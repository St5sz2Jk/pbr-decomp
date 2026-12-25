#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

// TODO Name: prepares the call of a request that failed
Unk8033FC68Result fn_80343B64(Unk8033DB54 **connection, const Unk80343EDC *request) {
    Unk8033DB54 *data = *connection;
    Unk8033CE74 callback = request->_0C;

    if (callback._0 != NULL) {
        switch (request->_00) {
            case UNK_80343EDC_LOGIN: {
                Unk80340D04 *result = (Unk80340D04 *)fn_80339314(sizeof(Unk80340D04));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80340D04));
                result->_00 = request->_1C;
                if (data->_434 == UNK_80348408_201) {
                    result->_04 = data->_1A0;
                    data->_1A0 = 0;
                }
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_NPR: {
                Unk80345674 *result = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80345674));
                result->_0 = request->_1C;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_DPR: {
                Unk80345674 *result = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80345674));
                result->_0 = request->_1C;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_PROFILE: {
                Unk80343854 *result = (Unk80343854 *)fn_80339314(sizeof(Unk80343854));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80343854));
                result->_000 = request->_1C;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_SEARCH: {
                Unk803471CC *result = (Unk803471CC *)fn_80339314(sizeof(Unk803471CC));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk803471CC));
                result->_0 = request->_1C;
                result->_C = NULL;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_RN: {
                Unk80347E24 *result = (Unk80347E24 *)fn_80339314(sizeof(Unk80347E24));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80347E24));
                result->_0 = request->_1C;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: adds a request
Unk8033FC68Result fn_80343EDC(Unk8033DB54 **connection,
                              Unk80343EDCType type,
                              void *requestData,
                              Unk80343EDC **request,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    Unk8033DB54 *data = *connection;
    Unk80343EDC *created = (Unk80343EDC *)fn_80339314(sizeof(Unk80343EDC));
    if (created == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    created->_00 = type;
    created->_04 = requestData;
    created->_08 = wait;
    created->_14 = 0;
    if (type == UNK_80343EDC_LOGIN) {
        created->_18 = 1;
    } else {
        created->_18 = data->_228++;
        if (data->_228 < 2) {
            data->_228 = 2;
        }
    }
    created->_1C = UNK_8033FC68_SUCCESS;
    created->_0C._0 = callback;
    created->_0C._4 = param;
    created->_20 = data->_440;
    data->_440 = created;
    *request = created;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: frees a request
void fn_80343FBC(Unk8033DB54 **connection, Unk80343EDC *request) {
    Unk8033DB54 *data = *connection;

    assert(connection != NULL);
    assert(request != NULL);
    if (request->_00 == UNK_80343EDC_SEARCH) {
        Unk80345EE4 *search = (Unk80345EE4 *)request->_04;
        data->_22C--;
        fn_80337C30(search->_004, 2);
        fn_80337BFC(search->_004);
        fn_80339338(search->_018.mData);
        search->_018.mData = NULL;
        fn_80339338(search->_008.mData);
        search->_008.mData = NULL;
    }
    fn_80339338(request->_04);
    request->_04 = NULL;
    fn_80339338(request);
}

// TODO Name: removes a request and frees it
void fn_8034405C(Unk8033DB54 **connection, Unk80343EDC *request) {
    Unk8033DB54 *data = *connection;
    Unk80343EDC *current;
    Unk80343EDC *previous = NULL;
    for (current = data->_440; current != NULL; current = current->_20) {
        if (current == request) {
            if (previous == NULL) {
                data->_440 = current->_20;
            } else {
                previous->_20 = request->_20;
            }
            fn_80343FBC(connection, request);
            return;
        }
        previous = current;
    }
}

// TODO Name: finds a request by its number
BOOL fn_803440A8(Unk8033DB54 **connection, Unk80343EDC **request, s32 id) {
    for (Unk80343EDC *current = (*connection)->_440; current != NULL; current = current->_20) {
        if (current->_18 == id) {
            if (request != NULL) {
                *request = current;
            }
            return TRUE;
        }
    }
    if (request != NULL) {
        *request = NULL;
    }
    return FALSE;
}

// TODO Name: whether a request other than a search is to be waited for
BOOL fn_803440F8(Unk8033DB54 **connection) {
    for (Unk80343EDC *current = (*connection)->_440; current != NULL; current = current->_20) {
        if (current->_08 && current->_00 != UNK_80343EDC_SEARCH) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: reads the answer to a request
Unk8033FC68Result fn_80344138(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    Unk8033FC68Result result = UNK_8033FC68_SUCCESS;
    switch (request->_00) {
        case UNK_80343EDC_LOGIN:   result = fn_80340D04(connection, request, text); break;
        case UNK_80343EDC_NPR:     result = fn_80345674(connection, request, text); break;
        case UNK_80343EDC_DPR:     result = fn_80345924(connection, request, text); break;
        case UNK_80343EDC_PROFILE: result = fn_80341A6C(connection, request, text); break;
        case UNK_80343EDC_RN:      result = fn_80347E24(connection, request, text); break;
        case UNK_80343EDC_SEARCH:  break;
    }
    if (result != UNK_8033FC68_SUCCESS) {
        request->_1C = result;
    }
    return result;
}
