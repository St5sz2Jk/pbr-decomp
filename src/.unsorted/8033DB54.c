#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <stdlib.h>
#include <string.h>

#define BUFFER_GROWTH 0x4000

// Ends a connection and frees it.
static inline void destroyConnection(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;

    fn_80341520(connection, TRUE);
    fn_803368CC(data->_444);
    fn_80339338(data);
}

// TODO Makes a connection, which is not started yet.
Unk8033FC68Result fn_8033DB54(Unk8033DB54 **connection, s32 arg1, s32 arg2, s32 arg3) {
    Unk8033DB54 *data;
    Unk8033FC68Result result;
    int i;

    *connection = NULL;
    data = (Unk8033DB54 *)fn_80339314(sizeof(Unk8033DB54));
    if (data == NULL) {
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    memset(data, 0, sizeof(Unk8033DB54));
    data->_000[0] = '\0';
    data->_434 = 0;
    data->_100 = TRUE;
    data->_104 = FALSE;
    data->_108 = FALSE;
    data->_10C = FALSE;
    data->_484 = arg1;
    data->_488 = arg2;
    data->_1A4 = arg3;
    if (!fn_8034560C(&data)) {
        fn_80339338(data);
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    data->_43C = 0;
    for (i = 0; i < (int)ARRAY_LENGTH(data->_1A8); i++) {
        data->_1A8[i]._0 = NULL;
        data->_1A8[i]._4 = NULL;
    }
    result = fn_8033DD88(&data);
    if (result != UNK_8033FC68_SUCCESS) {
        destroyConnection(&data);
        return result;
    }
    fn_80338FD0();
    srand(fn_80338FD8());
    *connection = data;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: frees a connection
void fn_8033DD18(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    fn_80341520(connection, TRUE);
    fn_803368CC(data->_444);
    fn_80339338(data);
    *connection = NULL;
}

// TODO Name: called by fn_8033DD88 for each profile
BOOL fn_8033DD6C(Unk8033DB54 **, Unk80345578 *profile, void *) {
    profile->_08 = NULL;
    profile->_10 = NULL;
    profile->_14 = 0;
    profile->_18 = NULL;
    return TRUE;
}

static inline void clearBuffer(Unk8033F31C *buffer) {
    buffer->mLength = 0;
    buffer->_C = 0;
    buffer->mSize = 0;
    fn_80339338(buffer->mData);
    buffer->mData = NULL;
}

// TODO Name: puts a connection back in its first state
Unk8033FC68Result fn_8033DD88(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    data->_110[0] = '\0';
    data->_12F[0] = '\0';
    data->_144[0] = '\0';
    data->_1F0 = -1;
    data->_1F4 = UNK_80341390_CLOSED;
    clearBuffer(&data->_1F8);
    data->_20C = 0;
    fn_80339338(data->_208);
    data->_208 = NULL;
    clearBuffer(&data->_210);
    clearBuffer(&data->_45C);
    clearBuffer(&data->_46C);
    data->_220 = -1;
    data->_228 = 2;
    while (data->_440 != NULL) {
        fn_8034405C(connection, data->_440);
    }
    data->_440 = NULL;
    data->_44C = 0;
    fn_80345BF0(connection, fn_8033DD6C, NULL);
    data->_19C = 0;
    data->_1A0 = 0;
    data->_198 = 0;
    data->_22C = 0;
    data->_438 = FALSE;
    data->_450 = NULL;
    data->_230 = -1;
    data->_234[0] = '\0';
    data->_334[0] = '\0';
    return UNK_8033FC68_SUCCESS;
}

// TODO Sends and receives on the connection to the server, and handles what it sent.
Unk8033FC68Result fn_8033DEC8(Unk8033DB54 **connection) {
    char *next;
    char *text;
    Unk80343EDC *request;
    s32 length;
    BOOL closed = FALSE;
    BOOL isWaiting;
    Unk8033FC68Result result;
    Unk8033DB54 *data = *connection;

    do {
        fn_8034232C(connection, &data->_210);
        result = fn_8033F994(connection, data->_1F0, &data->_210, &closed, TRUE, "CM");
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        result = fn_8033F854(connection, data->_1F0, &data->_1F8, &length, &closed, "CM");
        if (result != UNK_8033FC68_SUCCESS) {
            if (result == UNK_8033FC68_SOCKET_ERROR) {
                fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error reading from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            return result;
        }
        while ((next = strstr(data->_1F8.mData, "\\final\\")) != NULL) {
            *next = '\0';
            length = next - data->_1F8.mData;
            if (length > data->_20C) {
                data->_20C += (length < BUFFER_GROWTH) ? BUFFER_GROWTH : length;
                text = (char *)fn_80339324(data->_208, data->_20C + 1);
                if (text == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                data->_208 = text;
            }
            memcpy(data->_208, data->_1F8.mData, length + 1);
            next += 7;
            data->_1F8.mLength -= next - data->_1F8.mData;
            memmove(data->_1F8.mData, next, data->_1F8.mLength + 1);
            text = data->_208;
            next = strstr(text, "\\id\\");
            if (next != NULL) {
                if (fn_803440A8(connection, &request, atoi(next + 4))) {
                    result = fn_80344138(connection, request, data->_208);
                    if (result != UNK_8033FC68_SUCCESS) {
                        return result;
                    }
                }
            } else {
                if (fn_80347F94(connection, text, TRUE)) {
                    return UNK_8033FC68_SERVER_ERROR;
                }
                text = data->_208;
                if (strncmp(text, "\\bm\\", 4) == 0) {
                    result = fn_8033E350(connection, text);
                    if (result != UNK_8033FC68_SUCCESS) {
                        return result;
                    }
                } else if (strncmp(text, "\\ka\\", 4) == 0) {
                } else if (strncmp(text, "\\lt\\", 4) == 0) {
                    fn_8034808C(text, "\\lt\\", data->_48C, sizeof(data->_48C));
                }
            }
        }
        if (closed && data->_1F4 != UNK_80341390_5) {
            data->_1F4 = UNK_80341390_DISCONNECTED;
            fn_80348408(connection, UNK_80348408_CLOSED, "The server has closed the connection.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SUCCESS;
        }
        isWaiting = fn_803440F8(connection);
        if (isWaiting) {
            fn_80339024(10);
        }
    } while (isWaiting);
    return UNK_8033FC68_SUCCESS;
}

// TODO Checks the state of a connection. The linker stripped it.
Unk8033FC68Result checkState(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    if (data->_1F4 > UNK_80341390_5) {
        fn_80348458(connection, "Invalid state.");
        return UNK_8033FC68_2;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: does the work of a connection; id is the number of the request to wait for, or 0
Unk8033FC68Result fn_8033E1AC(Unk8033DB54 **connection, s32 id) {
    Unk8033DB54 *data = *connection;
    Unk8033FC68Result result = UNK_8033FC68_SUCCESS;
    Unk80343EDC *request;
    if (data->_1F4 == UNK_80341390_CONNECTING) {
        Unk80345CC4Bool waits;
        do {
            result = fn_80341390(connection);
            waits = result == UNK_8033FC68_SUCCESS && id != 0 && data->_1F4 == UNK_80341390_CONNECTING ?
                        UNK_80345CC4_TRUE :
                        UNK_80345CC4_FALSE;
            if (waits) {
                fn_80339024(10);
            }
        } while (waits);
        if (result != UNK_8033FC68_SUCCESS && fn_803440A8(connection, &request, 1)) {
            request->_1C = UNK_8033FC68_SERVER_ERROR;
        }
    }
    if (data->_1F4 == UNK_80341390_LOGGED_IN || data->_1F4 == UNK_80341390_CONNECTED || data->_1F4 == UNK_80341390_5) {
        if (result == UNK_8033FC68_SUCCESS) {
            result = fn_8033DEC8(connection);
        }
        if (result == UNK_8033FC68_SUCCESS) {
            result = fn_80344C7C(connection);
        }
    }
    if (result == UNK_8033FC68_SUCCESS) {
        result = fn_80347BEC(connection);
    }
    request = data->_440;
    while (request != NULL) {
        if (request->_1C != UNK_8033FC68_SUCCESS) {
            fn_80343B64(connection, request);
            Unk80343EDC *ended = request;
            request = request->_20;
            fn_8034405C(connection, ended);
        } else {
            request = request->_20;
        }
    }
    Unk8033FC68Result callResult = fn_80340000(connection, id);
    if (callResult != UNK_8033FC68_SUCCESS) {
        return callResult;
    }
    if (data->_438) {
        fn_80341520(connection, FALSE);
        fn_8033DD88(connection);
    }
    return result;
}
