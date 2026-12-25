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

extern const char NHTTPi_strMultipartBound[] = "--t9Sf4yfjf1RtvDu3AA";

void NHTTPi_InitRequestInfo(Unk802FFEDC *arg0) {
    arg0->mCurrent = NULL;
}

static inline void freeHdrList(Unk802F7E94 *first) {
    while (first != NULL) {
        Unk802F7E94 *last = first->mPrev;
        if (first != last) {
            Unk802F7E94 *previous = last->mPrev;
            NHTTPi_free(last);
            first->mPrev = previous;
        } else {
            NHTTPi_free(first);
            first = NULL;
        }
    }
}

static inline void freeRequest(NHTTPRequest *request) {
    freeHdrList(request->mHeaders);
    freeHdrList(request->mPostFields);
    NHTTPi_free(request->mUrl);
    NHTTPi_free(request->mHostName);
    NHTTPi_free(request);
}

// TODO: creates a request and its response. The escapes of the host name are decoded, those of the path are kept.
NHTTPRequest *fn_802F8CC0(Unk802FFED0 *arg0,
                          const char *url,
                          s32 method,
                          char *buffer,
                          u32 bufferSize,
                          void *userParam,
                          Unk802F8618Resize resize,
                          Unk802F8618Release release) {
    char copy[256];
    s32 hostNameSize;
    s32 allocSize;
    s32 urlSize;
    s32 i;
    s32 escapeCount;
    s32 digits;
    s32 schemeSize;
    s32 restSize;
    s32 decodedSize;
    BOOL isPath;
    char *rest;
    char *host;
    NHTTPRequest *request = NULL;
    if (method >= UNK802F8CC0_METHOD_COUNT || method < 0) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_UNKNOWN);
        goto failed;
    }
    request = static_cast<NHTTPRequest *>(NHTTPi_alloc(sizeof(NHTTPRequest), 4));
    if (request == NULL) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_ALLOC);
        goto failed;
    }
    NHTTPi_memclr(request, sizeof(NHTTPRequest));
    request->mResponse = static_cast<NHTTPResponse *>(NHTTPi_alloc(sizeof(NHTTPResponse), 4));
    if (request->mResponse == NULL) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_ALLOC);
        goto failed;
    }
    NHTTPi_memclr(request->mResponse, sizeof(NHTTPResponse));
    request->mResponse->mBuffer = buffer;
    request->mResponse->mBufferSize = bufferSize;
    request->mResponse->mResize = resize;
    request->mResponse->mRelease = release;
    urlSize = NHTTPi_strlen(url);
    if (urlSize <= HTTP_SIZE) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
        goto failed;
    }
    NHTTPi_memclr(copy, urlSize);
    NHTTPi_memcpy(copy, url, urlSize);
    request->mPort = 80;
    schemeSize = HTTP_SIZE;
    if (NHTTPi_strnicmp(copy, "http://", HTTP_SIZE) != 0) {
        if (NHTTPi_strnicmp(copy, "https://", HTTPS_SIZE) != 0) {
            NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
            goto failed;
        }
        request->mIsHttps = TRUE;
        schemeSize = HTTPS_SIZE;
        request->mPort = 443;
    }
    rest = &copy[schemeSize];
    restSize = urlSize - schemeSize;
    if (restSize <= 0) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
        goto failed;
    }
    i = 0;
    escapeCount = 0;
    digits = 0;
    for (; i < restSize && rest[i] != '/'; i++) {
        if (digits == 2) {
            digits--;
        } else if (digits == 1) {
            char c = NHTTPi_strToHex(&rest[i - 1], 2);
            digits--;
            if (c < 0) {
                NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
                goto failed;
            }
            if (c == '/') {
                escapeCount--;
                break;
            }
        } else if (rest[i] == '%') {
            digits = 2;
            escapeCount++;
        }
    }
    if (digits != 0) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
        goto failed;
    }
    allocSize = schemeSize + restSize - escapeCount * 2 + 1;
    request->mUrl = static_cast<char *>(NHTTPi_alloc(allocSize, 4));
    if (request->mUrl == NULL) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_ALLOC);
        goto failed;
    }
    NHTTPi_memclr(request->mUrl, allocSize);
    NHTTPi_memcpy(request->mUrl, copy, schemeSize);
    i = 0;
    decodedSize = 0;
    digits = 0;
    isPath = FALSE;
    for (; i < restSize; i++) {
        if (digits == 2) {
            digits--;
        } else if (digits == 1) {
            char c = NHTTPi_strToHex(&rest[i - 1], 2);
            request->mUrl[schemeSize + decodedSize - 1] = c;
            digits--;
            if (c == '/') {
                isPath = TRUE;
            }
        } else {
            if (rest[i] == '/') {
                isPath = TRUE;
            }
            if (!isPath & rest[i] == '%') {
                digits = 2;
            } else {
                request->mUrl[schemeSize + decodedSize] = rest[i];
            }
            decodedSize++;
        }
    }
    request->mUrl[decodedSize + schemeSize] = '\0';
    host = &request->mUrl[schemeSize];
    for (i = 0; i < decodedSize; i++) {
        if (host[i] == '/' || host[i] == ':') {
            request->mHostEnd = i + schemeSize;
            break;
        }
    }
    if (i == decodedSize) {
        request->mHostEnd = i + schemeSize;
        request->mPathStart = i + schemeSize;
    } else if (host[i] == '/') {
        request->mPathStart = request->mHostEnd;
    } else if (host[i] == ':') {
        for (; i < decodedSize; i++) {
            if (host[i] == '/') {
                request->mPathStart = i + schemeSize;
                break;
            }
        }
        if (i == decodedSize) {
            request->mPathStart = i + schemeSize;
        } else {
            s32 port =
                NHTTPi_strtonum(&request->mUrl[request->mHostEnd + 1], request->mPathStart - (request->mHostEnd + 1));
            if (port < 0) {
                port = request->mPort;
            } else if (port > 0xFFFF) {
                NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
                goto failed;
            }
            request->mPort = (u16)port;
        }
    }
    hostNameSize = request->mHostEnd - (request->mIsHttps ? HTTPS_SIZE : HTTP_SIZE);
    request->mHostName = static_cast<char *>(NHTTPi_alloc(hostNameSize + 1, 4));
    if (request->mHostName == NULL) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_ALLOC);
        goto failed;
    }
    NHTTPi_memclr(request->mHostName, hostNameSize + 1);
    NHTTPi_memcpy(request->mHostName, &request->mUrl[request->mIsHttps ? HTTPS_SIZE : HTTP_SIZE], hostNameSize);
    NHTTPi_memcpy(request->mMultipartBound, NHTTPi_strMultipartBound, sizeof(request->mMultipartBound));
    request->mMethod = method;
    request->mSslId = 0;
    request->mClientCert = NULL;
    request->mClientCertSize = 0;
    request->mPrivateKey = NULL;
    request->mPrivateKeySize = 0;
    request->mRootCA = NULL;
    request->mRootCASize = 0;
    request->_C8 = 0;
    request->mVerifyOption = 0;
    request->mResponse->mUserParam = userParam;
    request->mHasProxy = FALSE;
    request->mReceiveBufferSize = 0;
    return request;
failed:
    if (request != NULL) {
        if (request->mUrl != NULL) {
            NHTTPi_free(request->mUrl);
        }
        if (request->mHostName != NULL) {
            NHTTPi_free(request->mHostName);
        }
        if (request->mResponse != NULL) {
            NHTTPi_free(request->mResponse);
        }
        NHTTPi_free(request);
    }
    return NULL;
}

void NHTTP_DestroyRequest(Unk8057AAE0 *arg0, NHTTPRequest *request) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (connection != NULL) {
        connection->mResponse = NULL;
    }
    NHTTPi_free(request->mResponse);
    connection = NHTTPi_Request2Connection(lock, request);
    if (connection != NULL) {
        connection->mRequest = NULL;
    }
    freeRequest(request);
}

BOOL NHTTPi_destroyRequestObject(Unk802FFEEC *lock, NHTTPRequest *request) {
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (connection != NULL) {
        connection->mRequest = NULL;
    }
    freeRequest(request);
    return TRUE;
}

s32 NHTTP_SendRequestAsync(Unk8057AAE0 *arg0, NHTTPRequest *request) {
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(arg0);
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(arg0);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    if (request->mIsQueued) {
        NHTTPi_SetError(common, NHTTP_ERROR_UNKNOWN);
        return -1;
    }
    NHTTPi_lockReqList(lock);
    s32 id = NHTTPi_setReqQueue(NHTTPi_GetListInfoP(arg0), request);
    if (id >= 0) {
        request->mIsQueued = TRUE;
        NHTTPi_kickCommThread(thread);
    } else {
        NHTTPi_SetError(common, NHTTP_ERROR_ALLOC);
    }
    NHTTPi_unlockReqList(lock);
    return id;
}

BOOL NHTTP_CancelRequestAsync(Unk8057AAE0 *arg0, s32 id) {
    BOOL isFound = FALSE;
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(arg0);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    Unk802F81B4 *entry = current->mCurrent;
    NHTTPi_lockReqList(lock);
    if (entry != NULL && entry->mId == id && !entry->mRequest->mIsCanceled) {
        entry->mRequest->mIsCanceled = TRUE;
        NHTTPi_SocCancel(lock, entry->mRequest, entry->mSocket);
        isFound = TRUE;
    }
    if (!isFound) {
        isFound = NHTTPi_freeReqQueue(NHTTPi_GetListInfoP(arg0), lock, id);
    }
    NHTTPi_unlockReqList(lock);
    return isFound;
}

void NHTTPi_cancelAllRequests(Unk8057AAE0 *arg0) {
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(arg0);
    Unk802FFED4 *queue = NHTTPi_GetListInfoP(arg0);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    Unk802F81B4 *entry = current->mCurrent;
    NHTTPi_lockReqList(lock);
    if (entry != NULL && !entry->mRequest->mIsCanceled) {
        entry->mRequest->mIsCanceled = TRUE;
        NHTTPi_SocCancel(lock, entry->mRequest, entry->mSocket);
    }
    NHTTPi_allFreeReqQueue(queue, lock);
    NHTTPi_unlockReqList(lock);
}

void NHTTP_DestroyResponse(Unk802FFEEC *lock, NHTTPResponse *response) {
    while (response->mHeaderBlocks != NULL) {
        Unk802F8AF8 *next = response->mHeaderBlocks->mNext;
        NHTTPi_free(response->mHeaderBlocks);
        response->mHeaderBlocks = next;
    }
    if (response->_20 != NULL) {
        NHTTPi_free(response->_20);
    }
    if (response->_24 != NULL) {
        NHTTPi_free(response->_24);
    }
    if (response->mRelease != NULL) {
        response->mRelease(response->mBuffer, NHTTPi_free, response->mUserParam);
        response->mBuffer = NULL;
        response->mBufferSize = 0;
    }
    Unk802FEB18 *connection = NHTTPi_Response2Connection(lock, response);
    if (connection != NULL) {
        connection->mResponse = NULL;
    }
    NHTTPi_free(response);
}

// TODO: finds a field of the header. Returns the size of its value and gives its position, -1 without the field.
// Returns 0 without writing *position when the colon is the last character of the header.
s32 fn_802F974C(const NHTTPResponse *response, const char *name, s32 *position) {
    s32 colon;
    s32 lineEndSize = 0;
    s32 start = NHTTPi_findNextLineHdrRecvBuf(response, UNK802F974C_START, response->mHeaderSize, &colon, &lineEndSize);
    while (start > 0) {
        s32 next = NHTTPi_findNextLineHdrRecvBuf(response, start, response->mHeaderSize, &colon, &lineEndSize);
        if (colon > 0 && fn_802F8908(response, start, colon, name, '\0') == 0) {
            if (colon + 1 < response->mHeaderSize) {
                s32 end;
                s32 result =
                    NHTTPi_findNextLineHdrRecvBuf(response, colon + 1, response->mHeaderSize, NULL, &lineEndSize);
                if (result <= 0) {
                    end = response->mHeaderSize;
                } else if (result < lineEndSize) {
                    return -1;
                } else {
                    end = result - lineEndSize;
                }
                s32 value = NHTTPi_skipSpaceHdrRecvBuf(response, colon + 1, end);
                if (value < 0) {
                    value = end;
                }
                *position = value;
                return end - value;
            }
            return 0;
        }
        start = next;
    }
    return -1;
}
}
