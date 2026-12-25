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

#define WDi_Work WDi_GetWork()
#define WDi_WorkSize sizeof(WDi_Work_)

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/wd/wd_misc.c
// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/wd/wd_init.c
s32 WD_Startup(u32 flags) {
    s32 result;

    BOOL enabled = OSDisableInterrupts();

    if (!(WDi_Work->IOSFd < 0)) {
        result = WD_INTERNAL_ERR_ALREADY_INITIALIZED;
    } else {
        if (!WDi_Work->initialized) {
            memset(WDi_Work, 0, WDi_WorkSize);
            WDi_Work->initialized = TRUE;
            WDi_Work->IOSHeap = -1;
        }
        WDi_Work->IOSFd = IOS_Open("/dev/net/wd/command", flags | 0x10000);
        if (WDi_Work->IOSFd < 0) {
            result = WDi_Work->IOSFd;
        } else {
            result = WDi_SetupHeap(0x1000);
        }
    }

    OSRestoreInterrupts(enabled);
    return result;
}

s32 WD_Cleanup() {
    BOOL enabled = OSDisableInterrupts();

    s32 result = IOS_Close(WDi_Work->IOSFd);
    if (result >= 0) {
        WDi_Work->IOSFd = -1;
        result = WDi_CleanupHeap(); // always OK.
    }

    OSRestoreInterrupts(enabled);
    return result;
}
}
