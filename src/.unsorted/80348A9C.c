#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>

// TODO Name: calls the function at 0x24 of a socket. Like the next functions, returns FALSE when that call freed the
// socket
BOOL fn_80348A9C(Unk80349DE8 *socket) {
    if (socket == NULL) {
        return TRUE;
    }
    if (socket->_24 == NULL) {
        return TRUE;
    }

    socket->_1C++;
    socket->_24(socket);
    socket->_1C--;

    if (socket->_14 && socket->_1C == 0) {
        fn_8034D29C(socket);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x20 of a socket
BOOL fn_80348B30(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 time, void *message, s32 length) {
    if (socket == NULL || connection == NULL) {
        return TRUE;
    }
    if (socket->_20 == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    socket->_1C++;
    connection->_24++;
    socket->_20(socket, connection, address, port, time, message, length);
    socket->_1C--;
    connection->_24--;

    if (socket->_14 && socket->_1C == 0) {
        fn_8034D29C(socket);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: stores the result of a connection and calls its function at 0x28
BOOL fn_80348C18(Unk80349DB8 *connection, Unk8034D060Result result, void *message, s32 length) {
    if (connection == NULL) {
        return TRUE;
    }
    connection->_18 = result;
    if (connection->_28._0 == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._0(connection, result, message, length);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x2C of a connection
BOOL fn_80348CF4(Unk80349DB8 *connection, void *message, s32 length, BOOL numbered) {
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_28._4 == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._4(connection, message, length, numbered);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x30 of a connection
BOOL fn_80348DCC(Unk80349DB8 *connection, Unk80348DCCReason reason) {
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_28._8 == NULL) {
        return TRUE;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._8(connection, reason);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x34 of a connection
BOOL fn_80348E88(Unk80349DB8 *connection, s32 time) {
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_28._C == NULL) {
        return TRUE;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._C(connection, time);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls a function of the array at 0x98 of a connection
BOOL fn_80348F44(Unk80349DB8 *connection, s32 index, const void *message, s32 length, BOOL numbered) {
    if (connection == NULL) {
        return TRUE;
    }
    Unk80348F44Callback *callback = (Unk80348F44Callback *)fn_80335EF0(connection->_98, index);
    if (callback == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    connection->_24++;
    connection->_08->_1C++;
    (*callback)(connection, index, message, length, numbered);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls a function of the array at 0x9C of a connection
BOOL fn_8034904C(Unk80349DB8 *connection, s32 index, const void *message, s32 length, BOOL numbered) {
    if (connection == NULL) {
        return TRUE;
    }
    Unk80348F44Callback *callback = (Unk80348F44Callback *)fn_80335EF0(connection->_9C, index);
    if (callback == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    connection->_24++;
    connection->_08->_1C++;
    (*callback)(connection, index, message, length, numbered);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x28 of a socket for a message that is sent, or at 0x2C for one that is received
BOOL fn_80349154(Unk80349DE8 *socket,
                 Unk80349DB8 *connection,
                 u32 address,
                 u16 port,
                 BOOL noMessage,
                 const void *message,
                 s32 length,
                 BOOL sent) {
    Unk80349154Callback callback;

    if (socket == NULL) {
        return TRUE;
    }
    if (sent) {
        callback = socket->_28;
    } else {
        callback = socket->_2C;
    }
    if (callback == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    socket->_1C++;
    if (connection != NULL) {
        connection->_24++;
    }
    callback(socket, connection, address, port, noMessage, message, length);
    socket->_1C--;
    if (connection != NULL) {
        connection->_24--;
    }

    if (socket->_14 && socket->_1C == 0) {
        fn_8034D29C(socket);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x30 of a socket
BOOL fn_80349250(Unk80349DE8 *socket, u32 address, u16 port, void *message, s32 length, BOOL *handled) {
    *handled = FALSE;
    if (socket == NULL) {
        return TRUE;
    }
    if (socket->_30 == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    socket->_1C++;
    *handled = socket->_30(socket, address, port, message, length);
    socket->_1C--;

    if (socket->_14 && socket->_1C == 0) {
        fn_8034D29C(socket);
        return FALSE;
    }
    return TRUE;
}
