/**
 * @file tlc59711dmx.h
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

#ifndef TLC59711DMX_H_
#define TLC59711DMX_H_

#include <cstdint>

#include "rdm_slotinfo.h"
#include "tlc59711.h"

class TLC59711Dmx {
   public:
    TLC59711Dmx();
    ~TLC59711Dmx();

    void Start(uint32_t port_index = 0);
    void Stop(uint32_t port_index = 0);

    template <bool kDoUpdate>
    void SetData(uint32_t port_index, const uint8_t* data, uint32_t length);

    void Sync(uint32_t port_index);
    void Sync();

#ifdef CONFIG_TLC59711DMX_ENABLE_PCT
    void SetMaxPct(uint32_t nIndexLed, uint32_t nPct);
#endif
    void Blackout(bool blackout);

    void Print();

    void SetType(tlc59711::Type type);
    tlc59711::Type GetType() { return type_; }

    void SetCount(uint32_t count);
    [[nodiscard]] uint16_t GetCount() const { return count_; }

    void SetSpiSpeedHz(uint32_t spi_speed_hz);
    [[nodiscard]] uint32_t GetSpiSpeedHz() const { return spi_speed_hz_; }

    // RDM
    bool SetDmxStartAddress(uint16_t dmx_start_address);

    [[nodiscard]] uint16_t GetDmxStartAddress() const { return dmx_start_address_; }

    [[nodiscard]] uint16_t GetDmxFootprint() const { return dmx_footprint_; }

    bool GetSlotInfo(uint16_t slot_offset, rdm::slotinfo::SlotInfo& slot_info);

    static TLC59711Dmx* Get() { return s_this; }

   private:
    void Initialize();
    void UpdateMembers();

    uint16_t dmx_footprint_{TLC59711Channels::kOut};
    uint16_t count_{TLC59711Channels::kRgb};
    uint32_t spi_speed_hz_{0};
    uint16_t dmx_start_address_{1};
    bool started_{false};
    bool blackout_{false};
    TLC59711* tlc59711_{nullptr};
#ifdef CONFIG_TLC59711DMX_ENABLE_PCT
    uint16_t* m_ArrayMaxValue{nullptr};
#endif
    tlc59711::Type type_{tlc59711::Type::kRgb};

    inline static TLC59711Dmx* s_this;
};

#endif // TLC59711DMX_H_
