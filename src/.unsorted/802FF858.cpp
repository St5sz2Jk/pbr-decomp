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

static Unk802FEB18 *lbl_80640228;
static Unk8057AAE0 *lbl_8064022C;
static Unk8057AAE0 lbl_8057AAE0 ALIGN32;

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

s32 NHTTPi_PostSendCallback(Unk802FFEEC *lock, Unk802FEB18 *connection, const char *name, u32 position) {
    Unk802FFAF8 event;
    const char *postData;
    u32 postDataSize;
    s32 result = -1;

    if (NHTTPi_GetConnection(lock, connection) != NULL && NHTTPi_Connection2Response(lock, connection) != NULL &&
        connection->mCallback != NULL) {
        event.mName = name;
        event.mPostData = connection->mPostData;
        event.mPostDataSize = connection->mPostDataSize;
        event.mPosition = position;
        result = connection->mCallback(connection, UNK802FEB18_POST_SEND, &event);

        postDataSize = event.mPostDataSize;
        postData = event.mPostData;
        connection = NHTTPi_GetConnection(lock, connection);
        if (connection != NULL) {
            connection->mPostData = postData;
            connection->mPostDataSize = postDataSize;
        }
    }
    return result;
}

static inline void callBufferEvent(Unk802FFEEC *lock, Unk802FEB18 *connection, s32 type) {
    if (NHTTPi_GetConnection(lock, connection) != NULL) {
        NHTTPResponse *response = NHTTPi_Connection2Response(lock, connection);
        if (response != NULL && connection->mCallback != NULL) {
            Unk802FFBE0 event;

            event.mBuffer = response->mBuffer;
            event.mBufferSize = response->mBufferSize;
            event.mBodySize = response->mBodySize;
            connection->mCallback(connection, type, &event);

            s32 bodySize = event.mBodySize;
            u32 bufferSize = event.mBufferSize;
            char *buffer = event.mBuffer;
            connection = NHTTPi_GetConnection(lock, connection);
            if (connection != NULL) {
                response = NHTTPi_Connection2Response(lock, connection);
                if (response != NULL) {
                    response->mBuffer = buffer;
                    response->mBufferSize = bufferSize;
                    response->mBodySize = bodySize;
                }
            }
        }
    }
}

void NHTTPi_BufferFullCallback(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    callBufferEvent(lock, connection, UNK802FEB18_BUFFER_FULL);
}

void NHTTPi_ReceivedCallback(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    callBufferEvent(lock, connection, UNK802FEB18_RECEIVED);
}

void NHTTPi_CompleteCallback(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    if (NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND) != NULL && connection->mCallback != NULL) {
        connection->mCallback(connection, UNK802FEB18_END, NULL);
    }
}

Unk8057AAE0 *NHTTPi_GetSystemInfoP() {
    if (lbl_8064022C == NULL) {
        Unk8057AAE0 *library = &lbl_8057AAE0;
        lbl_8064022C = library;
        fn_802F7B34(&library->_000);
        NHTTPi_InitListInfo(&library->_800);
        NHTTPi_InitRequestInfo(&library->_808);
        NHTTPi_InitMutexInfo(&library->_80C);
        NHTTPi_InitThreadInfo(&library->_840);
    }
    return lbl_8064022C;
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
