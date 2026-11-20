/**
 * @file rdm_device.cpp
 *
 */
/* Copyright (C) 2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#include "firmware/firmwareversion.h"

#ifndef _TIME_STAMP_
#define _TIME_STAMP_ 0
#endif // _TIME_STAMP_

namespace rdm::device {
static constexpr char kRootLabel[] =
#ifdef CONFIG_RDM_DEVICE_ROOT_LABEL
    CONFIG_RDM_DEVICE_ROOT_LABEL;
#elifdef RASPPI
    "Raspberry Pi RDM Device";
#elifdef __linux__
    "Linux RDM Device";
#elifdef __APPLE__
    "MacOS RDM Device";
#else
    "RDM Device";
#endif // CONFIG_RDM_DEVICE_ROOT_LABEL

const char* RootLabel(uint8_t& length) {
    length = sizeof(rdm::device::kRootLabel) - 1;
    return kRootLabel;
}
uint16_t DeviceModel() {
    return 0;
}

uint32_t BootSoftwareVersionId() {
    return 0;
}

uint32_t SoftwareVersionId() {
    return _TIME_STAMP_;
}

const char* SoftwareVersionLabel(uint32_t& length) {
    const auto& info = FirmwareVersion::Instance().GetVersion();
    length = static_cast<uint32_t>(info.software_version.size());
    return info.software_version.data();
}
} // namespace rdm::device