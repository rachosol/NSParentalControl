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


/* rachosol: sleep watcher for the temporary pause.
 *
 * Registers a PSC power-management module so the system tells the sysmodule
 * when the console is about to sleep or shut down. The temporary pause is
 * ended at that moment. Without this module the pause is not offered at all,
 * so it can never outlive a sleep.
 */

#pragma once

#include <switch.h>

namespace alefbet::pctrl::sleep_watcher {

    /*! @brief Opens psc:m. Must be called from __appInit, before smExit(). */
    void initializeService();

    /*! @brief Thread entry point: waits for power state changes forever. */
    void loop(void* arg);

}
