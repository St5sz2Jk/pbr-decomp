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

static const char lbl_803FE148[] = "Content-Disposition: form-data; name=\"";
static const char lbl_803FE170[] = "Content-Type: application/octet-stream\r\nContent-Transfer-Encoding: binary\r\n";
static const char lbl_803FE1BC[] = "Content-Type: application/x-www-form-urlencoded\r\n";
static const char lbl_803FE1F0[] = "Content-Type: multipart/form-data; boundary=";

enum {
    UNK802FAB38_BUFFER_SIZE = 256,
};

void NHTTPi_InitThreadInfo(Unk802FFEE4 *arg0) {
    arg0->mIsQueueInitialized = FALSE;
}

void NHTTPi_IsCreateCommThreadMessageQueueOn(Unk802FFEE4 *arg0) {
    arg0->mIsQueueInitialized = TRUE;
}

BOOL NHTTPi_IsCreateCommThreadMessageQueue(Unk802FFEE4 *arg0) {
    return arg0->mIsQueueInitialized;
}

static BOOL NHTTPi_CheckHeaderEnd(const char *lastBytes, s32 position) {
    if (lastBytes[(position - 2) & 3] == '\r' && lastBytes[(position - 1) & 3] == '\r') {
        return TRUE;
    }
    if (lastBytes[(position - 2) & 3] == '\n' && lastBytes[(position - 1) & 3] == '\n') {
        return TRUE;
    }
    if (lastBytes[(position - 4) & 3] == '\r' && lastBytes[(position - 3) & 3] == '\n' &&
        lastBytes[(position - 2) & 3] == '\r' && lastBytes[(position - 1) & 3] == '\n') {
        return TRUE;
    }
    return FALSE;
}

// Collects data in a buffer of 256 bytes and sends the buffer when it is full.
static s32 NHTTPi_SaveBuf(NHTTPRequest *request, char *buffer, s32 socket, s32 *used, const char *data, s32 size) {
    s32 copySize;
    s32 remaining = size;
    while (remaining > 0) {
        if (request->mIsCanceled) {
            return -1;
        }
        copySize = remaining;
        if (copySize > UNK802FAB38_BUFFER_SIZE - *used) {
            copySize = UNK802FAB38_BUFFER_SIZE - *used;
        }
        NHTTPi_memcpy(buffer + *used, data, copySize);
        *used += copySize;
        data += copySize;
        remaining -= copySize;
        if (*used == UNK802FAB38_BUFFER_SIZE) {
            s32 sent = NHTTPi_SocSend(request, socket, buffer, UNK802FAB38_BUFFER_SIZE, 0);
            if (sent <= 0) {
                return sent;
            }
            *used -= sent;
        }
    }
    return size;
}

// Asks the callback of the request for all the parts of the body and adds up their sizes.
static BOOL
NHTTPi_GetPostContentlength(Unk802FFEEC *lock, NHTTPRequest *request, const char *name, s32 *length, s32 encoding) {
    u32 position = 0;
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (connection == NULL) {
        return FALSE;
    }
    connection->mPostData = NULL;
    while (TRUE) {
        if (request->mIsCanceled) {
            return FALSE;
        }
        connection->mPostDataSize = 0;
        if (NHTTPi_PostSendCallback(lock, connection, name, position) < 0) {
            return FALSE;
        }
        const char *data = connection->mPostData;
        u32 size = connection->mPostDataSize;
        if (size == 0) {
            break;
        }
        if (data == NULL) {
            return FALSE;
        }
        position += size;
        switch (encoding) {
            case UNK802FAC18_RAW:
            case UNK802FAC18_MULTIPART:   *length += size; break;
            case UNK802FAC18_URL_ENCODED: *length += NHTTPi_getUrlEncodedSize2(data, size); break;
        }
    }
    return TRUE;
}

// Asks the callback of the request for each part of the body and sends it.
static s32 NHTTPi_SendPostData(
    Unk802FFEEC *lock, NHTTPRequest *request, char *buffer, const char *name, s32 socket, s32 *used, s32 encoding) {
    u32 position = 0;
    u32 size;
    u32 i;
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (connection == NULL) {
        return UNK802FAD1C_NO_DATA;
    }
    connection->mPostData = NULL;
    while (TRUE) {
        if (request->mIsCanceled) {
            return UNK802FAD1C_NO_DATA;
        }
        connection->mPostDataSize = 0;
        if (NHTTPi_PostSendCallback(lock, connection, name, position) < 0) {
            return UNK802FAD1C_NO_DATA;
        }
        size = connection->mPostDataSize;
        const char *data = connection->mPostData;
        if (size == 0) {
            break;
        }
        if (data == NULL) {
            return UNK802FAD1C_NO_DATA;
        }
        position += size;
        switch (encoding) {
            case UNK802FAC18_RAW:
            case UNK802FAC18_MULTIPART: {
                s32 sent = NHTTPi_SaveBuf(request, buffer, socket, used, data, size);
                if (sent < 0) {
                    return UNK802FAD1C_FAILED;
                }
                if (sent == 0) {
                    return UNK802FAD1C_CLOSED;
                }
                break;
            }
            case UNK802FAC18_URL_ENCODED:
                for (i = 0; i < size; i++) {
                    char encoded[3];
                    NHTTPi_memclr(encoded, sizeof(encoded));
                    s32 sent =
                        NHTTPi_SaveBuf(request, buffer, socket, used, encoded, NHTTPi_encodeUrlChar(encoded, data[i]));
                    if (sent < 0) {
                        return UNK802FAD1C_FAILED;
                    }
                    if (sent == 0) {
                        return UNK802FAD1C_CLOSED;
                    }
                }
                break;
        }
    }
    return UNK802FAD1C_SENT;
}

// Asks for a new buffer when the buffer of the response is full or missing. Returns whether there is room.
static BOOL NHTTPi_BufFull(Unk802FFEEC *lock, NHTTPResponse *response) {
    BOOL result = FALSE;
    BOOL isFull = NHTTPi_isRecvBufFull(response, response->mBodySize);
    if (response->mBufferSize == 0 || response->mBuffer == NULL || isFull) {
        Unk802FEB18 *connection = NHTTPi_Response2Connection(lock, response);
        if (connection != NULL) {
            NHTTPi_BufferFullCallback(lock, connection);
            if (response->mBuffer != NULL && response->mBufferSize != 0 &&
                !NHTTPi_isRecvBufFull(response, response->mBodySize)) {
                result = TRUE;
            }
        }
    } else if (!isFull) {
        result = TRUE;
    }
    return result;
}

static inline s32 NHTTPi_SendData(Unk802FE914 *work, const char *data, s32 size) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    s32 sent =
        NHTTPi_SaveBuf(current->mCurrent->mRequest, thread->mBuffer, common->mSocket, &work->mBufferUsed, data, size);
    if (sent < 0) {
        return UNK802FAD1C_FAILED;
    }
    if (sent == 0) {
        return UNK802FAD1C_CLOSED;
    }
    return UNK802FAD1C_SENT;
}

// Sends the line with the name and the password for the proxy.
static inline s32 NHTTPi_SendProxyAuthorization(Unk802FE914 *work) {
    NHTTPRequest *request = NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP())->mCurrent->mRequest;
    s32 result;
    if ((result = NHTTPi_SendData(work, "Proxy-Authorization: Basic ", 27)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, request->mProxyAuthorization, request->mProxyAuthorizationSize)) !=
        UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    return UNK802FAD1C_SENT;
}

// Sends the line with the name and the password for the server.
static inline s32 NHTTPi_SendAuthorization(Unk802FE914 *work) {
    NHTTPRequest *request = NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP())->mCurrent->mRequest;
    s32 result;
    if ((result = NHTTPi_SendData(work, "Authorization: Basic ", 21)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, request->mAuthorization, request->mAuthorizationSize)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    return UNK802FAD1C_SENT;
}

// TODO: asks the proxy to connect to the host of the request.
s32 fn_802FAF78(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    char *buffer = thread->mBuffer;
    char port[10];
    s32 result;
    s32 portSize = NHTTPi_intToStr(port, request->mPort);
    if ((result = NHTTPi_SendData(work, "CONNECT ", 8)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, &request->mUrl[HTTPS_SIZE], request->mHostEnd - HTTPS_SIZE)) !=
        UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, ":", 1)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, port, portSize)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, " HTTP/1.1\r\n", 11)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "Host: ", 6)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, &request->mUrl[HTTPS_SIZE], request->mHostEnd - HTTPS_SIZE)) !=
        UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, ":", 1)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, port, portSize)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "Content-Length: 0\r\nPragma: no-cache\r\n", 37)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendProxyAuthorization(work)) != UNK802FAD1C_SENT) {
        return result;
    }
    // BUG: the result is not checked.
    NHTTPi_SendData(work, "\r\n", 2);
    if (work->mBufferUsed > 0) {
        s32 sent = NHTTPi_SocSend(request, common->mSocket, buffer, work->mBufferUsed, 0);
        if (sent < 0) {
            return UNK802FAD1C_FAILED;
        }
        if (sent == 0) {
            return UNK802FAD1C_CLOSED;
        }
    }
    work->mBufferUsed = 0;
    NHTTPi_memclr(buffer, UNK802FAB38_BUFFER_SIZE);
    return UNK802FAD1C_SENT;
}

// TODO: receives the response of the proxy to "CONNECT ". Returns whether its result code is 200.
BOOL fn_802FB714(Unk802FE914 *) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    char *buffer = thread->mBuffer;
    NHTTPRequest *request = current->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    BOOL isConnected = FALSE;
    s32 size = 0;
    char header[512];
    while (TRUE) {
        s32 received = fn_802F9D24(request, common->mSocket, &header[size], sizeof(header) - size, 0);
        size += received;
        response->mResultCode = NHTTPi_strToInt(&header[9], 3);
        if (NHTTPi_strnicmp(header, "HTTP/", 5) == 0 && header[8] == ' ' && response->mResultCode == 200) {
            isConnected = TRUE;
        }
        s32 i = 0;
        BOOL isComplete = FALSE;
        for (; i < size; i++) {
            if (i > 1 && header[i - 1] == '\r' && header[i] == '\r') {
                isComplete = TRUE;
            } else if (i > 1 && header[i - 1] == '\n' && header[i] == '\n') {
                isComplete = TRUE;
            } else if (i > 3 && header[i - 3] == '\r' && header[i - 2] == '\n' && header[i - 1] == '\r' &&
                       header[i] == '\n') {
                isComplete = TRUE;
            }
        }
        if (isComplete) {
            return isConnected != FALSE;
        }
        if (received < 0) {
            return FALSE;
        }
        if (size >= (s32)sizeof(header)) {
            s32 result = fn_802F9D24(request, common->mSocket, buffer, 1, 0);
            if (result < 0) {
                return FALSE;
            }
            if (result != 0) {
                return FALSE;
            }
        }
    }
}

// TODO: sends the headers of the request and frees them.
s32 fn_802FB8F8(Unk802FE914 *work) {
    NHTTPRequest *request = NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP())->mCurrent->mRequest;
    s32 result;
    for (Unk802F7E94 *header = NHTTPi_getHdrFromList(&request->mHeaders); header != NULL;
         header = NHTTPi_getHdrFromList(&request->mHeaders)) {
        if ((result = NHTTPi_SendData(work, header->mName, NHTTPi_strlen(header->mName))) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, ": ", 2)) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, header->mValue, NHTTPi_strlen(header->mValue))) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
            return result;
        }
        NHTTPi_free(header);
    }
    return UNK802FAD1C_SENT;
}

// TODO: sends the content length and the raw body of the request.
s32 fn_802FBB50(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    s32 contentLength = 0;
    char *buffer = thread->mBuffer;
    char text[12];
    s32 result;
    if (request->mPostData == NULL) {
        if (!NHTTPi_GetPostContentlength(lock, request, NULL, &contentLength, UNK802FAC18_RAW)) {
            return UNK802FAD1C_NO_DATA;
        }
    } else {
        contentLength = request->mPostDataSize;
    }
    s32 textSize = NHTTPi_intToStr(text, contentLength);
    if ((result = NHTTPi_SendData(work, "Content-Length: ", 16)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, text, textSize)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if (request->mPostData == NULL) {
        if ((result = NHTTPi_SendPostData(lock,
                                          request,
                                          buffer,
                                          NULL,
                                          common->mSocket,
                                          &work->mBufferUsed,
                                          UNK802FAC18_RAW)) != UNK802FAD1C_SENT) {
            return result;
        }
    } else {
        if ((result = NHTTPi_SendData(work, request->mPostData, request->mPostDataSize)) != UNK802FAD1C_SENT) {
            return result;
        }
    }
    return UNK802FAD1C_SENT;
}

// TODO: sends the content type, the content length and the fields of the request as parts between boundaries.
s32 fn_802FBE90(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    s32 contentLength = 0;
    char *buffer = thread->mBuffer;
    char text[12];
    s32 result;
    Unk802F7E94 *entry;
    for (entry = request->mPostFields; entry != NULL; entry = entry->mNext) {
        contentLength += sizeof(request->mMultipartBound) + 2;
        contentLength += NHTTPi_strlen(entry->mName) + 38 + 3;
        if (entry->mIsBinary) {
            contentLength += 75;
        }
        contentLength += 2;
        if (entry->mValue == NULL) {
            if (!NHTTPi_GetPostContentlength(lock, request, entry->mName, &contentLength, UNK802FAC18_MULTIPART)) {
                return UNK802FAD1C_NO_DATA;
            }
        } else {
            contentLength += entry->mValueSize;
        }
        contentLength += 2;
        if (entry == request->mPostFields->mPrev) {
            break;
        }
    }
    contentLength += sizeof(request->mMultipartBound) + 4;
    s32 textSize = NHTTPi_intToStr(text, contentLength);
    if ((result = NHTTPi_SendData(work, lbl_803FE1F0, 44)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, &request->mMultipartBound[2], sizeof(request->mMultipartBound) - 2)) !=
        UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "Content-Length: ", 16)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, text, textSize)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    for (entry = request->mPostFields; entry != NULL; entry = entry->mNext) {
        if ((result = NHTTPi_SendData(work, request->mMultipartBound, sizeof(request->mMultipartBound))) !=
            UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, lbl_803FE148, 38)) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, entry->mName, NHTTPi_strlen(entry->mName))) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, "\"\r\n", 3)) != UNK802FAD1C_SENT) {
            return result;
        }
        if (entry->mIsBinary) {
            if ((result = NHTTPi_SendData(work, lbl_803FE170, 75)) != UNK802FAD1C_SENT) {
                return result;
            }
        }
        if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
            return result;
        }
        if (entry->mValue == NULL) {
            if ((result = NHTTPi_SendPostData(lock,
                                              request,
                                              buffer,
                                              entry->mName,
                                              common->mSocket,
                                              &work->mBufferUsed,
                                              UNK802FAC18_MULTIPART)) != UNK802FAD1C_SENT) {
                return result;
            }
        } else {
            if ((result = NHTTPi_SendData(work, entry->mValue, entry->mValueSize)) != UNK802FAD1C_SENT) {
                return result;
            }
        }
        if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
            return result;
        }
        if (entry == request->mPostFields->mPrev) {
            break;
        }
    }
    if ((result = NHTTPi_SendData(work, request->mMultipartBound, sizeof(request->mMultipartBound))) !=
        UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "--\r\n", 4)) != UNK802FAD1C_SENT) {
        return result;
    }
    return UNK802FAD1C_SENT;
}

// TODO: sends the content type, the content length and the fields of the request in URL encoding.
s32 fn_802FC850(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    s32 contentLength = 0;
    char *buffer = thread->mBuffer;
    char text[12];
    s32 result;
    s32 encodedSize;
    s32 i;
    Unk802F7E94 *entry;
    for (entry = request->mPostFields; entry != NULL; entry = entry->mNext) {
        contentLength += NHTTPi_getUrlEncodedSize(entry->mName);
        contentLength++;
        if (entry->mValue == NULL) {
            if (!NHTTPi_GetPostContentlength(lock, request, entry->mName, &contentLength, UNK802FAC18_URL_ENCODED)) {
                return UNK802FAD1C_NO_DATA;
            }
        } else {
            contentLength += NHTTPi_getUrlEncodedSize(entry->mValue);
        }
        if (entry == request->mPostFields->mPrev) {
            break;
        }
        contentLength++;
    }
    s32 textSize = NHTTPi_intToStr(text, contentLength);
    if ((result = NHTTPi_SendData(work, lbl_803FE1BC, 49)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "Content-Length: ", 16)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, text, textSize)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    for (entry = request->mPostFields; entry != NULL; entry = entry->mNext) {
        for (i = 0; entry->mName[i] != '\0'; i++) {
            encodedSize = NHTTPi_encodeUrlChar(text, entry->mName[i]);
            if ((result = NHTTPi_SendData(work, text, encodedSize)) != UNK802FAD1C_SENT) {
                return result;
            }
        }
        if ((result = NHTTPi_SendData(work, "=", 1)) != UNK802FAD1C_SENT) {
            return result;
        }
        if (entry->mValue == NULL) {
            if ((result = NHTTPi_SendPostData(lock,
                                              request,
                                              buffer,
                                              entry->mName,
                                              common->mSocket,
                                              &work->mBufferUsed,
                                              UNK802FAC18_URL_ENCODED)) != UNK802FAD1C_SENT) {
                return result;
            }
        } else {
            for (i = 0; entry->mValue[i] != '\0'; i++) {
                encodedSize = NHTTPi_encodeUrlChar(text, entry->mValue[i]);
                if ((result = NHTTPi_SendData(work, text, encodedSize)) != UNK802FAD1C_SENT) {
                    return result;
                }
            }
        }
        if (entry == request->mPostFields->mPrev) {
            break;
        }
        if ((result = NHTTPi_SendData(work, "&", 1)) != UNK802FAD1C_SENT) {
            return result;
        }
    }
    return UNK802FAD1C_SENT;
}

// Ends the current request: frees it, sets its result and calls the callback of the connection.
static void NHTTPi_ThreadReqEnd(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = current->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (request->mIsCanceled) {
        work->mError = NHTTP_ERROR_CANCELED;
        work->mIsKeepAlive = FALSE;
    }
    if (!work->mIsKeepAlive && common->mSocket >= 0) {
        if (NHTTPi_SocClose(lock, request, common->mSocket) < 0) {
            work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
        }
        common->mSocket = -1;
    }
    if (work->mError == NHTTP_ERROR_NONE) {
        response->_10 = TRUE;
    } else {
        response->_10 = FALSE;
        NHTTPi_SetError(common, work->mError);
        if (response->mBuffer == work->mDiscardBuffer) {
            response->mBuffer = NULL;
            response->mBufferSize = 0;
        }
    }
    if (connection != NULL) {
        connection->mError = work->mError;
    }
    NHTTPi_lockReqList(lock);
    NHTTPi_free(current->mCurrent);
    current->mCurrent = NULL;
    NHTTPi_unlockReqList(lock);
    NHTTPi_destroyRequestObject(lock, request);
    if (connection != NULL && response->_10) {
        connection->_0 = 5;
    }
    NHTTPi_CompleteCallback(lock, connection);
    if (connection != NULL) {
        OSSignalCond(&connection->mCond);
    }
}

// Takes the next request of the queue. Without one the thread sleeps.
static BOOL NHTTPi_ThreadExecReqQueue(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPi_lockReqList(lock);
    Unk802F81B4 *entry = NHTTPi_getReqFromReqQueue(NHTTPi_GetListInfoP(library));
    if (entry != NULL) {
        Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
        work->mId = entry->mId;
        current->mCurrent = entry;
    } else {
        work->mId = -1;
    }
    NHTTPi_unlockReqList(lock);
    if (work->mId < 0) {
        NHTTPi_idleCommThread(NHTTPi_GetThreadInfoP(library));
        return FALSE;
    }
    return TRUE;
}

// Sets the address and the port to connect to: those of the proxy when the request has one.
static BOOL NHTTPi_ThreadHostAddrProc(Unk802FE914 *work) {
    NHTTPRequest *request = NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP())->mCurrent->mRequest;
    const char *hostName = request->mHostName;
    if (request->mHasProxy) {
        hostName = request->mProxyHostName;
    }
    if (NHTTPi_strlen(hostName) == 0 || NHTTPi_strcmp(hostName, work->mHostName) != 0) {
        work->mAddress = NHTTPi_resolveHostname(request, hostName);
        if (work->mAddress == 0) {
            if (request->mHasProxy) {
                work->mError = NHTTP_ERROR_DNS_PROXY;
                return FALSE;
            }
            work->mError = NHTTP_ERROR_DNS;
            return FALSE;
        }
    } else {
        work->mAddress = work->mLastAddress;
    }
    NHTTPi_memclr(work->mHostName, sizeof(work->mHostName));
    NHTTPi_memcpy(work->mHostName, hostName, NHTTPi_strlen(hostName));
    work->mPort = request->mPort;
    if (request->mHasProxy) {
        work->mPort = request->mProxyPort;
    }
    if (work->mAddress != work->mLastAddress || work->mPort != work->mLastPort || request->mIsHttps == TRUE) {
        work->mIsKeepAlive = FALSE;
    }
    work->mLastAddress = work->mAddress;
    work->mLastPort = work->mPort;
    return TRUE;
}

// TODO: opens the socket and connects it, unless the connection is kept.
BOOL fn_802FD1B0(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    NHTTPRequest *request = current->mCurrent->mRequest;
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    if (!work->mIsKeepAlive) {
        if (common->mSocket >= 0 && NHTTPi_SocClose(lock, request, common->mSocket) < 0) {
            common->mSocket = -1;
            work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
            return FALSE;
        }
        common->mSocket = NHTTPi_SocOpen(request);
        if (common->mSocket < 0) {
            work->mError = NHTTP_ERROR_SOCKET;
            return FALSE;
        }
        NHTTPi_lockReqList(lock);
        current->mCurrent->mSocket = common->mSocket;
        NHTTPi_unlockReqList(lock);
        if (request->mIsCanceled) {
            return FALSE;
        }
        if (NHTTPi_SocConnect(common, lock, request, common->mSocket, work->mAddress, work->mPort) < 0) {
            if (request->mHasProxy) {
                work->mError = NHTTP_ERROR_CONNECT_PROXY;
                work->mLastAddress = work->mAddress;
                return FALSE;
            }
            if (NHTTPi_GetSSLError(common) != 0) {
                work->mError = NHTTP_ERROR_SSL;
                return FALSE;
            }
            work->mError = NHTTP_ERROR_CONNECT;
            return FALSE;
        }
    } else {
        NHTTPi_lockReqList(lock);
        current->mCurrent->mSocket = common->mSocket;
        NHTTPi_unlockReqList(lock);
    }
    return TRUE;
}

// TODO: with "https://" and a proxy, asks the proxy for the connection and starts SSL.
s32 fn_802FD338(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = current->mCurrent->mRequest;
    work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
    if (request->mIsHttps && request->mHasProxy) {
        s32 result = fn_802FAF78(work);
        if (result != UNK802FAD1C_SENT) {
            return result;
        }
        if (!fn_802FB714(work)) {
            return UNK802FAD1C_FAILED;
        }
        if (fn_802F9A38(common, lock, request, common->mSocket) != 0) {
            if (NHTTPi_GetSSLError(common) != 0) {
                work->mError = NHTTP_ERROR_SSL;
            }
            return UNK802FAD1C_FAILED;
        }
    }
    return UNK802FAD1C_SENT;
}

// Whether the fields of the request are sent as parts between boundaries: when one of them is binary or _D0 says so.
static inline BOOL isMultipart(NHTTPRequest *request) {
    Unk802F7E94 *entry;
    BOOL result;
    Unk802F7E94 *fields;

    if (request->_D0 == 0) {
        fields = request->mPostFields;
        result = FALSE;
        for (entry = fields; entry != NULL; entry = entry->mNext) {
            if (entry->mIsBinary) {
                result = TRUE;
                break;
            }
            if (entry == fields->mPrev) {
                break;
            }
        }
    } else {
        result = request->_D0 == 2;
    }
    return result;
}

// TODO: sends the request: its first line, its headers and its body.
s32 fn_802FD434(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    char *buffer = NHTTPi_GetThreadInfoP(library)->mBuffer;
    s32 urlSize = NHTTPi_strlen(request->mUrl);
    s32 result = UNK802FAD1C_SENT;
    s32 schemeSize;
    work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
    if (connection != NULL) {
        connection->_0 = 2;
    }
    work->mBufferUsed = 0;
    switch (request->mMethod) {
        case UNK802F8CC0_GET:  result = NHTTPi_SendData(work, "GET ", 4); break;
        case UNK802F8CC0_POST: result = NHTTPi_SendData(work, "POST ", 5); break;
        case UNK802F8CC0_HEAD: result = NHTTPi_SendData(work, "HEAD ", 5); break;
    }
    if (result != UNK802FAD1C_SENT) {
        return result;
    }
    if (request->mHasProxy && !request->mIsHttps) {
        if ((result = NHTTPi_SendData(work, request->mUrl, urlSize)) != UNK802FAD1C_SENT) {
            return result;
        }
    } else if (urlSize > request->mPathStart) {
        if ((result = NHTTPi_SendData(work, &request->mUrl[request->mPathStart], urlSize - request->mPathStart)) !=
            UNK802FAD1C_SENT) {
            return result;
        }
    } else {
        if ((result = NHTTPi_SendData(work, "/", 1)) != UNK802FAD1C_SENT) {
            return result;
        }
    }
    if ((result = NHTTPi_SendData(work, " HTTP/1.1\r\n", 11)) != UNK802FAD1C_SENT) {
        return result;
    }
    schemeSize = request->mIsHttps ? HTTPS_SIZE : HTTP_SIZE;
    if ((result = NHTTPi_SendData(work, "Host: ", 6)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, &request->mUrl[schemeSize], request->mHostEnd - schemeSize)) !=
        UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if (request->mHasProxy && !request->mIsHttps && request->mProxyAuthorizationSize > 0) {
        if ((result = NHTTPi_SendProxyAuthorization(work)) != UNK802FAD1C_SENT) {
            return result;
        }
    }
    if (request->mAuthorizationSize > 0) {
        if ((result = NHTTPi_SendAuthorization(work)) != UNK802FAD1C_SENT) {
            return result;
        }
    }
    if ((result = fn_802FB8F8(work)) != UNK802FAD1C_SENT) {
        return result;
    }
    if (request->mMethod == UNK802F8CC0_POST) {
        if (request->_10 != 0) {
            result = fn_802FBB50(work);
        } else if (isMultipart(request)) {
            result = fn_802FBE90(work);
        } else {
            result = fn_802FC850(work);
        }
        if (result != UNK802FAD1C_SENT) {
            if (result == UNK802FAD1C_NO_DATA) {
                work->mError = NHTTP_ERROR_SOCKET;
            }
            return result;
        }
    } else {
        if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
            return result;
        }
    }
    if (work->mBufferUsed > 0) {
        s32 sent = NHTTPi_SocSend(request, common->mSocket, buffer, work->mBufferUsed, 0);
        if (sent < 0) {
            return UNK802FAD1C_FAILED;
        }
        if (sent == 0) {
            return UNK802FAD1C_CLOSED;
        }
    }
    return UNK802FAD1C_SENT;
}

// TODO: receives the header of the response, one byte at a time.
BOOL fn_802FDE70(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    Unk802FEB18 *connection = NHTTPi_Request2Connection(NHTTPi_GetMutexInfoP(library), request);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    char lastBytes[4] = {0};
    if (connection != NULL) {
        connection->_0 = 3;
    }
    response->mHeaderSize = 0;
    NHTTPi_memclr(work->_304, sizeof(work->_304));
    Unk802F8AF8 *block = response->mHeaderBlocks;
    work->mPosition = 0;
    do {
        s32 received;
        if (request->mIsCanceled) {
            return FALSE;
        }
        if (work->mPosition < (s32)sizeof(response->mHeader)) {
            received = fn_802F9D24(request, common->mSocket, &response->mHeader[work->mPosition], 1, 0);
            lastBytes[work->mPosition & 3] = response->mHeader[work->mPosition];
        } else {
            s32 offset = work->mPosition & (sizeof(block->mData) - 1);
            if (offset == 0) {
                if (block != NULL) {
                    block->mNext = static_cast<Unk802F8AF8 *>(NHTTPi_alloc(sizeof(Unk802F8AF8), 4));
                    block = block->mNext;
                } else {
                    block = static_cast<Unk802F8AF8 *>(NHTTPi_alloc(sizeof(Unk802F8AF8), 4));
                    response->mHeaderBlocks = block;
                }
                if (block == NULL) {
                    work->mError = NHTTP_ERROR_ALLOC;
                    return FALSE;
                }
                block->mNext = NULL;
            }
            received = fn_802F9D24(request, common->mSocket, &block->mData[offset], 1, 0);
            lastBytes[work->mPosition & 3] = block->mData[offset];
        }
        if (received <= 0) {
            work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
            return FALSE;
        }
        work->mPosition += received;
    } while (!NHTTPi_CheckHeaderEnd(lastBytes, work->mPosition));
    response->mHeaderSize = work->mPosition;
    if (response->mHeaderSize == 0) {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }
    return TRUE;
}

// TODO: reads the result code and the fields of the header that the thread needs.
BOOL fn_802FE050(Unk802FE914 *work) {
    Unk8057AAE0 *system = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetReqInfoP(system)->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    char *buffer = NHTTPi_GetThreadInfoP(system)->mBuffer;
    s32 colon;
    s32 position;
    s32 size;

    if (!NHTTPi_loadFromHdrRecvBuf(response, work->_304, 0, sizeof(work->_304))) {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }
    if (NHTTPi_strnicmp(work->_304, "HTTP/", 5) != 0) {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }
    if (work->_304[8] != ' ') {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }
    response->mResultCode = NHTTPi_strToInt(&work->_304[9], 3);
    if (response->mResultCode < 0) {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }
    if (NHTTPi_findNextLineHdrRecvBuf(response, UNK802F974C_START, response->mHeaderSize, &colon, NULL) < 0) {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }

    work->mContentLength = fn_802F974C(response, "Content-Length", &position);
    if (work->mContentLength == 0) {
        work->mError = 0;
        return FALSE;
    }
    if (work->mContentLength > UNK802FAB38_BUFFER_SIZE) {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }
    if (work->mContentLength > 0) {
        if (!NHTTPi_loadFromHdrRecvBuf(response, buffer, position, work->mContentLength)) {
            work->mError = NHTTP_ERROR_HTTPPARSE;
            return FALSE;
        }
        work->mContentLength = NHTTPi_strToInt(buffer, work->mContentLength);
        if (work->mContentLength < 0) {
            work->mError = NHTTP_ERROR_HTTPPARSE;
            return FALSE;
        }
        response->_C = work->mContentLength;
    } else {
        response->_C = -1;
    }

    if (request->mIsHttps) {
        work->mIsKeepAlive = FALSE;
    } else {
        size = fn_802F974C(response, "Connection", &position);
        if (size == 0) {
            work->mError = NHTTP_ERROR_HTTPPARSE;
            work->mIsKeepAlive = FALSE;
            return FALSE;
        }
        if (size > UNK802FAB38_BUFFER_SIZE) {
            work->mIsKeepAlive = FALSE;
        } else if (size > 0) {
            if (fn_802F8908(response, position, position + size, "Keep-Alive", '\0') == 0) {
                work->mIsKeepAlive = TRUE;
            } else {
                work->mIsKeepAlive = FALSE;
            }
        } else {
            work->mIsKeepAlive = FALSE;
        }
    }

    work->mIsChunked = fn_802F974C(response, "Transfer-Encoding", &position);
    if (work->mIsChunked == 0) {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }
    if (work->mIsChunked > UNK802FAB38_BUFFER_SIZE) {
        work->mIsChunked = FALSE;
    } else {
        work->mIsChunked = work->mIsChunked > 0 ?
                               fn_802F8908(response, position, position + work->mIsChunked, "chunked", ';') == 0 :
                               FALSE;
    }

    work->mError = 0;
    response->mHasResultCode = TRUE;
    return TRUE;
}

static inline s32 skipLine(NHTTPRequest *request, s32 socket) {
    s32 index;
    s32 size = 0;
    char lastBytes[2];
    lastBytes[0] = '\0';
    lastBytes[1] = '\0';
    for (index = 0; lastBytes[index & 1] != '\r' || lastBytes[(index - 1) & 1] != '\n'; index++) {
        s32 received = fn_802F9D24(request, socket, &lastBytes[index & 1], 1, 0);
        if (received <= 0) {
            return received;
        }
        size += received;
    }
    return size;
}

// When the buffer of the response is full, the rest is received in mDiscardBuffer.
static inline void checkBuffer(Unk802FE914 *work, Unk802FFEEC *lock, NHTTPResponse *response) {
    if (!NHTTPi_BufFull(lock, response)) {
        work->mError = NHTTP_ERROR_BUFFULL;
        response->mBuffer = work->mDiscardBuffer;
        response->mBufferSize = sizeof(work->mDiscardBuffer);
    }
}

// TODO: receives the body of the response.
BOOL fn_802FE34C(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    char *buffer = NHTTPi_GetThreadInfoP(library)->mBuffer;
    s32 received;
    // These responses have no body.
    if (request->mMethod == UNK802F8CC0_HEAD || response->mResultCode == 204 || response->mResultCode == 304 ||
        (response->mResultCode >= 100 && response->mResultCode < 200)) {
        return TRUE;
    }
    NHTTPi_SetVirtualContentLength(connection, 0);
    if (connection != NULL) {
        connection->_0 = 4;
    }
    if (work->mContentLength >= 0) {
        NHTTPi_SetVirtualContentLength(connection, work->mContentLength);
        while (work->mContentLength > 0) {
            if (work->mError != NHTTP_ERROR_BUFFULL) {
                checkBuffer(work, lock, response);
            }
            if (work->mError == NHTTP_ERROR_BUFFULL) {
                received = NHTTPi_RecvBufN(request, common->mSocket, 0, work->mContentLength, 0);
            } else {
                received = NHTTPi_RecvBufN(request, common->mSocket, response->mBodySize, work->mContentLength, 0);
            }
            if (received < 0) {
                return FALSE;
            }
            if (received == 0) {
                break;
            }
            if (work->mError != NHTTP_ERROR_BUFFULL) {
                response->mBodySize += received;
                response->_8 += received;
            }
            work->mContentLength -= received;
        }
        if (work->mError != NHTTP_ERROR_BUFFULL) {
            if (work->mContentLength != 0) {
                work->mError = NHTTPi_isRecvBufFull(response, response->mBodySize) ? NHTTP_ERROR_BUFFULL :
                                                                                     NHTTP_ERROR_REVOLUTIONWIFI;
            } else {
                work->mError = NHTTP_ERROR_NONE;
            }
        }
    } else {
        work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
        if (work->mIsChunked) {
            s32 chunkSize = -1;
            char lastBytes[2];
            while (TRUE) {
                lastBytes[0] = '\0';
                lastBytes[1] = '\0';
                for (work->mPosition = 0; work->mPosition < UNK802FAB38_BUFFER_SIZE; work->mPosition++) {
                    if (fn_802F9D24(request, common->mSocket, buffer + work->mPosition, 1, 0) < 0) {
                        return FALSE;
                    }
                    s32 position = work->mPosition;
                    lastBytes[position & 1] = buffer[position];
                    if (lastBytes[position & 1] == ';' ||
                        (lastBytes[position & 1] == '\n' && lastBytes[(position - 1) & 1] == '\r')) {
                        if (lastBytes[position & 1] == '\n') {
                            position--;
                        } else if (skipLine(request, common->mSocket) <= 0) {
                            return FALSE;
                        }
                        if (position == 0) {
                            return FALSE;
                        }
                        chunkSize = NHTTPi_strToHex(buffer, position);
                        if (chunkSize < 0) {
                            return FALSE;
                        }
                        break;
                    }
                }
                if (work->mPosition == UNK802FAB38_BUFFER_SIZE) {
                    work->mError = NHTTP_ERROR_HTTPPARSE;
                    return FALSE;
                }
                if (chunkSize <= 0) {
                    break;
                }
                NHTTPi_SetVirtualContentLength(connection, chunkSize);
                while (chunkSize > 0) {
                    if (work->mError != NHTTP_ERROR_BUFFULL) {
                        checkBuffer(work, lock, response);
                    }
                    if (work->mError == NHTTP_ERROR_BUFFULL) {
                        received = NHTTPi_RecvBufN(request, common->mSocket, 0, chunkSize, 0);
                    } else {
                        received = NHTTPi_RecvBufN(request, common->mSocket, response->mBodySize, chunkSize, 0);
                    }
                    if (received <= 0) {
                        return FALSE;
                    }
                    response->mBodySize += received;
                    response->_8 += received;
                    chunkSize -= received;
                    if (chunkSize == 0 && fn_802F9D24(request, common->mSocket, buffer, 2, 0) <= 0) {
                        return FALSE;
                    }
                }
            }
            skipLine(request, common->mSocket);
            work->mError = NHTTP_ERROR_NONE;
        } else {
            while (TRUE) {
                checkBuffer(work, lock, response);
                if (work->mError == NHTTP_ERROR_BUFFULL) {
                    received = NHTTPi_RecvBuf(request, common->mSocket, 0, 0);
                } else {
                    received = NHTTPi_RecvBuf(request, common->mSocket, response->mBodySize, 0);
                }
                if (received < 0) {
                    return FALSE;
                }
                if (received == 0) {
                    if (work->mError != NHTTP_ERROR_BUFFULL) {
                        work->mError = NHTTP_ERROR_NONE;
                    }
                    break;
                }
                response->mBodySize += received;
                response->_8 += received;
            }
        }
    }
    connection = NHTTPi_Response2Connection(lock, response);
    if (work->mError == NHTTP_ERROR_NONE && connection != NULL) {
        NHTTPi_ReceivedCallback(lock, connection);
    }
    return TRUE;
}

void NHTTPi_CommThreadProcMain() {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    Unk802FE914 work;
    work.mId = -1;
    NHTTPi_memclr(work.mHostName, sizeof(work.mHostName));
    NHTTPi_memclr(work.mDiscardBuffer, sizeof(work.mDiscardBuffer));
    work.mAddress = -1;
    work.mLastAddress = -1;
    work.mBufferUsed = 0;
    work.mIsKeepAlive = FALSE;
    work.mIsChunked = FALSE;
    work.mIsRetry = FALSE;
    work.mContentLength = 0;
    work.mError = NHTTP_ERROR_NONE;
    while (!common->mIsThreadStopped) {
        if (!work.mIsRetry) {
            if (!NHTTPi_ThreadExecReqQueue(&work)) {
                continue;
            }
            if (current->mCurrent->mRequest->mIsCanceled) {
                NHTTPi_ThreadReqEnd(&work);
                continue;
            }
            if (!NHTTPi_ThreadHostAddrProc(&work)) {
                NHTTPi_ThreadReqEnd(&work);
                continue;
            }
        }
        if (work.mIsRetry == TRUE) {
            work.mIsRetry = FALSE;
        }
        if (!fn_802FD1B0(&work)) {
            NHTTPi_ThreadReqEnd(&work);
            continue;
        }
        switch (fn_802FD338(&work)) {
            case UNK802FAD1C_CLOSED: work.mIsRetry = TRUE; continue;
            case UNK802FAD1C_FAILED: NHTTPi_ThreadReqEnd(&work); continue;
            case UNK802FAD1C_SENT:   break;
        }
        switch (fn_802FD434(&work)) {
            case UNK802FAD1C_CLOSED:  work.mIsRetry = TRUE; continue;
            case UNK802FAD1C_FAILED:
            case UNK802FAD1C_NO_DATA: NHTTPi_ThreadReqEnd(&work); continue;
            case UNK802FAD1C_SENT:    break;
        }
        if (current->mCurrent->mRequest->mIsCanceled) {
            NHTTPi_ThreadReqEnd(&work);
            continue;
        }
        if (!fn_802FDE70(&work)) {
            NHTTPi_ThreadReqEnd(&work);
            continue;
        }
        if (!fn_802FE050(&work)) {
            NHTTPi_ThreadReqEnd(&work);
            continue;
        }
        fn_802FE34C(&work);
        NHTTPi_ThreadReqEnd(&work);
    }
}
}
