#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

s32 lbl_8063E650 = 125;    // number of bytes to read at once when the speed is limited
s32 lbl_8063E654 = 250;    // time in ms between two reads when the speed is limited
u16 lbl_80640380 = 0;      // port to connect to with lbl_80640384. No code writes it
char *lbl_80640384 = NULL; // host to connect to for all requests

void fn_803512E4(void) {}

void fn_803512E8(void) {}

void fn_803512EC(void) {}

void fn_803512F0(void) {}

// TODO Name: decrypts the buffer at 0xC0 into the buffer at 0x9C
BOOL fn_803512F4(Unk80351284 *request) {
    s32 sourceLength = 0;
    s32 length = 0;
    Unk80350C2CResult result;

    do {
        do {
            const char *source = request->_0C0.mData + request->_0C0._10;
            sourceLength = request->_0C0.mLength - request->_0C0._10;
            char *destination = request->_09C.mData + request->_09C.mLength;
            length = request->_09C.mSize - request->_09C.mLength;
            result = request->_190._1C(request, &request->_190, source, &sourceLength, destination, &length);
            if (result == UNK_80350C2C_NO_SPACE) {
                if (!fn_803507F4(&request->_09C, request->_09C._14)) {
                    return FALSE;
                }
            } else if (result == UNK_80350C2C_FAILED) {
                return FALSE;
            }
        } while (result == UNK_80350C2C_NO_SPACE && length == 0);
        if (sourceLength > request->_0C0.mLength) {
            return FALSE;
        }
        request->_0C0._10 += sourceLength;
        request->_09C.mLength += length;
    } while (length > 0);

    if (request->_0C0._10 > 255) {
        s32 left = request->_0C0.mLength - request->_0C0._10;
        if (left == 0) {
            fn_80351030(&request->_0C0);
        } else {
            memmove(request->_0C0.mData, request->_0C0.mData + request->_0C0._10, left);
            request->_0C0.mLength = left;
            request->_0C0._10 = 0;
        }
    }
    return TRUE;
}

// TODO Name: reads the socket. The byte after the data is set to 0
Unk80351444Result fn_80351444(Unk80351284 *request, char *data, s32 *length) {
    s32 size = *length - 1;

    if (request->_158) {
        u32 now = fn_80338FD8();
        if (now < request->_15C + lbl_8063E654) {
            return UNK_80351444_NOTHING;
        }
        request->_15C = now;
        size = size < lbl_8063E650 ? size : lbl_8063E650;
    }

    s32 result = fn_80337DD0(request->_04C, data, size, 0);
    if (result == -1) {
        s32 error = fn_80337FA8(request->_04C);
        if (error == UNK_80337FA8_56) {
            request->_154 = TRUE;
            return UNK_80351444_CLOSED;
        }
        if (error == UNK_80337FA8_6 || error == UNK_80337FA8_26 || error == UNK_80337FA8_76) {
            return UNK_80351444_NOTHING;
        }
        request->_050 = error;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        request->_154 = TRUE;
        return UNK_80351444_FAILED;
    }
    if (result == 0) {
        request->_154 = TRUE;
        return UNK_80351444_CLOSED;
    }
    data[result] = '\0';
    *length = result;
    return UNK_80351444_DATA;
}

// TODO Name: writes to the socket and returns the number of bytes, or -1 after an error
s32 fn_8035157C(Unk80351284 *request, const char *data, s32 length) {
    if (data == NULL || length == 0) {
        return 0;
    }
    s32 sent = fn_80337E60(request->_04C, data, length, 0);
    if (sent == -1) {
        s32 error = fn_80337FA8(request->_04C);
        if (error == UNK_80337FA8_6 || error == UNK_80337FA8_26 || error == UNK_80337FA8_76) {
            return 0;
        }
        request->_050 = error;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        return -1;
    }
    if (request->_010 == UNK_80353D2C_SEND_ELEMENTS && !request->_17C) {
        request->_16C += sent;
    }
    return sent;
}

// TODO Name: sends data, encrypted if the connection is. What the socket does not take stays in the buffer at 0x54
Unk80351638Result fn_80351638(Unk80351284 *request, const char *data, s32 length) {
    s32 sent = 0;

    if (request->_190._04 && request->_190._0C == TRUE) {
        if (!fn_80350C2C(&request->_054, data, length)) {
            return UNK_80351638_FAILED;
        }
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 >= request->_054.mLength) {
            fn_80351030(&request->_054);
            return UNK_80351638_SENT;
        }
        return UNK_80351638_LATER;
    }
    if (request->_054._10 >= request->_054.mLength) {
        sent = fn_8035157C(request, data, length);
        if (sent == -1) {
            return UNK_80351638_FAILED;
        }
        if (sent == length) {
            return UNK_80351638_SENT;
        }
    }
    if (!fn_80350ABC(&request->_054, data + sent, length - sent)) {
        return UNK_80351638_FAILED;
    }
    return UNK_80351638_LATER;
}
