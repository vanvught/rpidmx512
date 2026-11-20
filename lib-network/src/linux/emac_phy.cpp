#include "common/utils/utils_string.h"
#ifndef CONFIG_NETWORK_USE_MINIMUM
/**
 * net_phy.cpp
 *
 */
/* Copyright (C) 2023 by Arjan van Vught mailto:info@gd32-dmx.org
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

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdint>
#ifndef __APPLE__
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/ethtool.h>
#include <linux/sockios.h>
#endif // __APPLE__

#include "linux/network.h"
#include "firmware/debug/debug_debug.h"

#ifndef __APPLE__
static struct ethtool_link_settings* ethtoolLinkSettings;

static int _phy_customized_status() {
    DEBUG_ENTRY();

    int fd = socket(AF_INET, SOCK_DGRAM, 0);

    if (fd < 0) {
        perror("socket");
        DEBUG_EXIT();
        return -1;
    }

    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strcpy(ifr.ifr_name, network::iface::InterfaceName());

    char buffer[sizeof(struct ethtool_link_settings) + sizeof(uint32_t) * 3 * 128];
    ethtoolLinkSettings = (struct ethtool_link_settings*)buffer;
    memset(buffer, 0, sizeof(buffer));

    ethtoolLinkSettings->cmd = ETHTOOL_GLINKSETTINGS;
    ifr.ifr_data = (caddr_t)ethtoolLinkSettings;

    if (ioctl(fd, SIOCETHTOOL, &ifr) == -1) {
        perror("ioctl");
        close(fd);
        DEBUG_EXIT();
        return -1;
    }

    if (ethtoolLinkSettings->link_mode_masks_nwords >= 0) {
        close(fd);
        DEBUG_EXIT();
        return -1;
    }

    ethtoolLinkSettings->cmd = ETHTOOL_GLINKSETTINGS;
    ethtoolLinkSettings->link_mode_masks_nwords = -ethtoolLinkSettings->link_mode_masks_nwords;

    if (ioctl(fd, SIOCETHTOOL, &ifr) == -1) {
        perror("ioctl");
        close(fd);
        DEBUG_EXIT();
        return -1;
    }

    DEBUG_PRINTF("ethtool_link_settings.speed = %i", ethtoolLinkSettings->speed);
    DEBUG_PRINTF("ethtool_link_settings.duplex = %i", ethtoolLinkSettings->duplex);
    DEBUG_PRINTF("ethtool_link_settings.autoneg = %i", ethtoolLinkSettings->autoneg);

    close(fd);
    DEBUG_EXIT();
    return 0;
}

#undef DUPLEX_HALF
#undef DUPLEX_FULL
#endif // __APPLE__

#include "emac/emac_phy.h"

namespace emac::phy {
void CustomizedStatus(phy::Status& phyStatus) {
    phyStatus.link = emac::phy::Link::kStateUp;
    phyStatus.duplex = emac::phy::Duplex::kDuplexFull;
    phyStatus.speed = emac::phy::Speed::kSpeed1000;
    phyStatus.autonegotiation = true;

#ifndef __APPLE__
    if (_phy_customized_status() < 0) {
        return;
    }

    switch (ethtoolLinkSettings->speed) {
        case 10:
            phyStatus.speed = emac::phy::Speed::kSpeed10;
            break;
        case 100:
            phyStatus.speed = emac::phy::Speed::kSpeed100;
            break;
        case 1000:
            phyStatus.speed = emac::phy::Speed::kSpeed1000;
            break;
        default:
            break;
    }

    phyStatus.duplex = (ethtoolLinkSettings->duplex == 1) ? emac::phy::Duplex::kDuplexFull : emac::phy::Duplex::kDuplexHalf;
    phyStatus.autonegotiation = (ethtoolLinkSettings->autoneg == 1);
#endif // __APPLE__
}

// Ensure order matches enum class Speed
constexpr const char* kSpeedNames[] = {
    common::kUnknown,
    "10baseT",   // Speed::SPEED10
    "100baseTX", // Speed::SPEED100
    "1000baseT"  // Speed::SPEED1000
};

static_assert(static_cast<size_t>(phy::Speed::kUnknown) == 0, "Enum ordering mismatch");
static_assert(static_cast<size_t>(phy::Speed::kSpeed1000) < (sizeof(kSpeedNames) / sizeof(kSpeedNames[0])), "Enum range mismatch");

const char* ToString(phy::Link link) {
    return link == phy::Link::kStateUp ? "up" : "down";
}

const char* ToString(phy::Duplex duplex) {
    switch (duplex) {
        case phy::Duplex::kUnknown:
            return "unknown";
        case phy::Duplex::kDuplexHalf:
            return "half";
        case phy::Duplex::kDuplexFull:
            return "full";
    }
    return "error";
}

const char* ToString(phy::Speed speed) {
    const auto kIndex = static_cast<size_t>(speed);
    if (kIndex < sizeof(kSpeedNames) / sizeof(kSpeedNames[0])) {
        return kSpeedNames[kIndex];
    }
    return "error";
}

const char* ToStringAutonegotiation(bool autonegotiation) {
    return autonegotiation ? "on" : "off";
}
} // namespace emac::phy
#endif // CONFIG_NETWORK_USE_MINIMUM
