/*
 * NS Parental Control
 * Copyright (C) 2025 Tristan Israël
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "monitor.h"
#include "logger.h"
#include "helpers.h"
#include "database/settings.h"
#include "database/history_db.h"
#include "database/settings_db.h"
#include "notifications_controller.h"
#include <chrono>
#include <list>
#include <algorithm>
//#include "pctrl_screen.hpp"

using namespace alefbet::pctrl::logger;
using namespace alefbet::pctrl::helpers;
using namespace alefbet::pctrl::database::settings;
using namespace alefbet::pctrl::database::history;
using namespace std::chrono_literals;

constexpr std::chrono::minutes MainLoopDelayInMinutes = 1min;
constexpr std::chrono::nanoseconds MainLoopDelayInNanos = std::chrono::duration_cast<std::chrono::nanoseconds>(MainLoopDelayInMinutes);
constexpr u64 BlockConfirmationDelayInNanos = 10'000'000'000ULL; // Delay before confirming a block (user selected after the launch)
constexpr u64 UserSelectionPollDelayInNanos = 1'000'000'000ULL;  // Verification delay while the user is being selected
constexpr u64 UserSelectionMaxWaitInNanos = 120'000'000'000ULL;  // Maximum wait for the end of the user selection
constexpr u64 UserSelectionGracePeriodInNanos = 30'000'000'000ULL; // Maximum wait for a game to ask for the user after its launch
constexpr u64 ParentalLockShowMaxWaitInNanos = 10'000'000'000ULL; // rachosol: time for Ultrahand to open the lock screen
constexpr u64 EnforcementDelayInNanos = 5'000'000'000ULL; // Delay between two verifications of the rules while waiting

namespace {
    u64 nowInNanos() {
        return armTicksToNs(armGetSystemTick());
    }
}

namespace alefbet::pctrl::srv {

    /*! @brief Sleeps until the next iteration of the monitoring loop.
     *
     * The iterations are scheduled on fixed deadlines so that the processing time
     * of an iteration does not delay the following ones: one counted minute is
     * one real minute. After a long pause (console sleep) a new period starts.
     *
     * While waiting, the play rules are verified regularly so that a game
     * launched while the user is not allowed to play is stopped within a few
     * seconds instead of up to one minute.
     *
     * @param nextIterationNs Deadline of the current iteration (system tick in ns), updated in place.
     */
    void Monitor::waitForNextIteration(u64& nextIterationNs) {
        const u64 period = MainLoopDelayInNanos.count();
        nextIterationNs += period;

        u64 now = nowInNanos();
        if(now >= nextIterationNs) {
            nextIterationNs = now + period;
        }

        while(now < nextIterationNs) {
            svcSleepThread(std::min(nextIterationNs - now, EnforcementDelayInNanos));

            if(running_) {
                enforceRulesForRunningApplication();
            }

            now = nowInNanos();
        }
    }

    /*! @brief Checks whether the current user of the running application is known.
     *
     * Until the user is selected, the account service still returns the
     * previous user, so no decision can be taken:
     * - while the user selection ("Who is playing?") is displayed;
     * - for a title that does not have its user selected by the HOME menu
     *   before its launch, during the first seconds after the launch, until the
     *   user selection has been displayed and closed (a game may ask for the
     *   user after its loading screens). After UserSelectionGracePeriodInNanos
     *   the current user is used, for the games that never ask for the user.
     *
     * @param pid Process ID of the running application.
     * @return true if the current user can be used for the decisions.
     */
    bool Monitor::isUserContextSettled(u64 pid) {
        if(pid == 0) return false;

        if(pid != launchPid_) {
            // A new application has been launched
            launchPid_ = pid;
            launchTimeNs_ = nowInNanos();
            userSelectionSeen_ = false;
            userSelectedBeforeLaunch_ = isUserSelectedBeforeLaunch(getRunningApplicationTitleId(pid));
            logDebug("[Monitor] New application, user selected before launch: %s\n", userSelectedBeforeLaunch_ ? "yes" : "no");
        }

        if(isUserSelectionInProgress()) {
            userSelectionSeen_ = true;
            return false;
        }

        return userSelectedBeforeLaunch_ || userSelectionSeen_ ||
               nowInNanos() - launchTimeNs_ >= UserSelectionGracePeriodInNanos;
    }

    /*! @brief rachosol rs4: user whose rules apply to what is running.
     *
     * The current user (last user opened since the console started) when there
     * is one. Otherwise (homebrew forwarders, a game launched with R held, the
     * homebrew menu, right after the console started) the most restrictive user
     * of the console is chosen (core::pickFallbackUser), so that nothing runs
     * unlimited and its time is counted. The returned user is invalid only
     * when the console has no user.
     */
    structs::UserData Monitor::getEffectiveUser() {
        const auto current = getCurrentUser();
        if(current.isValid()) {
            lastFallbackUserId_.clear();
            return current;
        }

        const auto users = getUsersList();
        std::vector<core::FallbackCandidate> candidates;
        candidates.reserve(users.size());
        const auto now = getAdjustedCurrentTime();
        for(const auto& u : users) {
            const auto userId = accountUidToString(u.uid);
            const auto eval = core::evaluatePlayRules(getEffectiveDailyLimit(userId),
                                                      getUserUsageTimeForToday(u.uid),
                                                      now,
                                                      getGameStartTime(userId),
                                                      getBedtime(userId),
                                                      false,
                                                      false);
            candidates.push_back({eval.shouldBlock, eval.remainingTimeInMinutes});
        }

        const int index = core::pickFallbackUser(candidates);
        if(index < 0) return structs::UserData{};

        const auto& chosen = users[static_cast<size_t>(index)];
        const auto chosenId = accountUidToString(chosen.uid);
        if(chosenId != lastFallbackUserId_) {
            logInfo("[Monitor] No user selected: the rules of %s apply\n", chosen.nickname.c_str());
            lastFallbackUserId_ = chosenId;
        }
        return chosen;
    }

    /*! @brief rachosol rs4: counts and limits the album applet (homebrew menu).
     *
     * Only when no application is running: an application in the background
     * is handled by the regular rules. When the play time is over the lock
     * screen covers the applet. The applet is never terminated: killing a
     * library applet makes the HOME menu abort (qlaunch, LibraryAppletThread,
     * 2144-0001), tested on 21.1.0 with rs4.
     *
     * @param record Whether to record one minute of usage (monitoring loop only).
     */
    void Monitor::handleAlbumApplet(bool record) {
        if(getRunningApplicationPid() != 0) return;
        const u64 albumPid = getAlbumAppletPid();
        if(albumPid == 0) return;

        const auto user = getEffectiveUser();
        if(!user.isValid()) return;

        if(record) {
            constexpr u64 AlbumAppletProgramId = 0x010000000000100D;
            const auto& entry = addToHistory(user.uid, AlbumAppletProgramId, MainLoopDelayInMinutes.count());
            if(!entry.isValid()) logError("[Monitor] The usage of the homebrew menu could not be recorded\n");
        }

        bool outsidePlayWindow = false;
        if(!isUserOutOfPlayTime(user.uid, &outsidePlayWindow)) return;

        if((helpers::getParentalLockState() & helpers::ParentalLockActive) == 0) {
            logInfo("[Monitor] Homebrew menu (album) used by %s while not allowed to play: lock screen\n", user.nickname.c_str());
        }
        helpers::activateParentalLock(outsidePlayWindow ? helpers::ParentalLockOutsidePlayWindow : 0, user.uid);
    }

    /*! @brief Checks whether the running application must be stopped for its current user.
     *
     * Uses the same tamper-protected decision as the monitoring loop
     * (core::evaluatePlayRules) but does not record any usage. The current user
     * is read again at each call: it changes when a game asks for the user after
     * its launch.
     *
     * @param pid Process ID of the application the decision is about.
     * @param titleBlocked Set to true if the application is blocked because the title is blocked for the user (optional).
     * @return true if the application is still running and its user is not allowed to play.
     */
    bool Monitor::isRunningApplicationBlocked(u64 pid, bool* titleBlocked) {
        if(titleBlocked != nullptr) *titleBlocked = false;
        if(pid == 0 || getRunningApplicationPid() != pid) return false;

        // Until the user is selected, the current user is still the previous one
        if(!isUserContextSettled(pid)) return false;

        const auto user = getEffectiveUser();  // rachosol rs4: also without a selected user
        if(!user.isValid()) return false;

        auto settings = loadSettings();
        const bool isEnabled = !settings.contains(SETTING_ENABLED) ||
                               settings[SETTING_ENABLED].int_value != 0;
        if(!isEnabled) return false;

        // rachosol: temporary pause, nothing is blocked (also cancels a running countdown)
        if(helpers::isTemporarilyPaused()) return false;

        const auto& userId = accountUidToString(user.uid);
        const auto titleId = getRunningApplicationTitleId(pid);
        const auto eval = core::evaluatePlayRules(getEffectiveDailyLimit(userId),
                                                  getUserUsageTimeForToday(user.uid),
                                                  getAdjustedCurrentTime(),
                                                  getGameStartTime(userId),
                                                  getBedtime(userId),
                                                  false,
                                                  isTitleBlacklistedForUser(userId, titleId));

        if(eval.shouldBlock) {
            logInfo("[Monitor] Application used by %s while not allowed to play\n", user.nickname.c_str());
        }

        if(titleBlocked != nullptr) *titleBlocked = eval.titleBlocked;
        return eval.shouldBlock;
    }

    /*! @brief Stops the running application after the timeout countdown.
     *
     * Many games are launched before the user is selected: until then, the
     * current user is the previous one. The decision is therefore confirmed a few
     * seconds later before the countdown starts, and evaluated again during the
     * countdown, which is cancelled when the current user is allowed to play.
     * When the title is blocked for the user, the user is told why before the
     * countdown starts.
     *
     * @param pid Process ID of the running application.
     */
    void Monitor::stopApplication(u64 pid) {
        // rachosol: a blocked game suspended in the HOME menu is left there.
        // Pressing HOME now would resume it.
        const u64 titleId = getRunningApplicationTitleId(pid);
        if(helpers::getApplicationFocus(titleId).state == helpers::FocusState::OutOfFocus) {
            logDebug("[Monitor] The blocked application is suspended in the HOME menu\n");
            return;
        }

        // rachosol: the countdown was already shown for this game (it was suspended
        // and has been resumed): suspend it again at once.
        const bool alreadyWarned = (warnedPid_ == pid);

        if(!alreadyWarned) {
            svcSleepThread(BlockConfirmationDelayInNanos);
        }

        // Wait for the end of the user selection: the decision must be taken on the selected user
        for(u64 waited = 0 ; waited < UserSelectionMaxWaitInNanos && !isUserContextSettled(pid) ; waited += UserSelectionPollDelayInNanos) {
            svcSleepThread(UserSelectionPollDelayInNanos);
        }

        bool titleBlocked = false;
        if(!isRunningApplicationBlocked(pid, &titleBlocked)) {
            logInfo("[Monitor] The block is not confirmed, the application keeps running\n");
            return;
        }

        const AccountUid uid = getEffectiveUser().uid;  // rachosol: user of the parental lock screen

        if(alreadyWarned) {
            logInfo("[Monitor] The blocked application was resumed, suspending it again\n");
            if(helpers::stopCurrentApplication() == helpers::StopResult::Suspended) {
                NotificationsController::notifyGameSuspended();
            }
            lockIfStopped(pid, uid);
            return;
        }

        if(titleBlocked) {
            logInfo("[Monitor] The title is blocked for the user\n");
            NotificationsController::notifyTitleNotAllowed();
        }

        warnedPid_ = pid;
        service_->showScreenTimeout(pid, [this, pid]() {
            return isRunningApplicationBlocked(pid);
        });

        lockIfStopped(pid, uid);  // rachosol
    }

    /*! @brief rachosol: whether the play time of a user is over (daily limit or play window).
     *
     * Blocked titles are not considered: a blocked game is suspended, but the
     * console stays usable for the other games, without the lock screen.
     */
    bool Monitor::isUserOutOfPlayTime(const AccountUid& uid, bool* outsidePlayWindow) {
        if(!accountUidIsValid(&uid)) return false;

        const auto userId = accountUidToString(uid);
        const auto eval = core::evaluatePlayRules(getEffectiveDailyLimit(userId),
                                                  getUserUsageTimeForToday(uid),
                                                  getAdjustedCurrentTime(),
                                                  getGameStartTime(userId),
                                                  getBedtime(userId),
                                                  false,
                                                  false);
        if(outsidePlayWindow != nullptr) *outsidePlayWindow = eval.outsidePlayWindow;
        return eval.shouldBlock;
    }

    /*! @brief rachosol: lock screen after a stop, and last resort when the game is not suspended.
     *
     * When the play time is over, the lock screen is requested. If the game
     * could not be suspended (still in focus or focus unknown) and is still
     * blocked, it is kept running behind the lock screen; it is closed only
     * when the lock screen does not appear within 10 seconds (original
     * Ultrahand menu, another overlay open) or for a blocked title.
     */
    void Monitor::lockIfStopped(u64 pid, const AccountUid& uid) {
        bool outsidePlayWindow = false;
        const bool outOfPlayTime = isUserOutOfPlayTime(uid, &outsidePlayWindow);
        if(outOfPlayTime) {
            helpers::activateParentalLock(outsidePlayWindow ? helpers::ParentalLockOutsidePlayWindow : 0, uid);
        }

        if(getRunningApplicationPid() != pid) return;
        if(helpers::getApplicationFocus(getRunningApplicationTitleId(pid)).state == helpers::FocusState::OutOfFocus) return;
        if(!isRunningApplicationBlocked(pid)) return;   // allowed again meanwhile (extra time...)

        if(outOfPlayTime && helpers::waitForParentalLockShown(ParentalLockShowMaxWaitInNanos)) {
            logInfo("[Monitor] The game is not suspended but covered by the lock screen: it is not closed\n");
            return;
        }

        logError("[Monitor] Last resort: the game is not suspended nor covered by the lock screen, closing it\n");
        helpers::terminateCurrentApplication(false);
    }

    /*! @brief rachosol: lifts the lock screen when the user may play again (extra time, new day, ...). */
    void Monitor::refreshParentalLock() {
        AccountUid uid = {};
        if(!helpers::getParentalLockUser(uid)) {
            if((helpers::getParentalLockState() & helpers::ParentalLockActive) != 0) {
                helpers::clearParentalLock("no user");
            }
            return;
        }

        bool outsidePlayWindow = false;
        if(helpers::isTemporarilyPaused()) {
            helpers::clearParentalLock("temporary pause");
        } else if(!isUserOutOfPlayTime(uid, &outsidePlayWindow)) {
            helpers::clearParentalLock("play allowed again");
        } else {
            // The reason follows the rules: a playtime window moved from Home
            // Assistant turns "not time to play" into "no time left" (extra time offered)
            helpers::updateParentalLockReasons(outsidePlayWindow ? helpers::ParentalLockOutsidePlayWindow : 0);
            helpers::ensureParentalLockShown();
        }
    }

    /*! @brief Stops the running application if its user is not allowed to play. */
    void Monitor::enforceRulesForRunningApplication() {
        refreshParentalLock();  // rachosol

        const u64 pid = getRunningApplicationPid();

        // rachosol: nothing to enforce on a game suspended in the HOME menu
        if(pid != 0 && helpers::getApplicationFocus(getRunningApplicationTitleId(pid)).state == helpers::FocusState::OutOfFocus) {
            return;
        }

        if(isRunningApplicationBlocked(pid)) {
            stopApplication(pid);
        } else if(pid == 0 && helpers::isEnabled() && !helpers::isTemporarilyPaused()) {
            handleAlbumApplet(false);  // rachosol rs4: close the homebrew menu within seconds
        }
    }

    /*! @brief Starts the monitoring loop if not already running.
     *
     * This only sets a flag: the monitoring thread (created once at startup)
     * wakes up on its own. It cannot restart a thread that has exited, which
     * is why Monitor::loop never returns.
     */
    void Monitor::start() {
        if(running_) return;
        running_ = true;
    }

    /*! @brief Main monitoring loop that tracks application usage and enforces limits.
     *
     * The loop never exits: when the service is disabled it goes idle so that
     * the monitoring thread stays alive and automatically resumes when the
     * service is enabled again, either from the overlay (start()/stop()) or by
     * a remote command that only writes the enabled setting.
     */
    void Monitor::loop() {        
        logDebug("[Monitor] Starting monitoring loop\n");        
        structs::UserData user;
        u64 pid = 0;
        bool wasEnabled = false;
        bool wasPaused = false;
        u64 nextIterationNs = nowInNanos();

        while(true) {
            if(!running_) {
                // The enabled setting is the source of truth: a remote command
                // from Home Assistant writes it without calling start(), so the
                // monitor resumes on its own. Otherwise the console would stay
                // unmonitored while Home Assistant reports it as enabled.
                if(helpers::isEnabled()) {
                    running_ = true;
                    logInfo("[Monitor] Parental control enabled again, resuming\n");
                } else {
                    // Do nothing, but keep the thread alive so that the
                    // monitoring can be resumed with start()
                    if(wasEnabled) {
                        logInfo("[Monitor] Parental Control is now disabled.\n");
                        wasEnabled = false;
                    }
                    resetTimeJumpState(); // A long idle period must not be mistaken for a clock manipulation
                    svcSleepThread(500'000'000); // Wait for 500ms
                    nextIterationNs = nowInNanos();
                    continue;
                }
            }

            logDebug("[Monitor] Monitoring loop has started\n");
            auto settings = loadSettings();

            // Verify whether the service is enabled
            const bool isEnabled = !settings.contains(SETTING_ENABLED) ||
                                   settings[SETTING_ENABLED].int_value != 0;

            if(!isEnabled) {
                helpers::clearParentalLock("parental control disabled");
                if(wasEnabled) {
                    logInfo("[Monitor] Parental Control is now disabled.\n");
                    wasEnabled = false;
                }

                // Do not exit the loop: go idle so that the monitoring
                // automatically resumes when the service is enabled again
                resetTimeJumpState();
                svcSleepThread(MainLoopDelayInNanos.count());
                nextIterationNs = nowInNanos();
                continue;
            }

            if(!wasEnabled) {
                logInfo("[Monitoring] Parental control is now enabled.\n");
                wasEnabled = true;
            }

            // rachosol: temporary pause (in memory, ended by sleep, shutdown or a
            // command). Nothing is recorded nor enforced, as when disabled.
            if(helpers::isTemporarilyPaused()) {
                helpers::clearParentalLock("temporary pause");
                if(!wasPaused) {
                    logInfo("[Monitor] Temporary pause: usage not recorded\n");
                    wasPaused = true;
                }
                resetTimeJumpState();
                svcSleepThread(1'000'000'000ULL);
                nextIterationNs = nowInNanos();
                continue;
            }
            if(wasPaused) {
                logInfo("[Monitor] Temporary pause ended: usage recorded again\n");
                wasPaused = false;
            }

            if(!notified_) {
                NotificationsController::notifyMonitoringStarted();
                notified_ = true;
            }

            logDebug("[Monitor] Update usages\n");
            // Update time jump offset even when no game is running
            const auto adjustedTimeMinutes = getAdjustedCurrentTime();
            
            // Query the active application and user
            // and update the database
            pid = getRunningApplicationPid();
            u16 daily_limit = 0;            
            
            if(pid != 0) {
                const auto title_id = getRunningApplicationTitleId(pid);
                user = getEffectiveUser();  // rachosol rs4

                if(!isUserContextSettled(pid)) {
                    // The current user is still the previous one: neither record nor evaluate this minute
                    logDebug("[Monitor] The user is being selected\n");
                } else if(helpers::getApplicationFocus(title_id).state == helpers::FocusState::OutOfFocus) {
                    // rachosol: a game suspended in the HOME menu is not being played
                    logDebug("[Monitor] The application is suspended: minute not recorded\n");
                } else if(user.isValid()) {
                    logDebug("[Monitor] Title %i is currently in used by %s. Updating history.\n", title_id, user.nickname.c_str());                    

                    const auto& entry = addToHistory(user.uid, title_id, MainLoopDelayInMinutes.count());

                    if(!entry.isValid()) {
                        logError("[Monitor] The usage could not be recorded\n");
                        // Never skip the wait, otherwise the loop would spin without pausing
                        waitForNextIteration(nextIterationNs);
                        continue;
                    }

                    const auto totalDuration = getUserUsageTimeForToday(user.uid);                    

                    const auto& userId = accountUidToString(user.uid);
                    daily_limit = getEffectiveDailyLimit(userId);

                    const auto gameStartTime = getGameStartTime(userId);
                    const auto bedtime = getBedtime(userId);

                    bool showRemainingTime = false;
                    if(settings.contains(SETTING_SHOW_REMAINING_TIME)) {
                        showRemainingTime = settings[SETTING_SHOW_REMAINING_TIME].int_value > 0;
                    }

                    // Pure enforcement decision (tamper-protected time + play window + daily limit + blocked titles)
                    const auto eval = core::evaluatePlayRules(daily_limit, totalDuration, adjustedTimeMinutes, gameStartTime, bedtime, showRemainingTime,
                                                              isTitleBlacklistedForUser(userId, title_id));

                    logDebug("[Monitor] Remaining time for user %s is %i minutes. Daily limit=%i\n", user.nickname.c_str(), eval.remainingTimeInMinutes, daily_limit);

                    if(eval.outsidePlayWindow) {
                        logInfo("[Monitor] Current time %s is outside the play window (%s to %s) for user %s\n", formatTimeInMinutes(adjustedTimeMinutes).c_str(), formatTimeInMinutes(gameStartTime).c_str(), formatTimeInMinutes(bedtime).c_str(), user.nickname.c_str());
                    }

                    if(!eval.shouldBlock && warnedPid_ == pid) {
                        warnedPid_ = 0; // Allowed again (extra time): a new block shows the countdown again
                    }

                    if(eval.shouldNotify) {
                        NotificationsController::notifyRemainingTime(eval.remainingTimeInMinutes);
                    } else if(eval.shouldBlock) {
                        logInfo("[Monitor] Timeout for the user %s\n", user.nickname.c_str());
                        stopApplication(pid);
                    }
                } else {
                    logDebug("[Monitor] No user found\n");
                }
            } else {
                logDebug("[Monitor] No title running\n");
                handleAlbumApplet(true);  // rachosol rs4

                if(currentTitle_ > 0) {
                    logDebug("[Monitor] The game has been closed\n");

                    currentTitle_ = 0;
                }
            }

            logDebug("[Monitoring] loop\n");
            waitForNextIteration(nextIterationNs);
        }
    }

    /*! @brief Puts the monitoring loop to sleep and resets notification state.
     *
     * The loop does not exit: it goes idle and resumes when start() is called
     * again or when the enabled setting is set back to 1.
     */
    void Monitor::stop() {
        logInfo("[Monitor] Stopping monitor\n");
        running_ = false;
        notified_ = false;
    }

}