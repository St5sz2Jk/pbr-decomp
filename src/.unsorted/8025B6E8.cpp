#include ".unsorted/8025B6E8.hpp"

#include ".unsorted/8025E348.hpp"

#include <cstring>
#include <revolution/os.h>

/* 0x80424F60 */ Unk80424F60 lbl_80424F60 = {
    fn_8025E474,
    fn_8025E4D0,
    8,
    1,
    0x3FFF15,
    0xFFFFFFFF,
    0,
    4000,
    200,
    15,
    4,
    4,
    TRUE,
    0,
    4,
};

/* 0x8063F958 */ Unk802F13A0Callback lbl_8063F958;
/* 0x8063F95C */ Unk802F13A0Callback lbl_8063F95C;

/* 0x804FE520 */ Unk804FE520 lbl_804FE520;
/* 0x804FE930 */ Unk8025BAB8 lbl_804FE930[256];

// TODO Name; first step of the DS link start-up, called by fn_80262B00
void fn_8025B6E8() {
    fn_8025BA00();
}

// TODO Name; fn_80262B04 registers fn_80262BDC with index 4
s32 fn_8025B6EC(u32 index, Unk802F0588Callback callback) {
    if (index >= 16) {
        return -1;
    }
    u16 entry = index;
    lbl_80424F60.mPorts[entry].mCallback = callback;
    lbl_80424F60.mPorts[entry]._4 = 2;
    return 0;
}

// TODO Name; called back when a message of fn_8025B768 completes
s32 fn_8025B720(Unk802F13A0Callback callback) {
    lbl_8063F95C = callback;
    return 0;
}

// TODO Name; completion of the messages queued by fn_8025B768
void fn_8025B72C(s32 result, Unk802F13A0 *message) {
    lbl_8063F95C(result, message);
    // The message is the first member of its pool entry
    fn_8025BB50((Unk8025BAB8 *)message);
}

// TODO Name; fn_802620F0 passes a mask of stations, 4 and an outgoing packet
s32 fn_8025B768(u16 arg0, u32 arg1, void *data, u32 size) {
    u32 stations = arg0;
    Unk8025BAB8 *entry = fn_8025BAB8();
    if (entry == NULL) {
        return MP_RESULT_NOT_ENOUGH_MEMORY;
    }
    entry->_00._00 = data;
    return fn_802F13A0(static_cast<const u8 *>(data), size, stations, arg1, &entry->_38, fn_8025B72C, &entry->_00);
}

// TODO Name; called back when a message of fn_8025B838 completes
s32 fn_8025B7F0(Unk802F13A0Callback callback) {
    lbl_8063F958 = callback;
    return 0;
}

// TODO Name; completion of the messages queued by fn_8025B838
void fn_8025B7FC(s32 result, Unk802F13A0 *message) {
    lbl_8063F958(result, message);
    // The message is the first member of its pool entry
    fn_8025BB50((Unk8025BAB8 *)message);
}

// TODO Name; replaces the 0x70 bytes set by fn_8025B968 while the library runs
s32 fn_8025B838(const void *data, u32 size) {
    Unk8025BAB8 *entry = fn_8025BAB8();
    if (entry == NULL) {
        return MP_RESULT_NOT_ENOUGH_MEMORY;
    }
    s32 result = fn_802F1234(static_cast<const u8 *>(data), size);
    if (result < 0) {
        return result;
    }
    return fn_802F39C8(fn_8025B7FC, &entry->_00);
}

// TODO Name
void fn_8025B8B4(u32 arg0) {
    lbl_80424F60._28 = arg0;
}

// TODO Name
void fn_8025B8C4(u32 arg0) {
    lbl_80424F60._2C = arg0;
}

// TODO Name
void fn_8025B8D4(u32 arg0) {
    lbl_80424F60._10 = arg0;
}

// TODO Name
void fn_8025B8E4(u32 arg0) {
    lbl_80424F60._14 = arg0;
}

// TODO Name; fn_80261A64 uses it as the maximum number of queued messages
s32 fn_8025B8F4() {
    return lbl_80424F60._38;
}

// TODO Name; arg1 also applies the flag to the running library
void fn_8025B904(BOOL arg0, BOOL arg1) {
    lbl_80424F60._30 = arg0 != 0;
    if (arg1) {
        fn_802F1308(arg0);
        fn_802F38A8();
    }
}

// TODO Name
void fn_8025B948(u32 arg0) {
    lbl_80424F60._24 = arg0;
}

// TODO Name
void fn_8025B958(u16 arg0) {
    lbl_80424F60._20 = arg0;
}

// TODO Name; data that fn_8025B838 replaces once the library runs
void fn_8025B968(const void *data, u32 size) {
    if (size > sizeof(lbl_80424F60.mData)) {
        size = sizeof(lbl_80424F60.mData);
    }
    memset(lbl_80424F60.mData, 0, sizeof(lbl_80424F60.mData));
    memcpy(lbl_80424F60.mData, data, size);
    lbl_80424F60.mDataSize = size;
}

// TODO Name
void fn_8025B9DC(u32 arg0) {
    lbl_80424F60._18 = arg0;
}

// TODO Name; starts the MP library
s32 fn_8025B9EC() {
    return fn_802F0588(&lbl_80424F60);
}

// TODO Name; stops the MP library
s32 fn_8025B9F8() {
    return fn_802F0760();
}

// TODO Name; the caller passes the index of a connected station
s32 fn_8025B9FC(u32 arg0) {
    return fn_802F1BB8(arg0);
}

// TODO Name; marks every entry of the message pool as free
void fn_8025BA00() {
    lbl_804FE520._000 = ARRAY_LENGTH(lbl_804FE930);
    lbl_804FE520._004 = 0;
    lbl_804FE520._008 = 0;
    for (s32 i = 0; i < 256; i++) {
        lbl_804FE520._00C[i] = &lbl_804FE930[i];
    }
}

// TODO Name; takes a cleared entry from the message pool
Unk8025BAB8 *fn_8025BAB8() {
    if (lbl_804FE520._000 == 0) {
        return NULL;
    }
    BOOL enabled = OSDisableInterrupts();
    Unk8025BAB8 *entry = lbl_804FE520._00C[lbl_804FE520._008];
    lbl_804FE520._000--;
    lbl_804FE520._008++;
    if (lbl_804FE520._008 >= ARRAY_LENGTH(lbl_804FE520._00C)) {
        lbl_804FE520._008 = 0;
    }
    OSRestoreInterrupts(enabled);
    memset(entry, 0, sizeof(Unk8025BAB8));
    return entry;
}

// TODO Name; returns an entry to the message pool
void fn_8025BB50(Unk8025BAB8 *entry) {
    BOOL enabled = OSDisableInterrupts();
    lbl_804FE520._000++;
    lbl_804FE520._00C[lbl_804FE520._004] = entry;
    lbl_804FE520._004++;
    if (lbl_804FE520._004 >= ARRAY_LENGTH(lbl_804FE520._00C)) {
        lbl_804FE520._004 = 0;
    }
    OSRestoreInterrupts(enabled);
}
