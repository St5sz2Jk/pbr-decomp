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
        entry->mIsBinary = FALSE;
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
}
