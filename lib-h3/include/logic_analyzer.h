/**
 * @file logic_analyzer.h
 *
 */
/* Copyright (C) 2023-2025 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifndef LOGIC_ANALYZER_H_
#define LOGIC_ANALYZER_H_

#include "board/logic_analyzer.h"
#if defined(LOGIC_ANALYZER)
#include "h3.h"
#endif // LOGIC_ANALYZER

namespace logic_analyzer
{
inline void Init()
{
#if defined(LOGIC_ANALYZER)
#if defined(LOGIC_ANALYZER_CH0_GPIO_PINx)
    H3GpioFsel(LOGIC_ANALYZER_CH0_GPIO_PINx, GPIO_FSEL_OUTPUT);
    H3GpioClr(LOGIC_ANALYZER_CH0_GPIO_PINx);
#endif // LOGIC_ANALYZER_CH0_GPIO_PINx

#if defined(LOGIC_ANALYZER_CH1_GPIO_PINx)
    H3GpioFsel(LOGIC_ANALYZER_CH1_GPIO_PINx, GPIO_FSEL_OUTPUT);
    H3GpioClr(LOGIC_ANALYZER_CH1_GPIO_PINx);
#endif // LOGIC_ANALYZER_CH1_GPIO_PINx

#if defined(LOGIC_ANALYZER_CH2_GPIO_PINx)
    H3GpioFsel(LOGIC_ANALYZER_CH2_GPIO_PINx, GPIO_FSEL_OUTPUT);
    H3GpioClr(LOGIC_ANALYZER_CH2_GPIO_PINx);
#endif // LOGIC_ANALYZER_CH2_GPIO_PINx

#if defined(LOGIC_ANALYZER_CH3_GPIO_PINx)
    H3GpioFsel(LOGIC_ANALYZER_CH3_GPIO_PINx, GPIO_FSEL_OUTPUT);
    H3GpioClr(LOGIC_ANALYZER_CH3_GPIO_PINx);
#endif // LOGIC_ANALYZER_CH3_GPIO_PINx

#if defined(LOGIC_ANALYZER_CH4_GPIO_PINx)
    H3GpioFsel(LOGIC_ANALYZER_CH4_GPIO_PINx, GPIO_FSEL_OUTPUT);
    H3GpioClr(LOGIC_ANALYZER_CH4_GPIO_PINx);
#endif // LOGIC_ANALYZER_CH4_GPIO_PINx

#if defined(LOGIC_ANALYZER_CH5_GPIO_PINx)
    H3GpioFsel(LOGIC_ANALYZER_CH5_GPIO_PINx, GPIO_FSEL_OUTPUT);
    H3GpioClr(LOGIC_ANALYZER_CH5_GPIO_PINx);
#endif // LOGIC_ANALYZER_CH5_GPIO_PINx

#if defined(LOGIC_ANALYZER_CH6_GPIO_PINx)
    H3GpioFsel(LOGIC_ANALYZER_CH6_GPIO_PINx, GPIO_FSEL_OUTPUT);
    H3GpioClr(LOGIC_ANALYZER_CH6_GPIO_PINx);
#endif // LOGIC_ANALYZER_CH6_GPIO_PINx

#if defined(LOGIC_ANALYZER_CH7_GPIO_PINx)
    H3GpioFsel(LOGIC_ANALYZER_CH7_GPIO_PINx, GPIO_FSEL_OUTPUT);
    H3GpioClr(LOGIC_ANALYZER_CH7_GPIO_PINx);
#endif // LOGIC_ANALYZER_CH7_GPIO_PINx

#endif // LOGIC_ANALYZER
}

inline void Ch0Clear()
{
#if defined(LOGIC_ANALYZER_CH0_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioClr(LOGIC_ANALYZER_CH0_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH0_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch0Set()
{
#if defined(LOGIC_ANALYZER_CH0_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioSet(LOGIC_ANALYZER_CH0_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH0_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch1Clear()
{
#if defined(LOGIC_ANALYZER_CH1_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioClr(LOGIC_ANALYZER_CH1_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH1_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch1Set()
{
#if defined(LOGIC_ANALYZER_CH1_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioSet(LOGIC_ANALYZER_CH1_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH1_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch2Clear()
{
#if defined(LOGIC_ANALYZER_CH2_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioClr(LOGIC_ANALYZER_CH2_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH2_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch2Set()
{
#if defined(LOGIC_ANALYZER_CH2_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioSet(LOGIC_ANALYZER_CH2_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH2_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch3Clear()
{
#if defined(LOGIC_ANALYZER_CH3_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioClr(LOGIC_ANALYZER_CH3_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH3_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch3Set()
{
#if defined(LOGIC_ANALYZER_CH3_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioSet(LOGIC_ANALYZER_CH3_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH3_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch4Clear()
{
#if defined(LOGIC_ANALYZER_CH4_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioClr(LOGIC_ANALYZER_CH4_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH4_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch4Set()
{
#if defined(LOGIC_ANALYZER_CH4_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioSet(LOGIC_ANALYZER_CH4_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH4_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch5Clear()
{
#if defined(LOGIC_ANALYZER_CH5_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioClr(LOGIC_ANALYZER_CH5_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH5_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch5Set()
{
#if defined(LOGIC_ANALYZER_CH5_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioSet(LOGIC_ANALYZER_CH5_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH5_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch6Clear()
{
#if defined(LOGIC_ANALYZER_CH6_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioClr(LOGIC_ANALYZER_CH6_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH6_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch6Set()
{
#if defined(LOGIC_ANALYZER_CH6_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioSet(LOGIC_ANALYZER_CH6_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH6_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch7Clear()
{
#if defined(LOGIC_ANALYZER_CH7_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioClr(LOGIC_ANALYZER_CH7_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH7_GPIO_PINx) && defined(LOGIC_ANALYZER)
}

inline void Ch7Set()
{
#if defined(LOGIC_ANALYZER_CH7_GPIO_PINx) && defined(LOGIC_ANALYZER)
    H3GpioSet(LOGIC_ANALYZER_CH7_GPIO_PINx);
#endif // defined(LOGIC_ANALYZER_CH7_GPIO_PINx) && defined(LOGIC_ANALYZER)
}
} // namespace logic_analyzer

#endif // LOGIC_ANALYZER_H_
