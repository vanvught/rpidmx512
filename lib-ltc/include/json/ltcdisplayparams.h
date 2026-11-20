/**
 * @file ltcdisplayparams.h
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

#ifndef JSON_LTCDISPLAYPARAMS_H_
#define JSON_LTCDISPLAYPARAMS_H_

#include "configurationstore.h"
#include "json/ltcdisplayparamsconst.h"
#include "json/json_key.h"
#include "json/json_params_base.h"

namespace json {
class LtcDisplayParams : public JsonParamsBase<LtcDisplayParams> {
   public:
    LtcDisplayParams();

    LtcDisplayParams(const LtcDisplayParams&) = delete;
    LtcDisplayParams& operator=(const LtcDisplayParams&) = delete;

    LtcDisplayParams(LtcDisplayParams&&) = delete;
    LtcDisplayParams& operator=(LtcDisplayParams&&) = delete;

    void Load() { JsonParamsBase::Load(LtcDisplayParamsConst::kFileName); }
    void Store(std::string_view buffer);
    void Set();

   protected:
    void Dump();

   private:
    static void SetOledIntensity(std::string_view value);
    static void SetRotaryFullstep(std::string_view value);
    static void SetMaX7219Type(std::string_view value);
    static void SetMaX7219Intensity(std::string_view value);
    static void SetPixelType(std::string_view value);
    static void SetInfoMsg(std::string_view value);

    static constexpr json::Key kLtcDisplayKeys[] = {
        MakeKey(SetOledIntensity, LtcDisplayParamsConst::kOledIntensity),       //
        MakeKey(SetRotaryFullstep, LtcDisplayParamsConst::kRotaryFullstep),     //
        MakeKey(SetMaX7219Type, LtcDisplayParamsConst::kMax7219Type),           //
        MakeKey(SetMaX7219Intensity, LtcDisplayParamsConst::kMax7219Intensity), //
        MakeKey(SetPixelType, LtcDisplayParamsConst::kPixelType),               //
        MakeKey(SetInfoMsg, LtcDisplayParamsConst::kInfoMsg),                   //
    };

    inline static common::store::LtcDisplay store_ltcdisplay;

    friend class JsonParamsBase<LtcDisplayParams>;
};
} // namespace json

#endif // JSON_LTCDISPLAYPARAMS_H_
