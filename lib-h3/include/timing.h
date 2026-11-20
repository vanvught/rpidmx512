/**
 * @file timing.h
 * @brief H2+/H3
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

#ifndef H3_TIMING_H_
#define H3_TIMING_H_

#include "h3.h"

namespace timing {

[[nodiscard]] inline uint32_t Micros() {
    return H3_TIMER->AVS_CNT1;
}

[[nodiscard]] inline uint32_t Millis() {
    return H3_TIMER->AVS_CNT0;
}

void DelayUs(uint32_t us, uint32_t offset = 0);

struct CpuTicks {
    uint32_t value;
    explicit CpuTicks(uint32_t raw_ticks) : value(raw_ticks) {}
};

inline void DelayUs(uint32_t micros, CpuTicks start_ticks) {
    DelayUs(micros, start_ticks.value);
}

[[nodiscard]] uint32_t UpTime();
} // namespace timing

#endif // H3_TIMING_H_
