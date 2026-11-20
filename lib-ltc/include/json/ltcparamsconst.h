/**
 * @file ltcparamsconst.h
 *
 */
/* Copyright (C) 2025 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef JSON_LTCPARAMSCONST_H_
#define JSON_LTCPARAMSCONST_H_

#include "json/json_key.h"

namespace json {
struct LtcParamsConst {
    static constexpr char kFileName[] = "ltc.json";

    static constexpr auto kSource = json::MakeKey("source");
    // System time
    static constexpr auto kAutoStart = json::MakeKey("auto_start");
    static constexpr auto kGpsStart = json::MakeKey("gps_start");
    static constexpr auto kUtcOffset = json::MakeKey("utc_offset");
    // Output options
    static constexpr auto kDisableDisplayOled = json::MakeKey("disable_display");
    static constexpr auto kDisableMax7219 = json::MakeKey("disable_max7219");
    static constexpr auto kDisableMidi = json::MakeKey("disable_midi");
    static constexpr auto kDisableArtnet = json::MakeKey("disable_artnet");
    static constexpr auto kDisableLtc = json::MakeKey("disable_ltc");
    static constexpr auto kDisableRtpmidi = json::MakeKey("disable_rtp-midi");
    static constexpr auto kDisableEtc = json::MakeKey("disable_etc");
    // System clock / RTC
    static constexpr auto kShowSystime = json::MakeKey("show_systime");
    static constexpr auto kDisableTimesync = json::MakeKey("disable_timesync");
    // NTP
    static constexpr auto kNtpEnable = json::MakeKey("ntp_enable");
    static constexpr auto kNtpYear = json::MakeKey("year");
    static constexpr auto kNtpMonth = json::MakeKey("month");
    static constexpr auto kNtpDay = json::MakeKey("day");
    // LTC
    static constexpr auto kLtcVolume = json::MakeKey("volume");
    // Art-Net
    static constexpr auto kTimecodeIp = json::MakeKey("timecode_ip");
    // source=internal
    static constexpr auto kFps = json::MakeKey("fps");
    static constexpr auto kStartFrame = json::MakeKey("start_frame");
    static constexpr auto kStartSecond = json::MakeKey("start_second");
    static constexpr auto kStartMinute = json::MakeKey("start_minute");
    static constexpr auto kStartHour = json::MakeKey("start_hour");
    static constexpr auto kIgnoreStart = json::MakeKey("ignore_start");
    static constexpr auto kStopFrame = json::MakeKey("stop_frame");
    static constexpr auto kStopSecond = json::MakeKey("stop_second");
    static constexpr auto kStopMinute = json::MakeKey("stop_minute");
    static constexpr auto kStopHour = json::MakeKey("stop_hour");
    static constexpr auto kIgnoreStop = json::MakeKey("ignore_stop");
    static constexpr auto kAltFunction = json::MakeKey("alt_function");
    static constexpr auto kSkipSeconds = json::MakeKey("skip_seconds");
    static constexpr auto kSkipFree = json::MakeKey("skip_free");
    // OSC
    static constexpr auto kOscEnable = json::MakeKey("osc_enable");
    static constexpr auto kOscPort = json::MakeKey("osc_port");
    // WS28xx Display
    static constexpr auto kWS28xxEnable = json::MakeKey("ws28xx_enable");
    // RGB panel
    static constexpr auto kRgbpanelEnable = json::MakeKey("rgbpanel_enable");
};
} // namespace json

#endif // JSON_LTCPARAMSCONST_H_
