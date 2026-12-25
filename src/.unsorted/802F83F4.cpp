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

void NHTTPi_InitMutexInfo(Unk802FFEEC *lock) {
    lock->mIsInitialized = FALSE;
}

void NHTTPi_initLockReqList(Unk802FFEEC *lock) {
    if (!lock->mIsInitialized) {
        OSInitMutex(&lock->mMutex);
        lock->mIsInitialized = TRUE;
    }
}

void NHTTPi_exitLockReqList() {}

void NHTTPi_lockReqList(Unk802FFEEC *lock) {
    OSLockMutex(&lock->mMutex);
}

void NHTTPi_unlockReqList(Unk802FFEEC *lock) {
    OSUnlockMutex(&lock->mMutex);
}

BOOL NHTTPi_createCommThread(Unk802FFEE4 *arg0, OSPriority priority, u8 *stack) {
    if (!NHTTPi_IsCreateCommThreadMessageQueue(arg0)) {
        OSInitMessageQueue(&arg0->mQueue, arg0->mMessages, ARRAY_LENGTH(arg0->mMessages));
        NHTTPi_IsCreateCommThreadMessageQueueOn(arg0);
    }
    OSCreateThread(&arg0->mThread,
                   NHTTPi_CommThreadProc,
                   NULL,
                   stack + UNK802F844C_STACK_SIZE,
                   UNK802F844C_STACK_SIZE,
                   priority,
                   0);
    OSResumeThread(&arg0->mThread);
    return TRUE;
}

void NHTTPi_destroyCommThread(Unk802FFEE4 *arg0, Unk802FFED0 *arg1) {
    arg1->mIsThreadStopped = TRUE;
    OSSendMessage(&arg0->mQueue, NULL, 0);
    OSJoinThread(&arg0->mThread, NULL);
}

void NHTTPi_idleCommThread(Unk802FFEE4 *arg0) {
    OSMessage message;
    OSReceiveMessage(&arg0->mQueue, &message, OS_MESSAGE_BLOCK);
}

void NHTTPi_kickCommThread(Unk802FFEE4 *arg0) {
    OSSendMessage(&arg0->mQueue, NULL, 0);
}

// Stops the console when the current thread is the one of the library and must not be, or the other way round.
void NHTTPi_CheckCurrentThread(Unk802FFEE4 *arg0, BOOL isOther) {
    OSThread *thread = OSGetCurrentThread();
    OSThread *commThread = &arg0->mThread;

    if (thread != NULL) {
        if ((!isOther && thread != commThread) || (isOther && thread == commThread)) {
            OSReport("%s:illegal thread\n", __FUNCTION__);
            OSPanic("NHTTP_os_RVL.c", 223, "halt\n");
        }
    }
}

void *NHTTPi_CommThreadProc(void *arg) {
    NHTTPi_CommThreadProcMain();
    return NULL;
}
}
