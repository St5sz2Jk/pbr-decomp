#include ".unsorted/8025E348.hpp"
#include ".unsorted/802ED204.hpp"
#include "decomp.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <private/ios.h>
#include <private/ipc.h>
#include <private/nwc24/NWC24Schedule.h>
#include <private/os.h>
#include <revolution/ncd.h>
#include <revolution/os.h>
#include <revolution/os/OSCond.h>
#include <revolution/soex.h>
#include <revolution/wpad.h>

extern "C" {

static int GetStartupErrorCode(int error, int connectionType);

// TODO: connection type of the first enabled network configuration, 99 when none is enabled, when the enabled ones are
// of several kinds, or when they cannot be read.
int fn_802F4D18() {
    u32 wired;
    u32 wireless;
    u32 other;
    int connectionType = 99;

    if (NCDiGetEnabledConfigList(&wired, &wireless, &other) >= 0) {
        connectionType = NETiGetConnectionTypeFromConfigList(wired, wireless, other);
    }
    return connectionType;
}

static inline s32 getFirstConfig(u32 list) {
    s32 i;
    u32 mask;

    for (i = 0, mask = 1; i < 32; i++, mask <<= 1) {
        if (list & mask) {
            return i;
        }
    }
    return -1;
}

int NETiGetConnectionTypeFromConfigList(u32 wired, u32 wireless, u32 other) {
    int connectionType = 99;

    if (wired != 0) {
        if (wireless == 0 && other == 0) {
            connectionType = getFirstConfig(wired) + 20;
        }
    } else if (wireless != 0) {
        if (other == 0) {
            connectionType = getFirstConfig(wireless) + 30;
        }
    } else if (other != 0) {
        connectionType = getFirstConfig(other) + 40;
    }
    return connectionType;
}

int NETGetStartupErrorCodeEx(int error, int connectionType) {
    return GetStartupErrorCode(error, connectionType) - connectionType;
}

static int GetStartupErrorCode(int error, int connectionType) {
    if (error >= 0) {
        return 0;
    }
    switch (error) {
        case SO_ERR_45:               return -50200;
        case SO_ERR_INVALID_ARGUMENT: return -50300;
        case SO_ERR_62:               return -50400;
        case SO_ERR_111:              return -52700;
        case SO_ERR_121:
            if (connectionType >= 20 && connectionType < 30) {
                return -51400;
            }
            return -51000;
        case SO_ERR_NOT_INITIALIZED:
        case SO_ERR_48:
        case SO_ERR_TIMEOUT:
        case SO_ERR_112:
            if (connectionType >= 20 && connectionType < 30) {
                return -51400;
            }
            return -51300;
        case SO_ERR_100:
        case SO_ERR_101:
        case SO_ERR_102:   return -52000;
        case SO_ERR_FATAL: return -50100;
        default:           OSReport("Unknown SOStartup Error: %d\n", error); return -50100;
    }
}

/* 0x8063DEC0 */ static const char *lbl_8063DEC0 = "<< REX-PPC 1.0.0.1 (RevoEX-1.0plus1) REL 070416023413 >>";

#pragma push
#pragma force_active on // nothing calls it
// Imported from doldecomp/ogws (CC0), src/revolution/NET/NETVersion.c
const char *NETGetRexPPCVersionPrintable(void) {
    return lbl_8063DEC0;
}
#pragma pop

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/net/wireless_macaddr.c
int NETGetWirelessMacAddress(void *data) {
    return NCDiGetWirelessMacAddress((u8 *)data);
}
}
