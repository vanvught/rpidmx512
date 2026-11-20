/**
 * @file console.cpp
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

#include <cstring>

#include "console.h"
#include "firmware/ansi_colour.h"

namespace uart0 {
void Init();
void PutChar(int);
void Puts(const char*);
} // namespace uart0

namespace console {
void PutChar(int c) {
    uart0::PutChar(c);
}

void Puts(const char* s) {
    uart0::Puts(s);
}

void Write(const char* s, unsigned int n) {
    char c;

    while (((c = *s++) != 0) && (n-- != 0)) {
        PutChar(static_cast<int>(c));
    }
}

void Error(const char* s) {
    Write(ansi::Colours::Fg::kRed, sizeof(ansi::Colours::Fg::kRed) - 1);
    Write(s, strlen(s));
    Write(ansi::Colours::Fg::kDefault, sizeof(ansi::Colours::Fg::kDefault) - 1);
}

void __attribute__((cold)) Init() {
    uart0::Init();

    Write(ansi::Colours::Fg::kDefault, sizeof(ansi::Colours::Fg::kDefault) - 1);
    Write(ansi::Colours::Bg::kDefault, sizeof(ansi::Colours::Bg::kDefault) - 1);
}
} // namespace console
