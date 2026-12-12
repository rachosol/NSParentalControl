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

#pragma once

#include "switch.h"
#include <tesla.hpp>
#include <string>
#include <vector>

namespace alefbet::pctrl::lock {

    // rachosol: size of the framebuffer of the lock screen. It is scaled to the
    // whole screen (tsl::forceFullscreenLayer) and uses about as much memory
    // as the usual 448x720 overlay framebuffer (the overlay heap is 4 MB on HOS 21).
    constexpr u16 FramebufferWidth = 768;
    constexpr u16 FramebufferHeight = 432;

    /*! @brief Whether the overlay was opened in lock mode ("--lock"). */
    bool isLockModeRequested(int argc, char** argv);

    /*! @brief Prepares the overlay framework for the full-screen lock screen (before tsl::loop). */
    void prepareLockMode();
}

/*! @brief rachosol: full-screen lock screen shown when the play time is over.
 *
 * Opened by Ultrahand (rachosol fork) when the sysmodule requests it. It cannot
 * be closed with B, HOME or the overlay combo: it closes by itself when the
 * user may play again (extra time, temporary pause, parental control disabled)
 * or when the sysmodule cannot be reached.
 */
class LockScreenGui : public tsl::Gui {
public:
    LockScreenGui();
    ~LockScreenGui();

    tsl::elm::Element* createUI() override;
    void update() override;
    virtual bool handleInput(u64 keysDown, u64 keysHeld, const HidTouchState &touchPos, HidAnalogStickState joyStickPosLeft, HidAnalogStickState joyStickPosRight) override;

private:
    enum class Mode { Menu, Pin };
    enum class Action { ExtraTime, Sleep, Disable };
    std::vector<Action> actions() const;
    std::string* statusFor(Action action);

    void draw(tsl::gfx::Renderer* renderer, s32 x, s32 y, s32 w, s32 h);
    void drawMenu(tsl::gfx::Renderer* renderer, s32 w);
    void drawPin(tsl::gfx::Renderer* renderer, s32 w);
    void refreshState();
    void requestExtraTime();
    void requestSleep();
    void closeLockScreen();

    Mode mode_ = Mode::Menu;
    int selected_ = 0;
    u32 lockState_ = 0x01;
    u32 framesUntilRefresh_ = 0;
    std::string extraTimeStatus_;
    std::string disableStatus_;
    std::string sleepStatus_;
    std::vector<u64> pin_;
    bool pinError_ = false;
    bool closing_ = false;
};
