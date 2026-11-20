/**
 * @file config.h
 *
 */
/* Copyright (C) 2021 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef CONFIG_H_
#define CONFIG_H_

#include "ip4/ip4_address.h"

namespace dmx {
inline constexpr auto kUdpPortDmxStart = 50000U;
inline constexpr auto kUdpPortRdmStart = 51000U;

inline constexpr auto kControllerUdpPortDmxStart = 40000U;
inline constexpr auto kControllerUdpPortRdmStart = 41000U;

inline constexpr auto kDmxMulticastIp = network::ConvertToUint(239, 255, 0, 1);
inline constexpr auto kRdmMulticastIp = network::ConvertToUint(239, 255, 0, 2);

inline constexpr auto kControllerIp = network::ConvertToUint(127, 0, 0, 1);
} // namespace dmx

#endif /* CONFIG_H_ */
