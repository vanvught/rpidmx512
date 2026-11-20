/**
 * @file dmx.cpp
 *
 */
/* Copyright (C) 2021-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#include <cassert>
#include <cstdint>
#include <cstring>
#include <cstdio>

#include "dmx.h"
#include "config.h"
#include "dmxconst.h"
#include "e120.h"
#include "network_config.h"
#include "network_igmp.h"
#include "rdm_e120.h"
#include "network_udp.h"
#include "timing.h"

#ifdef __clang__
#pragma GCC diagnostic ignored "-Wunused-private-field"
#endif // __clang__

namespace dmx {
constexpr uint32_t kDmxSlotsCompleteFlag = 0x8000;
constexpr uint32_t kRdmSlotsCompleteFlag = 0x4000;

enum class TxRxState {
    kIdle,
    kDmxBreak,
    kDmxMab,
    kDmxData,
    kDmxInter,
    kRdmData,
    kRdmChecksumh,
    kRdmChecksuml,
    kRdmdisc, //
};
enum class RdmTxState { kIdle, kBreak, kMab, kData, kDirection };
enum class PortState { kIdle, kTx, kRx };

struct DmxTxDataPacket {
    uint8_t data[dmx::buffer::kSize];
    uint32_t length;
};

struct DmxTxPacket {
    DmxTxDataPacket data[2];
    uint32_t write_index;
    uint32_t read_index;
    bool data_pending;
};

struct DmxTxData {
    DmxTxPacket dmx;
    OutputStyle output_style;
    TxRxState state;
};

struct RdmTxDataPacket {
    uint8_t data[sizeof(struct TRdmMessage)];
    uint32_t length;
    uint32_t int_tx_count;
};

struct RdmTxPacket {
    struct RdmTxDataPacket data;
};

struct RdmTxData {
    RdmTxPacket rdm;
    RdmTxState state;
};

struct DmxTransmit {
    uint32_t break_time;
    uint32_t mab_time;
    uint32_t inter_time;
};

struct RxDmxPackets {
    uint32_t per_second;
    uint32_t count;
    uint32_t count_previous;
};

struct RxDmxData {
    uint8_t data[dmx::buffer::kSize];
    uint32_t slots_in_packet;
};

struct RxData {
    struct Dmx {
        RxDmxData current;
        RxDmxData previous;
    } dmx;
    struct Rdm {
        uint8_t data[sizeof(struct TRdmMessage)];
        uint32_t index;
        struct Net {
            uint32_t ip;
            uint16_t port;
        } net;
    } rdm;
    TxRxState state;
};
} // namespace dmx

// DMX RX
dmx::RxDmxPackets sv_rx_dmx_packets[dmx::config::max::kPorts];
// DMX RDM RX
dmx::RxData sv_rx_buffer[dmx::config::max::kPorts];

dmx::TotalStatistics sv_total_statistics[dmx::config::max::kPorts];

uint32_t gsv_rdm_data_receive_end[dmx::config::max::kPorts];

Dmx* Dmx::s_this = nullptr;

namespace {
int handles_port_dmx[dmx::config::max::kPorts];
int handles_port_rdm[dmx::config::max::kPorts];
} // namespace

void Dmx::DataDisable(uint32_t port_index) {
    printf("port_index=%u\n", port_index);
}

void Dmx::DataEnable(uint32_t port_index) {
    printf("port_index=%u\n", port_index);
}

void Dmx::SetPortDirection(uint32_t port_index, dmx::Direction direction, bool enable_data) {
    printf("port_index=%u, direction=%u\n", port_index, static_cast<uint32_t>(direction));
    assert(port_index < dmx::config::max::kPorts);

    if (direction != port_direction_[port_index]) {
        DataDisable(port_index);

        switch (direction) {
            case dmx::Direction::kOutput:
                port_direction_[port_index] = dmx::Direction::kOutput;
                break;
            case dmx::Direction::kInput:
            default:
                port_direction_[port_index] = dmx::Direction::kInput;
                break;
        }
    } else if (!enable_data) {
        DataDisable(port_index);
    }

    if (enable_data) {
        DataEnable(port_index);
    }
}

void CallbackDmx(const uint8_t* buffer, uint32_t size, [[maybe_unused]] uint32_t from_ip, [[maybe_unused]] uint16_t from_port) {
    constexpr uint32_t kPortIndex = 0;

    auto& dmx = sv_rx_buffer[kPortIndex].dmx;

    if (buffer == nullptr || size == 0 || size > sizeof(dmx.current.data)) {
        return;
    }

    if (buffer[0] != dmx::kStartCode) {
        return;
    }

    auto& rx_buffer = sv_rx_buffer[kPortIndex];

    memcpy(rx_buffer.dmx.current.data, buffer, size);

    rx_buffer.dmx.current.slots_in_packet = (size - 1) | dmx::kDmxSlotsCompleteFlag;
}

void CallbackRdm([[maybe_unused]] const uint8_t* buffer, uint32_t size, [[maybe_unused]] uint32_t from_ip, [[maybe_unused]] uint16_t from_port) {
    constexpr uint32_t kPortIndex = 0;

    auto& rdm = sv_rx_buffer[kPortIndex].rdm;

    if (buffer == nullptr || size == 0 || size > sizeof(rdm.data)) {
        return;
    }

    if ((rdm.index & dmx::kRdmSlotsCompleteFlag) != 0) {
        puts("collision");
        rdm.data[0] = 0xff;
        return;
    }

#if RDM_RESPONDER
    rdm.net.ip = from_ip;
    rdm.net.port = from_port;
#else
    rdm.net.ip = 0;
    rdm.net.port = 0;
#endif // RDM_RESPONDER

    memcpy(rdm.data, buffer, size);

    rdm.index = size | dmx::kRdmSlotsCompleteFlag;
}

Dmx::Dmx() {
    printf("Dmx: dmx::config::max::kPorts=%u\n", dmx::config::max::kPorts);

    assert(s_this == nullptr);
    s_this = this;

    for (uint32_t i = 0; i < dmx::config::max::kPorts; i++) {
        handles_port_dmx[i] = network::udp::Begin(dmx::kUdpPortDmxStart + i, CallbackDmx);
        assert(handles_port_dmx[i] != -1);

#ifdef RDM_RESPONDER
        handles_port_rdm[i] = network::udp::Begin(dmx::kUdpPortRdmStart + i, CallbackRdm);
        network::igmp::JoinGroup(handles_port_rdm[i], dmx::kRdmMulticastIp);
#else
        handles_port_rdm[i] = network::udp::Begin(dmx::kControllerUdpPortRdmStart + i, CallbackRdm);
#endif // RDM_RESPONDER
        assert(handles_port_rdm[i] != -1);

        SetPortDirection(i, dmx::Direction::kInput, false);
    }
}

// DMX Send

void Dmx::SetTransmitBreakTime([[maybe_unused]] uint32_t break_time) {
    printf("break_time=%u\n", break_time);
}

void Dmx::SetTransmitMabTime([[maybe_unused]] uint32_t mab_time) {
    printf("mab_time=%u\n", mab_time);
}

void Dmx::SetTransmitPeriodTime([[maybe_unused]] uint32_t period) {
    printf("period=%u\n", period);
}

void Dmx::SetTransmitSlots([[maybe_unused]] uint16_t slots) {}

template <dmx::SendStyle kDmxSendStyle>
void Dmx::SetTransmitDataWithoutSC(uint32_t port_index, const uint8_t* data, uint32_t length) {
    assert(port_index < dmx::config::max::kPorts);
    assert(data != nullptr);
    assert(length != 0);
    assert(length <= 512);

    uint8_t dmx_send_buffer[513]{};

    dmx_send_buffer[0] = 0;
    memcpy(&dmx_send_buffer[1], data, length);

#ifdef RDM_RESPONDER
    network::udp::Send(handles_port_dmx[port_index], dmx_send_buffer, length, dmx::kControllerIp, dmx::kControllerUdpPortDmxStart + port_index);
#else
    network::udp::Send(handles_port_dmx[port_index], dmx_send_buffer, length, dmx::kDmxMulticastIp, dmx::kUdpPortDmxStart + port_index);
#endif // RDM_RESPONDER
}

void Dmx::Sync() {}

void Dmx::Blackout() {
    puts("Blackout");
}

void Dmx::FullOn() {
    puts("FullOn");
}

dmx::TotalStatistics& Dmx::GetTotalStatistics(uint32_t port_index) {
    sv_total_statistics[port_index].dmx.received = sv_rx_dmx_packets[port_index].count;
    return sv_total_statistics[port_index];
}

// DMX Receive
const uint8_t* Dmx::GetDmxAvailable(uint32_t port_index) {
    auto slots_in_packet = sv_rx_buffer[port_index].dmx.current.slots_in_packet;

    if ((slots_in_packet & dmx::kDmxSlotsCompleteFlag) != dmx::kDmxSlotsCompleteFlag) {
        return nullptr;
    }

    slots_in_packet &= ~dmx::kDmxSlotsCompleteFlag;
    slots_in_packet--; // Remove SC from length
    sv_rx_buffer[port_index].dmx.current.slots_in_packet = slots_in_packet;

    return const_cast<const uint8_t*>(sv_rx_buffer[port_index].dmx.current.data);
}

const uint8_t* Dmx::GetDmxCurrentData(uint32_t port_index) {
    return const_cast<const uint8_t*>(sv_rx_buffer[port_index].dmx.current.data);
}

uint32_t Dmx::GetDmxUpdatesPerSecond([[maybe_unused]] uint32_t port_index) {
    return sv_rx_dmx_packets[port_index].per_second;
}

// RDM Receive

const uint8_t* Dmx::RdmReceive(uint32_t port_index) {
    if ((sv_rx_buffer[port_index].rdm.index & dmx::kRdmSlotsCompleteFlag) != dmx::kRdmSlotsCompleteFlag) {
        return nullptr;
    }

    sv_rx_buffer[port_index].rdm.index = 0;

    const auto* data = const_cast<const uint8_t*>(sv_rx_buffer[port_index].rdm.data);

    if (data[0] == E120_SC_RDM) {
        const auto* rdm_command = reinterpret_cast<const struct TRdmMessage*>(data);

        uint32_t index;
        uint16_t checksum = 0;

        for (index = 0; index < e120::kMessageLengthMin; index++) {
            checksum = static_cast<uint16_t>(checksum + data[index]);
        }

        for (; index < rdm_command->message_length; index++) {
            checksum = static_cast<uint16_t>(checksum + data[index]);
        }

        if (data[index++] == static_cast<uint8_t>(checksum >> 8)) {
            if (data[index] == static_cast<uint8_t>(checksum)) {
                sv_total_statistics[port_index].rdm.received.good = sv_total_statistics[port_index].rdm.received.good + 1;
                return data;
            }
        }
        sv_total_statistics[port_index].rdm.received.bad = sv_total_statistics[port_index].rdm.received.bad + 1;
        return nullptr;
    }

    sv_total_statistics[port_index].rdm.received.discovery_response = sv_total_statistics[port_index].rdm.received.discovery_response + 1;
    return data;
}

// RDM Send
void Dmx::RdmTransmit(uint32_t port_index, const uint8_t* data, uint32_t length) {
    assert(port_index < dmx::config::max::kPorts);
    assert(data != nullptr);
    assert(length != 0);

#ifdef RDM_RESPONDER
    auto& rdm = sv_rx_buffer[port_index].rdm;
    auto controller_ip = dmx::kControllerIp;
    if (rdm.net.ip != 0) {
        controller_ip = rdm.net.ip;
    }
    network::udp::Send(handles_port_rdm[port_index], data, length, controller_ip, dmx::kControllerUdpPortRdmStart + port_index);
#else
    network::udp::Send(handles_port_rdm[port_index], data, length, dmx::kRdmMulticastIp, dmx::kUdpPortRdmStart + port_index);
#endif // RDM_RESPONDER

    sv_total_statistics[port_index].rdm.sent.classes++;
}

void Dmx::RdmTransmitDiscoveryRespondMessage(uint32_t port_index, const uint8_t* data, uint32_t length) {
    assert(port_index < dmx::config::max::kPorts);
    assert(data != nullptr);
    assert(length != 0);

    SetPortDirection(port_index, dmx::Direction::kOutput, false);

#ifdef RDM_RESPONDER
    auto& rdm = sv_rx_buffer[port_index].rdm;
    auto controller_ip = dmx::kControllerIp;
    if (rdm.net.ip != 0) {
        controller_ip = rdm.net.ip;
    }
    network::udp::Send(handles_port_rdm[port_index], data, length, controller_ip, dmx::kControllerUdpPortRdmStart + port_index);
#else
    network::udp::Send(handles_port_rdm[port_index], data, length, dmx::kRdmMulticastIp, dmx::kUdpPortRdmStart + port_index);
#endif // RDM_RESPONDER
    timing::DelayUs(rdm::responder::kDataDirectionDelay);

    SetPortDirection(port_index, dmx::Direction::kInput, true);

    sv_total_statistics[port_index].rdm.sent.discovery_response++;
}

// Explicit template instantiations
template void Dmx::SetTransmitDataWithoutSC<dmx::SendStyle::kDirect>(const uint32_t, const uint8_t*, uint32_t);
template void Dmx::SetTransmitDataWithoutSC<dmx::SendStyle::kSync>(const uint32_t, const uint8_t*, uint32_t);
