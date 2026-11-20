/**
 * @file netif.cpp
 *
 */
/* Copyright (C) 2024-2026 by Arjan van Vught mailto:info@gd32-dmx.org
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

#ifdef DEBUG_NET_NETIF
#undef NDEBUG
#endif // DEBUG_NET_NETIF

#include "core/netif.h"
#include "network.h"
#include "firmware/debug/debug_debug.h"

namespace network::global
{
uint32_t broadcast_mask;
uint32_t on_network_mask;
} // namespace network::global

namespace netif::global
{
struct Netif netif_default;
}

namespace netif
{
static void NetifDoUpdateGlobals()
{
    auto& netif = netif::global::netif_default;
    netif.broadcast_ip.addr = (netif.ip.addr | ~netif.netmask.addr);

    network::global::broadcast_mask = ~(netif.netmask.addr);
    network::global::on_network_mask = netif.ip.addr & netif.netmask.addr;
}

static bool NetifDoSetNetmask(network::ip4_addr_t netmask, network::ip4_addr_t& old_nm)
{
    DEBUG_ENTRY();
    auto& netif = netif::global::netif_default;

    if (netmask.addr != netif.netmask.addr)
    {
        old_nm.addr = netif.netmask.addr;
        netif.netmask.addr = netmask.addr;

        NetifDoUpdateGlobals();

        DEBUG_EXIT();
        return true; // netmask changed
    }

    DEBUG_EXIT();
    return false; // netmask unchanged
}

static bool NetifDoSetGw(network::ip4_addr_t gw, network::ip4_addr_t& old_gw)
{
    DEBUG_ENTRY();
    auto& netif = netif::global::netif_default;

    if (gw.addr != netif.gw.addr)
    {
        old_gw.addr = netif.gw.addr;
        netif.gw.addr = gw.addr;

        DEBUG_EXIT();
        return true; // gateway changed
    }

    DEBUG_EXIT();
    return false; // gateway unchanged
}

void SetNetmask(network::ip4_addr_t netmask)
{
    network::ip4_addr_t old_nm;

    if (NetifDoSetNetmask(netmask, old_nm))
    {
        netif::netif_ext_callback_args_t args;
        args.ipv4_changed.old_netmask = old_nm;
    }
}

void SetGw(network::ip4_addr_t gw)
{
    network::ip4_addr_t old_gw;

    if (NetifDoSetGw(gw, old_gw))
    {
        netif::netif_ext_callback_args_t args;
        args.ipv4_changed.old_gw = old_gw;
    }
}
void Init()
{
    auto& netif = netif::global::netif_default;

    netif.ip.addr = 0;
    netif.netmask.addr = 0;
    netif.gw.addr = 0;
    netif.broadcast_ip.addr = 0;
    netif.secondary_ip.addr = 2 + ((static_cast<uint32_t>(static_cast<uint8_t>(netif.hwaddr[3] + 0xFF + 0xFF))) << 8) +
                              ((static_cast<uint32_t>(netif.hwaddr[4])) << 16) + ((static_cast<uint32_t>(netif.hwaddr[5])) << 24);
    netif.flags = 0;
    netif.dhcp = nullptr;
    netif.acd = nullptr;
    netif.autoip = nullptr;
}
} // namespace netif
