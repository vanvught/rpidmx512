/**
 * @file debug_exception.cpp
 *
 */
/* Copyright (C) 2018-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#include <cstdio>

#include "h3.h"
#include "firmware/ansi_colour.h"

extern "C" void DebugException(unsigned int type, unsigned int address) {
    __sync_synchronize();

    puts(ansi::Colours::Fg::kRed);

    if (type == 0) {
        printf("\nUndefined exception at address: %p\n", (void*)address);
    } else if (type == 1) {
        printf("\nPrefetch abort at address: %p\n", (void*)address);
    } else if (type == 2) {
        uint32_t dfar;
        uint32_t dfsr;
        uint32_t sctlr;

        asm volatile("mrc p15, 0, %0, c6, c0, 0" : "=r"(dfar));
        asm volatile("mrc p15, 0, %0, c5, c0, 0" : "=r"(dfsr));
        asm volatile("mrc p15, 0, %0, c1, c0, 0" : "=r"(sctlr));

        printf("\nData abort at PC: %p\n", reinterpret_cast<void*>(address));

        printf("DFAR  = 0x%08x\n", static_cast<unsigned>(dfar));
        printf("DFSR  = 0x%08x\n", static_cast<unsigned>(dfsr));
        printf("SCTLR = 0x%08x\n", static_cast<unsigned>(sctlr));
    } else {
        printf("\nUnknown exception! [%u]\n", type);
    }

    puts(ansi::Colours::Fg::kDefault);

    H3_TIMER->WDOG0_MODE = 0;

    for (;;) {
    }
}
