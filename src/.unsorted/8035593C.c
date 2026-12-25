#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <ctype.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern s32 lbl_8063E650;           // number of bytes to read at once when the speed is limited
extern u16 lbl_80640380;           // port to connect to with lbl_80640384
extern char *lbl_80640384;         // host to connect to for all requests
extern Unk80336828 **lbl_806403C8; // table for the functions that get none. No code writes it

// TODO Name: finds the host, the port and the rest in the address of a request
BOOL fn_8035593C(Unk80351284 *request) {
    char *text;
    char *space;
    s32 length;
    char last;

    if (request == NULL) {
        return FALSE;
    }
    if (request->_014 == NULL) {
        return FALSE;
    }
    text = request->_014;
    if (strncmp(text, "http://", 7) == 0) {
        request->_028 = 0;
        text += 7;
    } else if (strncmp(text, "https://", 8) == 0) {
        request->_028 = 1;
        text += 8;
    } else {
        return FALSE;
    }
    length = strcspn(text, ":/");
    last = text[length];
    text[length] = '\0';
    request->_018 = fn_80338F04(text);
    if (request->_018 == NULL) {
        return FALSE;
    }
    text[length] = last;
    text += length;
    if (*text == ':') {
        text++;
        request->_020 = atoi(text);
        if (request->_020 == 0) {
            return FALSE;
        }
        do {
            text++;
        } while (*text != '\0' && *text != '/');
    } else if (request->_028 == 1) {
        request->_020 = 443;
    } else {
        request->_020 = 80;
    }
    if (*text == '\0') {
        text = "/";
    }
    request->_024 = fn_80338F04(text);
    while ((space = strchr(request->_024, ' ')) != NULL) {
        *space = '+';
    }
    return request->_024 != NULL;
}

// TODO Name: state UNK_80353D2C_START
void fn_80355AE8(Unk80351284 *request) {
    fn_8035124C(request, NULL, 0);
    fn_80338FD0();
    if (!fn_8035593C(request)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ADDRESS;
        return;
    }
    if (request->_028 == 1 && !request->_190._04) {
        fn_80351EA0(request->_004, TRUE);
    } else if (request->_028 != 1 && request->_190._04) {
        fn_80351EA0(request->_004, FALSE);
    }
    request->_010 = UNK_80353D2C_FIND_HOST;
    fn_8035124C(request, NULL, 0);
}

// TODO Name: state UNK_80353D2C_FIND_HOST
void fn_80355BA4(Unk80351284 *request) {
    const char *host;

    if (request->_1B0 != NULL) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
        return;
    }
    if (request->_188 != NULL) {
        host = request->_188;
    } else if (lbl_80640384 != NULL) {
        host = lbl_80640384;
    } else {
        host = request->_018;
    }
    request->_01C = fn_80337F70(host);
    if (request->_01C == 0xFFFFFFFF) {
        if (fn_80338C14(host, &request->_1B0) == -1) {
            request->_1B0 = NULL;
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_NO_HOST;
            return;
        }
    }
    if (request->_01C == 0xFFFFFFFF) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
        return;
    }
    request->_010 = UNK_80353D2C_CONNECT;
    fn_8035124C(request, NULL, 0);
}

// TODO Name: state UNK_80353D2C_WAIT_HOST
void fn_80355CA8(Unk80351284 *request) {
    request->_01C = fn_80338E10(request->_1B0);
    if (request->_01C == 0xFFFFFFFF) {
        request->_1B0 = NULL;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_NO_HOST;
    } else if (request->_01C == 0) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
    } else {
        request->_1B0 = NULL;
        request->_010 = UNK_80353D2C_CONNECT;
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: state UNK_80353D2C_CONNECT
void fn_80355D48(Unk80351284 *request) {
    if (request->_04C == -1) {
        request->_04C = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, SO_IPPROTO_TCP);
        if (request->_04C == -1) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            request->_050 = fn_80337FA8(request->_04C);
            return;
        }
        if (!fn_80338654(request->_04C, FALSE)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            request->_050 = fn_80337FA8(request->_04C);
            return;
        }
        if (request->_158) {
            fn_803386CC(request->_04C, lbl_8063E650);
        }

        SOSockAddrIn address;
        memset(&address, 0, sizeof(address));
        address.family = SO_PF_INET;
        if (request->_188 != NULL) {
            address.port = SOHtoNs(request->_18C);
        } else if (lbl_80640384 != NULL) {
            address.port = SOHtoNs(lbl_80640380);
        } else {
            address.port = SOHtoNs(request->_020);
        }
        address.addr.addr = request->_01C;
        if (fn_80337CDC(request->_04C, &address, sizeof(address)) == -1) {
            s32 error = fn_80337FA8(request->_04C);
            if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_NOT_CONNECTED;
                request->_050 = error;
                return;
            }
        }
    }

    BOOL writable;
    BOOL failed;
    s32 result = fn_80337FB0(request->_04C, NULL, &writable, &failed);
    if (result == -1 || (result == 1 && failed)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_NOT_CONNECTED;
        if (result == -1) {
            request->_050 = fn_80337FA8(request->_04C);
        } else {
            request->_050 = 0;
        }
        return;
    }
    if (result == 1 && writable) {
        if (!request->_190._04) {
            request->_010 = UNK_80353D2C_SEND;
        } else {
            request->_010 = UNK_80353D2C_ENCRYPT;
        }
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: state UNK_80353D2C_ENCRYPT
void fn_80355F58(Unk80351284 *request) {
    char data[1025];
    s32 length;

    if (!request->_190._08 && request->_190._10(request, &request->_190) == UNK_80350C2C_FAILED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_ENCRYPTION;
        return;
    }
    if (request->_054._10 < request->_054.mLength) {
        if (!fn_80351054(request)) {
            return;
        }
        if (request->_054._10 < request->_054.mLength) {
            return;
        }
        fn_80351030(&request->_054);
    }
    length = sizeof(data);
    Unk80351444Result result = fn_80351444(request, data, &length);
    if (result == UNK_80351444_CLOSED || result == UNK_80351444_FAILED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_ENCRYPTION;
        return;
    }
    if (result == UNK_80351444_DATA) {
        if (!fn_80350ABC(&request->_0C0, data, length)) {
            return;
        }
        if (!fn_803512F4(request)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_ENCRYPTION;
            return;
        }
        if (request->_190._0C) {
            request->_010 = UNK_80353D2C_SEND;
            fn_8035124C(request, NULL, 0);
        }
    }
}

// TODO Name: sends the first line and the headers of a request
void fn_80356090(Unk80351284 *request) {
    Unk80350ABC *buffer;
    const char *method;

    if (request->_054.mLength == 0) {
        if (request->_190._04 == 0) {
            buffer = &request->_054;
        } else {
            buffer = &request->_078;
        }
        if (request->_160 != NULL && !request->_180) {
            method = "POST ";
        } else if (request->_00C == UNK_803567B0_HEAD) {
            method = "HEAD ";
        } else {
            method = "GET ";
        }
        fn_80350ABC(buffer, method, 0);
        if (request->_188 != NULL || lbl_80640384 != NULL) {
            fn_80350ABC(buffer, request->_014, 0);
        } else {
            fn_80350ABC(buffer, request->_024, 0);
        }
        fn_80350ABC(buffer, " HTTP/1.1\r\n", 0);
        if (request->_020 == 80) {
            fn_80350E04(buffer, "Host", request->_018);
        } else {
            fn_80350ABC(buffer, "Host: ", 0);
            fn_80350ABC(buffer, request->_018, 0);
            fn_80350EAC(buffer, ':');
            fn_80350FE4(buffer, request->_020);
            fn_80350ABC(buffer, "\r\n", 2);
        }
        if (request->_02C == NULL || strstr(request->_02C, "User-Agent") == NULL) {
            fn_80350E04(buffer, "User-Agent", "GameSpyHTTP/1.0");
        }
        if (request->_038) {
            fn_80350E04(buffer, "Connection", "Keep-Alive");
        } else {
            fn_80350E04(buffer, "Connection", "close");
        }
        if (request->_160 != NULL && !request->_180) {
            char text[16];
            sprintf(text, "%d", request->_170);
            fn_80350E04(buffer, "Content-Length", text);
            fn_80350E04(buffer, "Content-Type", fn_80354280(request));
        }
        if (request->_02C != NULL) {
            fn_80350ABC(buffer, request->_02C, 0);
        }
        fn_80350ABC(buffer, "\r\n", 2);
        if (request->_190._04) {
            if (!fn_80350C2C(&request->_054, buffer->mData, buffer->mLength)) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_ENCRYPTION;
                return;
            }
            fn_80351030(buffer);
        }
    }

    if (!fn_80351054(request)) {
        return;
    }
    if (request->_054._10 < request->_054.mLength) {
        return;
    }
    fn_80351030(&request->_054);
    if (request->_160 != NULL && !request->_180) {
        request->_010 = UNK_80353D2C_SEND_ELEMENTS;
    } else {
        request->_010 = UNK_80353D2C_WAIT_ANSWER;
    }
    fn_8035124C(request, NULL, 0);
}

// TODO Name: state UNK_80353D2C_SEND_ELEMENTS
void fn_80356364(Unk80351284 *request) {
    s32 sentBefore = request->_16C;
    Unk80351638Result result = fn_803556F0(request);

    if (result == UNK_80351638_FAILED) {
        BOOL readable = FALSE;
        fn_8035498C(request);
        if (fn_80337FB0(request->_04C, &readable, NULL, NULL) == 1 && readable) {
            request->_010 = UNK_80353D2C_STATUS;
            fn_8035124C(request, NULL, 0);
        }
    } else if (result == UNK_80351638_3) {
        request->_17C = FALSE;
    } else {
        if (sentBefore != request->_16C) {
            fn_80351284(request);
        }
        if (result == UNK_80351638_SENT) {
            fn_8035498C(request);
            request->_180 = TRUE;
            request->_010 = UNK_80353D2C_WAIT_ANSWER;
            fn_8035124C(request, NULL, 0);
        }
    }
}

// TODO Name: state UNK_80353D2C_WAIT_ANSWER
void fn_8035645C(Unk80351284 *request) {
    BOOL readable;
    BOOL failed;
    s32 result = fn_80337FB0(request->_04C, &readable, NULL, &failed);

    if (result == -1 || (result == 1 && failed)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        if (result == -1) {
            request->_050 = fn_80337FA8(request->_04C);
        } else {
            request->_050 = 0;
        }
        return;
    }
    if (result == 1 && readable) {
        request->_010 = UNK_80353D2C_STATUS;
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: reads the first line of the answer
BOOL fn_80356514(Unk80351284 *request) {
    s32 major;
    s32 minor;
    s32 status;
    s32 offset;

    if (sscanf(request->_09C.mData, "HTTP/%d.%d %d%n", &major, &minor, &status, &offset) != 3 || major < 1 ||
        status < 100 || status >= 600) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ANSWER;
        return FALSE;
    }

    char character;
    while ((character = request->_09C.mData[offset]) != '\0' && isspace(character)) {
        offset++;
    }
    request->_10C = major;
    request->_110 = minor;
    request->_114 = status;
    request->_118 = offset;
    return TRUE;
}

// TODO Name: state UNK_80353D2C_STATUS
void fn_8035662C(Unk80351284 *request) {
    char data[1024];
    s32 length = sizeof(data);
    Unk80351444Result result = fn_80351444(request, data, &length);

    if (result == UNK_80351444_FAILED) {
        return;
    }
    if (result == UNK_80351444_NOTHING) {
        return;
    }
    if (result == UNK_80351444_DATA) {
        if (request->_190._04) {
            if (!fn_80350ABC(&request->_0C0, data, length)) {
                return;
            }
            if (!fn_803512F4(request)) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_ENCRYPTION;
                return;
            }
        } else if (!fn_80350ABC(&request->_09C, data, length)) {
            return;
        }
    }

    char *lineEnd = strstr(request->_09C.mData, "\r\n");
    if (lineEnd != NULL) {
        *lineEnd = '\0';
        s32 lineLength = lineEnd - request->_09C.mData;
        if (!fn_80356514(request)) {
            return;
        }
        request->_11C = lineLength + 2;
        if (request->_114 == 100 && request->_17C) {
            request->_17C = FALSE;
            fn_80351030(&request->_09C);
            request->_010 = UNK_80353D2C_SEND_ELEMENTS;
            fn_8035124C(request, NULL, 0);
            return;
        }
        request->_010 = UNK_80353D2C_HEADERS;
        fn_8035124C(request, NULL, 0);
    } else if (result == UNK_80351444_CLOSED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ANSWER;
        request->_050 = fn_80337FA8(request->_04C);
    }
}

// TODO Name: keeps the data that comes, and gives it to the function at 0x40
BOOL fn_803567B0(Unk80351284 *request, const char *data, s32 length) {
    const char *givenData = NULL;
    s32 givenLength = 0;

    request->_124 += length;
    if (request->_124 == request->_128 || request->_154) {
        request->_120 = TRUE;
    }
    if (request->_00C == UNK_803567B0_KEEP) {
        if (!fn_80350ABC(&request->_0E4, data, length)) {
            return FALSE;
        }
        givenData = request->_0E4.mData;
        givenLength = request->_0E4.mLength;
    } else if (request->_00C == UNK_803567B0_1) {
        if (length != 0) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_13;
            return FALSE;
        }
        givenData = data;
        givenLength = length;
    } else if (request->_00C == UNK_803567B0_GIVE) {
        givenData = data;
        givenLength = length;
    }
    fn_8035124C(request, givenData, givenLength);
    return TRUE;
}

// Adds characters to the size of the next part, cut if there are too many.
static inline void addSizeText(Unk80351284 *request, const char *data, s32 length) {
    if (length != 0 && request->_144 < (s32)sizeof(request->_138) - 1) {
        if ((s32)sizeof(request->_138) - 1 - request->_144 < length) {
            length = (s32)sizeof(request->_138) - 1 - request->_144;
        }
        memcpy(request->_138 + request->_144, data, length);
        request->_144 += length;
        request->_138[request->_144] = '\0';
    }
}

// Returns the number that a text in hexadecimal starts with, or -1.
static inline s32 readSize(const char *text) {
    s32 size;
    if (sscanf(text, "%x", &size) != 1) {
        return -1;
    }
    return size;
}

// TODO Name: handles data that was received, in parts if the answer has "Transfer-Encoding: chunked"
BOOL fn_80356894(Unk80351284 *request, const char *data, s32 length) {
    s32 size;
    const char *end;

    if (request->_134) {
        while (length > 0) {
            if (request->_14C == UNK_80356894_SIZE) {
                end = strchr(data, '\n');
                if (end != NULL) {
                    addSizeText(request, data, end - data);
                    end++;
                    length -= end - data;
                    data = end;
                    request->_148 = readSize(request->_138);
                    if (request->_148 == -1) {
                        request->_120 = TRUE;
                        request->_03C = UNK_80353C6C_BAD_ANSWER;
                        return FALSE;
                    }
                    if (request->_148 == 0) {
                        request->_14C = UNK_80356894_END;
                    } else {
                        request->_14C = UNK_80356894_DATA;
                    }
                } else {
                    addSizeText(request, data, length);
                    return TRUE;
                }
            } else if (request->_14C == UNK_80356894_DATA) {
                size = request->_148 < length ? request->_148 : length;
                if (!fn_803567B0(request, data, size)) {
                    return FALSE;
                }
                data += size;
                length -= size;
                request->_148 -= size;
                if (request->_148 == 0) {
                    request->_14C = UNK_80356894_DATA_END;
                }
            } else if (request->_14C == UNK_80356894_DATA_END) {
                end = strchr(data, '\n');
                if (end == NULL) {
                    return TRUE;
                }
                end++;
                length -= end - data;
                data = end;
                request->_138[0] = '\0';
                request->_144 = 0;
                request->_148 = 0;
                request->_14C = UNK_80356894_SIZE;
            } else if (request->_14C == UNK_80356894_END) {
                request->_120 = TRUE;
                return TRUE;
            } else {
                return FALSE;
            }
        }
        return TRUE;
    }
    return fn_803567B0(request, data, length);
}

// TODO Name: reads the headers of the answer
void fn_80356B00(Unk80351284 *request) {
    char data[0x1000];
    s32 length = sizeof(data);
    BOOL hasHeaders = TRUE;
    Unk80351444Result result;
    char *headers;
    char *end;
    char *rest;
    s32 restLength;
    char *lengthHeader;

    result = fn_80351444(request, data, &length);
    if (result == UNK_80351444_FAILED) {
        return;
    }
    if (result == UNK_80351444_NOTHING) {
        return;
    }
    if (result == UNK_80351444_DATA) {
        if (request->_190._04) {
            if (!fn_80350ABC(&request->_0C0, data, length)) {
                return;
            }
            if (!fn_803512F4(request)) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_ENCRYPTION;
                return;
            }
        } else if (!fn_80350ABC(&request->_09C, data, length)) {
            return;
        }
    }

    headers = request->_09C.mData + request->_11C;
    if (request->_114 / 100 == 1 && (strncmp(headers, "\r\n", 2) == 0 || strncmp(headers, "\n\n", 2) == 0)) {
        end = headers;
        hasHeaders = FALSE;
    } else {
        end = strstr(headers, "\r\n\r\n");
    }
    if (end == NULL) {
        end = strstr(headers, "\n\n");
    }
    if (end != NULL) {
        if (hasHeaders == TRUE) {
            end += 2;
        }
        *end = '\0';
        rest = end + 2;
        restLength = request->_09C.mLength - (rest - request->_09C.mData);
        request->_09C.mLength = end - request->_09C.mData + 1;
        request->_09C._10 = request->_09C.mLength;

        if (request->_114 / 100 == 1) {
            // The real answer follows.
            if (restLength != 0) {
                memmove(request->_09C.mData, rest, restLength + 1);
                request->_09C.mLength = restLength;
            } else {
                fn_80351030(&request->_09C);
            }
            if (request->_17C) {
                request->_17C = FALSE;
                request->_010 = UNK_80353D2C_SEND_ELEMENTS;
                fn_8035124C(request, NULL, 0);
            }
            request->_010 = UNK_80353D2C_STATUS;
            fn_8035124C(request, NULL, 0);
            return;
        }

        if (request->_114 / 100 == 3) {
            char *location;
            if (request->_130 > 10) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_404;
                return;
            }
            location = strstr(headers, "Location:");
            if (location != NULL) {
                char *locationEnd;
                location += 9;
                while (isspace(*location)) {
                    location++;
                }
                for (locationEnd = location; *locationEnd != '\0' && !isspace(*locationEnd); locationEnd++) {}
                *locationEnd = '\0';
                if (*location == '/') {
                    request->_12C = (char *)fn_80339314(strlen(request->_018) + strlen(location) + 14);
                    if (request->_12C == NULL) {
                        // BUG: goes on, and writes to NULL.
                        request->_120 = TRUE;
                        request->_03C = UNK_80353C6C_OUT_OF_MEMORY;
                    }
                    sprintf(request->_12C, "http://%s:%d%s", request->_018, request->_020, location);
                } else {
                    request->_12C = fn_80338F04(location);
                    if (request->_12C == NULL) {
                        request->_120 = TRUE;
                        request->_03C = UNK_80353C6C_OUT_OF_MEMORY;
                    }
                }
                return;
            }
        }

        lengthHeader = strstr(headers, "Content-Length:");
        if (lengthHeader != NULL) {
            char limit[] = "2147483647";
            char *number = lengthHeader + 16;
            char *numberEnd = number;
            s32 limitLength = strlen(limit);
            s32 numberLength;
            while (numberEnd != NULL && *numberEnd != '\0' && *numberEnd != '\n' && *numberEnd != '\r' &&
                   *numberEnd != ' ') {
                numberEnd++;
            }
            numberLength = numberEnd - number;
            if (numberLength > limitLength) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_TOO_LONG;
                return;
            }
            if (limitLength == numberLength && strncmp(number, limit, numberLength) >= 0) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_TOO_LONG;
                return;
            }
            request->_128 = atoi(number);
        }
        request->_134 = strstr(headers, "Transfer-Encoding: chunked") != NULL;
        if (request->_134) {
            request->_138[0] = '\0';
            request->_144 = 0;
            request->_148 = 0;
            request->_14C = UNK_80356894_SIZE;
        }
        if (request->_00C == UNK_803567B0_HEAD || request->_00C == UNK_803567B0_4) {
            request->_120 = TRUE;
            return;
        }
        request->_010 = UNK_80353D2C_DATA;
        if (lengthHeader != NULL && request->_128 == 0) {
            request->_120 = TRUE;
            return;
        }
        if (restLength > 0) {
            fn_80356894(request, rest, restLength);
        }
    } else if (result == UNK_80351444_CLOSED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ANSWER;
        request->_050 = fn_80337FA8(request->_04C);
    }
}

// TODO Name: state UNK_80353D2C_DATA
void fn_80357074(Unk80351284 *request) {
    char data[0x2000];
    s32 length;
    u32 start = fn_80338FD8();
    u32 elapsed = 0;

    while (!request->_120 && elapsed < request->_184) {
        length = sizeof(data);
        Unk80351444Result result = fn_80351444(request, data, &length);
        if (result == UNK_80351444_FAILED) {
            return;
        }
        if (result == UNK_80351444_NOTHING) {
            return;
        }
        if (result == UNK_80351444_CLOSED) {
            request->_120 = TRUE;
            if (request->_128 > 0 && request->_124 < request->_128) {
                request->_03C = UNK_80353C6C_INCOMPLETE;
            }
            return;
        }
        if (request->_190._04) {
            if (!fn_80350ABC(&request->_0C0, data, length)) {
                return;
            }
            request->_09C.mLength = request->_09C._10;
            if (!fn_803512F4(request)) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_ENCRYPTION;
                return;
            }
            s32 decryptedLength = request->_09C.mLength - request->_09C._10;
            if (decryptedLength != 0) {
                if (!fn_80356894(request, request->_09C.mData + request->_09C._10, decryptedLength)) {
                    return;
                }
            }
        } else if (!fn_80356894(request, data, length)) {
            return;
        }
        elapsed = fn_80338FD8() - start;
    }
}
