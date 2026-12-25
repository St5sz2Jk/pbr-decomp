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
    MPDL_ERR_NOT_RUNNING = -236, // fn_802F4650 also returns it when MPDL is already running
};

/* 0x80445CA8 */ char __MPDLVersion[] = "<< RVL_SDK - MPDL \trelease build: Mar  9 2007 15:08:14 (0x4199_60831) >>";
/* 0x80579200 */ Unk802F4B30 lbl_80579200[16];
/* 0x80579480 */ Unk802F433C lbl_80579480 ALIGN32;
/* 0x80579540 */ Unk802F13A0 lbl_80579540 ALIGN32;
/* 0x80579580 */ u8 lbl_80579580[0x200] ALIGN32;
/* 0x80579780 */ u8 lbl_80579780[0x20] ALIGN32;
/* 0x805797A0 */ Unk805797A0 lbl_805797A0 ALIGN32;
/* 0x80640200 */ Unk802F4650 *volatile lbl_80640200;
/* 0x80640204 */ u32 lbl_80640204;
/* 0x80640208 */ BOOL lbl_80640208;
/* 0x8064020C */ u32 lbl_8064020C;
/* 0x80640210 */ s32 lbl_80640210;           // number of entries put in state 1 and not back in state 0
/* 0x80640214 */ volatile BOOL lbl_80640214; // set by fn_802F4650, even when it fails, cleared by fn_802F4910

static inline BOOL isRunning() {
    return lbl_80640214;
}

// TODO: stops the console with a message.
void fn_802F401C(const char *file, int line, const char *format, ...) {
    va_list list;

    va_start(list, format);
    OSReport("%s:%d:panic! ", file, line);
    OSVReport(format, list);
    OSPanic("mpdlsystem.c", 130, "\n\n(program is terminated)");
    va_end(list);
}

static inline void setInformation(const Unk802EEB88 *text, Unk802F4B30 *information) {
    information->_00 = text->_0_4;
    information->_04 = text->_0_0;
    information->_08 = text->mLength;
    memcpy(information->_0A, text->mText, sizeof(information->_0A));
    information->_24 = 0;
}

// TODO: callback of the parent.
void fn_802F40FC(Unk802EF150 *parent, s32 event, u32 arg) {
    Unk802F4B30 *information;
    u16 index;

    switch (event) {
        case 0:
            index = arg;
            switch (parent->mEntries[index].mState) {
                case 2:
                    if (!lbl_80640208) {
                        fn_802F0418(parent, index, 3);
                        information = &lbl_80579200[index];
                        setInformation(&parent->mEntries[index]._8.mText, information);
                    } else {
                        fn_802F0418(parent, index, 0);
                    }
                    break;
                case 3:
                    if (lbl_80640208) {
                        fn_802F0418(parent, index, 4);
                    }
                    break;
                case 4:
                    lbl_80579200[index]._24 =
                        parent->mEntries[index].mBlock * 100 / parent->mEntries[index].mTransfer->mBlocks.mBlockCount;
                    break;
                case 5:
                    lbl_80579200[index]._24 = 100;
                    fn_802F0418(parent, index, 6);
                    break;
            }
            break;
        case 1:
        case 2:
        case 3: break;
        case 8: lbl_8064020C |= 1 << (u16)arg; break;
    }
}

// TODO: copies a block to dest.
BOOL fn_802F428C(Unk802EF9A0 *transfer, u8 *dest, const Unk802EEEC8 *block) {
    const Unk802F428C *source = transfer->mSource;
    const u8 *segment = NULL;

    switch (block->mSegment) {
        case UNK802EEC4C_0: segment = (const u8 *)source; break;
        case UNK802EEC4C_1: segment = (const u8 *)source + LOAD_LE32(source->_20); break;
        case UNK802EEC4C_2: segment = (const u8 *)source + LOAD_LE32(source->_30); break;
    }
    memcpy(dest, segment + block->mOffset, block->mSize);
    return TRUE;
}

static inline Unk802F4650 *getWork() {
    return lbl_80640200;
}

// TODO: thread of MPDL. Runs until lbl_80640214 is FALSE.
void *fn_802F433C(void *arg) {
    while (lbl_80640214) {
        BOOL enabled = OSDisableInterrupts();
        fn_802F1234((const u8 *)&lbl_80579480.mMessage, fn_802EF244(getWork()->mParent, &lbl_80579480));
        fn_802F1308(!lbl_80640208 && getWork()->_38);
        fn_802F1354(getWork()->_3C);
        OSRestoreInterrupts(enabled);
        fn_802F38A8();
        OSSleepTicks(OSMillisecondsToTicks((s64)100));
    }
    return NULL;
}

static inline void sendNext() {
    if (isRunning() && lbl_80640210 > 0) {
        Unk802EF9A0Message message;

        message.mData = lbl_80579580;
        message.mSize = getWork()->mConfiguration._28;
        message.mEntries = 0xFFFE;
        fn_802EF9A0(getWork()->mParent, &message);
        fn_802F13A0(message.mData, message.mSize, message.mEntries, 1, &lbl_80640204, fn_802F4420, &lbl_80579540);
    }
}

// TODO: sends the next message of the parent while there are entries. It is also the callback of that sending.
void fn_802F4420(s32 result, Unk802F13A0 *sent) {
    sendNext();
}

// TODO: callback of the port of MPDL.
void fn_802F44B0(s32 type, Unk802F361C *event) {
    Unk802EF150 *parent = getWork()->mParent;
    s32 station;

    switch (type) {
        case 1: return;
        case 2: return;
        case 4:
            station = event->_10;
            memcpy(lbl_80579200[station]._1E, event->_18.address, sizeof(lbl_80579200[station]._1E));
            fn_802EF76C(parent, station);
            if (++lbl_80640210 == 1) {
                sendNext();
            }
            break;
        case 5:
            station = event->_10;
            fn_802EF850(parent, station);
            lbl_80640210--;
            if (!(lbl_8064020C & (1 << station))) {
                memset(&lbl_80579200[station], 0, sizeof(lbl_80579200[station]));
            }
            break;
        case 3: {
            Unk802EF9A0Message message;

            message.mData = (u8 *)event->_14.data;
            message.mSize = event->_18.size;
            message.mEntries = 1 << event->_10;
            fn_802EFCD0(parent, event->_10, &message);
            break;
        }
    }
}

// TODO: starts MPDL.
s32 fn_802F4650(Unk802F4650 *config) {
    s32 result;

    if (lbl_80640214) {
        OSReport("already MPDL is running now.\n");
        result = MPDL_ERR_NOT_RUNNING;
    } else {
        lbl_80640214 = TRUE;
        lbl_80640200 = config;
        config->mConfiguration.mAllocate = config->mAllocate;
        config->mConfiguration.mFree = config->mFree;
        config->mConfiguration.mPriority = config->_08;
        config->mConfiguration._0C = 1;
        config->mConfiguration._10 = config->_0C;
        config->mConfiguration._14 = config->_10;
        config->mConfiguration._18 = config->_14;
        config->mConfiguration.mTimeout = 4000;
        config->mConfiguration._20 = 200;
        config->mConfiguration._24 = 15;
        config->mConfiguration._28 = 496;
        config->mConfiguration._2C = 8;
        config->mConfiguration._30 = FALSE;
        config->mConfiguration._34 = FALSE;
        config->mConfiguration._38 = 0;
        config->mConfiguration.mDataSize = 0;
        lbl_80640210 = 0;
        lbl_8064020C = 0;
        lbl_80640208 = FALSE;
        memset(lbl_80579200, 0, sizeof(lbl_80579200));
        config->_38 = TRUE;
        config->_3C = TRUE;
        config->mParent = (Unk802EF150 *)config->mAllocate(sizeof(Unk802EF150));
        config->mTransfer = (Unk802EF9A0 *)config->mAllocate(sizeof(Unk802EF9A0));
        if (config->mParent == NULL || config->mTransfer == NULL) {
            OSReport("failed to allocate enough memory to startup MPDL.\n");
            result = -240;
        } else {
            Unk802EF150 *parent = config->mParent;
            u32 offset;
            const u8 *banner;
            const u8 *program = (const u8 *)config->_2C;

            banner = program + BSWAP32(*(const u32 *)(program + 0x68));
            offset = *(const u32 *)(program + 0x80);

            fn_802EF150(parent, fn_802F40FC, config->_1C, config->_18, config->mConfiguration._28);
            fn_802EFFCC(parent,
                        config->mTransfer,
                        banner + 0x20,
                        banner + 0x220,
                        config->_28,
                        config->_20,
                        config->_24,
                        config->_0C,
                        0,
                        program + BSWAP32(offset),
                        lbl_80579780,
                        program,
                        fn_802F428C,
                        (const Unk802F428C *)program);
            setInformation(&parent->mEntries[0]._8.mText, lbl_80579200);
            config->mConfiguration.mPorts[1].mCallback = fn_802F44B0;
            config->mConfiguration.mPorts[1]._4 = 2;
            result = fn_802F0588(&config->mConfiguration);
        }
    }

    if (result != 0) {
        if (config->mParent != NULL) {
            config->mFree(config->mParent);
            config->mParent = NULL;
            config->mFree(config->mTransfer);
            config->mTransfer = NULL;
        }
        lbl_80640200 = NULL;
    } else {
        OSCreateThread(&lbl_805797A0.mThread,
                       fn_802F433C,
                       NULL,
                       lbl_805797A0.mStack + sizeof(lbl_805797A0.mStack),
                       sizeof(lbl_805797A0.mStack),
                       5,
                       1);
        OSResumeThread(&lbl_805797A0.mThread);
    }
    return result;
}

// TODO: stops MPDL and frees its memory.
s32 fn_802F4910() {
    s32 result;
    Unk802F4650 *work = lbl_80640200;

    if (!lbl_80640214) {
        OSReport("MPDL is not running now.\n");
        result = MPDL_ERR_NOT_RUNNING;
    } else {
        lbl_80640214 = FALSE;
        OSJoinThread(&lbl_805797A0.mThread, NULL);
        result = fn_802F0760();
        work->mFree(work->mParent);
        work->mParent = NULL;
        work->mFree(work->mTransfer);
        work->mTransfer = NULL;
        lbl_80640200 = NULL;
    }
    return result;
}

// Set of the entries in the states 2 to 6.
static inline u32 getActiveEntries() {
    u32 entries = 0;

    if (lbl_80640214) {
        const Unk802EF150 *parent = getWork()->mParent;
        for (s32 i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
            if (parent->mEntries[i].mState >= 2 && parent->mEntries[i].mState <= 6) {
                entries |= 1 << i;
            }
        }
    }
    return entries;
}

// TODO: moves the active entries on with choice 4 and sets lbl_80640208. Returns their set.
u32 fn_802F49BC() {
    u32 entries = 0;
    BOOL enabled = OSDisableInterrupts();
    Unk802F4650 *work = lbl_80640200;

    if (work == NULL) {
        OSReport("MPDL is not running now.\n");
    } else {
        Unk802EF150 *parent = work->mParent;
        entries = getActiveEntries();
        for (s32 i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
            if (entries & (1 << i)) {
                fn_802F0418(parent, i, 4);
            }
        }
        lbl_80640208 = TRUE;
    }
    OSRestoreInterrupts(enabled);
    return entries;
}

static inline BOOL isActive(s32 station) {
    s32 state = getWork()->mParent->mEntries[station].mState;

    return state >= 2 && state <= 6;
}

// TODO: copies the information of a station when it is an active entry. Returns whether it is one.
BOOL fn_802F4B30(s32 station, Unk802F4B30 *info) {
    BOOL result = FALSE;

    if (lbl_80640214) {
        BOOL isParent = station == 0;
        BOOL active = isActive(station);
        BOOL isDone = (lbl_8064020C & (1 << station)) != 0;

        result = isParent || active || isDone;
        if (result) {
            __memcpy(info, &lbl_80579200[station], sizeof(*info));
        }
    }
    return result;
}

// TODO: set of the active entries.
u32 fn_802F4C20() {
    return getActiveEntries();
}

// TODO: set of the entries that event 8 was called for.
u32 fn_802F4CF8() {
    return lbl_8064020C;
}

// TODO: sets _38 and _3C of the configuration.
void fn_802F4D00(BOOL arg0, BOOL arg1) {
    Unk802F4650 *work = lbl_80640200;

    if (work != NULL) {
        work->_38 = arg0;
        work->_3C = arg1;
    }
}
}
