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

enum {
    // Not one of the results that fn_8025E518 names. Returned when a wait of MP_WAIT ends without success.
    MP_RESULT_235 = -235,
};

// Reports of the debug library. The release build leaves the empty statements, which change the branches after them.
#define MP_TRACE(message) ((void)0)

#define MP_STATIONS 16
#define MP_PERIOD 16720 // of mPeriodAlarm, in microseconds
#define MP_WAIT 30000   // for the wireless driver, in milliseconds

extern WD_Info lbl_805790C0;
extern Unk802EE38C lbl_80579160;
extern const char *lbl_8063DEB0;
extern s32 lbl_8063DEB4; // result of NCDLockWirelessDriver, -1 when the driver is not locked
extern BOOL lbl_8063DEB8;
extern BOOL lbl_806401F8; // TRUE while MP is running
extern BOOL lbl_806401FC;
extern Unk802F0858 *const lbl_80643030;
extern const u8 lbl_80643038[6]; // address of an unused station

static inline s32 lockWirelessDriver() {
    s32 id;
    if (lbl_8063DEB4 >= 0) {
        return MP_RESULT_ALREADY_IN_USE;
    }
    id = NCDLockWirelessDriver();
    if (id < 0 && id != -2) {
        return MP_RESULT_ALREADY_IN_USE;
    }
    lbl_8063DEB4 = id;
    return 0;
}

static inline s32 unlockWirelessDriver() {
    s32 id = lbl_8063DEB4;
    if (id >= 0) {
        lbl_8063DEB4 = -1;
        if (NCDUnlockWirelessDriver(id) < 0) {
            return MP_RESULT_ALREADY_IN_USE;
        }
    }
    return 0;
}

// TODO: starts MP with a copy of the configuration.
s32 fn_802F0588(const Unk80424F60 *configuration) {
    BOOL enabled;
    s32 result;

    result = lockWirelessDriver();
    if (result < 0) {
        return result;
    }
    enabled = OSDisableInterrupts();
    if (lbl_806401F8 == TRUE) {
        OSRestoreInterrupts(enabled);
        unlockWirelessDriver();
        return MP_RESULT_ILLEGAL_STATE;
    }
    lbl_806401F8 = FALSE;
    OSRegisterVersion(lbl_8063DEB0);
    if ((result = fn_802F0858(configuration)) >= 0 && (result = fn_802F1DB8()) >= 0 && (result = fn_802F1488()) >= 0 &&
        (lbl_80643030->mConfiguration._0C != 1 || (result = fn_802F2404()) >= 0) && (result = fn_802F3158()) >= 0 &&
        (result = fn_802F3AB0()) >= 0 && (result = fn_802F3320()) >= 0) {
        lbl_806401F8 = TRUE;
    }
    OSRestoreInterrupts(enabled);
    if (result < 0) {
        fn_802F0760();
        return result;
    }
    if ((result = fn_802F14E4()) >= 0 && (result = fn_802F3428()) >= 0 && (result = fn_802F0C30()) >= 0 &&
        (lbl_80643030->mConfiguration._0C != 1 || (result = fn_802F254C()) >= 0)) {
        result = fn_802F31A4();
    }
    if (result < 0) {
        fn_802F0760();
        return result;
    }
    return 0;
}

static inline void freeWork() {
    if (lbl_80643030 != (void *)NULL) {
        void (*release)(void *) = lbl_80643030->mConfiguration.mFree;
        memset(lbl_80643030->mMessages, 0, sizeof(lbl_80643030->mMessages));
        memset(lbl_80643030, 0, sizeof(*lbl_80643030));
        release((u8 *)lbl_80643030 - ((u8 *)lbl_80643030)[-1]);
    }
    *(Unk802F0858 **)&lbl_80643030 = NULL;
}

// TODO: stops MP and frees its memory. Always returns 0.
s32 fn_802F0760() {
    BOOL enabled;

    fn_802F0D74();
    unlockWirelessDriver();
    fn_802F320C();
    fn_802F2760();
    fn_802F156C();
    enabled = OSDisableInterrupts();
    lbl_806401F8 = FALSE;
    fn_802F34EC();
    fn_802F3B2C();
    fn_802F3264();
    if (lbl_80643030 != (void *)NULL && lbl_80643030->mConfiguration._0C == 1) {
        fn_802F2808();
    }
    fn_802F1628();
    fn_802F1EA4();
    freeWork();
    OSRestoreInterrupts(enabled);
    return 0;
}

static inline BOOL isMem2(const void *address) {
    return SO_IS_MEM2(address);
}

// TODO: allocates the work and initializes it.
s32 fn_802F0858(const Unk80424F60 *configuration) {
    Unk802F13A0 *messages;
    OSMessageQueue *queue;
    Unk802F0858 *work;
    s32 i;
    u8 *block;

    if (configuration->mAllocate == NULL || configuration->mFree == NULL) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    block = (u8 *)configuration->mAllocate(sizeof(Unk802F0858) + 64);
    work = (Unk802F0858 *)(((u32)block + 32) & ~31);
    ((u8 *)work)[-1] = (u8 *)work - block; // for mFree
    if (lbl_8063DEB8 && work != NULL && !isMem2(work)) {
        configuration->mFree((u8 *)work - ((u8 *)work)[-1]);
        work = NULL;
    }
    if (work == NULL) {
        *(Unk802F0858 **)&lbl_80643030 = NULL;
        return MP_RESULT_NOT_ENOUGH_MEMORY;
    }
    *(Unk802F0858 **)&lbl_80643030 = work;
    memset(work, 0, sizeof(*work));
    memcpy(&work->mConfiguration, configuration, sizeof(work->mConfiguration));
    messages = work->mMessages;
    memset(messages, 0, sizeof(work->mMessages));
    queue = &work->mFreeMessageQueue;
    OSInitMessageQueue(queue, work->mFreeMessageSlots, ARRAY_LENGTH(work->mFreeMessageSlots));
    for (i = 0; i < (s32)ARRAY_LENGTH(work->mMessages); i++) {
        OSSendMessage(queue, &messages[i], 0);
    }
    return 0;
}

// TODO: takes an unused message, and waits for one with OS_MESSAGE_BLOCK.
s32 fn_802F09B0(Unk802F13A0 **message, s32 flags) {
    OSMessage free;

    if (flags == OS_MESSAGE_BLOCK) {
        OSReceiveMessage(&lbl_80643030->mFreeMessageQueue, &free, OS_MESSAGE_BLOCK);
    } else if (!OSReceiveMessage(&lbl_80643030->mFreeMessageQueue, &free, 0)) {
        *message = NULL;
        return MP_RESULT_BUSY;
    }
    *message = (Unk802F13A0 *)free;
    if (free == NULL) {
        return MP_RESULT_CLOSED;
    }
    return 0;
}

// TODO: puts a message back with the unused ones.
BOOL fn_802F0A44(Unk802F13A0 *message) {
    return OSSendMessage(&lbl_80643030->mFreeMessageQueue, message, 0);
}

// TODO: queues a message. With OS_MESSAGE_BLOCK, waits until the message is done.
s32 fn_802F0A58(OSMessageQueue *queue, Unk802F13A0 *message, s32 flags) {
    if (flags == OS_MESSAGE_BLOCK) {
        BOOL enabled;
        OSInitSemaphore(&message->mSemaphore, 0);
        enabled = OSDisableInterrupts();
        OSSendMessage(queue, message, OS_MESSAGE_BLOCK);
        OSWaitSemaphore(&message->mSemaphore);
        OSRestoreInterrupts(enabled);
    } else if (!OSSendMessage(queue, message, 0)) {
        return MP_RESULT_BUSY;
    }
    return 0;
}

// TODO: ends a message: signals its semaphore or calls its callback.
void fn_802F0AF0(s32 result, Unk802F13A0 *message) {
    message->mResult = result;
    if (message->mWait == TRUE) {
        OSSignalSemaphore(&message->mSemaphore);
    } else {
        message->mCallback(result, message);
    }
}

// TODO: compares two addresses. Returns TRUE when they are the same.
BOOL fn_802F0B14(const u8 *left, const u8 *right) {
    for (s32 i = 0; i < 6; i++) {
        if (left[i] != right[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO: lowest 16 bits of the time.
u32 fn_802F0BAC() {
    return OSGetTime() & 0xFFFF;
}

// TODO: number of bits set.
u8 fn_802F0BD8(u32 value) {
    value = value - ((value >> 1) & 0x55555555);
    value = (value & 0x33333333) + ((value >> 2) & 0x33333333);
    value = value + (value >> 4);
    value &= 0x0F0F0F0F;
    value += value >> 8;
    value += value >> 16;
    return value;
}

static inline s32 readInformation() {
    s32 result = WD_GetInfo(&lbl_805790C0);
    if (result < 0) {
        return result;
    }
    memcpy(lbl_80643030->mAddress, lbl_805790C0.MAC, sizeof(lbl_80643030->mAddress));
    lbl_80643030->mChannels = lbl_805790C0.NTRallowedChannel;
    return 0;
}

// TODO: starts the wireless driver, with up to 30 seconds for it to be ready, and reads the address and the channels.
s32 fn_802F0C30() {
    s32 mode;
    s32 result;
    OSTime end;

    switch (lbl_80643030->mConfiguration._0C) {
        case 1:  mode = 1; break;
        default: return MP_RESULT_ILLEGAL_PARAMETER;
    }
    end = OSGetTime() + OSMillisecondsToTicks(MP_WAIT);
    while (TRUE) {
        result = WD_Startup(mode);
        if (result != -6) {
            break;
        }
        OSSleepMilliseconds(10);
        if (OSGetTime() > end) {
            return MP_RESULT_235;
        }
    }
    if (result < 0) {
        return result;
    }
    readInformation();
    result = fn_802F107C();
    if (result < 0) {
        WD_Cleanup();
        return result;
    }
    return 0;
}

static inline s32 setParameters() {
    s32 result;
    Unk802EDEEC *parameters = &lbl_80643030->_55E0;

    memset(parameters, 0, sizeof(*parameters));
    parameters->_AC = 4;
    parameters->_AE = lbl_80643030->mConfiguration._20;
    parameters->_B0 = lbl_80643030->mConfiguration._24;
    parameters->_B2 = 0;
    parameters->_138 = 0;
    parameters->_B1 = 0;
    parameters->_B4 = lbl_80643030->mConfiguration._18;
    result = fn_802EDEEC(parameters, 0x3007F00000000);
    if (result < 0) {
        return result;
    }
    return 0;
}

static inline s32 countStations() {
    u32 own = lbl_80643030->mStation;
    u32 i;
    s32 count = 0;
    for (i = 0; i < ARRAY_LENGTH(lbl_80643030->mAddresses); i++) {
        if (i != own && !fn_802F0B14(lbl_80643030->mAddresses[i], lbl_80643038)) {
            count++;
        }
    }
    return count;
}

static inline s32 stop() {
    OSTime end;
    s32 result = fn_802EDE50(0);

    if (result < 0) {
        return result;
    }
    end = OSGetTime() + OSMillisecondsToTicks(MP_WAIT);
    while (fn_802EDED8() == 1) {
        OSSleepMilliseconds(10);
        if (OSGetTime() > end) {
            return MP_RESULT_235;
        }
    }
    return 0;
}

// TODO: disconnects all the stations and stops the wireless driver.
void fn_802F0D74() {
    if (lbl_80643030 != (void *)NULL) {
        s32 delay;
        lbl_80643030->mConfiguration._24 = 0;
        setParameters();
        if (fn_802F1308(FALSE) == 0) {
            fn_802F3D40();
        }
        delay = countStations() * lbl_80643030->mConfiguration._20;
        if (delay < 600) {
            delay = 600;
        }
        if (delay > 4000) {
            delay = 4000;
        }
        fn_802F1C1C();
        OSSleepMilliseconds((u32)delay);
    }
    if (fn_802EDED8() == 1) {
        stop();
    }
    WD_Cleanup();
}

// TODO: calls fn_802EE180. Returns 0 or an error.
s32 fn_802F0F80(const void *data, u32 size, const Unk802EE180 *arg2) {
    s32 result = fn_802EE180(data, size, arg2);
    return result < 0 ? result : 0;
}

// TODO: receives a block. Returns its size or an error.
s32 fn_802F0FAC(void *buffer, u32 size) {
    s32 result = fn_802EE464(buffer, size);
    u32 received;

    if (result < 0) {
        return result;
    }
    received = result;
    return received;
}

// TODO: calls fn_802EDFC4 with the time of fn_802F3F18. Returns 0 or an error.
s32 fn_802F0FD4(const void *arg0) {
    s32 result = fn_802EDFC4(fn_802F3F18(), arg0);
    return result < 0 ? result : 0;
}

// TODO: calls fn_802EE064 with the time of fn_802F3F18. Returns 0 or an error.
s32 fn_802F1014() {
    s32 result = fn_802EE064(fn_802F3F18());
    return result < 0 ? result : 0;
}

// TODO: calls fn_802EE0EC with the address of a station. Returns MP_RESULT_ILLEGAL_PARAMETER for
// MP_RESULT_WD_ILLEGAL_PARAMETER.
s32 fn_802F1044(const u8 *address) {
    s32 result = fn_802EE0EC(address);
    return result == MP_RESULT_WD_ILLEGAL_PARAMETER ? MP_RESULT_ILLEGAL_PARAMETER : result;
}

// TODO: sets the parameters of the wireless driver, unless the channel of the configuration is not allowed, calls
// fn_802EDE50, waits until fn_802EDED8 no longer returns 0 and gives WPAD the channel that the driver uses.
s32 fn_802F107C() {
    s32 result;
    OSTime end;
    u8 *block;

    if (lbl_80643030->mChannels == 0 || (lbl_80643030->mConfiguration._18 != 0 &&
                                         (lbl_80643030->mChannels & (1 << lbl_80643030->mConfiguration._18)) == 0)) {
        return MP_RESULT_NOT_ALLOWED;
    }
    result = setParameters();
    if (result < 0) {
        return result;
    }
    result = fn_802F3D40();
    if (result < 0) {
        return result;
    }
    result = fn_802EDE50(1);
    if (result < 0) {
        return result;
    }
    end = OSGetTime() + OSMillisecondsToTicks(MP_WAIT);
    while (fn_802EDED8() == 0) {
        OSSleepMilliseconds(10);
        if (OSGetTime() > end) {
            return MP_RESULT_235;
        }
    }
    block = (u8 *)OSRoundDown32B(OSPhysicalToCached(OS_ADDR_WIFI_AFH_CHANNEL));
    DCInvalidateRange(block, 0x20);
    if (block[2] != 0) {
        fn_802A7AE0(block[2]);
    }
    return 0;
}

// TODO: sets the data that MP announces, up to 112 bytes.
s32 fn_802F1234(const u8 *arg0, u32 size) {
    BOOL enabled;
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    if (size > sizeof(lbl_80643030->mConfiguration.mData)) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (arg0 == (void *)NULL) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    enabled = OSDisableInterrupts();
    lbl_80643030->mConfiguration.mDataSize = size;
    memcpy(lbl_80643030->mConfiguration.mData, arg0, size);
    if (size < sizeof(lbl_80643030->mConfiguration.mData)) {
        memset(lbl_80643030->mConfiguration.mData + size, 0, sizeof(lbl_80643030->mConfiguration.mData) - size);
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// TODO: sets whether MP accepts new stations.
s32 fn_802F1308(BOOL arg0) {
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    lbl_80643030->mConfiguration._30 = arg0 ? TRUE : FALSE;
    return 0;
}

// TODO: sets _34 of the configuration.
s32 fn_802F1354(BOOL arg0) {
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    lbl_80643030->mConfiguration._34 = arg0 ? TRUE : FALSE;
    return 0;
}

// TODO: queues a message for a set of stations. *arg4 receives the stations that did not answer.
s32 fn_802F13A0(
    const u8 *data, u32 size, u32 stations, s32 flags, u32 *arg4, Unk802F13A0Callback callback, Unk802F13A0 *message) {
    s32 result;
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    message->mCallback = callback;
    message->mWait = FALSE;
    message->mData = data;
    message->mSize = size;
    message->mFlags = flags;
    message->mStations = stations;
    message->mRemaining = stations;
    message->_30 = arg4;
    if (flags & 8) {
        BOOL enabled = OSDisableInterrupts();
        u16 number = lbl_80643030->mSent[flags & 7]++;
        OSRestoreInterrupts(enabled);
        message->mNumber = number;
    } else {
        message->mNumber = 0;
    }
    message->mRemaining &= fn_802F1D98();
    result = fn_802F0A58(&lbl_80643030->mSendQueue, message, 0);
    if (result < 0) {
        return result;
    }
    return 0;
}

// TODO: initializes the queues of the messages to send.
s32 fn_802F1488() {
    OSInitMessageQueue(&lbl_80643030->mSendQueue, lbl_80643030->mSendSlots, ARRAY_LENGTH(lbl_80643030->mSendSlots));
    OSInitMessageQueue(&lbl_80643030->mResendQueue,
                       lbl_80643030->mResendSlots,
                       ARRAY_LENGTH(lbl_80643030->mResendSlots));
    OSInitMessageQueue(&lbl_80643030->mSentQueue, lbl_80643030->mSentSlots, ARRAY_LENGTH(lbl_80643030->mSentSlots));
    return 0;
}

static inline void emptyQueue(OSMessageQueue *queue) {
    OSMessage message;
    while (OSReceiveMessage(queue, &message, 0)) {}
}

// TODO: empties the queues of the messages to send.
s32 fn_802F14E4() {
    emptyQueue(&lbl_80643030->mSendQueue);
    emptyQueue(&lbl_80643030->mResendQueue);
    emptyQueue(&lbl_80643030->mSentQueue);
    return 0;
}

static inline void cancelMessages(OSMessageQueue *queue, OSMessage *message) {
    while (OSReceiveMessage(queue, message, 0)) {
        fn_802F3604(MP_RESULT_CLOSED, (Unk802F13A0 *)*message);
    }
}

// TODO: ends the messages that are still in the queues, with MP_RESULT_CLOSED.
void fn_802F156C() {
    if (lbl_80643030 != NULL) {
        OSMessage message;
        cancelMessages(&lbl_80643030->mSendQueue, &message);
        cancelMessages(&lbl_80643030->mResendQueue, &message);
        cancelMessages(&lbl_80643030->mSentQueue, &message);
    }
}

// TODO: clears the slots of the queues.
void fn_802F1628() {
    if (lbl_80643030 != NULL) {
        memset(lbl_80643030->mSendSlots, 0, sizeof(lbl_80643030->mSendSlots));
        memset(lbl_80643030->mResendSlots, 0, sizeof(lbl_80643030->mResendSlots));
        memset(lbl_80643030->mSentSlots, 0, sizeof(lbl_80643030->mSentSlots));
    }
}

static inline u16 swap16(u16 value) {
    return ((value >> 8) & 0xFF) | ((value << 8) & 0xFF00);
}

// last is twice the last number received, or 1 before the first one.
static inline BOOL isNewNumber(u16 last, u32 number) {
    if (last & 1) {
        return TRUE;
    }
    return (u16)(last - (number << 1)) >= 256;
}

// TODO: reads the messages that a station sent in one block and calls fn_802F361C for each one that is for this console
// and new. The first two bytes of the block come separately, in header.
void fn_802F1688(u32 station, u16 header, const u8 *data, s32 size) {
    s32 remaining;
    u16 word;
    BOOL first;
    const u8 *cursor;
    u32 own;
    u32 length;
    u32 port;
    u32 number;
    u32 stations;
    BOOL hasNumber;
    BOOL hasStations;
    const u8 *payload;
    u32 extra;
    u32 total;

    if (size != 0 && (size & 1) == 0) {
        remaining = size;
        cursor = data;
        word = header;
        own = 1 << lbl_80643030->mStation;
        first = TRUE;
        while (remaining > 0) {
            if (!first) {
                word = swap16(*(const u16 *)cursor);
                cursor += 2;
                remaining -= 2;
            } else {
                first = FALSE;
            }
            length = (word & 0xFF) << 1;
            if (length == 0) {
                length = 512;
            }
            port = (word >> 8) & 0xF;
            hasStations = (word >> 12) & 1;
            hasNumber = (word >> 11) & 1;
            extra = (hasStations ? 2 : 0) + (hasNumber ? 2 : 0);
            total = length;
            total += extra;
            if (total > remaining) {
                return;
            }
            payload = cursor;
            cursor += length;
            remaining -= length;
            if (hasNumber) {
                number = swap16(*(const u16 *)cursor);
                cursor += 2;
                remaining -= 2;
            } else {
                number = 0;
            }
            if (hasStations) {
                stations = swap16(*(const u16 *)cursor);
                cursor += 2;
                remaining -= 2;
            } else {
                stations = 0xFFFF;
            }
            if (stations & own) {
                if (hasNumber) {
                    if (!isNewNumber(lbl_80643030->mReceived[port & 7][station], number)) {
                        continue;
                    }
                    lbl_80643030->mReceived[port & 7][station] = number << 1;
                }
                fn_802F361C(port, station, (void *)payload, length, number);
            }
        }
    }
}

static inline void requeue(OSMessageQueue *queue, Unk802F13A0 *message) {
    message->mRemaining &= fn_802F1D98();
    if (message->mRemaining != 0) {
        OSSendMessage(queue, message, 0);
    } else {
        fn_802F3604(0, message);
    }
}

// TODO: handles the sent messages when the set of stations that answered is known: ends them or queues them again.
void fn_802F1820(u32 stations) {
    OSMessage received;
    u32 missing = fn_802F1D98() & ~stations;
    OSMessageQueue *resend = &lbl_80643030->mResendQueue;
    OSMessageQueue *sent = &lbl_80643030->mSentQueue;

    while (OSReceiveMessage(sent, &received, 0) == TRUE) {
        u32 remaining;
        Unk802F13A0 *message;

        remaining = missing & ((Unk802F13A0 *)received)->mRemaining;
        ((Unk802F13A0 *)received)->mRemaining = remaining;
        message = (Unk802F13A0 *)received;
        if ((message->mFlags & 8) && remaining != 0) {
            requeue(resend, message);
        } else {
            fn_802F3604(0, message);
        }
    }
}

static inline BOOL receiveAny(OSMessageQueue *first, OSMessageQueue *second, OSMessage *message) {
    BOOL found = OSReceiveMessage(first, message, 0);

    if (!found) {
        found = OSReceiveMessage(second, message, 0);
    }
    return found;
}

// TODO: writes the next message of the queues, or an empty one, to a buffer. Returns its size or an error.
s32 fn_802F18FC(u8 *buffer, u32 size, u32 stations, BOOL last) {
    OSMessage received;
    Unk802F13A0 *message;
    BOOL found;
    const void *data;
    u32 dataSize;
    u32 destinations;
    u32 flags;
    u32 number;
    BOOL hasStations;
    u32 total;
    u8 length;
    BOOL hasNumber;
    u16 header;
    u32 index;

    found = receiveAny(&lbl_80643030->mResendQueue, &lbl_80643030->mSendQueue, &received);
    if (found) {
        message = (Unk802F13A0 *)received;
        if (message->mRemaining == 0) {
            fn_802F3604(0, message);
            found = FALSE;
        } else if ((message->mRemaining & ~stations) == 0) {
            data = message->mData;
            dataSize = message->mSize;
            flags = message->mFlags;
            destinations = message->mStations;
            number = message->mNumber;
            hasStations = (destinations & 0xFFFE) != 0xFFFE;
            OSSendMessage(&lbl_80643030->mSentQueue, message, 0);
        } else {
            found = FALSE;
            requeue(&lbl_80643030->mResendQueue, message);
        }
    }
    if (!found) {
        data = NULL;
        destinations = 0xFFFF;
        dataSize = 0;
        flags = 0;
        number = 0;
        hasStations = FALSE;
    }
    hasNumber = (flags & 8) != 0;
    total = 2 + dataSize + (hasNumber ? 2 : 0) + (hasStations ? 2 : 0);
    if (total > size) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    length = (dataSize + 1) >> 1;
    header = swap16((hasStations ? 0x1000 : 0) | ((flags << 8) & 0xF00) | length);
    *(u16 *)buffer = swap16(header);
    if (data != NULL) {
        memcpy(buffer + 2, data, dataSize);
    }
    index = length + 1;
    if (hasNumber) {
        ((u16 *)buffer)[index] = swap16(number);
        index++;
    }
    if (hasStations) {
        ((u16 *)buffer)[index] = swap16(destinations);
    }
    if (last) {
        *(u16 *)buffer |= 0x8000;
    }
    return total;
}

// TODO: ends the next messages without sending them, up to a number of them.
void fn_802F1B0C(s32 count) {
    OSMessage message;
    u32 stations = fn_802F1D98();

    while (receiveAny(&lbl_80643030->mResendQueue, &lbl_80643030->mSendQueue, &message)) {
        ((Unk802F13A0 *)message)->mRemaining &= stations;
        fn_802F3604(0, (Unk802F13A0 *)message);
        if (--count <= 0) {
            break;
        }
    }
}

static inline u32 getStations() {
    if (lbl_806401F8) {
        return lbl_80643030->mStations;
    }
    return 0;
}

// TODO: disconnects a station.
s32 fn_802F1BB8(u32 station) {
    u32 stations;

    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    stations = getStations();
    if ((stations & (1 << station)) == 0) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    return fn_802F1F30(station, FALSE, FALSE);
}

// TODO: disconnects all the stations.
s32 fn_802F1C1C() {
    u32 i;
    u32 own;
    s32 result;

    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    own = lbl_80643030->mStation;
    for (i = 0; i < ARRAY_LENGTH(lbl_80643030->mAddresses); i++) {
        if (i != own && !fn_802F0B14(lbl_80643030->mAddresses[i], lbl_80643038)) {
            result = fn_802F1F30(i, FALSE, FALSE);
            if (result < 0) {
                return result;
            }
        }
    }
    return 0;
}

// TODO: lowest level of the connected stations, from 0 to 3.
s32 fn_802F1CD4() {
    u32 stations;
    u32 i;
    s32 lowest;
    s32 level;

    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    stations = lbl_80643030->mStations;
    if (stations == 0) {
        return 0;
    }
    lowest = 4;
    for (i = 0; i < MP_STATIONS; i++) {
        if (stations & (1 << i)) {
            level = fn_802F232C(i);
            if (level < lowest) {
                lowest = level;
            }
        }
    }
    if (lowest == 4) {
        lowest = 0;
    }
    return lowest;
}

// TODO: set of the connected stations, 0 when MP is not running.
u32 fn_802F1D98() {
    return getStations();
}

// TODO: initializes the list of stations. This console is the first one.
s32 fn_802F1DB8() {
    lbl_80643030->mStations = 0;
    memset(lbl_80643030->mAddresses, 0, sizeof(lbl_80643030->mAddresses));
    memset(lbl_80643030->mReasons, 0, sizeof(lbl_80643030->mReasons));
    memset(lbl_80643030->mLevels, 0, sizeof(lbl_80643030->mLevels));
    memset(lbl_80643030->mLevelIndices, 0, sizeof(lbl_80643030->mLevelIndices));
    memset(lbl_80643030->mLastTicks, 0, sizeof(lbl_80643030->mLastTicks));
    switch (lbl_80643030->mConfiguration._0C) {
        case 1: {
            BOOL enabled = OSDisableInterrupts();
            lbl_80643030->mStation = 0;
            memcpy(lbl_80643030->mAddresses[0], lbl_80643030->mAddress, sizeof(lbl_80643030->mAddress));
            lbl_80643030->mReasons[0] = 0;
            OSRestoreInterrupts(enabled);
            break;
        }
        default: return MP_RESULT_ILLEGAL_PARAMETER;
    }
    return 0;
}

// TODO: clears the list of stations.
void fn_802F1EA4() {
    if (lbl_80643030 != NULL) {
        lbl_80643030->mStation = 0;
        lbl_80643030->mStations = 0;
        memset(lbl_80643030->mAddresses, 0, sizeof(lbl_80643030->mAddresses));
        memset(lbl_80643030->mReasons, 0, sizeof(lbl_80643030->mReasons));
        memset(lbl_80643030->mLevels, 0, sizeof(lbl_80643030->mLevels));
        memset(lbl_80643030->mLevelIndices, 0, sizeof(lbl_80643030->mLevelIndices));
        memset(lbl_80643030->mLastTicks, 0, sizeof(lbl_80643030->mLastTicks));
    }
}

// TODO: disconnects a station. arg1 chooses the reason. With arg2, the station leaves the list at once.
s32 fn_802F1F30(u32 station, BOOL arg1, BOOL arg2) {
    u8 address[6];
    u32 result;
    u16 reason;
    BOOL enabled;

    if (station >= MP_STATIONS) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    reason = arg1 ? 0x8001 : 0xF002;
    enabled = OSDisableInterrupts();
    memcpy(address, lbl_80643030->mAddresses[station], sizeof(address));
    lbl_80643030->mReasons[station] = reason;
    OSRestoreInterrupts(enabled);
    if (fn_802F0B14(lbl_80643030->mAddresses[station], lbl_80643038)) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    result = fn_802F1044(address);
    if (result == MP_RESULT_ILLEGAL_PARAMETER) {
        arg2 = TRUE;
    }
    if (arg2) {
        fn_802F2158(station, reason, address);
    }
    return result;
}

static inline s32 addStation(u32 station, const u8 *address, const u8 *arg2, u32 arg3) {
    BOOL enabled;
    BOOL accepted = FALSE;
    if (station >= MP_STATIONS) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (lbl_80643030->mConfiguration._30) {
        accepted = TRUE;
    }
    enabled = OSDisableInterrupts();
    memcpy(lbl_80643030->mAddresses[station], address, 6);
    lbl_80643030->mReasons[station] = 0;
    memset(lbl_80643030->mLevels[station], 0, sizeof(lbl_80643030->mLevels[station]));
    lbl_80643030->mLevelIndices[station] = 0;
    lbl_80643030->mLastTicks[station] = OSGetTick();
    if (accepted) {
        lbl_80643030->mStations |= 1 << station;
    } else {
        lbl_80643030->mStations &= ~(1 << station);
    }
    fn_802F35CC(station);
    OSRestoreInterrupts(enabled);
    if (!accepted) {
        fn_802F1044(address);
    } else {
        fn_802F36FC(station, address, arg2, arg3);
    }
    return 0;
}

// TODO: adds a station to the list, or disconnects it when MP does not accept new stations.
void fn_802F2018(u32 station, const u8 *address, const u8 *arg2, u32 arg3) {
    addStation(station, address, arg2, arg3);
}

// TODO: forgets a station and calls fn_802F37DC if it was connected.
void fn_802F2158(u32 station, u32 reason, const u8 *address) {
    if (station >= MP_STATIONS) {
        return;
    }
    bool connected;
    BOOL enabled = OSDisableInterrupts();
    fn_802F35CC(station);
    connected = ((1 << station) & lbl_80643030->mStations) != 0;
    if (connected && fn_802F0B14(lbl_80643030->mAddresses[station], address) && lbl_80643030->mReasons[station] != 0) {
        reason = lbl_80643030->mReasons[station];
    }
    memset(lbl_80643030->mAddresses[station], 0, sizeof(lbl_80643030->mAddresses[station]));
    lbl_80643030->mReasons[station] = 0;
    lbl_80643030->mStations &= ~(1 << station);
    memset(lbl_80643030->mLevels[station], 0, sizeof(lbl_80643030->mLevels[station]));
    lbl_80643030->mLevelIndices[station] = 0;
    lbl_80643030->mLastTicks[station] = 0;
    OSRestoreInterrupts(enabled);
    if (connected) {
        fn_802F37DC(station, reason, address);
    }
}

// TODO: keeps a level of a station.
void fn_802F2280(u32 station, s32 level) {
    u32 index = lbl_80643030->mLevelIndices[station];
    lbl_80643030->mLevels[station][index++] = level;
    if (index >= ARRAY_LENGTH(lbl_80643030->mLevels[station])) {
        index = 0;
    }
    lbl_80643030->mLevelIndices[station] = index;
}

// TODO: keeps the time of the last data of a station.
void fn_802F22BC(u32 station) {
    lbl_80643030->mLastTicks[station] = OSGetTick();
}

// TODO: returns TRUE when the last data of a station is older than the time.
BOOL fn_802F22F8(u32 station, u32 tick) {
    return (s32)(lbl_80643030->mLastTicks[station] - tick) < 0;
}

// TODO: disconnects a station with the reason 0x8001.
s32 fn_802F2314(u32 station) {
    return fn_802F1F30(station, TRUE, FALSE);
}

// TODO: disconnects a station with the reason 0x8001, and the station leaves the list at once.
s32 fn_802F2320(u32 station) {
    return fn_802F1F30(station, TRUE, TRUE);
}

// TODO: level of a station, from 0 to 3: mean of its last 16 values.
s32 fn_802F232C(u32 station) {
    if (station >= MP_STATIONS) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    s32 sum = 0;
    for (u32 i = 0; i < ARRAY_LENGTH(lbl_80643030->mLevels[station]); i++) {
        sum += lbl_80643030->mLevels[station][i];
    }
    sum /= (s32)ARRAY_LENGTH(lbl_80643030->mLevels[station]);
    if (sum >= 189) {
        return 3;
    }
    if (sum >= 180) {
        return 2;
    }
    return sum >= 176;
}

static inline void setUpBlocks(OSMessageQueue *queue, OSMessage *slots, Unk802F28AC *blocks) {
    s32 i;

    memset(slots, 0, sizeof(lbl_80643030->mBlockSlots));
    OSInitMessageQueue(queue, slots, ARRAY_LENGTH(lbl_80643030->mBlockSlots));
    memset(blocks, 0, sizeof(lbl_80643030->mBlocks));
    for (i = 0; i < (s32)ARRAY_LENGTH(lbl_80643030->mBlocks); i++) {
        OSSendMessage(queue, &blocks[i], 0);
    }
}

// TODO: initializes the queues, the alarms and the threads that send and receive.
s32 fn_802F2404() {
    lbl_80643030->_6DE0 = 0;
    OSCreateAlarm(&lbl_80643030->mPauseAlarm);
    OSCreateAlarm(&lbl_80643030->mPeriodAlarm);
    OSCreateAlarm(&lbl_80643030->mCheckAlarm);
    OSInitSemaphore(&lbl_80643030->mPeriodSemaphore, 0);
    OSInitSemaphore(&lbl_80643030->mPauseSemaphore, 0);
    OSInitMessageQueue(&lbl_80643030->mPeriodQueue,
                       lbl_80643030->mPeriodSlots,
                       ARRAY_LENGTH(lbl_80643030->mPeriodSlots));
    OSInitMessageQueue(&lbl_80643030->mReceivedQueue,
                       lbl_80643030->mReceivedSlots,
                       ARRAY_LENGTH(lbl_80643030->mReceivedSlots));
    OSInitMessageQueue(&lbl_80643030->mCheckQueue, lbl_80643030->mCheckSlots, ARRAY_LENGTH(lbl_80643030->mCheckSlots));
    setUpBlocks(&lbl_80643030->mBlockQueue, lbl_80643030->mBlockSlots, lbl_80643030->mBlocks);
    memset(lbl_80643030->mReceiveStack, 0, sizeof(lbl_80643030->mReceiveStack));
    memset(&lbl_80643030->mReceiveThread, 0, sizeof(lbl_80643030->mReceiveThread));
    memset(lbl_80643030->mSendStack, 0, sizeof(lbl_80643030->mSendStack));
    memset(&lbl_80643030->mSendThread, 0, sizeof(lbl_80643030->mSendThread));
    return 0;
}

// TODO: starts the threads that send and receive, and the alarms.
s32 fn_802F254C() {
    if (!OSCreateThread(&lbl_80643030->mReceiveThread,
                        fn_802F28AC,
                        NULL,
                        lbl_80643030->mReceiveStack + sizeof(lbl_80643030->mReceiveStack),
                        sizeof(lbl_80643030->mReceiveStack),
                        lbl_80643030->mConfiguration.mPriority + 1,
                        0)) {
        return MP_RESULT_NOT_ENOUGH_RESOURCE;
    }
    OSResumeThread(&lbl_80643030->mReceiveThread);
    setUpBlocks(&lbl_80643030->mBlockQueue, lbl_80643030->mBlockSlots, lbl_80643030->mBlocks);
    emptyQueue(&lbl_80643030->mReceivedQueue);
    if (!OSCreateThread(&lbl_80643030->mSendThread,
                        fn_802F2958,
                        NULL,
                        lbl_80643030->mSendStack + sizeof(lbl_80643030->mSendStack),
                        sizeof(lbl_80643030->mSendStack),
                        lbl_80643030->mConfiguration.mPriority,
                        0)) {
        return MP_RESULT_NOT_ENOUGH_RESOURCE;
    }
    OSResumeThread(&lbl_80643030->mSendThread);
    lbl_80643030->mNextPeriod = OSGetTime() + OSMicrosecondsToTicks(MP_PERIOD);
    OSSetPeriodicAlarm(&lbl_80643030->mPeriodAlarm, OSGetTime(), OSMicrosecondsToTicks(MP_PERIOD), fn_802F30B4);
    OSSetPeriodicAlarm(&lbl_80643030->mCheckAlarm, OSGetTime(), OSMicrosecondsToTicks(1000000), fn_802F3144);
    return 0;
}

// TODO: waits for the end of the two threads and cancels the alarms.
void fn_802F2760() {
    if (lbl_80643030 != NULL) {
        if (lbl_80643030->mSendThread.state != 0) {
            OSJoinThread(&lbl_80643030->mSendThread, NULL);
        }
        memset(&lbl_80643030->mSendThread, 0, sizeof(lbl_80643030->mSendThread));
        if (lbl_80643030->mReceiveThread.state != 0) {
            OSJoinThread(&lbl_80643030->mReceiveThread, NULL);
        }
        memset(&lbl_80643030->mReceiveThread, 0, sizeof(lbl_80643030->mReceiveThread));
        OSCancelAlarm(&lbl_80643030->mCheckAlarm);
        OSCancelAlarm(&lbl_80643030->mPeriodAlarm);
        OSCancelAlarm(&lbl_80643030->mPauseAlarm);
    }
}

// TODO: clears the slots of two queues.
void fn_802F2808() {
    if (lbl_80643030 != NULL) {
        memset(lbl_80643030->mReceivedSlots, 0, sizeof(lbl_80643030->mReceivedSlots));
        memset(lbl_80643030->mCheckSlots, 0, sizeof(lbl_80643030->mCheckSlots));
    }
}

// TODO: queues an empty block for the thread that sends.
void fn_802F2858() {
    OSMessage message;
    OSReceiveMessage(&lbl_80643030->mBlockQueue, &message, OS_MESSAGE_BLOCK);
    Unk802F28AC *block = (Unk802F28AC *)message;
    block->mData = NULL;
    block->mSize = 0;
    OSSendMessage(&lbl_80643030->mReceivedQueue, block, OS_MESSAGE_BLOCK);
}

// TODO: thread that receives the blocks and queues them for the thread that sends.
void *fn_802F28AC(void *arg) {
    OSMessageQueue *blocks;
    OSMessageQueue *received;
    Unk802F0858 *work = lbl_80643030;
    Unk802F2DFC *buffer;
    s32 size;
    OSMessage message;
    Unk802F28AC *block;

    if (work == NULL) {
        return NULL;
    }
    buffer = (Unk802F2DFC *)work->mReceiveBuffer;
    blocks = &work->mBlockQueue;
    received = &work->mReceivedQueue;
    while (TRUE) {
        size = fn_802F0FAC(buffer, sizeof(work->mReceiveBuffer));
        if (size == MP_RESULT_WD_CLOSED) {
            OSSendMessage(&work->mReceivedQueue, NULL, OS_MESSAGE_BLOCK);
            break;
        }
        OSReceiveMessage(blocks, &message, OS_MESSAGE_BLOCK);
        block = (Unk802F28AC *)message;
        block->mData = buffer;
        block->mSize = size;
        OSSendMessage(received, block, OS_MESSAGE_BLOCK);
    }
    return NULL;
}

static inline BOOL hasNoStations() {
    return lbl_80643030->mStations == 0;
}

static inline void pauseOneMillisecond() {
    OSSetAlarm(&lbl_80643030->mPauseAlarm, OSMicrosecondsToTicks(1000), fn_802F3078);
    OSWaitSemaphore(&lbl_80643030->mPauseSemaphore);
}

// TODO Does not match yet: thread that sends the blocks to the stations and waits for their answers. The game has a
// conditional branch over a jump where the compiler makes one branch, at the continue, the goto and the two breaks.
void *fn_802F2958(void *arg) {
    u32 stations = 0;
    BOOL last;
    Unk802F28AC *block;
    Unk802F2DFC *data;
    s32 size;
    u16 asked;
    u32 answered;
    s32 count;
    s32 result;

    while (TRUE) {
        OSMessage message;

        while (hasNoStations()) {
            if (OSReceiveMessage(&lbl_80643030->mReceivedQueue, &message, 0) && message == (void *)NULL) {
                MP_TRACE("end");
                goto end;
            }
            fn_802F1B0C(32);
            pauseOneMillisecond();
            OSWaitSemaphore(&lbl_80643030->mPeriodSemaphore);
        }
        if (OSReceiveMessage(&lbl_80643030->mCheckQueue, &message, 0)) {
            fn_802F2CA0();
            if (lbl_80643030->mConfiguration._38 == 0) {
                fn_802F1014();
            }
        }
        if (OSReceiveMessage(&lbl_80643030->mPeriodQueue, &message, 0)) {
            if (lbl_80643030->mConfiguration._38 != 0) {
                fn_802F1014();
            }
            count = lbl_80643030->mConfiguration._38;
            if (count <= 0 || count > 6) {
                count = 6;
            }
            lbl_80643030->_6DE0 = count;
            stations = (u16)lbl_80643030->mStations;
        }
        if (lbl_80643030->_6DE0 <= 1) {
            last = TRUE;
        } else {
            last = FALSE;
        }
        result = fn_802F18FC(lbl_80643030->mSendBuffer, sizeof(lbl_80643030->mSendBuffer), stations, last);
        if (result < 0) {
            MP_TRACE("no block to send");
            continue;
        }
        size = result;
        memset(&lbl_80643030->_5540, 0, sizeof(lbl_80643030->_5540));
        lbl_80643030->_5540._0 = 0;
        lbl_80643030->_5540._2 = 0;
        lbl_80643030->_5540._4 = 0;
        lbl_80643030->_5540._6 = lbl_80643030->mConfiguration._2C + 4;
        lbl_80643030->_5540.mStations = stations;
        if (last) {
            lbl_80643030->_5540._A = fn_802F2FA8(size, lbl_80643030->_5540._6, lbl_80643030->_5540.mStations);
        } else {
            lbl_80643030->_5540._A = 0;
        }
        lbl_80643030->_5540._C = 0;
        asked = lbl_80643030->_5540.mStations;
        if (fn_802F0F80(lbl_80643030->mSendBuffer, size, &lbl_80643030->_5540) == 0) {
            OSMessage received;

            OSReceiveMessage(&lbl_80643030->mReceivedQueue, &received, OS_MESSAGE_BLOCK);
            block = (Unk802F28AC *)received;
            if (block == (void *)NULL) {
                MP_TRACE("end");
                break;
            }
            data = block->mData;
            size = block->mSize;
            memset(block, 0, sizeof(*block));
            OSSendMessage(&lbl_80643030->mBlockQueue, block, OS_MESSAGE_BLOCK);
            answered = fn_802F2DFC(data, size, asked);
        } else {
            OSMessage received;

            if (OSReceiveMessage(&lbl_80643030->mReceivedQueue, &received, 0) == TRUE && received == (void *)NULL) {
                MP_TRACE("end");
                break;
            }
            answered = 0;
        }
        if ((asked & 0xFFFE) == answered) { // without station 0
            BOOL enabled = OSDisableInterrupts();
            lbl_80643030->_6DE0--;
            OSRestoreInterrupts(enabled);
        } else if (last) {
            stations &= ~answered;
        }
        pauseOneMillisecond();
        if (lbl_80643030->_6DE0 <= 0) {
            OSWaitSemaphore(&lbl_80643030->mPeriodSemaphore);
        }
    }
end:
    return NULL;
}

// TODO: disconnects the stations that sent nothing for the time of the configuration.
void fn_802F2CA0() {
    OSTick veryLateTick;
    u32 timeout = lbl_80643030->mConfiguration.mTimeout;

    if (timeout != 0) {
        u32 i;
        u32 late;
        u32 veryLate;
        u32 stations;
        OSTick lateTick;
        BOOL enabled;

        veryLateTick = OSGetTick() - OSMillisecondsToTicks(timeout * 2);
        lateTick = OSGetTick() - OSMillisecondsToTicks(timeout);
        late = 0;
        veryLate = 0;
        enabled = OSDisableInterrupts();
        stations = fn_802F1D98();
        for (i = 1; i < MP_STATIONS; i++) {
            if ((stations & (1 << i)) && fn_802F22F8(i, lateTick)) {
                if (lbl_80643030->mReasons[i] == 0) {
                    late |= 1 << i;
                } else if (fn_802F22F8(i, veryLateTick)) {
                    veryLate |= 1 << i;
                }
            }
        }
        OSRestoreInterrupts(enabled);
        for (i = 1; i < MP_STATIONS; i++) {
            if (late & (1 << i)) {
                fn_802F2314(i);
            } else if (veryLate & (1 << i)) {
                fn_802F2320(i);
            }
        }
    }
}

// TODO: reads a received block, with the data of up to 15 stations. Returns the set of stations that sent something.
u32 fn_802F2DFC(const Unk802F2DFC *data, u32 size, u16 stations) {
    const Unk802F2DFCEntry *entries[MP_STATIONS - 1] = {NULL};
    u32 result = 0;
    s32 i;
    const Unk802F2DFCEntry *entry;

    if (data != NULL) {
        if (size != (u16)(data->mCount * data->mEntrySize + 10)) {
            return 0;
        }
        fn_802F3DB8(data->_2);
        entry = (const Unk802F2DFCEntry *)data->mEntries;
        for (i = 0; i < data->mCount; i++) {
            u16 station = entry->mStation;
            if (station != 0) {
                if (station == 0 || station >= MP_STATIONS) {
                    break;
                }
                if (entry->mSize != 0xFFFF && entry->mSize != 0) {
                    entries[station - 1] = entry;
                    result |= 1 << station;
                }
            }
            entry = (const Unk802F2DFCEntry *)((const u8 *)entry + data->mEntrySize);
        }
    }
    for (i = 0; i < MP_STATIONS - 1; i++) {
        u8 station = i + 1;
        const Unk802F2DFCEntry *received = entries[i];
        if (received != NULL) {
            fn_802F1688(station, swap16(received->mHeader), received->mData, received->mSize - 2);
            fn_802F2280(station, entries[i]->_2 & 0xFF);
            fn_802F22BC(station);
        } else if (stations & (1 << station)) {
            fn_802F2280(station, 175);
        }
    }
    fn_802F1820(result);
    return result;
}

static inline u32 getDuration(s32 size, u16 arg1, u16 stations) {
    u32 perStation;
    u32 count;
    u32 duration;

    perStation = (arg1 & 0x8000) ? arg1 & 0x7FFF : (arg1 + 28) * 4 + 102;
    count = fn_802F0BD8(stations);
    duration = (size + 34) * 4 + 96;
    duration += perStation * count + 904;
    return duration;
}

// TODO: time left before the next period, less 200 microseconds, in units of 10 microseconds, or 0 when a block does
// not fit in it.
u16 fn_802F2FA8(s32 size, u16 arg1, u16 stations) {
    u32 duration = getDuration(size, arg1, stations);
    s32 remaining = OSTicksToMicroseconds((u32)lbl_80643030->mNextPeriod - (u32)OSGetTime()) / 10 - 20;

    if (remaining < 0) {
        remaining = 0;
    }
    if (remaining * 10 < duration) {
        remaining = 0;
    }
    return remaining;
}

// TODO: handler of mPauseAlarm, which ends a pause of 1 millisecond in fn_802F2958.
void fn_802F3078(OSAlarm *alarm, OSContext *context) {
    OSTryWaitSemaphore(&lbl_80643030->mPauseSemaphore);
    OSSignalSemaphore(&lbl_80643030->mPauseSemaphore);
}

// TODO: handler of mPeriodAlarm.
void fn_802F30B4(OSAlarm *alarm, OSContext *context) {
    lbl_80643030->mNextPeriod = OSGetTime() + OSMicrosecondsToTicks(MP_PERIOD);
    OSTryWaitSemaphore(&lbl_80643030->mPeriodSemaphore);
    OSSignalSemaphore(&lbl_80643030->mPeriodSemaphore);
    OSSendMessage(&lbl_80643030->mPeriodQueue, NULL, 0);
}

// TODO: handler of mCheckAlarm.
void fn_802F3144(OSAlarm *alarm, OSContext *context) {
    OSSendMessage(&lbl_80643030->mCheckQueue, NULL, 0);
}

// TODO: clears the thread of the notifications.
s32 fn_802F3158() {
    memset(lbl_80643030->mNotificationStack, 0, sizeof(lbl_80643030->mNotificationStack));
    memset(&lbl_80643030->mNotificationThread, 0, sizeof(lbl_80643030->mNotificationThread));
    return 0;
}

// TODO: starts the thread of the notifications.
s32 fn_802F31A4() {
    if (!OSCreateThread(&lbl_80643030->mNotificationThread,
                        fn_802F3268,
                        NULL,
                        lbl_80643030->mNotificationStack + sizeof(lbl_80643030->mNotificationStack),
                        sizeof(lbl_80643030->mNotificationStack),
                        lbl_80643030->mConfiguration.mPriority + 2,
                        0)) {
        return MP_RESULT_NOT_ENOUGH_RESOURCE;
    }
    OSResumeThread(&lbl_80643030->mNotificationThread);
    return 0;
}

// TODO: waits for the end of the thread of the notifications.
void fn_802F320C() {
    if (lbl_80643030 != NULL) {
        if (lbl_80643030->mNotificationThread.state != 0) {
            OSJoinThread(&lbl_80643030->mNotificationThread, NULL);
        }
        memset(&lbl_80643030->mNotificationThread, 0, sizeof(lbl_80643030->mNotificationThread));
    }
}

void fn_802F3264(void) {}

// TODO Does not match yet: thread of the notifications. Adds and removes stations, ends the announces and wakes the
// thread that sends. For the end of the loop the game has a bne and a b instead of one beq. An unused local array with
// an initializer before the break gives the same code, so something without effect was probably there.
void *fn_802F3268(void *arg) {
    Unk802EE38C *notification = &lbl_80579160;
    s32 result;

    while (TRUE) {
        result = fn_802EE38C(&lbl_80579160);
        if (result == MP_RESULT_WD_CLOSED) {
            break;
        }
        switch (notification->mType) {
            case 0: {
                const Unk802EE38CStation *data = &notification->_8;
                fn_802F2018(data->mStation, data->mAddress, data->_C, data->_8);
                break;
            }
            case 1: fn_802F2158(notification->_8.mStation, notification->_8._8, notification->_8.mAddress); break;
            case 2: break;
            case 3: fn_802F3BD4(); break;
            case 4: break;
            case 5: fn_802F2858(); break;
            case 6: break;
        }
    }
    return NULL;
}

// TODO: initializes the events and the numbers of the messages.
s32 fn_802F3320() {
    OSInitMutex(&lbl_80643030->mEventMutex);
    memset(lbl_80643030->mSent, 0, sizeof(lbl_80643030->mSent));
    memset(lbl_80643030->mReceived, 0, sizeof(lbl_80643030->mReceived));
    for (u32 station = 0; station < MP_STATIONS; station++) {
        for (u32 port = 0; port < 8; port++) {
            lbl_80643030->mReceived[port][station] = 1;
        }
    }
    return 0;
}

static inline Unk802F361C *lockEvent(Unk802F0858 *work) {
    OSLockMutex(&work->mEventMutex);
    memset(&work->mEvent, 0, sizeof(work->mEvent));
    return &work->mEvent;
}

static inline void unlockEvent(Unk802F0858 *work) {
    OSUnlockMutex(&work->mEventMutex);
}

// Calls the callbacks of all the ports.
static inline void sendEvent(Unk802F0858 *work, Unk802F361C *event, s32 type) {
    const Unk80424F60 *configuration = &work->mConfiguration;
    u32 i;

    event->_00 = 0;
    event->_04 = type;
    for (i = 0; i < ARRAY_LENGTH(work->mConfiguration.mPorts); i++) {
        event->_08 = i;
        if (configuration->mPorts[i].mCallback != NULL) {
            configuration->mPorts[i].mCallback(type, event);
        }
    }
}

// TODO: calls the callbacks with event 1. Returns 0 or -1.
s32 fn_802F3428() {
    s32 result;
    Unk802F361C *event = lockEvent(lbl_80643030);

    if (event != NULL) {
        sendEvent(lbl_80643030, event, 1);
        result = 0;
        unlockEvent(lbl_80643030);
    } else {
        result = -1;
    }
    return result;
}

// TODO: calls the callbacks with event 2 and clears the numbers of the messages.
void fn_802F34EC() {
    if (lbl_80643030 != NULL) {
        Unk802F361C *event = lockEvent(lbl_80643030);
        if (event != NULL) {
            sendEvent(lbl_80643030, event, 2);
            unlockEvent(lbl_80643030);
        }
        memset(lbl_80643030->mSent, 0, sizeof(lbl_80643030->mSent));
        memset(lbl_80643030->mReceived, 0, sizeof(lbl_80643030->mReceived));
    }
}

// TODO: forgets the numbers of the messages received from a station.
void fn_802F35CC(u32 station) {
    u16(*received)[16] = lbl_80643030->mReceived;
    u32 port;

    for (port = 0; port < 8; port++) {
        received[port][station] = 1;
    }
}

// TODO: ends a message after storing the stations that did not answer.
void fn_802F3604(s32 result, Unk802F13A0 *message) {
    if (message->_30 != NULL) {
        *message->_30 = message->mRemaining;
    }
    fn_802F0AF0(result, message);
}

static inline void sendPortEvent(Unk802F0858 *work, u32 port, Unk802F361C *event, s32 type) {
    if (port < ARRAY_LENGTH(work->mConfiguration.mPorts)) {
        event->_00 = 0;
        event->_08 = port;
        event->_04 = type;
        const Unk80424F60 *configuration = &work->mConfiguration;
        if (configuration->mPorts[port].mCallback != NULL) {
            configuration->mPorts[port].mCallback(type, event);
        }
    }
}

// TODO: calls the callback of a port with event 3: data from a station.
void fn_802F361C(u32 port, s32 station, void *data, u32 size, u32 arg4) {
    if (size != 0 && port < ARRAY_LENGTH(lbl_80643030->mConfiguration.mPorts) && size < 516) {
        Unk802F361C *event = lockEvent(lbl_80643030);
        if (event != NULL) {
            event->_00 = 0;
            event->_10 = station;
            event->_14.data = data;
            event->_18.size = size;
            event->_18.number = arg4;
            sendPortEvent(lbl_80643030, port, event, 3);
            unlockEvent(lbl_80643030);
        }
    }
}

// TODO: calls the callbacks with event 4: a station was added.
void fn_802F36FC(s32 station, const u8 *address, const u8 *arg2, u32 arg3) {
    Unk802F361C *event = lockEvent(lbl_80643030);

    if (event != NULL) {
        event->_00 = 0;
        event->_10 = station;
        event->_14._14 = arg3;
        memcpy(event->_18.address, address, sizeof(event->_18.address));
        memcpy(event->_18._1E, arg2, sizeof(event->_18._1E));
        sendEvent(lbl_80643030, event, 4);
        unlockEvent(lbl_80643030);
    }
}

// TODO: calls the callbacks with event 5: a station left.
void fn_802F37DC(s32 station, u32 reason, const u8 *address) {
    Unk802F361C *event = lockEvent(lbl_80643030);

    if (event != NULL) {
        event->_00 = 0;
        event->_10 = station;
        event->_14.reason = reason;
        memcpy(event->_18.address, address, sizeof(event->_18.address));
        sendEvent(lbl_80643030, event, 5);
        unlockEvent(lbl_80643030);
    }
}

static inline s32 announce(Unk802F0858 *work) {
    s32 result;
    OSLockMutex(&work->mAnnounceMutex);
    Unk802F3C18 *data = &work->_5560;
    if (data == NULL) {
        OSUnlockMutex(&work->mAnnounceMutex);
        return MP_RESULT_NOT_ENOUGH_MEMORY;
    }
    fn_802F3C18(data);
    result = fn_802F0FD4(data);
    OSUnlockMutex(&work->mAnnounceMutex);
    return result < 0 ? result : 0;
}

static inline s32 queueAnnounce(Unk802F13A0Callback callback, Unk802F13A0 *message, s32 flags) {
    s32 result = announce(lbl_80643030);
    if (result < 0) {
        return result;
    }
    message->mCallback = callback;
    message->mWait = flags == OS_MESSAGE_BLOCK;
    message->mData = NULL;
    message->mSize = 0;
    return fn_802F0A58(&lbl_80643030->mAnnounceQueue, message, flags);
}

// TODO: announces the data of the configuration and waits until this is done.
s32 fn_802F38A8() {
    Unk802F13A0 *message;
    s32 result;
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    result = fn_802F09B0(&message, OS_MESSAGE_BLOCK);
    if (result < 0) {
        return result;
    }
    result = queueAnnounce(NULL, message, OS_MESSAGE_BLOCK);
    fn_802F0A44(message);
    if (result < 0) {
        return result;
    }
    return 0;
}

// TODO: announces the data of the configuration. The callback is called when this is done.
s32 fn_802F39C8(Unk802F13A0Callback callback, Unk802F13A0 *message) {
    s32 result;
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    result = queueAnnounce(callback, message, 0);
    if (result < 0) {
        return result;
    }
    return 0;
}

static inline void clearTimes(Unk802F0858 *work) {
    work->_65F4 = 0;
    memset(work->_65F8, 0, sizeof(work->_65F8));
    work->_660C = 0;
    work->_6610 = 0;
}

// TODO: initializes the announces.
s32 fn_802F3AB0() {
    OSInitMessageQueue(&lbl_80643030->mAnnounceQueue,
                       lbl_80643030->mAnnounceSlots,
                       ARRAY_LENGTH(lbl_80643030->mAnnounceSlots));
    OSInitMutex(&lbl_80643030->mAnnounceMutex);
    memset(&lbl_80643030->_5560, 0, sizeof(lbl_80643030->_5560));
    clearTimes(lbl_80643030);
    return 0;
}

// TODO: ends the waiting announces with MP_RESULT_CLOSED.
void fn_802F3B2C() {
    if (lbl_80643030 != NULL) {
        OSMessage message;
        while (OSReceiveMessage(&lbl_80643030->mAnnounceQueue, &message, 0)) {
            fn_802F0AF0(MP_RESULT_CLOSED, (Unk802F13A0 *)message);
        }
        memset(lbl_80643030->mAnnounceSlots, 0, sizeof(lbl_80643030->mAnnounceSlots));
        memset(&lbl_80643030->_5560, 0, sizeof(lbl_80643030->_5560));
        clearTimes(lbl_80643030);
    }
}

// TODO: ends the next waiting announce.
void fn_802F3BD4() {
    OSMessage message;
    if (OSReceiveMessage(&lbl_80643030->mAnnounceQueue, &message, 0)) {
        fn_802F0AF0(0, (Unk802F13A0 *)message);
    }
}

static inline u32 swap32(u32 value) {
    return ((value & 0xFF000000) >> 24) | ((value & 0xFF0000) >> 8) | ((value & 0xFF00) << 8) | ((value & 0xFF) << 24);
}

// TODO: fills the data to announce.
void fn_802F3C18(Unk802F3C18 *arg0) {
    u32 number = lbl_80643030->mConfiguration._14;
    if (number == 0xFFFFFFFF) {
        number = fn_802F0BAC();
        lbl_80643030->mConfiguration._14 = number;
    }
    u32 size = lbl_80643030->mConfiguration.mDataSize;
    if (size > sizeof(arg0->mData)) {
        size = sizeof(arg0->mData);
    }
    u32 flags = 0;
    if (lbl_80643030->mConfiguration._30) {
        flags |= 1;
    }
    if (lbl_80643030->mConfiguration._34) {
        flags |= 2;
    }
    memset(arg0, 0, sizeof(*arg0));
    arg0->_0 = 0x100;
    arg0->_2 = 1;
    arg0->_3 = 8;
    arg0->_4 = swap32(lbl_80643030->mConfiguration._10);
    arg0->_8 = swap16(number);
    arg0->mDataSize = size;
    memcpy(arg0->mData, lbl_80643030->mConfiguration.mData, size);
    arg0->_B = flags;
    arg0->_C = swap16(lbl_80643030->mConfiguration._28);
    arg0->_E = swap16(lbl_80643030->mConfiguration._2C);
}

// TODO: announces the data of the configuration without a message.
s32 fn_802F3D40() {
    return announce(lbl_80643030);
}

// TODO: keeps how far a received time is from the time of this console. _65F4 is the highest of the last values.
void fn_802F3DB8(u16 arg0) {
    s32 index;
    s32 last;
    u32 count;
    u16 *samples;
    BOOL enabled;
    s32 min;
    s32 max;
    s32 wrapped; // highest value with 0x8000 added, for values on both sides of 0
    u32 i;
    OSTime now = OSGetTime();

    enabled = OSDisableInterrupts();
    index = lbl_80643030->_660C;
    count = lbl_80643030->_6610;
    samples = lbl_80643030->_65F8;
    samples[index] = arg0 - (OSTicksToMicroseconds(now) >> 6);
    last = index;
    count++;
    if (count > ARRAY_LENGTH(lbl_80643030->_65F8)) {
        count = ARRAY_LENGTH(lbl_80643030->_65F8);
    }
    index++;
    lbl_80643030->_6610 = count;
    if (index >= ARRAY_LENGTH(lbl_80643030->_65F8)) {
        index = 0;
    }
    lbl_80643030->_660C = index;
    OSRestoreInterrupts(enabled);
    min = 0x7FFFFFFF;
    wrapped = -1;
    max = -1;
    for (i = 0; i < count; i++) {
        u16 value;

        if (last < 0) {
            last += ARRAY_LENGTH(lbl_80643030->_65F8);
        }
        value = samples[last];
        if (value < min) {
            min = value;
        }
        if (value > max) {
            max = value;
        }
        if ((u16)(value + 0x8000) > wrapped) {
            wrapped = (u16)(value + 0x8000);
        }
        last--;
    }
    lbl_80643030->_65F4 = max - min < 0x8000 ? (u16)max : (u16)(wrapped - 0x8000);
}

// TODO: time for the announce, in units of 64 microseconds.
u32 fn_802F3F18() {
    OSTime time = lbl_80643030->mNextPeriod - OSMicrosecondsToTicks(6500);
    if (OSGetTime() > time) {
        time += OSMicrosecondsToTicks(MP_PERIOD);
    }
    return (OSTicksToMicroseconds(time) >> 6) + lbl_80643030->_65F4;
}

// TODO: memset for wdp_parent.c.
void *fn_802F4008(void *dest, int value, u32 size) {
    return memset(dest, value, size);
}

// TODO: memcpy for wdp_parent.c, with the source first.
void *fn_802F400C(const void *source, void *dest, u32 size) {
    return memcpy(dest, source, size);
}
}
