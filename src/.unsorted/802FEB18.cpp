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
    UNK802FF514_NAME_SIZE = 32,
};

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

// TODO: sets the proxy server of the network configuration for a request. Returns -1 when there is none.
s32 fn_802FF654(void *object) {
    Unk8057AAE0 *system = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(system), object);
    NCDIpConfig *config = &NHTTPi_GetBgnEndInfoP(system)->mIpConfig;
    const NCDProxyServerProfile *proxy = request->mIsHttps ? &config->proxy.ssl : &config->proxy.http;

    if (proxy->mode == 1) {
        u16 port = proxy->port;
        if (port != 0 && strlen(proxy->server) >= 6) {
            const char *name = NULL;
            const char *password = NULL;
            if (proxy->authType == 1) {
                name = proxy->username;
                password = proxy->password;
            }
            OSReport("Using proxy server %s:%d (%s/%s).\n",
                     proxy->server,
                     port,
                     name != NULL ? name : "[no-auth]",
                     password != NULL ? password : "[no-auth]");
            s32 result = fn_802FF514(request, proxy->server, proxy->port, name, password);
            if (result < 0) {
                OSReport("NHTTPSetProxy failed.(%d)\n", result);
                OSPanic("d_nhttp.c", 838, "NHTTPSetProxy");
            } else {
                return 0;
            }
        }
    }
    return -1;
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
}
