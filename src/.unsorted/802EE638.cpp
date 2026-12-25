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

#define PART_SIZE 98 // of the description of a transfer

extern const s32 lbl_803FE0F8[UNK802EEC4C_COUNT] = {0, 0, 1}; // whether the segment has its flag
extern const u8 lbl_80642A98[8] = {
    0x00, 0xFE, 0x7F, 0x02, 0x60, 0x01, 0x00, 0x00}; // address and size of the first segment, in memory of the DS

// TODO: fills the table of a CRC-8, most significant bit first.
void fn_802EE638(u8 *table, u32 polynomial) {
    for (u32 i = 0; i < 256; i++) {
        u32 value = i;
        for (u32 bit = 0; bit < 8; bit++) {
            if (value & 0x80) {
                value = (value << 1) ^ polynomial;
            } else {
                value <<= 1;
            }
        }
        table[i] = value;
    }
}

// TODO: fills the table of a CRC-32, least significant bit first.
void fn_802EE6D8(u32 *table, u32 polynomial) {
    for (u32 i = 0; i < 256; i++) {
        u32 value = i;
        for (u32 bit = 0; bit < 8; bit++) {
            if (value & 1) {
                value = (value >> 1) ^ polynomial;
            } else {
                value >>= 1;
            }
        }
        table[i] = value;
    }
}

static inline u32 getCrc8(const u8 *table, const u8 *data, u32 size) {
    u32 crc = 0;

    for (u32 i = 0; i < size; i++) {
        crc = table[(crc ^ *data++) & 0xFF];
    }
    return crc;
}

// TODO: CRC-8 of a buffer, with the table of fn_802EE638.
u8 fn_802EE778(const u8 *table, const u8 *data, u32 size) {
    return getCrc8(table, data, size);
}

// TODO: CRC-32 of a buffer, with the table of fn_802EE6D8.
u32 fn_802EE848(const u32 *table, const u8 *data, u32 size) {
    u32 crc = 0xFFFFFFFF;

    for (u32 i = 0; i < size; i++) {
        crc = (crc >> 8) ^ table[(crc ^ *data++) & 0xFF];
    }

    return ~crc;
}

// TODO: number of bits set.
u8 fn_802EE98C(u32 value) {
    u32 count = value - ((value >> 1) & 0x55555555);

    count = (count & 0x33333333) + ((count >> 2) & 0x33333333);
    count += count >> 4;
    count &= 0x0F0F0F0F;
    count += count >> 8;
    count += count >> 16;
    return count;
}

// TODO: checksum of 51 values of 16 bits: complement of their sum, with the carries added back.
u16 fn_802EE9E4(const u8 *data) {
    u32 sum = 0;

    for (s32 i = 0; i < 51; i++) {
        sum += LOAD_LE16(data);
        data += 2;
    }
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum = (sum >> 16) + (sum & 0xFFFF);
    return ~sum;
}

// TODO: compares two buffers. Returns the difference of the first bytes that differ, or 0.
int fn_802EEB4C(const u8 *left, const u8 *right, u32 size) {
    int difference = 0;

    for (u32 i = 0; difference == 0 && i < size; i++) {
        difference = left[i] - right[i];
    }
    return difference;
}

// TODO: copies a text and fills the rest with zeros. Returns its length.
u32 fn_802EEB88(u8 *dest, u32 size, const wchar_t *text) {
    u32 maxLength = size / 2;
    u32 i;
    u32 length;

    for (i = 0; i < maxLength; i++) {
        u16 character = *text++;
        if (character == 0) {
            break;
        }
        *dest++ = character;
        *dest++ = character >> 8;
    }
    length = i;
    for (; i < maxLength; i++) {
        *dest++ = 0;
        *dest++ = 0;
    }
    return length;
}

static inline BOOL isInside(u32 address, u32 size, u32 start, u32 end) {
    return address >= start && address + size <= end;
}

// TODO: checks the region of a segment. With arg3, segment 2 may also lie in two regions further up, and *arg4 tells
// that it does. arg4 may be NULL.
BOOL fn_802EEC4C(s32 segment, u32 address, u32 size, BOOL arg3, BOOL *arg4) {
    BOOL result = FALSE;

    if (arg4 != NULL) {
        *arg4 = FALSE;
    }
    if (segment < UNK802EEC4C_COUNT && ((address | size) & 0x80000000) == 0) {
        switch (segment) {
            case UNK802EEC4C_0: result = isInside(address, size, 0x027FFE00, 0x027FFF60); break;
            case UNK802EEC4C_1: result = isInside(address, size, 0x02000000, 0x022C0000); break;
            case UNK802EEC4C_2:
                if (isInside(address, size, 0x02000000, 0x02300000)) {
                    result = TRUE;
                } else if (arg3) {
                    if (isInside(address, size, 0x02300000, 0x023FE800) && size <= 0x40000) {
                        result = TRUE;
                        if (arg4 != NULL) {
                            *arg4 = TRUE;
                        }
                    } else if (isInside(address, size, 0x037F8000, 0x0380F000)) {
                        result = TRUE;
                        if (arg4 != NULL) {
                            *arg4 = TRUE;
                        }
                    }
                }
                break;
        }
    }
    return result;
}

// TODO: creates the block-transfer information. A message holds 6 bytes besides the block. Returns the number of
// blocks, 0 when it fails.
u32 fn_802EEDC8(Unk802EEDC8 *blocks, const Unk802EEDC8Header *header, u32 messageSize) {
    Unk802EEC4C i;
    u32 blockCount;
    u32 blockSize;

    blockSize = messageSize - 6;
    blockCount = 0;
    for (i = UNK802EEC4C_0; i < UNK802EEC4C_COUNT; i = (Unk802EEC4C)(i + 1)) {
        const Unk802EEDC8Segment *segment = &header->mSegments[i];
        u32 size = LOAD_LE32(header->mSegments[i].mSize);
        u32 address = LOAD_LE32(header->mSegments[i].mAddress);
        if (!fn_802EEC4C(i, address, size, TRUE, NULL)) {
            blockCount = 0;
            break;
        }
        blocks->mFirstBlock[i] = blockCount;
        blockCount += (size + blockSize - 1) / blockSize;
    }
    if (blockCount >= 0x3000) {
        blockCount = 0;
    }
    blocks->mBlockCount = blockCount;
    blocks->mBlockSize = (u16)blockSize;
    fn_802F400C(header, &blocks->mHeader, sizeof(blocks->mHeader));
    return blockCount;
}

// TODO: finds the segment, the offset and the size of a block. Returns FALSE when there is no such block.
BOOL fn_802EEEC8(const Unk802EEDC8 *blocks, u32 block, Unk802EEEC8 *result) {
    BOOL isFound = FALSE;

    if (block < blocks->mBlockCount) {
        for (s32 i = UNK802EEC4C_COUNT; --i >= 0;) {
            s32 index = block - blocks->mFirstBlock[i];
            if (index >= 0) {
                result->mSegment = i;
                u32 size = LOAD_LE32(blocks->mHeader.mSegments[i].mSize);
                result->mOffset = index * blocks->mBlockSize;
                result->mSize = size - result->mOffset;
                if (result->mSize > blocks->mBlockSize) {
                    result->mSize = blocks->mBlockSize;
                }
                isFound = TRUE;
                break;
            }
        }
    }
    return isFound;
}

// TODO: sets a bit. Returns FALSE when it was already set or is out of range, TRUE when there are no bits.
BOOL fn_802EEF54(u32 *bits, u32 count, u32 index) {
    BOOL result = bits == (void *)NULL;

    if (!result && index < count) {
        u32 bit = 1 << (index % 32);
        result = (bits[index / 32] & bit) == 0;
        if (result) {
            bits[index / 32] |= bit;
        }
    }
    return result;
}

static inline Unk802EF9A0 *getNextTransfer(Unk802EF150 *parent, Unk802EF9A0 *transfer) {
    if (transfer != NULL && transfer->mNext != NULL) {
        return transfer->mNext;
    }
    return parent->mFirst;
}

// TODO: takes the next transfer of the list for _10. Returns FALSE when the list is empty.
BOOL fn_802EEFA0(Unk802EF150 *parent) {
    BOOL result = FALSE;

    if (parent->mFirst == NULL) {
        parent->_10 = NULL;
    } else {
        Unk802EF9A0 *transfer = getNextTransfer(parent, parent->_10);
        parent->_10 = transfer;
        parent->_16 = 0;
        parent->_17 = transfer->mInfo.mHeader._6;
        parent->_14 = 1;
        result = TRUE;
    }
    return result;
}

// TODO: changes the state of an entry and calls the callback with event 0.
void fn_802EF004(Unk802EF150 *parent, s32 index, s32 state) {
    Unk802EF004 *entry = &parent->mEntries[index];
    Unk802EF9A0 *transfer = entry->mTransfer;
    s32 bit = 1 << index;
    u16 mask = bit;

    switch (entry->mState) {
        case 1: parent->_368 &= ~mask; break;
        case 7:
            transfer->_5D4 &= ~mask;
            parent->_36A &= ~mask;
            break;
        case 6: parent->_36E &= ~mask; break;
    }
    entry->mState = state;
    switch (state) {
        case 1: parent->_368 |= mask; break;
        case 7:
            transfer->_5D4 |= mask;
            parent->_36A |= mask;
            transfer->mEntries |= bit;
            transfer->mNewEntries |= bit;
            transfer->_5D2 |= (u16)bit;
            break;
        case 4:
            transfer->_5D0 |= bit;
            transfer->mBlock = 0;
            break;
        case 6: parent->_36E |= mask; break;
    }
    if (parent->mCallback != NULL) {
        parent->mCallback(parent, 0, index);
    }
}

static inline void resetEntry(Unk802EF150 *parent, s32 index) {
    Unk802EF004 *entry = &parent->mEntries[index];

    fn_802EF004(parent, index, 0);
    entry->mTransfer = NULL;
    fn_802F4008(&entry->_8, 0, sizeof(entry->_8));
    fn_802F4008(entry->mReceivedParts, 0, sizeof(entry->mReceivedParts));
    entry->mReceivedPartCount = 0;
    entry->mBlock = 0;
}

static inline void lockParent(Unk802EF150 *parent) {
    BOOL enabled = OSDisableInterrupts();

    if (++parent->mLockCount == 1) {
        parent->mInterrupts = enabled;
    }
}

static inline void unlockParent(Unk802EF150 *parent) {
    if (--parent->mLockCount == 0) {
        OSRestoreInterrupts(parent->mInterrupts);
    }
}

// TODO: initializes the parent. The text goes to the first entry.
void fn_802EF150(Unk802EF150 *parent, Unk802EF150Callback callback, const wchar_t *text, u32 arg3, u32 messageSize) {
    parent->mCallback = callback;
    parent->mMessageSize = messageSize;
    parent->mFirst = NULL;
    parent->_10 = NULL;
    parent->_18 = NULL;
    parent->_1C = NULL;
    parent->_17 = 0;
    parent->_20 = 0;
    parent->_368 = 0;
    parent->_36A = 0;
    parent->_36C = 0;
    parent->_36E = 0;
    parent->_370 = 0;
    parent->_372 = 0;
    parent->mLockCount = 0;
    parent->mEntries[0]._8.mText.mLength =
        fn_802EEB88(parent->mEntries[0]._8.mText.mText, sizeof(parent->mEntries[0]._8.mText.mText), text);
    parent->mEntries[0]._8.mText._0_0 = arg3;
    for (s32 i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
        resetEntry(parent, i);
    }
}

static inline u32 getStart(const Unk802EFFCC *info) {
    return info->mHeader._4_0 == 0 ? 0 : offsetof(Unk802EFFCC, mText);
}

static inline s32 getFirstBit(u32 bits) {
    return 32 - __cntlzw((bits - 1) & ~bits);
}

s32 fn_802EF244(Unk802EF150 *parent, Unk802F433C *work) {
    s32 result = -1;

    lockParent(parent);
    for (Unk802EF9A0 *transfer = parent->mFirst; transfer != NULL; transfer = transfer->mNext) {
        if (transfer->mNewEntries != 0) {
            Unk802EFFCC *info = &transfer->mInfo;

            for (s32 i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
                info->mTexts[i] = parent->mEntries[i]._8.mText;
            }
            transfer->mInfo.mEntries = transfer->mEntries | 1;
            transfer->mInfo.mNewEntries = transfer->mNewEntries;
            transfer->mInfo.mHeader._6++;
            transfer->mNewEntries = 0;
        }
    }

    if (parent->_10 != NULL || fn_802EEFA0(parent)) {
        Unk802EF9A0 *transfer;
        u32 partCount;
        Unk802EF244 *message;
        Unk802EFFCC *info;
        u32 remaining;
        u16 isPart;
        u32 size;

        transfer = parent->_10;
        message = &work->mMessage;
        info = &transfer->mInfo;
        size = offsetof(Unk802EFFCC, mHeader) - getStart(&transfer->mInfo);
        partCount = (size + PART_SIZE - 1) / PART_SIZE;
        isPart = parent->_16 < partCount;
        if (isPart) {
            u8 *dest;
            u32 partSize;
            u32 offset;
            const u8 *source;

            source = (const u8 *)&transfer->mInfo + getStart(&transfer->mInfo);
            dest = message->mPart.mData;
            offset = parent->_16 * PART_SIZE;
            partSize = size - offset >= PART_SIZE ? PART_SIZE : size - offset;
            fn_802F400C(offset + source, dest, partSize);
            fn_802F4008(message->mPart.mData + partSize, 0, PART_SIZE - partSize);
            message->mPart.mSize = partSize;
            message->mPart.mPart = parent->_16;
            message->mPart.mPartCount = partCount;
        } else {
            u16 count;
            u16 newEntries;
            Unk802EEB88 *text;
            s32 i;
            u16 entries;

            if (parent->_17 != info->mHeader._6) {
                parent->_17 = info->mHeader._6;
                parent->_14 = 1;
            }
            count = fn_802EE98C(transfer->mInfo.mEntries);
            STORE_LE16(message->mNames.mCount, count);
            entries = info->mEntries;
            STORE_LE16(message->mNames.mEntries, entries);
            newEntries = info->mNewEntries;
            STORE_LE16(message->mNames.mNewEntries, newEntries);
            if (parent->mCallback != NULL) {
                parent->mCallback(parent, 2, (u32)transfer);
            }
            fn_802F400C(info->_4C4, message->mNames._5E, sizeof(message->mNames._5E));
            if (parent->mCallback != NULL) {
                parent->mCallback(parent, 3, (u32)transfer);
            }
            text = message->mNames.mTexts;
            remaining = (parent->_14 ^ info->mEntries) & ~1;
            for (i = 0; i < 4 && remaining != 0; i++) {
                s32 index = getFirstBit(remaining);
                fn_802F400C(&info->mTexts[index], text, sizeof(*text));
                parent->_14 |= 1 << index;
                remaining &= ~(1 << index);
                text++;
            }
            fn_802F4008(&message->mNames.mTexts[i], 0, (4 - i) * sizeof(*text));
        }
        message->mHeader = info->mHeader;
        if (!isPart) {
            message->mHeader._4_0 = 2;
        }
        message->mHeader._7 = parent->_16++;
        u16 checksum = fn_802EE9E4((const u8 *)&message->mPart);
        STORE_LE16(message->mChecksum, checksum);
        if (!isPart && parent->_14 == info->mEntries) {
            fn_802EEFA0(parent);
        }
        result = sizeof(*message);
    }
    unlockParent(parent);
    return result;
}

// TODO: puts an entry in state 1.
void fn_802EF76C(Unk802EF150 *parent, s32 index) {
    lockParent(parent);
    resetEntry(parent, index);
    parent->_20 |= 1 << index;
    fn_802EF004(parent, index, 1);
    unlockParent(parent);
}

static inline void removeFromTransfer(Unk802EF004 *entry, u32 bit) {
    Unk802EF9A0 *transfer = entry->mTransfer;

    if (transfer != NULL) {
        transfer->mEntries &= ~bit;
        transfer->_5D2 &= ~bit;
        transfer->_5D0 &= ~bit;
        transfer->mNewEntries |= bit;
    }
}

static inline void notifyEntry(Unk802EF150 *parent, s32 index) {
    const Unk802EF004 *entry = &parent->mEntries[index];

    if (entry->mState == 6 && parent->mCallback != NULL) {
        parent->mCallback(parent, 8, index);
    }
}

// TODO: puts an entry back in state 0.
void fn_802EF850(Unk802EF150 *parent, s32 index) {
    u32 bit = 1 << index;
    Unk802EF004 *entry = &parent->mEntries[index];

    lockParent(parent);
    parent->_36C &= ~bit;
    parent->_370 &= ~bit;
    fn_802F4008(&entry->_8.mText, 0, sizeof(entry->_8.mText));
    removeFromTransfer(entry, bit);
    notifyEntry(parent, index);
    resetEntry(parent, index);
    unlockParent(parent);
}

// TODO: writes the next message to send, and the set of entries that receive it.
void fn_802EF9A0(Unk802EF150 *parent, Unk802EF9A0Message *message) {
    u8 *data = message->mData;

    lockParent(parent);
    data[0] = 0;
    message->mSize = 1;
    message->mEntries = 0xFFFF;
    if (parent->_36E != 0) {
        data[0] = 5;
        message->mEntries = parent->_36E;
    } else if (parent->_368 != 0) {
        data[0] = 1;
        message->mEntries = parent->_368;
    } else if (parent->_370 != 0) {
        data[0] = 6;
        message->mEntries = parent->_370;
    } else if (parent->_36C != 0) {
        data[0] = 2;
        message->mEntries = parent->_36C;
    } else if (parent->_36A != 0) {
        Unk802EF9A0 *transfer;
        s32 i;
        u32 mask;

        transfer = parent->_18 != NULL ? parent->_18 : parent->mFirst;
        mask = 0;
        for (i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
            const Unk802EF004 *entry = &parent->mEntries[i];
            if (parent->_36A & (1 << i)) {
                mask = 1 << entry->_8._1C;
                break;
            }
        }
        if (transfer != NULL) {
            do {
                transfer = transfer->mNext != NULL ? transfer->mNext : parent->mFirst;
            } while ((mask & (1 << transfer->mInfo.mHeader.mNumber)) == 0);
            parent->_18 = transfer;
            data[0] = 3;
            fn_802F400C(&transfer->mBlocks.mHeader, data + 1, sizeof(transfer->mBlocks.mHeader));
            message->mSize += sizeof(transfer->mBlocks.mHeader);
            message->mEntries = transfer->_5D4;
        }
    } else {
        Unk802EF9A0 *first = parent->_1C != NULL ? parent->_1C : parent->mFirst;
        Unk802EF9A0 *transfer = first;

        if (transfer != NULL) {
            do {
                transfer = transfer->mNext != NULL ? transfer->mNext : parent->mFirst;
            } while (transfer->_5D0 == 0 && transfer != first);
            if (transfer->_5D0 != 0) {
                Unk802EEEC8 block;

                parent->_1C = transfer;
                if (parent->_372 & (1 << transfer->mInfo.mHeader.mNumber)) {
                    s32 difference = transfer->mBlock - transfer->mLastBlock;
                    if (difference >= 0 && difference <= 2) {
                        transfer->mBlock++;
                        if (transfer->mBlock >= transfer->mBlocks.mBlockCount) {
                            transfer->mBlock = transfer->mLastBlock;
                        }
                    } else {
                        transfer->mBlock = transfer->mLastBlock;
                    }
                }
                u16 index = transfer->mBlock;
                if (fn_802EEEC8(&transfer->mBlocks, index, &block) && transfer->mRead(transfer, data + 5, &block)) {
                    data[0] = 4;
                    s32 number = transfer->mInfo.mHeader.mNumber;
                    data[1] = number;
                    data[2] = number >> 8;
                    data[3] = index;
                    data[4] = index >> 8;
                    message->mSize += block.mSize + 4;
                    message->mEntries = transfer->_5D0;
                }
            }
        }
    }
    message->mSize = (message->mSize + 1) & ~1;
    for (Unk802EF9A0 *transfer = parent->mFirst; transfer != NULL; transfer = transfer->mNext) {
        transfer->mLastBlock = 0;
    }
    parent->_372 = 0;
    unlockParent(parent);
}

// Puts an entry in a set, takes it out of _368 and calls the callback with event 1.
static inline void sendEvent1(Unk802EF150 *parent, s32 index, u16 *entries, s32 arg3) {
    Unk802F0418 argument;
    argument.mEntry = index;
    argument._4 = arg3;
    u32 bit = 1 << index;
    *entries |= bit;
    parent->_368 &= ~bit;
    if (parent->mCallback != NULL) {
        parent->mCallback(parent, 1, (u32)&argument);
    }
}

// TODO: handles a message from an entry.
void fn_802EFCD0(Unk802EF150 *parent, s32 index, const Unk802EF9A0Message *message) {
    Unk802EF004 *entry = &parent->mEntries[index];
    const u8 *data = message->mData;
    s32 state = entry->mState;

    lockParent(parent);
    switch (data[0]) {
        case 7:
            if (state == 1) {
                u32 part = data[1];
                if (fn_802EEF54(entry->mReceivedParts, 5, part)) {
                    u8 *dest = (u8 *)&entry->_8;
                    u32 offset = part * 6;
                    fn_802F400C(data + 2, dest + offset, 30 - offset < 6 ? 30 - offset : 6);
                    entry->mReceivedPartCount++;
                    if (entry->mReceivedPartCount >= 5) {
                        Unk802EF9A0 *transfer = parent->mFirst;
                        while (transfer != NULL && (fn_802EEB4C(transfer->mInfo.mHeader.mId,
                                                                entry->_8._0,
                                                                sizeof(transfer->mInfo.mHeader.mId)) != 0 ||
                                                    transfer->mInfo.mHeader.mNumber != entry->_8._1C)) {
                            transfer = transfer->mNext;
                        }
                        entry->mTransfer = transfer;
                        entry->_8.mText._0_4 = index;
                        if (transfer == NULL) {
                            sendEvent1(parent, index, &parent->_36C, 5);
                        } else if (fn_802EE98C(transfer->mEntries) >= transfer->mInfo.mMaxEntries) {
                            sendEvent1(parent, index, &parent->_370, 6);
                        } else {
                            fn_802EF004(parent, index, 2);
                        }
                    }
                }
            }
            break;
        case 8:
            if (state == 7) {
                fn_802EF004(parent, index, 3);
            }
            break;
        case 9:
            if (state == 4) {
                Unk802EF9A0 *transfer = entry->mTransfer;
                if (transfer != NULL) {
                    u16 block = LOAD_LE16(&data[1]);
                    entry->mBlock = LOAD_LE16(&data[3]);
                    if (transfer->mLastBlock < block) {
                        transfer->mLastBlock = block;
                    }
                    parent->_372 |= 1 << transfer->mInfo.mHeader.mNumber;
                    if (parent->mCallback != NULL) {
                        parent->mCallback(parent, 0, index);
                    }
                }
            }
            break;
        case 10:
            if (state == 4) {
                Unk802EF9A0 *transfer = entry->mTransfer;
                transfer->_5D0 &= ~(1 << index);
                entry->mBlock = transfer->mBlocks.mBlockCount;
                fn_802EF004(parent, index, 5);
            }
            break;
    }
    unlockParent(parent);
}

// TODO: initializes a transfer from a DS program and puts it at the end of the list.
void fn_802EFFCC(Unk802EF150 *parent,
                 Unk802EF9A0 *transfer,
                 const u8 *icon,
                 const u8 *palette,
                 u32 maxEntries,
                 const wchar_t *name,
                 const wchar_t *description,
                 u32 id,
                 u8 number,
                 const u8 *signature,
                 const u8 *arg10,
                 const u8 *program,
                 Unk802EF9A0Read read,
                 const Unk802F428C *source) {
    u32 address;
    Unk802EEDC8Header *header = &transfer->mBlocks.mHeader;
    const u8 *regions[UNK802EEC4C_COUNT];
    Unk802EEC4C i;
    u32 size;

    lockParent(parent);

    address = BSWAP32(*(const u32 *)(program + 0x24));
    STORE_LE32(header->mEntry9, address);
    size = BSWAP32(*(const u32 *)(program + 0x34));
    STORE_LE32(header->mEntry7, size);
    fn_802F4008(header->_8, 0, sizeof(header->_8));
    fn_802F400C(signature, header->mSignature, sizeof(header->mSignature));
    fn_802F400C(arg10, header->_C4, sizeof(header->_C4));

    regions[UNK802EEC4C_0] = lbl_80642A98;
    regions[UNK802EEC4C_1] = program + 0x28;
    regions[UNK802EEC4C_2] = program + 0x38;
    for (i = UNK802EEC4C_0; i < UNK802EEC4C_COUNT; i = (Unk802EEC4C)(i + 1)) {
        const u8 *region = regions[i];
        Unk802EEDC8Segment *segment = &header->mSegments[i];
        BOOL isElsewhere = FALSE;
        address = LOAD_LE32(region);
        size = LOAD_LE32(region + 4);
        if (!fn_802EEC4C(i, address, size, TRUE, &isElsewhere)) {
            fn_802F401C("wdp_parent.c", 922, "invalid segment region : %08X[%08X]\n", address, size);
        }
        STORE_LE32(segment->mSize, size);
        STORE_LE32(segment->mAddress, address);
        STORE_LE32(segment->mLoadAddress, address);
        fn_802F4008(segment->_D, 0, sizeof(segment->_D));
        segment->_C_0 = lbl_803FE0F8[i];
        segment->_C_1 = 0;
        if (isElsewhere) {
            STORE_LE32(segment->mLoadAddress, 0x22C0000);
        }
    }

    if (!fn_802EEDC8(&transfer->mBlocks, header, parent->mMessageSize)) {
        fn_802F401C("wdp_parent.c", 941, "failed to create block-transfer information.\n");
    } else {
        Unk802EFFCC *info = &transfer->mInfo;
        STORE_LE32(info->mHeader.mId, id);
        info->mHeader.mNumber = number;
        info->mHeader._5 = 0;
        info->mHeader._6 = 0;
        info->mHeader._4_0 = icon == NULL || palette == NULL;
        if (info->mHeader._4_0 == 1) {
            fn_802F4008(info, 0, offsetof(Unk802EFFCC, mText));
        } else {
            fn_802F400C(icon, info->mIcon, sizeof(info->mIcon));
            fn_802F400C(palette, info->mPalette, sizeof(info->mPalette));
        }
        info->mText = parent->mEntries[0]._8.mText;
        info->mMaxEntries = maxEntries;
        fn_802EEB88(info->mName, sizeof(info->mName), name);
        fn_802EEB88(info->mDescription, sizeof(info->mDescription), description);
        fn_802F4008(info->mTexts, 0, sizeof(info->mTexts));
        fn_802F4008(info->_4C4, 0, sizeof(info->_4C4));
        info->mEntries = 1;
        info->mNewEntries = 0;
        transfer->mSource = source;
        transfer->mRead = read;
        transfer->mEntries = 1;
        transfer->_5D2 = 0;
        transfer->_5D4 = 0;

        Unk802EF9A0 **next = &parent->mFirst;
        while (*next != NULL) {
            next = &(*next)->mNext;
        }
        *next = transfer;
        transfer->mNext = NULL;
    }
    unlockParent(parent);
}

// TODO: moves an entry on from state 2, 3 or 5. arg2 is the choice. Returns FALSE when it does not apply.
BOOL fn_802F0418(Unk802EF150 *parent, s32 index, s32 arg2) {
    BOOL result = FALSE;

    lockParent(parent);
    switch (parent->mEntries[index].mState) {
        case 2:
            if (arg2 == 3) {
                fn_802EF004(parent, index, 7);
                result = TRUE;
            } else if (arg2 == 0) {
                sendEvent1(parent, index, &parent->_36C, 6);
                result = TRUE;
            }
            break;
        case 3:
            if (arg2 == 4) {
                fn_802EF004(parent, index, 4);
                result = TRUE;
            }
            break;
        case 5:
            if (arg2 == 6) {
                fn_802EF004(parent, index, 6);
                result = TRUE;
            }
            break;
    }
    unlockParent(parent);
    return result;
}
}
