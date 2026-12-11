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


#include "sleep_watcher.h"
#include "helpers.h"
#include "logger.h"

using namespace alefbet::pctrl::logger;

namespace alefbet::pctrl::sleep_watcher {

    namespace {
        // Arbitrary module id outside the range used by the system modules.
        // sys-clk registers 0x7E; this one must differ from it.
        constexpr u32 PscModuleIdPctrl = 0xA1;

        bool g_serviceReady = false;
    }

    void initializeService() {
        const ::Result rc = pscmInitialize();
        g_serviceReady = R_SUCCEEDED(rc);
        if(!g_serviceReady) {
            logError("[Sleep] Could not open psc:m, error %i:%i. Temporary pause disabled.\n", R_MODULE(rc), R_DESCRIPTION(rc));
        }
    }

    void loop(void* /*arg*/) {
        if(!g_serviceReady) {
            helpers::setTemporaryPauseAvailable(false);
            return;
        }

        PscPmModule module;
        const u32 dependencies[] = { PscPmModuleId_Fs };
        ::Result rc = pscmGetPmModule(&module, static_cast<PscPmModuleId>(PscModuleIdPctrl), dependencies, sizeof(dependencies) / sizeof(u32), true);
        if(R_FAILED(rc)) {
            logError("[Sleep] Could not register the PSC module, error %i:%i. Temporary pause disabled.\n", R_MODULE(rc), R_DESCRIPTION(rc));
            helpers::setTemporaryPauseAvailable(false);
            return;
        }

        helpers::setTemporaryPauseAvailable(true);
        logInfo("[Sleep] Sleep watcher started, temporary pause available\n");

        while(true) {
            rc = eventWait(&module.event, UINT64_MAX);
            if(R_FAILED(rc)) {
                continue;
            }

            PscPmState state;
            u32 flags = 0;
            if(R_FAILED(pscPmModuleGetRequest(&module, &state, &flags))) {
                continue;
            }

            if(state == PscPmState_ReadySleep || state == PscPmState_ReadyShutdown) {
                if(helpers::isTemporarilyPaused()) {
                    helpers::setTemporaryPause(false);
                    logInfo("[Sleep] Console going to %s: temporary pause ended\n", state == PscPmState_ReadySleep ? "sleep" : "shutdown");
                }
            }

            // Always acknowledge, otherwise the console cannot go to sleep
            pscPmModuleAcknowledge(&module, state);
        }
    }

}
