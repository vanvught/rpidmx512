/**
 * @file remoteconfig.cpp
 *
 */
/* Copyright (C) 2019-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cassert>

#include "remoteconfig.h"
#include "common/utils/utils_string.h"
#include "firmware/debug/debug_dump.h"
#include "firmware/firmwareversion.h"
#include "timing.h"
#include "network_udp.h"
#ifndef CONFIG_REMOTECONFIG_MINIMUM
#include "apps/mdns.h"
#include "dmxnode_nodetype.h"
#include "json/remoteconfigparams.h"
#endif // CONFIG_REMOTECONFIG_MINIMUM
#include "common/utils/utils_array.h"
#include "display.h"
#include "configstore.h"

namespace remoteconfig::udp {
static constexpr auto kPort = 0x2905;
namespace get {
enum class Command {
    kReboot,  //
    kList,    //
    kVersion, //
    kDisplay, //
#ifndef CONFIG_REMOTECONFIG_MINIMUM
    kUptime,  //
#endif        // CONFIG_REMOTECONFIG_MINIMUM
    kTftp,    //
    kFactory, //
};
} // namespace get
namespace set {
enum class Command { kTftp, kDisplay };
} // namespace set
} // namespace remoteconfig::udp

constexpr struct RemoteConfig::Commands RemoteConfig::kGet[] = {
    {.handler = &RemoteConfig::HandleReboot, .cmd = "reboot##", .kLength = 8, .kGreaterThan = false},     //
    {.handler = &RemoteConfig::HandleList, .cmd = "list#", .kLength = 5, .kGreaterThan = false},          //
    {.handler = &RemoteConfig::HandleVersion, .cmd = "version#", .kLength = 8, .kGreaterThan = false},    //
    {.handler = &RemoteConfig::HandleDisplayGet, .cmd = "display#", .kLength = 8, .kGreaterThan = false}, //
#ifndef CONFIG_REMOTECONFIG_MINIMUM
    {.handler = &RemoteConfig::HandleUptime, .cmd = "uptime#", .kLength = 7, .kGreaterThan = false},   //
#endif                                                                                                 // CONFIG_REMOTECONFIG_MINIMUM
    {.handler = &RemoteConfig::HandleTftpGet, .cmd = "tftp#", .kLength = 5, .kGreaterThan = false},    //
    {.handler = &RemoteConfig::HandleFactory, .cmd = "factory##", .kLength = 9, .kGreaterThan = false} //
};

constexpr struct RemoteConfig::Commands RemoteConfig::kSet[] = {
    {.handler = &RemoteConfig::HandleTftpSet, .cmd = "tftp#", .kLength = 5, .kGreaterThan = true},      //
    {.handler = &RemoteConfig::HandleDisplaySet, .cmd = "display#", .kLength = 8, .kGreaterThan = true} //
};

static constexpr char kOutput[static_cast<uint32_t>(remoteconfig::Output::LAST)][12] = {"DMX", "RDM", "Monitor", "Pixel", "TimeCode", "OSC", "Config", "Stepper", "Player", "Art-Net", "Serial", "RGB Panel", "PWM"};

RemoteConfig::RemoteConfig(remoteconfig::Output output, uint32_t active_outputs) : output_(output), active_outputs_(active_outputs) {
    REMOTECONFIG_DEBUG_ENTRY();

    assert(output < remoteconfig::Output::LAST);

    assert(s_this == nullptr);
    s_this = this;

    network::iface::CopyMacAddressTo(s_list.mac_address);
    s_list.output = static_cast<uint8_t>(output);
    s_list.active_outputs = static_cast<uint8_t>(active_outputs);

    handle_ = network::udp::Begin(remoteconfig::udp::kPort, RemoteConfig::StaticCallbackFunction);
    assert(handle_ != -1);

#ifndef CONFIG_REMOTECONFIG_MINIMUM
    network::apps::mdns::ServiceRecordAdd(nullptr, network::apps::mdns::Services::kConfig);

#ifdef ENABLE_TFTP_SERVER
    network::apps::mdns::ServiceRecordAdd(nullptr, network::apps::mdns::Services::kTftp);
#endif // ENABLE_TFTP_SERVER

#ifdef ENABLE_HTTPD
    http_daemon_ = new HttpDaemon;
    assert(http_daemon_ != nullptr);
#endif // ENABLE_HTTPD
#endif // CONFIG_REMOTECONFIG_MINIMUM

#ifndef CONFIG_REMOTECONFIG_MINIMUM
    json::RemoteConfigParams params;
    params.Load();
    params.Set();
#endif // CONFIG_REMOTECONFIG_MINIMUM
    REMOTECONFIG_DEBUG_EXIT();
}

RemoteConfig::~RemoteConfig() {
    REMOTECONFIG_DEBUG_ENTRY();

#ifndef CONFIG_REMOTECONFIG_MINIMUM
#ifdef ENABLE_HTTPD

    delete http_daemon_;

#endif // ENABLE_HTTPD
    network::apps::mdns::ServiceRecordDelete(network::apps::mdns::Services::kConfig);
#endif // CONFIG_REMOTECONFIG_MINIMUM

    network::udp::End(remoteconfig::udp::kPort);
    handle_ = -1;

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::SetDisplayName(const char* display_name) {
    REMOTECONFIG_DEBUG_ENTRY();

    char array[common::store::remoteconfig::kDisplayNameLength];

    size_t len = strlen(display_name);
    len = len > (common::store::remoteconfig::kDisplayNameLength - 1) ? common::store::remoteconfig::kDisplayNameLength - 1 : len;
    memcpy(reinterpret_cast<char*>(array), display_name, len);

    for (size_t i = len; i < common::store::remoteconfig::kDisplayNameLength; i++) {
        array[i] = '\0';
    }

    ConfigStore::Instance().RemoteConfigUpdateArray(&common::store::RemoteConfig::display_name, array, common::store::remoteconfig::kDisplayNameLength);

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::HandleFactory() {
    REMOTECONFIG_DEBUG_ENTRY();

    ConfigStore::Instance().Reset();
    HandleReboot();

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::Input(const uint8_t* buffer, uint32_t size, uint32_t from_ip, [[maybe_unused]] uint16_t from_port) {
    udp_buffer_ = const_cast<char*>(reinterpret_cast<const char*>(buffer));
    bytes_received_ = size;
    ip_from_ = from_ip;

    debug::Dump(udp_buffer_, bytes_received_);

    if (udp_buffer_[bytes_received_ - 1] == '\n') {
        bytes_received_--;
    }

    const Commands* handler = nullptr;

    if (udp_buffer_[0] == '?') {
        bytes_received_--;
        for (uint32_t i = 0; i < (sizeof(kGet) / sizeof(kGet[0])); i++) {
            if ((kGet[i].kGreaterThan) && (bytes_received_ <= kGet[i].kLength)) {
                continue;
            }
            if ((!kGet[i].kGreaterThan) && (bytes_received_ != kGet[i].kLength)) {
                continue;
            }
            if (memcmp(&udp_buffer_[1], kGet[i].cmd, kGet[i].kLength) == 0) {
                handler = &kGet[i];
                break;
            }
        }

        if (handler != nullptr) {
            (this->*(handler->handler))();
            return;
        }

        network::udp::Send(handle_, reinterpret_cast<const uint8_t*>("ERROR#?\n"), 8, ip_from_, remoteconfig::udp::kPort);
        return;
    }

    if (udp_buffer_[0] == '!') {
        bytes_received_--;
        for (uint32_t i = 0; i < (sizeof(kSet) / sizeof(kSet[0])); i++) {
            if (kSet[i].kGreaterThan && (bytes_received_ <= kSet[i].kLength)) {
                continue;
            }
            if ((!kSet[i].kGreaterThan) && ((bytes_received_ - 1U) != kSet[i].kLength)) {
                continue;
            }
            if (memcmp(&udp_buffer_[1], kSet[i].cmd, kSet[i].kLength) == 0) {
                handler = &kSet[i];
                break;
            }
        }

        if (handler != nullptr) {
            (this->*handler->handler)();
            return;
        }

        network::udp::Send(handle_, reinterpret_cast<const uint8_t*>("ERROR#!\n"), 8, ip_from_, remoteconfig::udp::kPort);
        return;
    }
}

#ifndef CONFIG_REMOTECONFIG_MINIMUM
void RemoteConfig::HandleUptime() {
    REMOTECONFIG_DEBUG_ENTRY();

    const auto kUptime = timing::UpTime();
    const auto kLength = snprintf(udp_buffer_, remoteconfig::udp::kBufferSize - 1, "uptime: %us\n", static_cast<unsigned int>(kUptime));
    network::udp::Send(handle_, reinterpret_cast<const uint8_t*>(udp_buffer_), static_cast<uint32_t>(kLength), ip_from_, remoteconfig::udp::kPort);

    REMOTECONFIG_DEBUG_EXIT();
}
#endif // CONFIG_REMOTECONFIG_MINIMUM

void RemoteConfig::HandleVersion() {
    REMOTECONFIG_DEBUG_ENTRY();

    const auto& info = FirmwareVersion::Instance().GetVersion();
    const auto kLength = snprintf(udp_buffer_, remoteconfig::udp::kBufferSize, "version:[V%.*s] %.*s %.*s at %.*s\n",
      static_cast<int>(info.software_version.size()), 
      info.software_version.data(), 
      static_cast<int>(board::BoardName().size()), 
      board::BoardName().data(), 
      static_cast<int>(info.build_date.size()), 
      info.build_date.data(),
      static_cast<int>(info.build_time.size()), 
      info.build_time.data()
    );

    if (kLength < 0 || static_cast<uint32_t>(kLength) >= remoteconfig::udp::kBufferSize) {
        return;
    }

    network::udp::Send(handle_, reinterpret_cast<const uint8_t*>(udp_buffer_), static_cast<uint32_t>(kLength), ip_from_, remoteconfig::udp::kPort);

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::HandleList() {
    REMOTECONFIG_DEBUG_ENTRY();

    constexpr auto kCmdLength = kGet[static_cast<uint32_t>(remoteconfig::udp::get::Command::kList)].kLength;

    auto* list_response = &udp_buffer_[kCmdLength + 2U];

    constexpr auto kListResponseBufferLength = remoteconfig::udp::kBufferSize - (kCmdLength + 2U);

    uint8_t display_name[common::store::remoteconfig::kDisplayNameLength];

    ConfigStore::Instance().RemoteConfigCopyArray(display_name, &common::store::RemoteConfig::display_name);

    display_name[common::store::remoteconfig::kDisplayNameLength - 1U] = '\0';

#ifndef CONFIG_REMOTECONFIG_MINIMUM
    const char* node_type_name = dmxnode::GetNodeType(dmxnode::kNodeType);

    if (node_type_name == nullptr) {
        node_type_name = common::kUnknown;
    }
#else
    constexpr const char* node_type_name = "Bootloader TFTP";
#endif // CONFIG_REMOTECONFIG_MINIMUM

    const auto kOutputIndex = static_cast<uint32_t>(output_);
    assert(kOutputIndex < common::ArraySize(kOutput));

    const char* output_name = kOutput[kOutputIndex];

    if (output_name == nullptr) {
        output_name = common::kUnknown;
        ;
    }

    int list_length;

    if (display_name[0] != '\0') {
        list_length =
            snprintf(list_response, kListResponseBufferLength, IPSTR ",%s,%s,%u,%s\n", IP2STR(network::GetPrimaryIp()), node_type_name, output_name, static_cast<unsigned>(active_outputs_), reinterpret_cast<const char*>(display_name));
    } else {
        list_length = snprintf(list_response, kListResponseBufferLength, IPSTR ",%s,%s,%u\n", IP2STR(network::GetPrimaryIp()), node_type_name, output_name, static_cast<unsigned>(active_outputs_));
    }

    if (list_length < 0) {
        REMOTECONFIG_DEBUG_EXIT();
        return;
    }

    const auto kBytesToSend = static_cast<uint32_t>(std::min<size_t>(static_cast<size_t>(list_length), kListResponseBufferLength - 1U));

    network::udp::Send(handle_, reinterpret_cast<const uint8_t*>(list_response), kBytesToSend, ip_from_, remoteconfig::udp::kPort);

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::HandleDisplaySet() {
    REMOTECONFIG_DEBUG_ENTRY();

    constexpr auto kCmdLength = kSet[static_cast<uint32_t>(remoteconfig::udp::set::Command::kDisplay)].kLength;

    if (bytes_received_ != (kCmdLength + 1U)) {
        REMOTECONFIG_DEBUG_EXIT();
        return;
    }

    Display::Get()->SetSleep(udp_buffer_[kCmdLength + 1U] == '0');

    REMOTECONFIG_DEBUG_PRINTF("%c", udp_buffer_[kCmdLength + 1]);
    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::HandleDisplayGet() {
    REMOTECONFIG_DEBUG_ENTRY();

    const bool kIsOn = !Display::Get()->IsSleep();
    const auto kLength = snprintf(udp_buffer_, remoteconfig::udp::kBufferSize - 1, "display:%s\n", kIsOn ? "On" : "Off");

    network::udp::Send(handle_, reinterpret_cast<const uint8_t*>(udp_buffer_), static_cast<uint32_t>(kLength), ip_from_, remoteconfig::udp::kPort);

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::TftpExit() {
    REMOTECONFIG_DEBUG_ENTRY();

    const auto kCmdLength = kSet[static_cast<uint32_t>(remoteconfig::udp::set::Command::kTftp)].kLength;

    bytes_received_ = kCmdLength + 1U;
    udp_buffer_[kCmdLength + 1] = '0';

    HandleTftpSet();

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::HandleTftpSet() {
    REMOTECONFIG_DEBUG_ENTRY();

    constexpr auto kCmdLength = kSet[static_cast<uint32_t>(remoteconfig::udp::set::Command::kTftp)].kLength;

    if (bytes_received_ != (kCmdLength + 1U)) {
        REMOTECONFIG_DEBUG_EXIT();
        return;
    }

    enable_tftp_ = (udp_buffer_[kCmdLength + 1U] != '0');

    if (enable_tftp_) {
        Display::Get()->SetSleep(false);
    }

    PlatformHandleTftpSet();

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::HandleTftpGet() {
    REMOTECONFIG_DEBUG_ENTRY();

    PlatformHandleTftpGet();

    const auto kLength = snprintf(udp_buffer_, remoteconfig::udp::kBufferSize - 1, "tftp:%s\n", enable_tftp_ ? "On" : "Off");
    network::udp::Send(handle_, reinterpret_cast<const uint8_t*>(udp_buffer_), static_cast<uint32_t>(kLength), ip_from_, remoteconfig::udp::kPort);

    REMOTECONFIG_DEBUG_EXIT();
}

void RemoteConfig::HandleReboot() {
    REMOTECONFIG_DEBUG_ENTRY();
    board::Reboot();
    __builtin_unreachable();
}
