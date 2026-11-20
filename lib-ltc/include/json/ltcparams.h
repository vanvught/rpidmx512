/**
 * @file ltcparams.h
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

#ifndef JSON_LTCPARAMS_H_
#define JSON_LTCPARAMS_H_

#include "configurationstore.h"
#include "json/ltcparamsconst.h"
#include "json/json_key.h"
#include "json/json_params_base.h"
#include "ltc.h"

namespace json {
class LtcParams : public JsonParamsBase<LtcParams> {
   public:
    struct RgbLedType {
        static constexpr uint32_t kWS28Xx = (1U << 0);
        static constexpr uint32_t kRgbpanel = (1U << 1);
    };

    LtcParams();

    LtcParams(const LtcParams&) = delete;
    LtcParams& operator=(const LtcParams&) = delete;

    LtcParams(LtcParams&&) = delete;
    LtcParams& operator=(LtcParams&&) = delete;

    void Load() { JsonParamsBase::Load(LtcParamsConst::kFileName); }
    void Store(std::string_view buffer);
    void Set(struct ltc::TimeCode* start_time_code, struct ltc::TimeCode* stop_time_code);

   protected:
    void Dump();

   private:
    static void SetSource(std::string_view value);
    // Output options
    static void SetDisableDisplayOled(std::string_view value);
    static void SetDisableMax7219(std::string_view value);
    static void SetDisableMidi(std::string_view value);
    static void SetDisableArtnet(std::string_view value);
    static void SetDisableLtc(std::string_view value);
    static void SetDisableRtpmidi(std::string_view value);
    static void SetDisableEtc(std::string_view value);
    // System clock / RTC
    static void SetShowSystime(std::string_view value);
    static void SetDisableTimesync(std::string_view value);
    // source=systime
    static void SetAutoStart(std::string_view value);
    static void SetGpsStart(std::string_view value);
    static void SetUtcOffset(std::string_view value);
    // source=internal
    static void SetFps(std::string_view value);
    static void SetStartFrame(std::string_view value);
    static void SetStartSecond(std::string_view value);
    static void SetStartMinute(std::string_view value);
    static void SetStartHour(std::string_view value);
    static void SetIgnoreStart(std::string_view value);
    static void SetStopFrame(std::string_view value);
    static void SetStopSecond(std::string_view value);
    static void SetStopMinute(std::string_view value);
    static void SetStopHour(std::string_view value);
    static void SetIgnoreStop(std::string_view value);
    // Art-Net
    static void SetTimecodeIp(std::string_view value);
    // LTC output
    static void SetLtcVolume(std::string_view value);
    // WS28xx Display
#if !defined(CONFIG_LTC_DISABLE_WS28XX)
    static void SetWS28xxEnable(std::string_view value);
#endif
#if !defined(CONFIG_LTC_DISABLE_RGB_PANEL)
    // RGB panel
    static void SetRgbpanelEnable(std::string_view value);
#endif

    static constexpr json::Key kLtcKeys[] = {
        // source
        MakeKey(SetSource, LtcParamsConst::kSource), //
        // Output options
        MakeKey(SetDisableDisplayOled, LtcParamsConst::kDisableDisplayOled), //
        MakeKey(SetDisableMax7219, LtcParamsConst::kDisableMax7219),         //
        MakeKey(SetDisableMidi, LtcParamsConst::kDisableMidi),               //
        MakeKey(SetDisableArtnet, LtcParamsConst::kDisableArtnet),           //
        MakeKey(SetDisableLtc, LtcParamsConst::kDisableLtc),                 //
        MakeKey(SetDisableRtpmidi, LtcParamsConst::kDisableRtpmidi),         //
        MakeKey(SetDisableEtc, LtcParamsConst::kDisableEtc),                 //
        // System clock / RTC
        MakeKey(SetShowSystime, LtcParamsConst::kShowSystime),         //
        MakeKey(SetDisableTimesync, LtcParamsConst::kDisableTimesync), //
        // source=systime
        MakeKey(SetAutoStart, LtcParamsConst::kAutoStart), //
        MakeKey(SetGpsStart, LtcParamsConst::kGpsStart),   //
        MakeKey(SetUtcOffset, LtcParamsConst::kUtcOffset), //
        // LTC output
        MakeKey(SetLtcVolume, LtcParamsConst::kLtcVolume), //
        // source=internal
        MakeKey(SetFps, LtcParamsConst::kFps),                 //
        MakeKey(SetStartFrame, LtcParamsConst::kStartFrame),   //
        MakeKey(SetStartSecond, LtcParamsConst::kStartSecond), //
        MakeKey(SetStartMinute, LtcParamsConst::kStartMinute), //
        MakeKey(SetStartHour, LtcParamsConst::kStartHour),     //
        MakeKey(SetIgnoreStart, LtcParamsConst::kIgnoreStart), //
        MakeKey(SetStopFrame, LtcParamsConst::kStopFrame),     //
        MakeKey(SetStopSecond, LtcParamsConst::kStopSecond),   //
        MakeKey(SetStopMinute, LtcParamsConst::kStopMinute),   //
        MakeKey(SetStopHour, LtcParamsConst::kStopHour),       //
        MakeKey(SetIgnoreStop, LtcParamsConst::kIgnoreStop),   //
        // Art-Net
        MakeKey(SetTimecodeIp, LtcParamsConst::kTimecodeIp), //
#if !defined(CONFIG_LTC_DISABLE_WS28XX)
        // WS28xx Display
        MakeKey(SetWS28xxEnable, LtcParamsConst::kWS28xxEnable), //
#endif
#if !defined(CONFIG_LTC_DISABLE_RGB_PANEL)
        // RGB panel
        MakeKey(SetRgbpanelEnable, LtcParamsConst::kRgbpanelEnable), //
#endif
    };

    inline static common::store::Ltc store_ltc;

    friend class JsonParamsBase<LtcParams>;
};
} // namespace json

#endif // JSON_LTCPARAMS_H_
