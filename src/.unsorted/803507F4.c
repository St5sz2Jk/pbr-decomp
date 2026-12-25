#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <string.h>

#define MAX_ENCRYPTED 0x3F01 // most bytes that are encrypted at once

// TODO Name: makes a buffer larger
BOOL fn_803507F4(Unk80350ABC *buffer, s32 growth) {
    if (buffer == NULL) {
        return FALSE;
    }
    if (growth <= 0) {
        return FALSE;
    }
    s32 size = buffer->mSize + growth;
    char *data = (char *)fn_80339324(buffer->mData, size);
    if (data == NULL) {
        return FALSE;
    }
    buffer->mData = data;
    buffer->mSize = size;
    return TRUE;
}

// TODO Name: makes an empty buffer
BOOL fn_80350874(Unk80351284 *request, Unk80350ABC *buffer, s32 size, s32 growth) {
    if (request == NULL) {
        return FALSE;
    }
    if (buffer == NULL) {
        return FALSE;
    }
    if (size <= 0) {
        return FALSE;
    }
    if (growth <= 0) {
        return FALSE;
    }
    buffer->_00 = request;
    buffer->mData = NULL;
    buffer->mSize = 0;
    buffer->mLength = 0;
    buffer->_10 = 0;
    buffer->_14 = growth;
    buffer->_18 = FALSE;
    buffer->_1C = FALSE;
    buffer->_20 = FALSE;
    if (!fn_803507F4(buffer, size)) {
        return FALSE;
    }
    buffer->mData[0] = '\0';
    return TRUE;
}

// TODO Name: makes an empty buffer in a memory that cannot grow
BOOL fn_80350970(Unk80351284 *request, Unk80350ABC *buffer, char *data, s32 size) {
    if (request == NULL) {
        return FALSE;
    }
    if (buffer == NULL) {
        return FALSE;
    }
    if (data == NULL) {
        return FALSE;
    }
    if (size <= 0) {
        return FALSE;
    }
    buffer->_00 = request;
    buffer->mData = data;
    buffer->mSize = size;
    buffer->mLength = 0;
    buffer->_10 = 0;
    buffer->_14 = 0;
    buffer->_18 = TRUE;
    buffer->_1C = TRUE;
    buffer->_20 = FALSE;
    buffer->mData[0] = '\0';
    return TRUE;
}

// TODO Name: makes a buffer of data that cannot change
BOOL fn_803509E8(Unk80351284 *request, Unk80350ABC *buffer, char *data, s32 size) {
    if (request == NULL) {
        return FALSE;
    }
    if (buffer == NULL) {
        return FALSE;
    }
    if (data == NULL) {
        return FALSE;
    }
    if (size <= 0) {
        return FALSE;
    }
    buffer->_00 = request;
    buffer->mData = data;
    buffer->mSize = size;
    buffer->_10 = 0;
    buffer->_14 = 0;
    buffer->_18 = TRUE;
    buffer->_1C = TRUE;
    buffer->_20 = TRUE;
    buffer->mLength = size;
    return TRUE;
}

// TODO Name: frees the data of a buffer
void fn_80350A5C(Unk80350ABC *buffer) {
    if (buffer != NULL && buffer->mData != NULL) {
        if (!buffer->_1C) {
            fn_80339338(buffer->mData);
        }
        memset(buffer, 0, sizeof(*buffer));
    }
}

// TODO Name: adds data to a buffer. The length is 0 for a text
BOOL fn_80350ABC(Unk80350ABC *buffer, const char *data, s32 length) {
    s32 end;

    if (buffer == NULL) {
        return FALSE;
    }
    if (data == NULL) {
        return FALSE;
    }
    if (length < 0) {
        return FALSE;
    }
    if (buffer->_20) {
        return FALSE;
    }
    if (length == 0) {
        length = strlen(data);
    }
    end = buffer->mLength + length;
    while (end >= buffer->mSize) {
        if (buffer->_18) {
            buffer->_00->_120 = TRUE;
            buffer->_00->_03C = UNK_80353C6C_BUFFER_FULL;
            return FALSE;
        }
        if (!fn_803507F4(buffer, buffer->_14)) {
            buffer->_00->_120 = TRUE;
            buffer->_00->_03C = UNK_80353C6C_OUT_OF_MEMORY;
            return FALSE;
        }
    }
    memcpy(buffer->mData + buffer->mLength, data, length);
    buffer->mLength = end;
    buffer->mData[buffer->mLength] = '\0';
    return TRUE;
}

// TODO Name: adds data to a buffer, encrypted when the connection is. The length is 0 for a text
BOOL fn_80350C2C(Unk80350ABC *buffer, const char *data, s32 length) {
    s32 space = 0;
    s32 position = 0;

    if (buffer == NULL) {
        return FALSE;
    }
    if (data == NULL) {
        return FALSE;
    }
    if (length < 0) {
        return FALSE;
    }
    if (buffer->_20) {
        return FALSE;
    }
    if (!buffer->_00->_190._04 || !buffer->_00->_190._0C) {
        return fn_80350ABC(buffer, data, length);
    }
    if (length == 0) {
        length = strlen(data);
    }
    if (length == 0) {
        return TRUE;
    }
    space = buffer->mSize - buffer->mLength;
    do {
        s32 count = length < MAX_ENCRYPTED ? length : MAX_ENCRYPTED;
        Unk80350C2CResult result = buffer->_00->_190._18(buffer->_00,
                                                         &buffer->_00->_190,
                                                         data + position,
                                                         length,
                                                         buffer->mData + buffer->mLength,
                                                         &space);
        if (result == UNK_80350C2C_NO_SPACE) {
            if (!fn_803507F4(buffer, buffer->_14)) {
                return FALSE;
            }
            space = buffer->mSize - buffer->mLength;
        } else if (result == UNK_80350C2C_SUCCESS) {
            position += count;
            buffer->mLength = buffer->mSize - space;
        } else {
            return FALSE;
        }
    } while (position < length);
    return TRUE;
}

// TODO Name: adds a header, "name: value"
BOOL fn_80350E04(Unk80350ABC *buffer, const char *name, const char *value) {
    if (!fn_80350ABC(buffer, name, 0)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, ": ", 2)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, value, 0)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, "\r\n", 2)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: adds a character to a buffer
BOOL fn_80350EAC(Unk80350ABC *buffer, char character) {
    if (buffer == NULL) {
        return FALSE;
    }
    if (buffer->_20) {
        return FALSE;
    }
    if (buffer->mLength + 1 >= buffer->mSize) {
        if (buffer->_18) {
            buffer->_00->_120 = TRUE;
            buffer->_00->_03C = UNK_80353C6C_BUFFER_FULL;
            return FALSE;
        }
        if (!fn_803507F4(buffer, buffer->_14)) {
            buffer->_00->_120 = TRUE;
            buffer->_00->_03C = UNK_80353C6C_OUT_OF_MEMORY;
            return FALSE;
        }
    }
    buffer->mData[buffer->mLength] = character;
    buffer->mLength++;
    buffer->mData[buffer->mLength] = '\0';
    return TRUE;
}

// TODO Name: adds a number, as text
BOOL fn_80350FE4(Unk80350ABC *buffer, s32 value) {
    char text[16];
    sprintf(text, "%d", value);
    return fn_80350ABC(buffer, text, 0);
}

// TODO Name: empties a buffer
void fn_80351030(Unk80350ABC *buffer) {
    buffer->mLength = 0;
    buffer->_10 = 0;
    if (!buffer->_20) {
        buffer->mData[0] = '\0';
    }
}

// TODO Name: sends the buffer at 0x54 until its end or until the socket is full
BOOL fn_80351054(Unk80351284 *request) {
    BOOL writable;
    BOOL failed;
    s32 result;

    do {
        result = fn_80337FB0(request->_04C, NULL, &writable, &failed);
        if (result == -1 || (result == 1 && failed)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            if (result == -1) {
                request->_050 = fn_80337FA8(request->_04C);
            } else {
                request->_050 = 0;
            }
            return FALSE;
        }
        if (result < 1 || !writable) {
            return TRUE;
        }
        result =
            fn_8035157C(request, request->_054.mData + request->_054._10, request->_054.mLength - request->_054._10);
        if (result == -1) {
            return FALSE;
        }
        request->_054._10 += result;
    } while (request->_054._10 < request->_054.mLength);
    return TRUE;
}

// TODO Name: reads bytes from a buffer
BOOL fn_80351148(Unk80350ABC *buffer, void *data, s32 length) {
    if (length == 0) {
        return TRUE;
    }
    if (buffer->mLength < length) {
        return FALSE;
    }
    memcpy(data, buffer->mData + buffer->_10, length);
    buffer->_10 += length;
    return TRUE;
}
