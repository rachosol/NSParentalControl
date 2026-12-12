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

#include "lock_screen.h"
#include <cstring>
#include "logger.h"
#include "AppContext.h"
#include "helpers/ipc_helpers.h"
#include "i18n/i18n.h"

using namespace alefbet::pctrl;
using namespace alefbet::pctrl::i18n;
using namespace alefbet::pctrl::logger;

namespace {
    constexpr u32 RefreshEveryFrames = 60;      ///< About once per second
    constexpr u32 LockActive = 0x01;            ///< Same bits as helpers::ParentalLock* in the sysmodule
    constexpr u32 LockOutsidePlayWindow = 0x02;

    // Colours (RGBA4444)
    const tsl::Color Background(0x1, 0x1, 0x2, 0xF);
    const tsl::Color Accent(0xF, 0x8, 0x2, 0xF);
    const tsl::Color TextMain(0xF, 0xF, 0xF, 0xF);
    const tsl::Color TextDim(0xA, 0xA, 0xB, 0xF);
    const tsl::Color ButtonFill(0x2, 0x3, 0x4, 0xF);
    const tsl::Color ButtonSelected(0x0, 0xB, 0xF, 0xF);
    const tsl::Color ErrorColor(0xF, 0x4, 0x4, 0xF);

    constexpr s32 ButtonWidth = 440;
    constexpr s32 ButtonHeight = 40;
    constexpr s32 FirstButtonY = 268;
    constexpr s32 ButtonSpacing = 58;

    void drawCentered(tsl::gfx::Renderer* renderer, const std::string& text, s32 w, s32 y, u32 size, const tsl::Color& color) {
        const auto [textWidth, textHeight] = renderer->getTextDimensions(text, false, size);
        (void)textHeight;
        renderer->drawString(text, false, (w - textWidth) / 2, y, size, color);
    }

    /*! @brief Clock icon drawn with primitives (own design). */
    void drawClock(tsl::gfx::Renderer* renderer, s32 cx, s32 cy, s32 r) {
        for(s32 t = 0 ; t < 4 ; t++) {
            renderer->drawCircle(cx, cy, r - t, false, Accent);
        }
        renderer->drawRect(cx - 2, cy - (r * 3) / 5, 4, (r * 3) / 5, Accent);   // minute hand (12)
        renderer->drawRect(cx, cy - 2, (r * 2) / 5, 4, Accent);                 // hour hand (3)
        renderer->drawCircle(cx, cy, 4, true, Accent);
    }
}

namespace alefbet::pctrl::lock {

    bool isLockModeRequested(int argc, char** argv) {
        for(int i = 1 ; i < argc ; i++) {
            if(argv[i] != nullptr && std::strcmp(argv[i], "--lock") == 0) {
                return true;
            }
        }
        return false;
    }

    void prepareLockMode() {
        tsl::disableHiding = true;          // HOME, POWER and the combo do not hide it
        tsl::overrideBackButton = true;     // B does not close it
        tsl::forceFullscreenLayer = true;   // whole screen, framebuffer scaled
        tsl::parentalLockActive.store(true, std::memory_order_release);
        ult::DefaultFramebufferWidth = FramebufferWidth;
        ult::DefaultFramebufferHeight = FramebufferHeight;
    }
}

LockScreenGui::LockScreenGui() {
}

LockScreenGui::~LockScreenGui() {
}

tsl::elm::Element* LockScreenGui::createUI() {
    refreshState();
    return new tsl::elm::CustomDrawer([this](tsl::gfx::Renderer* renderer, s32 x, s32 y, s32 w, s32 h) {
        draw(renderer, x, y, w, h);
    });
}

void LockScreenGui::draw(tsl::gfx::Renderer* renderer, s32 x, s32 y, s32 w, s32 h) {
    (void)x; (void)y; (void)h;
    w = tsl::cfg::FramebufferWidth;

    renderer->fillScreen(Background);
    drawClock(renderer, w / 2, 92, 46);

    const bool outsideWindow = (lockState_ & LockOutsidePlayWindow) != 0;
    drawCentered(renderer, outsideWindow ? tr("It's not time to play.") : tr("You can't play anymore today."), w, 186, 28, TextMain);
    drawCentered(renderer, tr("The game is suspended."), w, 222, 18, TextDim);

    if(mode_ == Mode::Pin) {
        drawPin(renderer, w);
    } else {
        drawMenu(renderer, w);
    }

    drawCentered(renderer, tr("Press POWER to put the console to sleep."), w, 414, 15, TextDim);
}

void LockScreenGui::drawMenu(tsl::gfx::Renderer* renderer, s32 w) {
    const std::string labels[ActionCount] = { tr("Request extra time"), tr("Disable parental control") };
    const std::string* statuses[ActionCount] = { &extraTimeStatus_, &disableStatus_ };

    const s32 left = (w - ButtonWidth) / 2;
    for(int i = 0 ; i < ActionCount ; i++) {
        const s32 top = FirstButtonY + i * ButtonSpacing;
        const bool selected = (i == selected_);
        if(selected) {
            renderer->drawRoundedRect(left - 3, top - 3, ButtonWidth + 6, ButtonHeight + 6, 12, ButtonSelected);
        }
        renderer->drawRoundedRect(left, top, ButtonWidth, ButtonHeight, 10, ButtonFill);
        drawCentered(renderer, labels[i], w, top + 27, 19, TextMain);
        if(!statuses[i]->empty()) {
            drawCentered(renderer, *statuses[i], w, top + ButtonHeight + 15, 14, Accent);
        }
    }
}

void LockScreenGui::drawPin(tsl::gfx::Renderer* renderer, s32 w) {
    drawCentered(renderer, tr("Please enter Admin PIN"), w, 270, 19, TextMain);

    const s32 spacing = 44;
    const s32 left = w / 2 - (3 * spacing) / 2;
    for(size_t i = 0 ; i < 4 ; i++) {
        renderer->drawCircle(left + static_cast<s32>(i) * spacing, 306, 12, pin_.size() > i, TextMain);
    }

    if(pinError_) {
        drawCentered(renderer, tr("PIN is incorrect"), w, 350, 17, ErrorColor);
        drawCentered(renderer, tr("Press A to retry, B to cancel"), w, 374, 15, TextDim);
    }
}

void LockScreenGui::update() {
    if(closing_) return;
    if(framesUntilRefresh_ > 0) {
        framesUntilRefresh_--;
        return;
    }
    framesUntilRefresh_ = RefreshEveryFrames;
    refreshState();
}

/*! @brief Reads the lock state; closes when the user may play again or when the sysmodule cannot be reached. */
void LockScreenGui::refreshState() {
    u32 state = 0;
    if(!ipc::getParentalLockState(state)) {
        logError("[Lock] Could not read the lock state, closing the lock screen\n");
        closeLockScreen();
        return;
    }

    lockState_ = state;
    if((state & LockActive) == 0) {
        logInfo("[Lock] The lock was lifted, closing the lock screen\n");
        closeLockScreen();
        return;
    }

    if(mode_ == Mode::Menu) {
        const auto status = ipc::getExtraTimeRequestStatus();
        if(status.result == 0xFF) return;
        const std::string waiting = tr("Waiting for approval");
        if(status.pending != 0) {
            extraTimeStatus_ = waiting;
        } else if(extraTimeStatus_ == waiting) {
            extraTimeStatus_.clear();
        }
    }
}

void LockScreenGui::requestExtraTime() {
    const auto result = ipc::requestExtraTime();
    switch(result.result) {
        case 0:
        case 1: extraTimeStatus_ = tr("Waiting for approval"); break;
        case 2: extraTimeStatus_ = tr("No user / app started"); break;
        case 3: extraTimeStatus_ = tr("Home Assistant is not available"); break;
        case 4: extraTimeStatus_ = tr("Remote settings are blocked"); break;
        case 5: extraTimeStatus_ = tr("Parental control is disabled"); break;
        default: extraTimeStatus_ = tr("Unavailable"); break;
    }
}

void LockScreenGui::closeLockScreen() {
    if(closing_) return;
    closing_ = true;
    tsl::parentalLockActive.store(false, std::memory_order_release);
    tsl::disableHiding = false;
    tsl::Overlay::get()->close();
}

bool LockScreenGui::handleInput(u64 keysDown, u64 keysHeld, const HidTouchState &touchPos, HidAnalogStickState joyStickPosLeft, HidAnalogStickState joyStickPosRight) {
    (void)keysHeld; (void)touchPos; (void)joyStickPosLeft; (void)joyStickPosRight;
    if(closing_ || keysDown == 0) return true;   // all input is captured

    if(mode_ == Mode::Menu) {
        if(keysDown & (HidNpadButton_Up | HidNpadButton_StickLUp)) {
            selected_ = (selected_ + ActionCount - 1) % ActionCount;
        } else if(keysDown & (HidNpadButton_Down | HidNpadButton_StickLDown)) {
            selected_ = (selected_ + 1) % ActionCount;
        } else if(keysDown & HidNpadButton_A) {
            if(selected_ == ActionExtraTime) {
                requestExtraTime();
            } else {
                mode_ = Mode::Pin;
                pin_.clear();
                pinError_ = false;
                disableStatus_.clear();
            }
        }
        return true;
    }

    // PIN: four presses of any button or stick direction, like the admin panel
    if(pinError_) {
        if(keysDown & HidNpadButton_A) {
            pin_.clear();
            pinError_ = false;
        } else if(keysDown & HidNpadButton_B) {
            mode_ = Mode::Menu;
            pin_.clear();
            pinError_ = false;
        }
        return true;
    }

    if(pin_.size() < 4) {
        pin_.push_back(keysDown);
    }
    if(pin_.size() == 4) {
        if(!ipc::verifyPin(pin_)) {
            pinError_ = true;
        } else if(ipc::setTemporaryPause(true)) {
            logInfo("[Lock] Parental control paused from the lock screen\n");
            closeLockScreen();
        } else {
            pin_.clear();
            mode_ = Mode::Menu;
            disableStatus_ = tr("Unavailable");
        }
    }
    return true;
}
