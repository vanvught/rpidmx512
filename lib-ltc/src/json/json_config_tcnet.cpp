/**
 * @file json_config_tcnet.cpp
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

#include <json/tcnetparams.h>
#include <json/tcnetparamsconst.h>
#include <cstdint>
#include <utility>

#include "json/json_helpers.h"
#include "tcnet.h"

namespace json::config {
uint32_t GetTcNet(char* buffer, uint32_t length) {
    auto& tcnet = *TCNet::Get();
    char layer[2] = {tcnet::GetLayer(tcnet.GetLayer()), 0};

    return json::helpers::Serialize(buffer, length, [&](JsonDoc& doc) {
        doc[TcNetParamsConst::kNodeName.name] = tcnet.GetNodeName();
        doc[TcNetParamsConst::kLayer.name] = layer;
        doc[TcNetParamsConst::kTimecodeType.name] = static_cast<uint32_t>(tcnet::kFps[std::to_underlying(tcnet.GetTimeCodeType())]);
        doc[TcNetParamsConst::kUseTimecode.name] = tcnet.GetUseTimeCode();
    });
}

void SetTcNet(const char* buffer, uint32_t size) {
    ::json::TcNetParams tcnet_params;
    tcnet_params.Store(std::string_view{buffer, size});
    tcnet_params.Set();
}
} // namespace json::config