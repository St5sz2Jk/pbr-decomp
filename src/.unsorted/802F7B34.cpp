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

// TODO: clears the state that NHTTPi_GetBgnEndInfoP returns.
void fn_802F7B34(Unk802FFED0 *arg0) {
    arg0->mSslError = 0;
    arg0->mError = 0;
    arg0->mAllocate = NULL;
    arg0->mFree = NULL;
    arg0->_7CC = 0;
    arg0->mSocket = -1;
    arg0->mIsThreadStopped = FALSE;
    arg0->mThreadStack = NULL;
}

void *NHTTPi_alloc(u32 size, int align) {
    Unk802FFED0 *common = &NHTTPi_GetSystemInfoP()->_000;
    if (common->mAllocate != NULL) {
        return common->mAllocate(size, align);
    }
    return NULL;
}

void NHTTPi_free(void *block) {
    Unk802FFED0 *common = &NHTTPi_GetSystemInfoP()->_000;
    if (common->mFree != NULL) {
        common->mFree(block);
    }
}

void NHTTPi_SetError(Unk802FFED0 *arg0, s32 error) {
    arg0->mError = error;
}

void NHTTPi_SetSSLError(Unk802FFED0 *arg0, s32 sslError) {
    arg0->mSslError = sslError;
}

s32 NHTTPi_GetSSLError(Unk802FFED0 *arg0) {
    return arg0->mSslError;
}

// TODO: starts the library.
BOOL fn_802F7C18(Unk8057AAE0 *arg0, NHTTPAlloc allocate, NHTTPFree free, OSPriority priority) {
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(arg0);
    Unk802FFED4 *list = NHTTPi_GetListInfoP(arg0);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(arg0);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(arg0);

    common->mAllocate = allocate;
    common->mFree = free;
    common->mError = 0;
    common->mSslError = 0;
    common->mIsThreadStopped = FALSE;
    NHTTPi_InitListInfo(list);
    NHTTPi_InitRequestInfo(current);
    NHTTPi_initLockReqList(lock);
    common->mSocket = -1;
    common->mThreadStack = NHTTPi_alloc(UNK802F844C_STACK_SIZE, 8);
    if (common->mThreadStack == NULL) {
        NHTTPi_SetError(common, NHTTP_ERROR_ALLOC);
        NHTTPi_exitLockReqList();
        return FALSE;
    }
    if (!NHTTPi_createCommThread(thread, priority, (u8 *)common->mThreadStack)) {
        NHTTPi_SetError(common, NHTTP_ERROR_REVOLUTIONSDK);
        NHTTPi_free(common->mThreadStack);
        common->mThreadStack = NULL;
        NHTTPi_exitLockReqList();
        return FALSE;
    }

    NCDErr result = NCDGetCurrentIpConfig(&common->mIpConfig);
    if (result < 0) {
        OSReport("NCDGetCurrentIpConfig err = %d\n", result);
        OSPanic("NHTTP_bgnend.c", 227, "NCDGetCurrentIpConfig");
    }
    common->_7CC = 1;
    return TRUE;
}

void NHTTPi_CleanupAsync(Unk8057AAE0 *arg0, NHTTPCleanupCallback callback) {
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(arg0);
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(arg0);

    NHTTPi_CheckCurrentThread(thread, TRUE);
    NHTTPi_cancelAllRequests(arg0);
    NHTTPi_destroyCommThread(thread, common);
    NHTTPi_free(common->mThreadStack);
    common->mThreadStack = NULL;
    NHTTPi_exitLockReqList();
    common->_7CC = 0;
    if (callback != NULL) {
        callback();
    }
    s32 count = NHTTPi_GetConnectionListLength();
    if (count != 0) {
        printf("*warning: %d connections rests! Please free connections.\n", count);
    }
    if (common->mSocket >= 0) {
        SOClose(common->mSocket);
        common->mSocket = -1;
    }
}
}
