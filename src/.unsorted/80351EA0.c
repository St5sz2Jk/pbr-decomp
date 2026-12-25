#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

#define ENCRYPTED_HEADER_SIZE 5 // type, 3, 0 and length
#define DIGEST_SIZE 16          // hash at the end of what is encrypted
#define SECOND_DIGEST_SIZE 20   // hash of fn_8033C430
#define HASHES_MESSAGE_SIZE 40  // message of type UNK_80352BB0_HASHES
#define HASH_PADDING_1 "666666666666666666666666666666666666666666666666"
#define HASH_PADDING_2                                                                                                 \
    "\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\"
#define HASH_PADDING_SIZE 48
#define SECOND_HASH_PADDING_SIZE 40

const Unk80402560 lbl_80402560[1] = {
    {4, 0x10, 0x10}
};
const u8 lbl_80402570[9] = {
    0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01}; // nine bytes that fn_80352BB0 expects in front of the key

// TODO Name: sets whether a connection is encrypted. An encryption that has started cannot be removed, and
// "https://" needs one
BOOL fn_80351EA0(s32 index, BOOL encrypted) {
    Unk80351284 *request = fn_80351B98(index);

    if (request == NULL) {
        return FALSE;
    }
    if (request->_190._04 == encrypted) {
        return TRUE;
    }
    if (request->_190._00 != NULL && request->_190._04 != encrypted) {
        return FALSE;
    }
    if (!encrypted && strncmp(request->_014, "https://", 8) == 0) {
        return FALSE;
    }
    request->_190._04 = encrypted;
    if (!encrypted) {
        request->_190._00 = NULL;
        return TRUE;
    }
    request->_190._00 = NULL;
    request->_190._10 = fn_80352550;
    request->_190._14 = fn_80352724;
    request->_190._18 = fn_8035277C;
    request->_190._1C = fn_80352998;
    request->_190._08 = FALSE;
    request->_190._0C = FALSE;
    return TRUE;
}

// Reads a number of at most 4 bytes, highest byte first.
static inline BOOL readNumber(Unk80350ABC *buffer, u32 size, s32 *number) {
    if (size > sizeof(*number)) {
        return FALSE;
    }
    if (!fn_80351148(buffer, (char *)number + (sizeof(*number) - size), size)) {
        return FALSE;
    }
    *number = SOHtoNl(*number);
    return TRUE;
}

// TODO Name: reads the byte 0x30 and a length, which is in the next byte or in the bytes that it counts
BOOL fn_80351FA0(Unk80350ABC *buffer, s32 *length) {
    char byte = '\0';

    if (!fn_80351148(buffer, &byte, sizeof(byte))) {
        return FALSE;
    }
    if (byte != 0x30) {
        return FALSE;
    }
    if (!fn_80351148(buffer, &byte, sizeof(byte))) {
        return FALSE;
    }
    if ((byte & 0x80) == 0x80) {
        s32 number = 0;
        byte ^= 0x80;
        if (!readNumber(buffer, byte, &number)) {
            return FALSE;
        }
        if (number > buffer->mLength - buffer->_10) {
            return FALSE;
        }
        *length = number;
        return TRUE;
    }
    if (byte > buffer->mLength - buffer->_10) {
        return FALSE;
    }
    *length = byte;
    return TRUE;
}

// TODO Name: makes the keys of an encrypted connection from what both sides sent
void fn_803520FC(Unk80352550 *state) {
    Unk8033C430 firstHash;
    Unk80336CA4 hash;
    u8 keys[DIGEST_SIZE * 4];
    u8 digest[SECOND_DIGEST_SIZE];

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"A", 1);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"BB", 2);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4 + DIGEST_SIZE, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"CCC", 3);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4 + DIGEST_SIZE * 2, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"A", 1);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"BB", 2);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"CCC", 3);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE * 2, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"DDDD", 4);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE * 3, &hash);

    memcpy(state->_320, keys, DIGEST_SIZE);
    memcpy(state->_334, keys + DIGEST_SIZE, DIGEST_SIZE);
    memcpy(state->_348, keys + DIGEST_SIZE * 2, DIGEST_SIZE);
    memcpy(state->_358, keys + DIGEST_SIZE * 3, DIGEST_SIZE);
    state->_388 = DIGEST_SIZE;
    state->_38C = DIGEST_SIZE;
    state->_390 = DIGEST_SIZE;
    state->_394 = DIGEST_SIZE;
    fn_8033BF60(&state->_3A0, state->_348, state->_390);
    fn_8033BF60(&state->_4A2, state->_358, state->_394);
}

// TODO Name: starts the encryption of a connection: sends the first message
Unk80350C2CResult fn_80352550(Unk80351284 *request, Unk80350C2C *encryption) {
    Unk80352550Message message;
    u32 length;
    u32 innerLength;
    u32 zero;

    if (request->_054.mSize - request->_054.mLength < sizeof(message)) {
        return UNK_80350C2C_NO_SPACE;
    }
    encryption->_00 = fn_80339314(sizeof(Unk80352550));
    if (encryption->_00 == NULL) {
        return UNK_80350C2C_FAILED;
    }
    memset(encryption->_00, 0, sizeof(Unk80352550));
    Unk80352550 *state = (Unk80352550 *)encryption->_00;
    encryption->_08 = TRUE;
    encryption->_0C = FALSE;
    fn_80336CA4(&state->_5A4);
    fn_8033C430(&state->_5FC);
    message._00 = UNK_80352998_SETUP;
    message._01 = 3;
    message._02 = 0;
    length = SOHtoNl(sizeof(message) - offsetof(Unk80352550Message, _05));
    memcpy(message._03, (u8 *)&length + 2, sizeof(message._03));
    message._05 = 1;
    message._09 = 3;
    message._0A = 0;
    innerLength = SOHtoNl(sizeof(message) - offsetof(Unk80352550Message, _09));
    memcpy(message._06, (u8 *)&innerLength + 1, sizeof(message._06));
    zero = SOHtoNl(0);
    memcpy(message._0B, &zero, sizeof(message._0B));
    fn_80339060(fn_80338FD8());
    for (s32 i = 0; i < (s32)ARRAY_LENGTH(message._0F); i++) {
        message._0F[i] = fn_80339078(0, 255);
    }
    memcpy(state->_684, message._0B, sizeof(message._0B));
    memcpy(state->_684 + sizeof(message._0B), message._0F, sizeof(message._0F));
    message._2B = 0;
    message._2C = SOHtoNs(sizeof(message._2E));
    for (s32 i = 0; i < (s32)ARRAY_LENGTH(message._2E); i++) {
        message._2E[i] = SOHtoNs(lbl_80402560[i]._0);
    }
    message._30 = 1;
    message._31 = 0;
    fn_80336CE4(&state->_5A4, &message._05, sizeof(message) - offsetof(Unk80352550Message, _05));
    fn_8033C68C(&state->_5FC, &message._05, sizeof(message) - offsetof(Unk80352550Message, _05));
    return !fn_80350ABC(&request->_054, (char *)&message, sizeof(message)) ? UNK_80350C2C_NO_SPACE :
                                                                             UNK_80350C2C_SUCCESS;
}

// TODO Name: ends the encryption of a connection
Unk80350C2CResult fn_80352724(Unk80351284 *, Unk80350C2C *encryption) {
    if (encryption != NULL) {
        if (encryption->_00 != NULL) {
            fn_80339338(encryption->_00);
            encryption->_00 = NULL;
        }
        encryption->_08 = FALSE;
        encryption->_0C = FALSE;
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: encrypts data; adds a header of 5 bytes and the hash of the data
Unk80350C2CResult fn_8035277C(
    Unk80351284 *, Unk80350C2C *encryption, const char *source, s32 sourceLength, char *destination, s32 *length) {
    Unk80336CA4 hash;
    u8 digest[DIGEST_SIZE];
    u32 number;
    u16 shortLength;

    if (encryption != NULL) {
        Unk80352550 *state = (Unk80352550 *)encryption->_00;
        if (state == NULL || !encryption->_0C) {
            if (sourceLength > *length) {
                return UNK_80350C2C_NO_SPACE;
            }
            memcpy(destination, source, sourceLength);
            *length += sourceLength; // the other branch subtracts what it writes
        } else {
            shortLength = SOHtoNs(sourceLength);
            if (*length < sourceLength + ENCRYPTED_HEADER_SIZE) {
                return UNK_80350C2C_NO_SPACE;
            }
            destination[0] = UNK_80352998_DATA;
            destination[1] = 3;
            destination[2] = 0;
            fn_80336CA4(&hash);
            fn_80336CE4(&hash, state->_320, state->_388);
            fn_80336CE4(&hash, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336CE4(&hash, state->_310, sizeof(state->_310));
            fn_80336CE4(&hash, (const u8 *)"\x17", 1); // UNK_80352998_DATA
            fn_80336CE4(&hash, (u8 *)&shortLength, sizeof(shortLength));
            fn_80336CE4(&hash, (const u8 *)source, sourceLength);
            fn_80336DD0(digest, &hash);
            fn_80336CA4(&hash);
            fn_80336CE4(&hash, state->_320, state->_388);
            fn_80336CE4(&hash, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&hash, digest, sizeof(digest));
            fn_80336DD0(digest, &hash);
            fn_8033C2A4(&state->_3A0, (const u8 *)source, (u8 *)destination + ENCRYPTED_HEADER_SIZE, sourceLength);
            s32 position = sourceLength + ENCRYPTED_HEADER_SIZE;
            fn_8033C2A4(&state->_3A0, digest, (u8 *)destination + position, sizeof(digest));
            number = SOHtoNl(position + sizeof(digest) - ENCRYPTED_HEADER_SIZE);
            memcpy(destination + 3, (u8 *)&number + 2, 2);
            *length -= position + sizeof(digest);
            // Adds 1 to the number in _310, but goes on after the byte that does not overflow: the first byte is then
            // increased until it overflows too.
            s32 i = sizeof(state->_310) - 1;
            do {
                if (state->_310[i] == 0xFF) {
                    state->_310[i] = 0;
                    i--;
                } else {
                    state->_310[i]++;
                    i = 0;
                }
            } while (i >= 0);
        }
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: decrypts data
Unk80350C2CResult fn_80352998(Unk80351284 *request,
                              Unk80350C2C *encryption,
                              const char *source,
                              s32 *sourceLength,
                              char *destination,
                              s32 *length) {
    Unk80350ABC buffer;
    Unk80352550 *state;
    s32 position = 0;
    s32 written = 0;

    if (encryption == NULL || encryption->_00 == NULL) {
        memcpy(destination, source, *sourceLength);
        *length = *sourceLength;
        *sourceLength = 0;
        return UNK_80350C2C_SUCCESS;
    }
    state = (Unk80352550 *)encryption->_00;
    if (state == NULL) {
        return UNK_80350C2C_FAILED;
    }
    while (position < *sourceLength) {
        if ((u32)(*sourceLength - position) < ENCRYPTED_HEADER_SIZE) {
            break;
        }
        const u8 *header = (const u8 *)source + position;
        // SONtoHs changes nothing here, so the first byte is the low one. fn_8035277C writes the high one first.
        u16 size = SONtoHs(header[3] | (header[4] << 8));
        if (*sourceLength < position + size + ENCRYPTED_HEADER_SIZE) {
            break;
        }
        if (request->_190._0C && *length - written < size) {
            *sourceLength = position;
            *length = written;
            return written > 0 ? UNK_80350C2C_SUCCESS : UNK_80350C2C_NO_SPACE;
        }
        switch (header[0]) {
            case UNK_80352998_SETUP: {
                position += ENCRYPTED_HEADER_SIZE;
                if (request->_190._0C) {
                    u8 *data = (u8 *)source + position;
                    fn_8033C2A4(&state->_4A2, data, data, size);
                }
                fn_803509E8(request, &buffer, (char *)source + position, size);
                Unk80350C2CResult result = fn_80352BB0(request, encryption, &buffer);
                if (result != UNK_80350C2C_SUCCESS) {
                    return result;
                }
                break;
            }
            case UNK_80352998_DATA:
                position += ENCRYPTED_HEADER_SIZE;
                if (request->_190._0C) {
                    u8 *data = (u8 *)source + position;
                    fn_8033C2A4(&state->_4A2, data, data, size);
                }
                memcpy(destination + written, source + position, size - DIGEST_SIZE); // the hash is not checked
                written += size - DIGEST_SIZE;
                break;
            case UNK_80352998_ENCRYPTED:
                request->_190._0C = TRUE;
                position += ENCRYPTED_HEADER_SIZE;
                break;
            case UNK_80352998_SKIPPED: position += ENCRYPTED_HEADER_SIZE; break;
            default:                   return UNK_80350C2C_FAILED;
        }
        position += size;
    }
    *sourceLength = position;
    *length = written;
    if (*sourceLength < 0) {
        return UNK_80350C2C_FAILED;
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: handles messages of type UNK_80352998_SETUP. After UNK_80352BB0_LAST, sends the other messages of this
// side
Unk80350C2CResult fn_80352BB0(Unk80351284 *request, Unk80350C2C *encryption, Unk80350ABC *buffer) {
    Unk80352550 *state = (Unk80352550 *)encryption->_00;

    while (buffer->_10 < buffer->mLength) {
        s32 start = buffer->_10;
        char type = 0;

        if (!fn_80351148(buffer, &type, sizeof(type))) {
            return UNK_80350C2C_FAILED;
        }
        if (type == UNK_80352BB0_ANSWER) {
            s32 length = 0;
            s32 number = 0;
            char byte = 0;

            if (state->_000 != 0) {
                return UNK_80350C2C_FAILED;
            }
            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (length > buffer->mLength - buffer->_10) {
                return UNK_80350C2C_FAILED;
            }
            buffer->_10 += 2;
            if (!fn_80351148(buffer, state->_664, sizeof(state->_664))) {
                return UNK_80350C2C_FAILED;
            }
            if (!fn_80351148(buffer, &byte, sizeof(byte))) {
                return UNK_80350C2C_FAILED;
            }
            if (!fn_80351148(buffer, state->_004, byte)) {
                return UNK_80350C2C_FAILED;
            }
            state->_000 = byte;
            if (!readNumber(buffer, sizeof(state->_104), &number)) {
                return UNK_80350C2C_FAILED;
            }
            state->_104 = number;
            if (!fn_80351148(buffer, &byte, sizeof(byte))) {
                return UNK_80350C2C_FAILED;
            }
            if (byte != 0) {
                return UNK_80350C2C_FAILED;
            }
            s32 size = buffer->_10 - start;
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, size);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, size);
        } else if (type == UNK_80352BB0_KEY) {
            s32 length = 0;
            s32 listLength = 0;
            s32 count = 0;
            s32 end;

            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (!readNumber(buffer, 3, &listLength)) {
                return UNK_80350C2C_FAILED;
            }
            if (length != listLength + 3) {
                return UNK_80350C2C_FAILED;
            }
            end = buffer->_10 + listLength;
            if (listLength > buffer->mLength - buffer->_10) {
                return UNK_80350C2C_FAILED;
            }
            while (buffer->_10 < end) {
                s32 elementLength = 0;
                s32 elementStart;

                if (!readNumber(buffer, 3, &elementLength)) {
                    return UNK_80350C2C_FAILED;
                }
                elementStart = buffer->_10;
                if (elementLength > buffer->mLength - buffer->_10) {
                    return UNK_80350C2C_FAILED;
                }
                if (elementLength > 0xFFFF) {
                    return UNK_80350C2C_FAILED;
                }
                count++;
                // Only the first element is read. Each part of it is a type, a length and the data.
                if (count == 1) {
                    s32 partLength = 0;
                    s32 number;

                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mLength - buffer->_10 < 5) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0xA0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 3) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 1) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10++;
                    if ((u8)buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    number = (u8)buffer->mData[buffer->_10++];
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += number;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (partLength != 13) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 6) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != sizeof(lbl_80402570)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (memcmp(buffer->mData + buffer->_10, lbl_80402570, sizeof(lbl_80402570)) != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += sizeof(lbl_80402570);
                    if ((u8)buffer->mData[buffer->_10++] != 5) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (end - buffer->_10 < 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 3) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0x81) {
                        return UNK_80350C2C_FAILED;
                    }
                    // This is still the length of the part after the first one. The length at _10 is not read.
                    if (number > end - buffer->_10) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10++;
                    if ((u8)buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((buffer->mData[buffer->_10] & 0x80) == 0x80) {
                        s32 size = (u8)buffer->mData[buffer->_10++] & 0x7F;
                        if (size > 4) {
                            return UNK_80350C2C_FAILED;
                        }
                        number = 0;
                        while (size-- > 0) {
                            number = (number << 8) | (u8)buffer->mData[buffer->_10++];
                        }
                    } else {
                        number = (u8)buffer->mData[buffer->_10++];
                    }
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    number--;
                    // An Unk8033BF10 has only 0x100 bytes.
                    if (number > 0x800u) {
                        return UNK_80350C2C_FAILED;
                    }
                    state->_108._000._000 = number / 4;
                    memcpy((u8 *)state->_108._000._004 + (4 - number % 4) % 4, buffer->mData + buffer->_10, number);
                    fn_8033BF10(&state->_108._000);
                    buffer->_10 += number;
                    if (buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((buffer->mData[buffer->_10] & 0x80) == 0x80) {
                        s32 size = (u8)buffer->mData[buffer->_10++] & 0x7F;
                        if (size > 4) {
                            return UNK_80350C2C_FAILED;
                        }
                        number = 0;
                        while (size-- > 0) {
                            number = (number << 8) | (u8)buffer->mData[buffer->_10++];
                        }
                    } else {
                        number = (u8)buffer->mData[buffer->_10++];
                    }
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (number == 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (number > 0x800u) {
                        return UNK_80350C2C_FAILED;
                    }
                    state->_108._104._000 = (number - 1) / 4 + 1;
                    memcpy((u8 *)state->_108._104._004 + (4 - number % 4) % 4, buffer->mData + buffer->_10, number);
                    fn_8033BF10(&state->_108._104);
                    buffer->_10 += number;
                }
                buffer->_10 = elementStart + elementLength;
            }
            if (buffer->_10 != end) {
                return UNK_80350C2C_FAILED;
            }
            s32 size = buffer->_10 - start;
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, size);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, size);
        } else if (type == UNK_80352BB0_LAST) {
            s32 length = 0;
            u8 *message;
            u8 *lengthBytes;
            u8 digest[DIGEST_SIZE];
            u8 secondDigest[SECOND_DIGEST_SIZE];
            u8 header[7];

            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (length != 0) {
                return UNK_80350C2C_FAILED;
            }
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, buffer->_10 - start);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, buffer->_10 - start);
            length = state->_108._000._000 * 4 + 9;
            while (request->_054.mSize - request->_054.mLength < length) {
                if (!fn_803507F4(&request->_054, request->_054._14)) {
                    return UNK_80350C2C_FAILED;
                }
            }
            state->_6A4[0] = 3;
            state->_6A4[1] = 0;
            for (s32 i = 2; i < (s32)ARRAY_LENGTH(state->_6A4); i++) {
                fn_80339060(fn_80338FD8());
                state->_6A4[i] = fn_80339078(0, 256);
            }

            // UNK_80352BB0_ENCRYPTED_NUMBER
            message = (u8 *)request->_054.mData + request->_054.mLength;
            request->_054.mLength += 9;
            message[0] = UNK_80352998_SETUP;
            message[1] = 3;
            message[2] = 0;
            u32 messageLength = SOHtoNl(state->_108._000._000 * 4 + 4);
            memcpy(message + 3, (u8 *)&messageLength + 2, 2);
            message[5] = UNK_80352BB0_ENCRYPTED_NUMBER;
            u32 numberLength = SOHtoNl(state->_108._000._000 * 4);
            memcpy(message + 6, (u8 *)&numberLength + 1, 3);
            fn_80339694(&state->_108,
                        state->_6A4,
                        sizeof(state->_6A4),
                        (u8 *)request->_054.mData + request->_054.mLength);
            request->_054.mLength += state->_108._000._000 * 4;
            fn_80336CE4(&state->_5A4, message + ENCRYPTED_HEADER_SIZE, state->_108._000._000 * 4 + 4);
            fn_8033C68C(&state->_5FC, message + ENCRYPTED_HEADER_SIZE, state->_108._000._000 * 4 + 4);

            message = (u8 *)request->_054.mData + request->_054.mLength;
            message[0] = UNK_80352998_ENCRYPTED;
            message[1] = 3;
            message[2] = 0;
            message[3] = 0;
            message[4] = 1;
            request->_054.mLength += ENCRYPTED_HEADER_SIZE;
            request->_054.mData[request->_054.mLength++] = 1;
            fn_803520FC(state);

            // UNK_80352BB0_HASHES: the two hashes of all these messages, and the hash of the message, all encrypted.
            message = (u8 *)request->_054.mData + request->_054.mLength;
            message[0] = UNK_80352998_SETUP;
            message[1] = 3;
            message[2] = 0;
            message[3] = 0;
            message[4] = HASHES_MESSAGE_SIZE + DIGEST_SIZE;
            request->_054.mLength += ENCRYPTED_HEADER_SIZE;
            request->_054.mData[request->_054.mLength++] = UNK_80352BB0_HASHES;
            lengthBytes = (u8 *)request->_054.mData + request->_054.mLength;
            u32 hashesLength = SOHtoNl(DIGEST_SIZE + SECOND_DIGEST_SIZE);
            memcpy(lengthBytes, (u8 *)&hashesLength + 1, 3);
            request->_054.mLength += 3;
            fn_80336CE4(&state->_5A4, (const u8 *)"CLNT", 4);
            fn_80336CE4(&state->_5A4, state->_6D4, sizeof(state->_6D4));
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336DD0(digest, &state->_5A4);
            fn_8033C68C(&state->_5FC, (const u8 *)"CLNT", 4);
            fn_8033C68C(&state->_5FC, state->_6D4, sizeof(state->_6D4));
            fn_8033C68C(&state->_5FC, (const u8 *)HASH_PADDING_1, SECOND_HASH_PADDING_SIZE);
            fn_8033C49C(&state->_5FC, secondDigest);
            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_6D4, sizeof(state->_6D4));
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336DD0(digest, &state->_5A4);
            fn_8033C430(&state->_5FC);
            fn_8033C68C(&state->_5FC, state->_6D4, sizeof(state->_6D4));
            fn_8033C68C(&state->_5FC, (const u8 *)HASH_PADDING_2, SECOND_HASH_PADDING_SIZE);
            fn_8033C68C(&state->_5FC, secondDigest, sizeof(secondDigest));
            fn_8033C49C(&state->_5FC, secondDigest);
            memcpy(request->_054.mData + request->_054.mLength, digest, sizeof(digest));
            request->_054.mLength += sizeof(digest);
            memcpy(request->_054.mData + request->_054.mLength, secondDigest, sizeof(secondDigest));
            request->_054.mLength += sizeof(secondDigest);

            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_320, DIGEST_SIZE);
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, state->_310, sizeof(state->_310));
            header[0] = UNK_80352998_SETUP;
            header[1] = 0;
            header[2] = HASHES_MESSAGE_SIZE;
            header[3] = UNK_80352BB0_HASHES;
            header[4] = 0;
            header[5] = 0;
            header[6] = DIGEST_SIZE + SECOND_DIGEST_SIZE;
            fn_80336CE4(&state->_5A4, header, sizeof(header));
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336CE4(&state->_5A4, secondDigest, sizeof(secondDigest));
            fn_80336DD0(digest, &state->_5A4);
            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_320, DIGEST_SIZE);
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336DD0(digest, &state->_5A4);
            memcpy(request->_054.mData + request->_054.mLength, digest, sizeof(digest));
            request->_054.mLength += sizeof(digest);
            memset(state->_310, 0, sizeof(state->_310));
            u32 one = SOHtoNl(1);
            memcpy(state->_310 + 4, &one, 4);
            fn_8033C2A4(&state->_3A0,
                        message + ENCRYPTED_HEADER_SIZE,
                        message + ENCRYPTED_HEADER_SIZE,
                        HASHES_MESSAGE_SIZE + DIGEST_SIZE);
        } else if (type == UNK_80352BB0_HASHES) {
            // The hashes of the other side are not checked.
            buffer->_10 = buffer->mLength;
        } else {
            return UNK_80350C2C_FAILED;
        }
    }
    if (buffer->_10 == buffer->mLength) {
        return UNK_80350C2C_SUCCESS;
    }
    return UNK_80350C2C_FAILED;
}
