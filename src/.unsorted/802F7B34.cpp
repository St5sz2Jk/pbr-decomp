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

static const s32 HTTP_SIZE = sizeof("http://") - 1;
static const s32 HTTPS_SIZE = sizeof("https://") - 1;
extern const char NHTTPi_strMultipartBound[];
extern const char lbl_803FE1BC[];
extern Unk802FEB18 *lbl_80640228;

enum {
    UNK802F844C_STACK_SIZE  = 0x2000,
    UNK802F8AF8_SHIFT       = 9, // the data of a block of the header is 1 << 9 bytes
    UNK802FAB38_BUFFER_SIZE = 256,
    UNK802FF514_NAME_SIZE   = 32,
};

static BOOL NHTTPi_CheckHeaderEnd(const char *lastBytes, s32 position);
static Unk802FEB18 *NHTTPi_ControlConnectionList(Unk802FFEEC *lock, void *object, u32 operation);

// TODO: clears the state that NHTTPi_GetBgnEndInfoP returns.
void fn_802F7B34(Unk802FFED0 *arg0) {
    arg0->mSslError = 0;
    arg0->mError = 0;
    arg0->mAllocate = NULL;
    arg0->mFree = NULL;
    arg0->_7CC = 0;
    arg0->mSocket = -1;
    arg0->mIsThreadStopped = FALSE;
    arg0->mThreadStack = NULL;
}

void *NHTTPi_alloc(u32 size, int align) {
    Unk802FFED0 *common = &NHTTPi_GetSystemInfoP()->_000;
    if (common->mAllocate != NULL) {
        return common->mAllocate(size, align);
    }
    return NULL;
}

void NHTTPi_free(void *block) {
    Unk802FFED0 *common = &NHTTPi_GetSystemInfoP()->_000;
    if (common->mFree != NULL) {
        common->mFree(block);
    }
}

void NHTTPi_SetError(Unk802FFED0 *arg0, s32 error) {
    arg0->mError = error;
}

void NHTTPi_SetSSLError(Unk802FFED0 *arg0, s32 sslError) {
    arg0->mSslError = sslError;
}

s32 NHTTPi_GetSSLError(Unk802FFED0 *arg0) {
    return arg0->mSslError;
}

// TODO: sets the value of a name in a list, or adds an entry for it.
BOOL fn_802F7E94(Unk802F7E94 **list, Unk802FFED0 *arg1, const char *name, const char *value) {
    BOOL isFound = FALSE;
    Unk802F7E94 *entry = *list;

    if (entry != NULL) {
        if (NHTTPi_compareToken(name, entry->mName) != 0) {
            for (entry = entry->mNext; entry != *list; entry = entry->mNext) {
                if (NHTTPi_compareToken(name, entry->mName) == 0) {
                    isFound = TRUE;
                    break;
                }
            }
        } else {
            isFound = TRUE;
        }
    }
    if (isFound) {
        entry->mValue = value;
    } else {
        entry = static_cast<Unk802F7E94 *>(NHTTPi_alloc(sizeof(Unk802F7E94), 4));
        if (entry == NULL) {
            NHTTPi_SetError(arg1, NHTTP_ERROR_ALLOC);
            return FALSE;
        }
        entry->mName = name;
        entry->mValue = value;
        entry->mValueSize = 0;
        entry->_14 = 0;
        if (*list != NULL) {
            entry->mPrev = (*list)->mPrev;
            entry->mNext = *list;
            (*list)->mPrev->mNext = entry;
            (*list)->mPrev = entry;
        } else {
            entry->mNext = entry;
            entry->mPrev = entry;
            *list = entry;
        }
    }
    return TRUE;
}

Unk802F7E94 *NHTTPi_getHdrFromList(Unk802F7E94 **list) {
    Unk802F7E94 *entry = *list;
    if (entry != NULL) {
        if (entry != entry->mPrev) {
            entry->mPrev->mNext = entry->mNext;
            entry->mNext->mPrev = entry->mPrev;
            *list = entry->mNext;
        } else {
            *list = NULL;
        }
    }
    return entry;
}

BOOL NHTTP_AddHeaderField(NHTTPRequest *request, Unk802FFED0 *arg1, const char *name, const char *value) {
    if (request->mIsQueued) {
        return FALSE;
    }
    return fn_802F7E94(&request->mHeaders, arg1, name, value);
}

static inline u8 nextBoundaryCharacter(u8 c) {
    c++;
    if (c == 'z' + 1) {
        c = '0';
    } else if (c == 'Z' + 1) {
        c = 'a';
    } else if (c == '9' + 1) {
        c = 'A';
    }
    return c;
}

// Changes the boundary of the request until it is not in the value. FALSE when there is no such boundary.
static inline BOOL chooseBoundary(NHTTPRequest *request, const char *value, s32 valueSize) {
    if (fn_802FA7C8(value, valueSize, &request->mMultipartBound[2], sizeof(request->mMultipartBound) - 2) < 0) {
        return TRUE;
    }
    for (s32 i = sizeof(request->mMultipartBound) - 1; i >= 2; i--) {
        char c = request->mMultipartBound[i];
        while (TRUE) {
            c = nextBoundaryCharacter(c);
            request->mMultipartBound[i] = c;
            if (c == NHTTPi_strMultipartBound[i]) {
                break;
            }
            if (fn_802FA7C8(value, valueSize, &request->mMultipartBound[2], sizeof(request->mMultipartBound) - 2) < 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// TODO: adds a field to the body of a request, or replaces its value.
BOOL fn_802F8028(NHTTPRequest *request, Unk802FFED0 *arg1, const char *name, const char *value) {
    BOOL isAdded = FALSE;
    s32 valueSize = 0;
    if (request->mIsQueued) {
        return FALSE;
    }
    if (request->_10 != 0) {
        return FALSE;
    }
    if (value != NULL) {
        valueSize = NHTTPi_strlen(value);
    }
    if (chooseBoundary(request, value, valueSize)) {
        isAdded = fn_802F7E94(&request->mPostFields, arg1, name, value);
        if (isAdded) {
            request->mPostFields->mPrev->mValueSize = valueSize;
        }
    }
    return isAdded;
}

void NHTTPi_InitListInfo(Unk802FFED4 *arg0) {
    arg0->mFirst = NULL;
    arg0->mNextId = 0;
}

s32 NHTTPi_setReqQueue(Unk802FFED4 *arg0, NHTTPRequest *request) {
    s32 id = -1;
    Unk802F81B4 *entry = static_cast<Unk802F81B4 *>(NHTTPi_alloc(sizeof(Unk802F81B4), 4));
    if (entry != NULL) {
        if (arg0->mFirst != NULL) {
            entry->mPrev = arg0->mFirst->mPrev;
            entry->mNext = arg0->mFirst;
            arg0->mFirst->mPrev->mNext = entry;
            arg0->mFirst->mPrev = entry;
        } else {
            entry->mPrev = entry;
            entry->mNext = entry;
            arg0->mFirst = entry;
        }
        entry->mId = arg0->mNextId++;
        entry->mRequest = request;
        entry->mSocket = -1;
        id = entry->mId;
        if (arg0->mNextId < 0) {
            arg0->mNextId = 0;
        }
    }
    return id;
}

BOOL NHTTPi_freeReqQueue(Unk802FFED4 *arg0, Unk802FFEEC *lock, s32 id) {
    Unk802F81B4 *entry;
    Unk802F81B4 *found = NULL;
    BOOL isRemoved = FALSE;
    if (arg0->mFirst != NULL) {
        if (arg0->mFirst->mId == id) {
            found = arg0->mFirst;
        } else {
            for (entry = arg0->mFirst->mNext; entry != arg0->mFirst; entry = entry->mNext) {
                if (entry->mId == id) {
                    found = entry;
                    break;
                }
            }
        }
    }
    if (found != NULL) {
        if (arg0->mFirst != arg0->mFirst->mPrev) {
            found->mPrev->mNext = found->mNext;
            found->mNext->mPrev = found->mPrev;
            if (arg0->mFirst == found) {
                arg0->mFirst = found->mNext;
            }
        } else {
            arg0->mFirst = NULL;
        }
        Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, found->mRequest);
        NHTTPi_destroyRequestObject(lock, found->mRequest);
        NHTTPi_free(found);
        if (connection != NULL) {
            connection->mError = NHTTP_ERROR_CANCELED;
            NHTTPi_CompleteCallback(lock, connection);
        }
        isRemoved = TRUE;
    }
    return isRemoved;
}

void NHTTPi_allFreeReqQueue(Unk802FFED4 *arg0, Unk802FFEEC *lock) {
    while (arg0->mFirst != NULL) {
        NHTTPi_freeReqQueue(arg0, lock, arg0->mFirst->mId);
    }
}

Unk802F81B4 *NHTTPi_getReqFromReqQueue(Unk802FFED4 *arg0) {
    return (Unk802F81B4 *)NHTTPi_getHdrFromList((Unk802F7E94 **)&arg0->mFirst);
}

void NHTTPi_InitMutexInfo(Unk802FFEEC *lock) {
    lock->mIsInitialized = FALSE;
}

void NHTTPi_initLockReqList(Unk802FFEEC *lock) {
    if (!lock->mIsInitialized) {
        OSInitMutex(&lock->mMutex);
        lock->mIsInitialized = TRUE;
    }
}

void NHTTPi_exitLockReqList() {}

void NHTTPi_lockReqList(Unk802FFEEC *lock) {
    OSLockMutex(&lock->mMutex);
}

void NHTTPi_unlockReqList(Unk802FFEEC *lock) {
    OSUnlockMutex(&lock->mMutex);
}

BOOL NHTTPi_createCommThread(Unk802FFEE4 *arg0, OSPriority priority, u8 *stack) {
    if (!NHTTPi_IsCreateCommThreadMessageQueue(arg0)) {
        OSInitMessageQueue(&arg0->mQueue, arg0->mMessages, ARRAY_LENGTH(arg0->mMessages));
        NHTTPi_IsCreateCommThreadMessageQueueOn(arg0);
    }
    OSCreateThread(&arg0->mThread,
                   NHTTPi_CommThreadProc,
                   NULL,
                   stack + UNK802F844C_STACK_SIZE,
                   UNK802F844C_STACK_SIZE,
                   priority,
                   0);
    OSResumeThread(&arg0->mThread);
    return TRUE;
}

void NHTTPi_destroyCommThread(Unk802FFEE4 *arg0, Unk802FFED0 *arg1) {
    arg1->mIsThreadStopped = TRUE;
    OSSendMessage(&arg0->mQueue, NULL, 0);
    OSJoinThread(&arg0->mThread, NULL);
}

void NHTTPi_idleCommThread(Unk802FFEE4 *arg0) {
    OSMessage message;
    OSReceiveMessage(&arg0->mQueue, &message, OS_MESSAGE_BLOCK);
}

void NHTTPi_kickCommThread(Unk802FFEE4 *arg0) {
    OSSendMessage(&arg0->mQueue, NULL, 0);
}

void *NHTTPi_CommThreadProc(void *arg) {
    NHTTPi_CommThreadProcMain();
    return NULL;
}

static inline Unk802F8AF8 *findHeaderBlock(const NHTTPResponse *response, s32 position, s32 *offset) {
    if (position < (s32)sizeof(response->mHeader)) {
        *offset = position;
        return NULL;
    }
    position -= sizeof(response->mHeader);
    Unk802F8AF8 *block = response->mHeaderBlocks;
    for (s32 count = position >> UNK802F8AF8_SHIFT; count != 0; count--) {
        block = block->mNext;
    }
    *offset = position & (sizeof(block->mData) - 1);
    return block;
}

// Reads one character. *block is NULL while the position is in mHeader.
static inline char readHeaderCharacter(const NHTTPResponse *response, Unk802F8AF8 **block, s32 *offset) {
    if (*block == NULL) {
        if (*offset < (s32)sizeof(response->mHeader)) {
            s32 c = response->mHeader[(*offset)++];
            return c;
        }
        *block = response->mHeaderBlocks;
        *offset = 0;
    } else if (*offset == (s32)sizeof((*block)->mData)) {
        *offset = 0;
        *block = (*block)->mNext;
    }
    return (*block)->mData[(*offset)++];
}

// Position of the line after start, 0 when the header ends there, -1 without a line end.
// *colon receives the position of the first colon of the line, or -1.
s32 NHTTPi_findNextLineHdrRecvBuf(const NHTTPResponse *response, s32 start, s32 end, s32 *colon, s32 *lineEndSize) {
    if (colon != NULL) {
        *colon = -1;
    }
    if (start < end) {
        Unk802F8AF8 *block;
        s32 offset;
        s32 result = -1;
        BOOL isAfterReturn = FALSE;
        block = findHeaderBlock(response, start, &offset);
        for (; start < end; start++) {
            char c = readHeaderCharacter(response, &block, &offset);
            if (c == ':' && colon != NULL && *colon < 0) {
                *colon = start;
            }
            if (isAfterReturn) {
                if (c == '\n') {
                    result = start == end - 1 ? 0 : start + 1;
                    if (lineEndSize != NULL) {
                        *lineEndSize = 2;
                    }
                }
                return result;
            }
            if (c == '\r') {
                isAfterReturn = TRUE;
                result = start == end - 1 ? 0 : start + 1;
                if (lineEndSize != NULL) {
                    *lineEndSize = 1;
                }
            }
            if (c == '\n') {
                result = start == end - 1 ? 0 : start + 1;
                if (lineEndSize != NULL) {
                    *lineEndSize = 1;
                }
                return result;
            }
        }
    }
    return -1;
}

s32 NHTTPi_skipSpaceHdrRecvBuf(const NHTTPResponse *response, s32 start, s32 end) {
    s32 offset;
    if (start < end) {
        Unk802F8AF8 *block = findHeaderBlock(response, start, &offset);
        for (; start < end; start++) {
            if (readHeaderCharacter(response, &block, &offset) != ' ') {
                return start;
            }
        }
    }
    return -1;
}

// Copies a part of the header, which mHeader and the chain of blocks hold.
BOOL NHTTPi_loadFromHdrRecvBuf(const NHTTPResponse *response, char *dest, s32 position, s32 size) {
    s32 copySize;
    Unk802F8AF8 *block;
    if (position + size <= response->mHeaderSize) {
        if (size != 0) {
            if (position < (s32)sizeof(response->mHeader)) {
                copySize = size;
                if (copySize > (s32)sizeof(response->mHeader) - position) {
                    copySize = (s32)sizeof(response->mHeader) - position;
                }
                NHTTPi_memcpy(dest, &response->mHeader[position], copySize);
                position += copySize;
                size -= copySize;
                dest += copySize;
            }
            if (size != 0) {
                block = response->mHeaderBlocks;
                position -= sizeof(response->mHeader);
                s32 count = position >> UNK802F8AF8_SHIFT;
                position &= sizeof(block->mData) - 1;
                for (; count != 0; count--) {
                    block = block->mNext;
                }
                while (size != 0) {
                    copySize = size;
                    if (copySize > (s32)sizeof(block->mData) - position) {
                        copySize = (s32)sizeof(block->mData) - position;
                    }
                    NHTTPi_memcpy(dest, &block->mData[position], copySize);
                    position += copySize;
                    block = block->mNext;
                    position &= sizeof(block->mData) - 1;
                    size -= copySize;
                    dest += copySize;
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

BOOL NHTTPi_isRecvBufFull(NHTTPResponse *response, u32 position) {
    return position >= response->mBufferSize;
}

s32 NHTTPi_RecvBuf(NHTTPRequest *request, s32 socket, s32 position, s32 flags) {
    return fn_802F9D24(request,
                       socket,
                       request->mResponse->mBuffer + position,
                       request->mResponse->mBufferSize - position,
                       flags);
}

s32 NHTTPi_RecvBufN(NHTTPRequest *request, s32 socket, u32 position, s32 size, s32 flags) {
    if (request->mResponse->mBufferSize <= position) {
        return UNK802F9978_1003;
    }
    s32 available = request->mResponse->mBufferSize - position;
    return fn_802F9D24(request,
                       socket,
                       request->mResponse->mBuffer + position,
                       size > available ? available : size,
                       flags);
}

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

s32 NHTTPi_SocOpen(NHTTPRequest *request) {
    s32 socket = fn_802F61FC(SO_PF_INET, SO_SOCK_STREAM, 0);
    int receiveBufferSize = 0;
    if (request != NULL) {
        receiveBufferSize = request->mReceiveBufferSize;
    }
    if (socket >= 0 && receiveBufferSize != 0) {
        SOSetSockOpt(socket, SO_SOL_SOCKET, SO_SO_RCVBUF, &receiveBufferSize, sizeof(receiveBufferSize));
    }
    return socket;
}

s32 NHTTPi_SocClose(Unk802FFEEC *lock, NHTTPRequest *request, s32 socket) {
    NHTTPi_lockReqList(lock);
    if (request->mSslId > 0) {
        SSLShutdown(request->mSslId);
        request->mSslId = -1;
    }
    NHTTPi_unlockReqList(lock);
    return SOClose(socket);
}

s32 NHTTPi_SocConnect(Unk802FFED0 *arg0, Unk802FFEEC *lock, NHTTPRequest *request, s32 socket, u32 address, s32 port) {
    SOSockAddrIn sockAddr;
    sockAddr.len = sizeof(sockAddr);
    sockAddr.family = SO_PF_INET;
    sockAddr.port = SOHtoNs(port);
    sockAddr.addr.addr = address;
    if (SOConnect(socket, &sockAddr) < 0) {
        return request->mIsCanceled ? UNK802F9978_CANCELED : UNK802F9978_FAILED;
    }
    if (request->mIsHttps && !request->mHasProxy) {
        return fn_802F9A38(arg0, lock, request, socket);
    }
    return 0;
}

// TODO: starts SSL on a connected socket.
s32 fn_802F9A38(Unk802FFED0 *arg0, Unk802FFEEC *lock, NHTTPRequest *request, s32 socket) {
    BOOL isDone = FALSE;
    request->mSslId = SSLNew(request->mVerifyOption, request->mHostName);
    if (request->_C8 == 1) {
        fn_80300964(request->mSslId);
    } else if (request->mClientCert != NULL && request->mPrivateKey != NULL) {
        SSLSetClientCert(request->mSslId,
                         request->mClientCert,
                         request->mClientCertSize,
                         request->mPrivateKey,
                         request->mPrivateKeySize);
    }
    if (request->mRootCA != NULL) {
        SSLSetRootCA(request->mSslId, request->mRootCA, request->mRootCASize);
    } else {
        fn_80300B58(request->mSslId);
    }
    if (SSLConnect(request->mSslId, socket) < -1) {
        return UNK802F9978_FAILED;
    }
    while (!isDone) {
        Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
        s32 result = SSLDoHandshake(request->mSslId);
        NHTTPi_SetSSLError(arg0, result);
        if (connection != NULL) {
            connection->mSslError = result;
        }
        switch (result) {
            case 0:  isDone = TRUE; break;
            case -2:
            case -3:
            case -7: break;
            default: return UNK802F9978_FAILED;
        }
    }
    return 0;
}

// TODO: receives data. The parts of dest that are not aligned to 32 bytes go through an aligned buffer.
s32 fn_802F9B80(s32 socket, char *dest, s32 size, s32 flags) {
    char buffer[DEFAULT_ALIGN] ALIGN32;
    u32 chunkSize = (u32)dest % DEFAULT_ALIGN ? DEFAULT_ALIGN - (u32)dest % DEFAULT_ALIGN : 0;
    s32 total = 0;
    s32 received;
    NHTTPi_memclr(buffer, sizeof(buffer));
    if (chunkSize != 0) {
        if (chunkSize > size) {
            chunkSize = size;
        }
        received = SORecv(socket, buffer, chunkSize, flags);
        if (received > 0) {
            total = received;
            NHTTPi_memcpy(dest, buffer, received);
            if (received < chunkSize) {
                return total;
            }
            dest += received;
            size -= received;
        } else {
            return received;
        }
    }
    if (size > 0) {
        u32 middleSize = size & ~(DEFAULT_ALIGN - 1);
        if (middleSize != 0) {
            received = SORecv(socket, dest, middleSize, flags);
            if (received > 0) {
                total += received;
                if (received < middleSize) {
                    return total;
                }
                dest += received;
                size -= received;
            } else {
                if (total > 0) {
                    return total;
                }
                return received;
            }
        }
    }
    if (size > 0) {
        u32 endSize = size & (DEFAULT_ALIGN - 1);
        if (endSize != 0) {
            NHTTPi_memclr(buffer, sizeof(buffer));
            received = SORecv(socket, buffer, endSize, flags);
            if (received > 0) {
                total += received;
                NHTTPi_memcpy(dest, buffer, received);
            } else {
                if (total > 0) {
                    return total;
                }
                return received;
            }
        }
    }
    return total;
}

// TODO: receives data, through SSL when mSslId is set. The three errors UNK802F9D24 return 0.
s32 fn_802F9D24(const NHTTPRequest *request, s32 socket, char *dest, s32 size, s32 flags) {
    s32 received;
    if (request->mSslId > 0) {
        received = SSLRead(request->mSslId, dest, size);
    } else {
        received = fn_802F9B80(socket, dest, size, flags);
    }
    if (received < 0) {
        if (request->mIsCanceled) {
            return UNK802F9978_CANCELED;
        }
        if (request->mSslId > 0) {
            if (received == UNK802F9D24_SSL_7 || received == UNK802F9D24_SSL_6) {
                return 0;
            }
        } else if (received == UNK802F9D24_SOCKET_56) {
            return 0;
        }
        return UNK802F9978_FAILED;
    }
    return received;
}

// Sends data. The parts that are not aligned to 32 bytes go through an aligned buffer.
s32 NHTTPi_SocSend_sub(s32 socket, const char *data, s32 size, s32 flags) {
    char buffer[DEFAULT_ALIGN] ALIGN32;
    u32 chunkSize = (u32)data % DEFAULT_ALIGN ? DEFAULT_ALIGN - (u32)data % DEFAULT_ALIGN : 0;
    s32 total = 0;
    s32 sent;
    NHTTPi_memclr(buffer, sizeof(buffer));
    if (chunkSize != 0) {
        if (chunkSize > size) {
            chunkSize = size;
        }
        NHTTPi_memcpy(buffer, data, chunkSize);
        sent = SOSend(socket, buffer, chunkSize, flags);
        if (sent > 0) {
            total = sent;
            if (sent < chunkSize) {
                return sent;
            }
            data += sent;
            size -= sent;
        } else {
            return sent;
        }
    }
    if (size > 0) {
        u32 middleSize = size & ~(DEFAULT_ALIGN - 1);
        if (middleSize != 0) {
            sent = SOSend(socket, data, middleSize, flags);
            if (sent > 0) {
                total += sent;
                if (sent < middleSize) {
                    return total;
                }
                data += sent;
                size -= sent;
            } else {
                if (total > 0) {
                    return total;
                }
                return sent;
            }
        }
    }
    if (size > 0) {
        u32 endSize = size & (DEFAULT_ALIGN - 1);
        if (endSize != 0) {
            NHTTPi_memclr(buffer, sizeof(buffer));
            NHTTPi_memcpy(buffer, data, endSize);
            sent = SOSend(socket, buffer, endSize, flags);
            if (sent > 0) {
                total += sent;
            } else {
                if (total > 0) {
                    return total;
                }
                return sent;
            }
        }
    }
    return total;
}

// Sends data, through SSL when mSslId is set. The three errors UNK802F9D24 return 0.
s32 NHTTPi_SocSend(const NHTTPRequest *request, s32 socket, const char *data, s32 size, s32 flags) {
    s32 sent;
    if (request->mSslId > 0) {
        sent = SSLWrite(request->mSslId, data, size);
    } else {
        sent = NHTTPi_SocSend_sub(socket, data, size, flags);
    }
    if (sent < 0) {
        if (request->mIsCanceled) {
            return UNK802F9978_CANCELED;
        }
        if (request->mSslId > 0) {
            if (sent == UNK802F9D24_SSL_7 || sent == UNK802F9D24_SSL_6) {
                return 0;
            }
        } else if (sent == UNK802F9D24_SOCKET_56) {
            return 0;
        }
        return UNK802F9978_FAILED;
    }
    return sent;
}

void NHTTPi_SocCancel(Unk802FFEEC *lock, NHTTPRequest *, s32 socket) {
    NHTTPi_lockReqList(lock);
    if (socket >= 0) {
        SOShutdown(socket, 2);
    }
    NHTTPi_unlockReqList(lock);
}

u32 NHTTPi_resolveHostname(NHTTPRequest *request, const char *name) {
    u32 address = 0;
    SOAddrInfo *info;
    if (SOGetAddrInfo(name, NULL, NULL, &info) == 0) {
        NHTTPi_memcpy(&address, &static_cast<SOSockAddrIn *>(info->addr)->addr, sizeof(address));
        SOFreeAddrInfo(info);
    } else {
        address = 0;
    }
    return address;
}

void NHTTPi_memcpy(void *dest, const void *source, s32 size) {
    memcpy(dest, source, size);
}

s32 NHTTPi_strlen(const char *text) {
    return strlen(text);
}

int NHTTPi_strcmp(const char *arg0, const char *arg1) {
    return strcmp(arg0, arg1);
}

void NHTTPi_memclr(void *dest, s32 size) {
    memset(dest, 0, size);
}

// Size of the text once NHTTPi_encodeUrlChar has encoded each character.
s32 NHTTPi_getUrlEncodedSize(const char *text) {
    s32 size = 0;
    for (char c = *text++; c != '\0'; c = *text++) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ') {
            size++;
        } else {
            size += 3;
        }
    }
    return size;
}

s32 NHTTPi_getUrlEncodedSize2(const char *text, s32 textSize) {
    s32 size = 0;
    char c = *text++;
    for (s32 i = 0; i < textSize; i++) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ') {
            size++;
        } else {
            size += 3;
        }
        c = *text++;
    }
    return size;
}

s32 NHTTPi_encodeUrlChar(char *dest, char c) {
    if (c == ' ') {
        dest[0] = '+';
        return 1;
    }
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
        dest[0] = c;
        return 1;
    }
    s32 high = (c >> 4) & 0xF;
    s32 low = c & 0xF;
    dest[0] = '%';
    dest[1] = high < 10 ? high + '0' : high + 'A' - 10;
    dest[2] = low < 10 ? low + '0' : low + 'A' - 10;
    return 3;
}

static inline char toLower(char c) {
    return (c >= 'A') & (c <= 'Z') ? c + ('a' - 'A') : c;
}

// Reads a hexadecimal number of at most 31 bits. -1 when it is not valid.
s32 NHTTPi_strToHex(const char *text, s32 size) {
    if (size > 8) {
        return -1;
    }
    if (size == 8 & *text > '7') {
        return -1;
    }
    s32 value = 0;
    BOOL hasDigit = FALSE;
    for (s32 i = 0; i < size; i++) {
        char c = toLower(text[i]);
        if (c >= '0' && c <= '9') {
            value = (value << 4) + c - '0';
            hasDigit = TRUE;
        } else if (c >= 'a' && c <= 'f') {
            value = (value << 4) + c - 'a' + 10;
            hasDigit = TRUE;
        } else if (hasDigit && (c == ' ' || c == '\0')) {
            break;
        } else if (hasDigit || c != ' ') {
            return -1;
        }
    }
    return value;
}

s32 NHTTPi_strToInt(const char *text, s32 size) {
    if (size > 10) {
        return -1;
    }
    s32 value = 0;
    BOOL hasDigit = FALSE;
    for (s32 i = 0; i < size; i++) {
        char c = text[i];
        if (hasDigit && (c == ' ' || c == '\0')) {
            break;
        }
        if (hasDigit || c != ' ') {
            if (c < '0' || c > '9') {
                return -1;
            }
            s32 previous = value;
            hasDigit = TRUE;
            value = value * 10 + c - '0';
            if (previous > value) {
                return -1;
            }
        }
    }
    return value;
}

// Writes the value in decimal, without a terminator, and returns the number of digits.
s32 NHTTPi_intToStr(char *dest, u32 value) {
    u32 divisors[] = {1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10};
    s32 i;
    BOOL hasDigit;
    s32 size;
    size = 0;
    hasDigit = FALSE;
    for (i = 0; i < ARRAY_LENGTH(divisors); i++) {
        if (value >= divisors[i]) {
            u32 digit = value / divisors[i];
            value %= divisors[i];
            dest[size++] = digit + '0';
            hasDigit = TRUE;
        } else if (hasDigit) {
            dest[size++] = '0';
        }
    }
    dest[size] = value + '0';
    return size + 1;
}

// Reads a decimal number and skips the other characters. -1 without a digit or with more than 9 of them.
s32 NHTTPi_strtonum(const char *text, u32 size) {
    char c;
    s32 value;
    s32 count;
    count = 0;
    value = 0;
    for (; size != 0; size--, text++) {
        c = *text;
        if (c != ' ' && (c >= '0') & (c <= '9')) {
            value = value * 10 + c - '0';
            count++;
            if (count > 9) {
                return -1;
            }
        }
    }
    return count != 0 ? value : -1;
}

// TODO: 0 when the pattern is in the text, -1 when it is not.
s32 fn_802FA7C8(const char *text, s32 size, const char *pattern, s32 patternSize) {
    if (size < patternSize) {
        return -1;
    }
    for (s32 i = 0; i < size - patternSize + 1; i++) {
        if (pattern[0] == text[i]) {
            const char *candidate = &text[i];
            s32 j;
            for (j = 1; j < patternSize; j++) {
                if (candidate[j] != pattern[j]) {
                    break;
                }
            }
            if (j == patternSize) {
                return 0;
            }
        }
    }
    return -1;
}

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

// TODO: creates a connection with its request and its response.
Unk802FEB18 *
fn_802FEB18(const char *url, s32 method, char *buffer, u32 bufferSize, Unk802FEB18Callback callback, void *userParam) {
    Unk802FEB18 *connection;
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    connection = static_cast<Unk802FEB18 *>(NHTTPi_alloc(sizeof(Unk802FEB18), 4));
    if (connection == NULL) {
        NHTTPi_SetError(common, NHTTP_ERROR_ALLOC);
        return NULL;
    }
    connection->mRequest = fn_802F8CC0(common, url, method, buffer, bufferSize, userParam, NULL, NULL);
    if (connection->mRequest == NULL) {
        NHTTPi_free(connection);
        return NULL;
    }
    connection->mResponse = connection->mRequest->mResponse;
    connection->_0 = 0;
    connection->mCallback = callback;
    connection->mPostData = NULL;
    connection->mPostDataSize = 0;
    connection->mId = -1;
    NHTTPi_CommitConnectionList(lock, connection);
    connection->mError = NHTTP_ERROR_BUSY;
    OSInitCond(&connection->mCond);
    OSInitMutex(&connection->mMutex);
    NHTTPi_SetVirtualContentLength(connection, 0);
    connection->mRequestCallback = NULL;
    return connection;
}

s32 NHTTPStartConnection(Unk802FEB18 *connection) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    connection = NHTTPi_GetConnection(NHTTPi_GetMutexInfoP(library), connection);
    if (connection == NULL) {
        return -1;
    }
    if (connection->mRequest == NULL) {
        return -1;
    }
    connection->mId = NHTTP_SendRequestAsync(library, connection->mRequest);
    if (connection->mId >= 0) {
        connection->_0 = 1;
    }
    return 0;
}

s32 NHTTPGetBodyBuffer(Unk802FEB18 *connection, char **buffer, u32 *bufferSize) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    Unk802FEB18 *found = NHTTPi_GetConnection(lock, connection);
    if (found != NULL) {
        NHTTPResponse *response = NHTTPi_Connection2Response(lock, found);
        if (response != NULL) {
            *buffer = response->mBuffer;
            *bufferSize = response->mBufferSize;
            return response->mBodySize;
        }
        return -1;
    }
    return -1;
}

void *NHTTPGetUserParam(Unk802FEB18 *connection) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    Unk802FEB18 *found = NHTTPi_GetConnection(lock, connection);
    if (found != NULL) {
        NHTTPResponse *response = NHTTPi_Connection2Response(lock, found);
        return response != NULL ? response->mUserParam : NULL;
    }
    return NULL;
}

s32 NHTTPGetConnectionError(Unk802FEB18 *connection) {
    connection = NHTTPi_GetConnection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), connection);
    if (connection != NULL) {
        return connection->mError;
    }
    return -1;
}

// TODO: calls fn_802F7C18 on the state of the library.
s32 fn_802FEE28(NHTTPAlloc allocate, NHTTPFree free, OSPriority priority) {
    return fn_802F7C18(NHTTPi_GetSystemInfoP(), allocate, free, priority) ? 0 : -1;
}

void NHTTPCleanupAsync(NHTTPCleanupCallback callback) {
    NHTTPi_CleanupAsync(NHTTPi_GetSystemInfoP(), callback);
}

int NHTTPGetError() {
    return NHTTPi_GetSSLError(&NHTTPi_GetSystemInfoP()->_000);
}

static inline s32 callPostSend(Unk802FFEEC *lock, Unk802FEB18 *connection, Unk802FFAF8 *event) {
    if (connection != NULL) {
        NHTTPRequest *request = NHTTPi_Connection2Request(lock, connection);
        if (request != NULL) {
            Unk802FEEE0PostSend callback = request->mPostSendCallback;
            if (callback != NULL) {
                return callback(event->mName,
                                &event->mPostData,
                                &event->mPostDataSize,
                                event->mPosition,
                                NHTTPGetUserParam(connection));
            }
        }
    }
    return -1;
}

static inline s32 callResize(Unk802FFEEC *lock, Unk802FEB18 *connection, Unk802FFBE0 *event) {
    if (connection != NULL) {
        NHTTPResponse *response = NHTTPi_Connection2Response(lock, connection);
        if (response != NULL) {
            Unk802F8618Resize resize = response->mResize;
            if (resize != NULL) {
                char *buffer = event->mBuffer;
                s32 virtualContentLength = NHTTPi_GetVirtualContentLength(connection);
                event->mBuffer = resize(&buffer,
                                        &event->mBufferSize,
                                        virtualContentLength,
                                        NHTTPi_alloc,
                                        NHTTPi_free,
                                        NHTTPGetUserParam(connection));
                if (event->mBuffer != NULL && buffer != NULL) {
                    event->mBodySize = 0;
                }
            }
        }
    }
    return 0;
}

static inline s32 callRequestCallback(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    if (connection != NULL) {
        NHTTPRequestCallback callback = connection->mRequestCallback;
        if (callback != NULL) {
            NHTTPResponse *response = NHTTPi_Connection2Response(lock, connection);
            if (response != NULL) {
                s32 error = NHTTPGetConnectionError(connection);
                callback(error, response, NHTTPGetUserParam(connection));
            }
        }
    }
    return 0;
}

// TODO: callback of the connections that NHTTPCreateRequestEx makes. Passes each event to the callback of the request.
s32 fn_802FEEE0(Unk802FEB18 *connection, s32 event, void *arg) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    connection = NHTTPi_GetConnection(lock, connection);
    s32 result = 0;
    switch (event) {
        case UNK802FEB18_POST_SEND:   result = callPostSend(lock, connection, static_cast<Unk802FFAF8 *>(arg)); break;
        case UNK802FEB18_BUFFER_FULL: result = callResize(lock, connection, static_cast<Unk802FFBE0 *>(arg)); break;
        case UNK802FEB18_END:         result = callRequestCallback(lock, connection); break;
    }
    return result;
}

NHTTPRequest *NHTTPCreateRequest(
    const char *url, s32 method, char *buffer, u32 bufferSize, NHTTPRequestCallback requestCallback, void *userParam) {
    return NHTTPCreateRequestEx(url, method, buffer, bufferSize, requestCallback, userParam, NULL, NULL);
}

NHTTPRequest *NHTTPCreateRequestEx(const char *url,
                                   s32 method,
                                   char *buffer,
                                   u32 bufferSize,
                                   NHTTPRequestCallback requestCallback,
                                   void *userParam,
                                   Unk802F8618Resize resize,
                                   Unk802F8618Release release) {
    Unk802FEB18 *connection = fn_802FEB18(url, method, buffer, bufferSize, fn_802FEEE0, userParam);
    NHTTPRequest *request = NULL;
    if (connection != NULL) {
        Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
        Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
        connection = NHTTPi_GetConnection(lock, connection);
        request = NHTTPi_Connection2Request(lock, connection);
        if (request != NULL) {
            if (request->mResponse != NULL) {
                connection->mRequestCallback = requestCallback;
                request->mResponse->mResize = resize;
                request->mResponse->mRelease = release;
                return request;
            }
            NHTTP_DestroyRequest(library, request);
            NHTTPi_OmitConnectionList(lock, connection);
            NHTTPi_free(connection);
            request = NULL;
        }
    }
    return request;
}

// TODO: calls NHTTP_AddHeaderField on the request of a connection.
s32 fn_802FF1A0(void *object, const char *name, const char *value) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(library), object);
    if (request != NULL) {
        return NHTTP_AddHeaderField(request, NHTTPi_GetBgnEndInfoP(library), name, value) ? 0 : -1;
    }
    return -1;
}

// TODO: calls fn_802F8028 on the request of a connection.
s32 fn_802FF238(void *object, const char *name, const char *value) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(library), object);
    if (request != NULL) {
        return fn_802F8028(request, NHTTPi_GetBgnEndInfoP(library), name, value) ? 0 : -1;
    }
    return -1;
}

NHTTPConnection NHTTPSendRequestAsync(NHTTPRequest *request) {
    Unk802FEB18 *connection = NHTTPi_Request2Connection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), request);
    if (connection != NULL && NHTTPStartConnection(connection) == 0) {
        return connection->mId;
    }
    return -1;
}

int NHTTPCancelRequestAsync(NHTTPConnection id) {
    return NHTTP_CancelRequestAsync(NHTTPi_GetSystemInfoP(), id) ? 0 : -1;
}

void NHTTPDestroyResponse(NHTTPResponse *response) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    Unk802FEB18 *connection = NHTTPi_Response2Connection(lock, response);
    if (connection != NULL) {
        if (NHTTPi_Connection2Response(lock, connection) != NULL) {
            NHTTP_DestroyResponse(lock, connection->mResponse);
        }
        NHTTPi_OmitConnectionList(lock, connection);
        NHTTPi_free(connection);
    }
}

s32 NHTTPGetBodyAll(NHTTPResponse *response, char **buffer) {
    Unk802FEB18 *connection = NHTTPi_Response2Connection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), response);
    if (connection != NULL) {
        u32 bufferSize = 0;
        return NHTTPGetBodyBuffer(connection, buffer, &bufferSize);
    }
    return -1;
}

s32 NHTTPGetResultCode(void *object) {
    NHTTPResponse *response = NHTTPi_GetResponse(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (response == NULL) {
        return -1;
    }
    if (response->mHasResultCode) {
        return response->mResultCode;
    }
    return -1;
}

s32 NHTTPSetVerifyOption(void *object, u32 verifyOption) {
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (request == NULL) {
        return -1;
    }
    request->mVerifyOption = verifyOption;
    return 0;
}

// TODO: sets the proxy of a request. The name and the password have at most 32 characters.
s32 fn_802FF514(void *object, const char *hostName, s32 port, const char *name, const char *password) {
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (request == NULL || hostName == NULL) {
        return -1;
    }
    s32 hostNameSize = NHTTPi_strlen(hostName);
    if (hostNameSize > (s32)sizeof(request->mProxyHostName)) {
        return -1;
    }
    NHTTPi_memcpy(request->mProxyHostName, hostName, hostNameSize);
    request->mProxyPort = port;
    if (name != NULL && password != NULL) {
        char text[UNK802FF514_NAME_SIZE * 2 + 1];
        s32 nameSize = NHTTPi_strlen(name);
        s32 passwordSize = NHTTPi_strlen(password);
        if (nameSize <= UNK802FF514_NAME_SIZE && passwordSize <= UNK802FF514_NAME_SIZE) {
            NHTTPi_memclr(text, sizeof(text));
            NHTTPi_memcpy(text, name, nameSize);
            NHTTPi_memcpy(&text[nameSize], ":", 1);
            NHTTPi_memcpy(&text[nameSize + 1], password, passwordSize);
            request->mProxyAuthorizationSize = NHTTPi_Base64Encode(request->mProxyAuthorization, text);
        } else {
            return -1;
        }
    }
    request->mHasProxy = TRUE;
    return 0;
}

// TODO: sets _C8 and removes the client certificate of a request.
s32 fn_802FF798(void *object) {
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (request == NULL) {
        return -1;
    }
    request->_C8 = 1;
    request->mClientCert = NULL;
    request->mClientCertSize = 0;
    request->mPrivateKey = NULL;
    request->mPrivateKeySize = 0;
    return 0;
}

// TODO: removes the root certificate of a request.
s32 fn_802FF800(void *object) {
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (request == NULL) {
        return -1;
    }
    request->mRootCA = NULL;
    request->mRootCASize = 0;
    return 0;
}

static Unk802FEB18 *NHTTPi_ControlConnectionList(Unk802FFEEC *lock, void *object, u32 operation) {
    Unk802FEB18 *result = NULL;
    NHTTPi_lockReqList(lock);
    if (operation == UNK802FF858_ADD) {
        result = static_cast<Unk802FEB18 *>(object);
        result->mNext = lbl_80640228;
        lbl_80640228 = result;
    } else {
        for (Unk802FEB18 **link = &lbl_80640228; *link != NULL; link = &(*link)->mNext) {
            Unk802FEB18 *connection = *link;
            switch (operation) {
                case UNK802FF858_FIND:
                    if (connection == object) {
                        result = connection;
                    }
                    break;
                case UNK802FF858_FIND_REQUEST:
                    if (connection->mRequest == object) {
                        result = connection;
                    }
                    break;
                case UNK802FF858_FIND_RESPONSE:
                    if (connection->mResponse == object) {
                        result = connection;
                    }
                    break;
                case UNK802FF858_REMOVE:
                    if (connection == object) {
                        result = connection;
                        *link = connection->mNext;
                    }
                    break;
            }
            if (result != NULL) {
                break;
            }
        }
    }
    NHTTPi_unlockReqList(lock);
    return result;
}

s32 NHTTPi_CommitConnectionList(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    return NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_ADD) != (void *)NULL ? 0 : -1;
}

s32 NHTTPi_OmitConnectionList(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    return NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_REMOVE) != (void *)NULL ? 0 : -1;
}

NHTTPRequest *NHTTPi_Connection2Request(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    connection = NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND);
    return connection != NULL ? connection->mRequest : NULL;
}

NHTTPResponse *NHTTPi_Connection2Response(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    connection = NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND);
    return connection != NULL ? connection->mResponse : NULL;
}

Unk802FEB18 *NHTTPi_Request2Connection(Unk802FFEEC *lock, NHTTPRequest *request) {
    return NHTTPi_ControlConnectionList(lock, request, UNK802FF858_FIND_REQUEST);
}

Unk802FEB18 *NHTTPi_Response2Connection(Unk802FFEEC *lock, NHTTPResponse *response) {
    return NHTTPi_ControlConnectionList(lock, response, UNK802FF858_FIND_RESPONSE);
}

Unk802FEB18 *NHTTPi_GetConnection(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    return NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND);
}

NHTTPRequest *NHTTPi_GetRequest(Unk802FFEEC *lock, void *object) {
    Unk802FEB18 *connection = NHTTPi_ControlConnectionList(lock, object, UNK802FF858_FIND);
    return connection != NULL ? connection->mRequest : static_cast<NHTTPRequest *>(object);
}

NHTTPResponse *NHTTPi_GetResponse(Unk802FFEEC *lock, void *object) {
    Unk802FEB18 *connection = NHTTPi_ControlConnectionList(lock, object, UNK802FF858_FIND);
    return connection != NULL ? connection->mResponse : static_cast<NHTTPResponse *>(object);
}

s32 NHTTPi_GetConnectionListLength() {
    s32 count = 0;
    for (Unk802FEB18 *connection = lbl_80640228; connection != NULL; connection = connection->mNext) {
        count++;
    }
    return count;
}

void NHTTPi_CompleteCallback(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    if (NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND) != NULL && connection->mCallback != NULL) {
        connection->mCallback(connection, UNK802FEB18_END, NULL);
    }
}

Unk802FFED0 *NHTTPi_GetBgnEndInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_000;
}

Unk802FFED4 *NHTTPi_GetListInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_800;
}

Unk802FFEDC *NHTTPi_GetReqInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_808;
}

Unk802FFEE4 *NHTTPi_GetThreadInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_840;
}

Unk802FFEEC *NHTTPi_GetMutexInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_80C;
}

void NHTTPi_SetVirtualContentLength(Unk802FEB18 *connection, s32 virtualContentLength) {
    if (connection != NULL) {
        connection->mVirtualContentLength = virtualContentLength;
    }
}

s32 NHTTPi_GetVirtualContentLength(Unk802FEB18 *connection) {
    if (connection != NULL) {
        return connection->mVirtualContentLength;
    }
    return 0;
}
}
