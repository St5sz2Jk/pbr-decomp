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

enum {
    WD_IOCTLV_1002     = 0x1002,
    WD_IOCTLV_1003     = 0x1003,
    WD_IOCTLV_1004     = 0x1004,
    WD_IOCTLV_1006     = 0x1006,
    WD_IOCTLV_1007     = 0x1007,
    WD_IOCTLV_1008     = 0x1008,
    WD_IOCTLV_GET_INFO = 0x100E,
    WD_IOCTLV_1010     = 0x1010,
    WD_IOCTLV_8000     = 0x8000,
    WD_IOCTLV_8001     = 0x8001,
};

// Written from the binary, on the model of WD_GetInfo in koopthekoopa/wii-ipl (CC0),
// libs/RevoEX/src/wd/wd_request.c

// TODO: the MP library calls it with 1 when it starts and with 0 when it stops, then polls fn_802EDED8.
s32 fn_802EDE50(u32 arg0) {
    s32 result;
    struct Request {
        IOSIoVector vec[1];
        u32 arg0;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = (u8 *)&request->arg0;
    request->arg0 = arg0;

    request->vec[0].length = sizeof(request->arg0);

    result = WDi_Ioctlv(WD_IOCTLV_1002, 1, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: returns the state that fn_802EDE50 sets.
s32 fn_802EDED8() {
    return WDi_Ioctlv(WD_IOCTLV_1003, 0, 0, NULL);
}

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/wd/wd_misc.c
// TODO: sends the data of a parent and a time.
s32 fn_802EDEEC(const Unk802EDEEC *arg0, u64 arg1) {
    s32 result;
    struct Request {
        IOSIoVector vec[2];
        Unk802EDEEC arg0;
        u64 arg1;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = (u8 *)&request->arg0;
    request->vec[1].base = (u8 *)&request->arg1;
    request->arg0 = *arg0;
    request->arg1 = arg1;

    request->vec[0].length = sizeof(request->arg0);
    request->vec[1].length = sizeof(request->arg1);

    result = WDi_Ioctlv(WD_IOCTLV_1004, 2, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: sends a number and a block of 0x80 bytes.
s32 fn_802EDFC4(u16 arg0, const void *arg1) {
    s32 result;
    struct Request {
        IOSIoVector vec[2];
        u16 arg0;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = (u8 *)&request->arg0;
    request->arg0 = arg0;
    request->vec[1].base = (u8 *)arg1;

    request->vec[0].length = sizeof(request->arg0);
    request->vec[1].length = 0x80;

    result = WDi_Ioctlv(WD_IOCTLV_1006, 2, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: sends the number that fn_802EDFC4 also takes.
s32 fn_802EE064(u16 arg0) {
    s32 result;
    struct Request {
        IOSIoVector vec[1];
        u16 arg0;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->arg0 = arg0;
    request->vec[0].base = (u8 *)&request->arg0;
    request->vec[0].length = sizeof(request->arg0);

    result = WDi_Ioctlv(WD_IOCTLV_1010, 1, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: the MP library passes the MAC address of a station.
s32 fn_802EE0EC(const u8 *macAddr) {
    s32 result;
    struct Request {
        IOSIoVector vec[1];
        u8 macAddr[WD_BSSID_LENGTH];
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = request->macAddr;
    memcpy(request->macAddr, macAddr, WD_BSSID_LENGTH);

    request->vec[0].length = WD_BSSID_LENGTH;

    result = WDi_Ioctlv(WD_IOCTLV_1007, 1, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: sends data to stations.
s32 fn_802EE180(const void *data, u16 size, const Unk802EE180 *arg2) {
    s32 result;
    struct Request {
        IOSIoVector vec[2];
        Unk802EE180 arg2;
    } *request;

    if (size > 514) {
        return WD_INTERNAL_ERR_BAD_ARGUMENTS;
    }

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[1].base = (u8 *)&request->arg2;
    request->arg2 = *arg2;
    request->vec[0].base = (u8 *)data;
    request->vec[0].length = size;
    request->vec[1].length = sizeof(request->arg2);

    result = WDi_Ioctlv(WD_IOCTLV_1008, 2, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

s32 WD_GetInfo(WD_Info *info) {
    s32 result;
    struct Request {
        IOSIoVector vec[1];
        WD_Info info;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = (u8 *)&request->info;
    request->info = *info;
    request->vec[0].length = sizeof(request->info);

    result = WDi_Ioctlv(WD_IOCTLV_GET_INFO, 0, 1, request->vec);

    *info = request->info;
    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: waits for the next notification.
s32 fn_802EE38C(Unk802EE38C *notification) {
    s32 result;
    struct Request {
        IOSIoVector vec[1];
        Unk802EE38C notification;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = (u8 *)&request->notification;
    request->notification = *notification;
    request->vec[0].length = sizeof(request->notification);

    result = WDi_Ioctlv(WD_IOCTLV_8001, 0, 1, request->vec);

    *notification = request->notification;
    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: fills a buffer for the receiving thread of the MP library.
s32 fn_802EE464(void *buffer, u16 size) {
    s32 result;
    IOSIoVector *vec;

    vec = (IOSIoVector *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(IOSIoVector), DEFAULT_ALIGN);

    vec[0].base = (u8 *)buffer;
    vec[0].length = size;

    result = WDi_Ioctlv(WD_IOCTLV_8000, 0, 1, vec);

    iosFree(WDi_Work->IOSHeap, vec);

    return result;
}
}
