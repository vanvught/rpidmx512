/**
 * @file modeparams.cpp
 *
 */
/* Copyright (C) 2025-2026 by Arjan van Vught mailto:info@gd32-dmx.org
*
* Permission is hereby granted, free of charge, to any person obtaining a copy
* of this software and associated documentation files (the "Software"), to deal
* in the Software without restriction, including without limitation the rights
* to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
* copies of the Software, and to permit persons to whom the Software is
* furnished to do so, subject to the following conditions:

* The above copyright notice and this permission notice shall be included in
* all copies or substantial portions of the Software.

* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
* LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
* OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
* THE SOFTWARE.
*/

#include <cstdint>

#include "json/modeparams.h"
#include "json/modeparamsconst.h"
#include "json/dmxnodeparamsconst.h"
#include "json/sparkfundmxparamsconst.h"
#include "json/json_parser.h"
#include "json/json_parsehelper.h"
#include "configstore.h"
#include "configurationstore.h"
#include "dmxnode.h"
#include "common/utils/utils_flags.h"
#include "firmware/debug/debug_printbits.h"
#include "firmware/debug/debug_debug.h"
#include "l6470dmx_debug.h"

using common::store::l6470dmx::mode::Flags;

namespace json {
ModeParams::ModeParams(uint32_t motor_index) : motor_index_(motor_index) {
    DEBUG_PRINTF("Motor index: %u", motor_index_);

    assert(motor_index < common::store::l6470dmx::kMaxMotors);
    strncpy(file_name_, SparkFunDmxParamsConst::kFileNameMotor, sizeof(file_name_));
    file_name_[5] = static_cast<char>(motor_index + '0');

    ConfigStore::Instance().DmxL6470CopyModeIndexed(motor_index, &store_mode);
}

void ModeParams::SetDmxMode(std::string_view value) {
    if (value.size() == 1) {
        const auto kMode = json::ParseValue<uint8_t>(value);
        if (kMode < L6470DMXMODE_UNDEFINED) {
            store_mode.dmx_mode = kMode;
        }
    }
}

void ModeParams::SetDmxStartAddress(std::string_view value) {
    store_mode.dmx_start_address = ParseValue<uint16_t>(value);
}

void ModeParams::SetMaxSteps(std::string_view value) {
    store_mode.max_steps = ParseValue<uint32_t>(value);
}

void ModeParams::SetSwitchAct(std::string_view value) {
    if (value == "copy") {
        store_mode.switch_action = L6470_ABSPOS_COPY;
    }
}

void ModeParams::SetSwitchDir(std::string_view value) {
    if (value == "forward") {
        store_mode.switch_dir = L6470_DIR_FWD;
    }
}

void ModeParams::SetSwitchSps(std::string_view value) {
    store_mode.switch_steps_per_sec = ParseValue<uint32_t>(value);
}

void ModeParams::SetSwitch(std::string_view value) {
    if (value.size() != 1) {
        return;
    }

    store_mode.flags = common::SetFlagValue(store_mode.flags, Flags::Flag::kUseSwitch, value.front() != '0');
}

void ModeParams::Store(std::string_view buffer) {
    store_mode.flags = 0;
    store_mode.dmx_mode = L6470DMXMODE_UNDEFINED;
    store_mode.dmx_start_address = dmxnode::kAddressInvalid;
    store_mode.switch_action = L6470_ABSPOS_RESET;
    store_mode.switch_dir = L6470_DIR_REV;

    ParseJsonWithTable(buffer, kModeKeys);
    ConfigStore::Instance().DmxL6470StoreModeIndexed(motor_index_, &store_mode);

    Dump();
}

void ModeParams::Dump() {
    if constexpr (kDebugL6470DmxEnabled) {
        const auto kFlags = store_mode.flags;
        debug::PrintBits(kFlags);
        printf("flags=%.4x\n", static_cast<unsigned>(kFlags));
        printf(" %s=%u\n", ModeParamsConst::kDmxMode.name, static_cast<unsigned>(store_mode.dmx_mode));
        printf(" %s=%u\n", DmxNodeParamsConst::kDmxStartAddress.name, static_cast<unsigned>(store_mode.dmx_start_address));

        for (uint32_t i = 0; i < common::store::l6470dmx::mode::kMaxDmxFootprint; i++) {
            printf(" SlotInfo\n");
            printf("  Slot:%u %2x:%4x\n", static_cast<unsigned>(i), store_mode.slot_info[i].type, store_mode.slot_info[i].category);
        }

        printf(" %s=%u steps\n", ModeParamsConst::kMaxSteps.name, static_cast<unsigned>(store_mode.max_steps));
        printf(" %s=%u\n", ModeParamsConst::kSwitchAct.name, static_cast<unsigned>(store_mode.switch_action));
        printf(" %s=%u\n", ModeParamsConst::kSwitchDir.name, static_cast<unsigned>(store_mode.switch_dir));
        printf(" %s=%u step/s\n", ModeParamsConst::kSwitchSps.name, static_cast<unsigned>(store_mode.switch_steps_per_sec));
        printf(" %s=%u\n", ModeParamsConst::kSwitch.name, static_cast<unsigned>(common::IsFlagSet(kFlags, common::store::l6470dmx::mode::Flags::Flag::kUseSwitch)));
    }
}
} // namespace json