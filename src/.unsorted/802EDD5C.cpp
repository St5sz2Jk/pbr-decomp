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

/* 0x80445BB0 */ WDi_Work_ wdifWork = {-1, FALSE, 0};

#define WDi_Work WDi_GetWork()
#define WDi_WorkSize sizeof(WDi_Work_)

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/wd/wd_misc.c
// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/wd/wd_misc.c
struct WDi_Work_ *WDi_GetWork() {
    return &wdifWork;
}

s32 WDi_Ioctlv(s32 cmd, u32 readCount, u32 writeCount, IOSIoVector *vec) {
    s32 fd;
    if (wdifWork.IOSFd < 0) {
        return WD_INTERNAL_ERR_INVALID_FD;
    }
    fd = wdifWork.IOSFd;
    return IOS_Ioctlv(fd, cmd, readCount, writeCount, vec);
}

s32 WDi_SetupHeap(u32 size) {
    u8 *lo = (u8 *)IPCGetBufferLo();

    if (wdifWork.IOSHeap == -1) {
        u8 *hi = (u8 *)IPCGetBufferHi();
        if ((lo + size) > hi) {
            return IPC_RESULT_ALLOC_FAILED;
        }

        wdifWork.IOSHeap = iosCreateHeap(lo, size);
        if (wdifWork.IOSHeap < 0) {
            return wdifWork.IOSHeap;
        }
        IPCSetBufferLo((void *)((u32)lo + size));
    }

    return WD_INTERNAL_ERR_OK;
}

s32 WDi_CleanupHeap() {
    return WD_INTERNAL_ERR_OK;
}
}
