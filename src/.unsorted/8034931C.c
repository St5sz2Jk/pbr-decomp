#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

#define QUESTION_LENGTH 32

#define START_TIME_LIMIT 60000  // since the other side started the connection
#define SENT_TIME_LIMIT 30000   // since the last message
#define AGAIN_TIME_LIMIT 1000   // since a message without an answer
#define RECEIVED_TIME_LIMIT 100 // since UNK_8034C1C4_RECEIVED is due

// TODO Name: makes a connection in state UNK_80349DB8_STARTED_HERE
Unk8034D060Result fn_8034931C(Unk80349DE8 *socket, Unk80349DB8 **connection, u32 address, u16 port) {
    Unk8034D060Result result = fn_8034D308(socket, connection, address, port);
    if (result != UNK_8034D060_SUCCESS) {
        return result;
    }
    (*connection)->_0C = UNK_80349DB8_STARTED_HERE;
    (*connection)->_10 = TRUE;
    return UNK_8034D060_SUCCESS;
}

// TODO Name: makes a connection in state UNK_80349DB8_STARTED_BY_PEER
Unk8034D060Result fn_80349370(Unk80349DE8 *socket, Unk80349DB8 **connection, u32 address, u16 port) {
    Unk8034D060Result result = fn_8034D308(socket, connection, address, port);
    if (result != UNK_8034D060_SUCCESS) {
        return result;
    }
    (*connection)->_0C = UNK_80349DB8_STARTED_BY_PEER;
    (*connection)->_10 = FALSE;
    return UNK_8034D060_SUCCESS;
}

// TODO Name: starts a connection with a question, and keeps what fn_8034C1C4 sends with the answer
Unk8034D060Result fn_803493C4(Unk80349DB8 *connection, const void *message, s32 length, const Unk80349A8C *callbacks) {
    u8 question[QUESTION_LENGTH];

    fn_8034DDD4(&message, &length);
    if (length > 0) {
        connection->_38 = fn_80339314(length);
        if (connection->_38 == NULL) {
            return UNK_8034D060_OUT_OF_MEMORY;
        }
        memcpy(connection->_38, message, length);
        connection->_3C = length;
    }
    if (callbacks != NULL) {
        connection->_28 = *callbacks;
    }
    fn_80348534(question);
    fn_80348644(connection->_68, question);
    fn_8034C558(connection, question);
    connection->_0C = UNK_80349DB8_STARTED_HERE;
    return UNK_8034D060_SUCCESS;
}

// TODO Name: sends a message of type UNK_8034C1C4_ACCEPT to a connection in state UNK_80349DB8_UNDECIDED
BOOL fn_80349498(Unk80349DB8 *connection, const Unk80349A8C *callbacks) {
    if (connection->_14) {
        connection->_14 = FALSE;
        return FALSE;
    }
    connection->_14 = FALSE;
    if (connection->_0C != UNK_80349DB8_UNDECIDED) {
        return FALSE;
    }
    fn_8034C63C(connection);
    connection->_0C = UNK_80349DB8_OPEN;
    if (callbacks != NULL) {
        connection->_28 = *callbacks;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_REFUSE to a connection in state UNK_80349DB8_UNDECIDED
void fn_8034953C(Unk80349DB8 *connection, const void *message, s32 length) {
    connection->_14 = FALSE;
    if (connection->_0C != UNK_80349DB8_UNDECIDED) {
        return;
    }
    fn_8034DDD4(&message, &length);
    fn_8034C704(connection, message, length);
    connection->_0C = UNK_80349DB8_CLOSING;
}

// TODO Name: sends data to the address of a connection
BOOL fn_803495A4(Unk80349DB8 *connection, const void *message, s32 length) {
    if (!fn_8034D648(connection->_08, connection->_00, connection->_04, message, length)) {
        return FALSE;
    }
    connection->_88 = fn_80338FD8();
    return TRUE;
}

// TODO Name: gives up a connection that takes too long to open
BOOL fn_80349600(Unk80349DB8 *connection, u32 time) {
    BOOL isLate;

    if (connection->_0C < UNK_80349DB8_OPEN) {
        isLate = FALSE;
        if (connection->_10) {
            if (connection->_20 != 0 && time - connection->_1C > connection->_20) {
                isLate = TRUE;
            }
        } else if (connection->_0C < UNK_80349DB8_UNDECIDED && time - connection->_1C > START_TIME_LIMIT) {
            isLate = TRUE;
        }
        if (isLate) {
            fn_8034CD54(connection);
            fn_803498F0(connection);
            if (!fn_80348C18(connection, UNK_8034D060_NO_ANSWER, NULL, 0)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_EMPTY when nothing was sent for a while.
static inline BOOL sendEmpty(Unk80349DB8 *connection, u32 time) {
    if (time - connection->_88 > SENT_TIME_LIMIT) {
        if (!fn_8034C8C0(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Sends again the messages that the other side did not receive yet.
static inline BOOL sendAgain(Unk80349DB8 *connection, u32 time) {
    s32 count = fn_80335EE8(connection->_60);
    s32 i;

    for (i = 0; i < count; i++) {
        Unk8034CE0C *message = (Unk8034CE0C *)fn_80335EF0(connection->_60, i);
        if (time - message->_C > AGAIN_TIME_LIMIT) {
            if (!fn_8034CE0C(connection, message)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_RECEIVED if one is due for a while.
static inline BOOL sendReceived(Unk80349DB8 *connection, u32 time) {
    if (!connection->_90) {
        return TRUE;
    }
    if (time - connection->_94 > RECEIVED_TIME_LIMIT) {
        if (!fn_8034CAB4(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: sends what is due on a connection
BOOL fn_803496FC(Unk80349DB8 *connection, u32 time) {
    if (!fn_80349600(connection, time)) {
        return FALSE;
    }
    if (!sendEmpty(connection, time)) {
        return FALSE;
    }
    if (!sendAgain(connection, time)) {
        return FALSE;
    }
    if (!sendReceived(connection, time)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: ends a connection. With now, the other side is told that there is none, and the connection is freed
void fn_80349848(Unk80349DB8 *connection, BOOL now) {
    if (now) {
        if (connection->_0C < UNK_80349DB8_CLOSED) {
            fn_803498F0(connection);
            fn_8034CD54(connection);
            fn_80348DCC(connection, UNK_80348DCC_OWN_END);
            fn_8034D57C(connection);
        }
    } else {
        connection->_0C = UNK_80349DB8_CLOSING;
        fn_8034C7F8(connection);
    }
}

// TODO Name: sets the state UNK_80349DB8_CLOSED and moves the connection to the array at 0x10 of its socket
void fn_803498F0(Unk80349DB8 *connection) {
    if (connection->_0C != UNK_80349DB8_CLOSED) {
        connection->_0C = UNK_80349DB8_CLOSED;
        fn_80336A78(connection->_08->_0C, &connection);
        fn_80335F20(connection->_08->_10, &connection);
    }
}

// TODO Name: frees a connection
void fn_8034994C(Unk80349DB8 *connection) {
    if (connection->_38 != NULL) {
        fn_80339338(connection->_38);
    }
    if (connection->_44.mData != NULL) {
        fn_80339338(connection->_44.mData);
    }
    if (connection->_50.mData != NULL) {
        fn_80339338(connection->_50.mData);
    }
    if (connection->_5C != NULL) {
        fn_80335E54(connection->_5C);
    }
    if (connection->_60 != NULL) {
        fn_80335E54(connection->_60);
    }
    if (connection->_98 != NULL) {
        fn_80335E54(connection->_98);
    }
    if (connection->_9C != NULL) {
        fn_80335E54(connection->_9C);
    }
    fn_80339338(connection);
}
