#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

// TODO Name: hash of the address and port of a connection
s32 fn_8034CFB8(const void *element, s32 bucketCount) {
    const Unk80349DB8 *connection = *(const Unk80349DB8 *const *)element;
    return connection->_00 * connection->_04 % bucketCount;
}

// TODO Name: compares the addresses and ports of two connections
int fn_8034CFD8(const void *element0, const void *element1) {
    const Unk80349DB8 *connection0 = *(const Unk80349DB8 *const *)element0;
    const Unk80349DB8 *connection1 = *(const Unk80349DB8 *const *)element1;
    if (connection0->_00 != connection1->_00) {
        return connection0->_00 - connection1->_00;
    }
    return (s16)(connection0->_04 - connection1->_04);
}

// TODO Name: called for each element of the array at 0x10 of a socket
void fn_8034D00C(void *element) {
    fn_8034994C(*(Unk80349DB8 **)element);
}

// TODO Name: connection of a socket to an address and port, NULL for none
Unk80349DB8 *fn_8034D014(Unk80349DE8 *socket, u32 address, u16 port) {
    Unk80349DB8 key;
    Unk80349DB8 *keyPointer;

    key._00 = address;
    key._04 = port;
    keyPointer = &key;
    Unk80349DB8 **element = (Unk80349DB8 **)fn_80336B1C(socket->_0C, &keyPointer);
    if (element != NULL) {
        return *element;
    }
    return NULL;
}

// TODO Name: opens a socket
Unk8034D060Result fn_8034D060(Unk80349DE8 **socket,
                              const char *ownAddress,
                              s32 sendBufferSize,
                              s32 receiveBufferSize,
                              Unk803499F0Callback callback,
                              s32 prefix) {
    SOSockAddrIn socketAddress;
    u32 address;
    s32 addressLength;
    u16 port;
    Unk80349DE8 *newSocket;

    fn_80338FD0();
    if (receiveBufferSize == 0) {
        receiveBufferSize = 0x10000;
    }
    if (sendBufferSize == 0) {
        sendBufferSize = 0x10000;
    }
    if (!fn_8034DC30(ownAddress, &address, &port)) {
        return UNK_8034D060_BAD_ADDRESS;
    }
    newSocket = (Unk80349DE8 *)fn_80339314(sizeof(Unk80349DE8));
    if (newSocket == NULL) {
        return UNK_8034D060_OUT_OF_MEMORY;
    }
    memset(newSocket, 0, sizeof(Unk80349DE8));
    newSocket->_00 = -1;
    newSocket->_3C = receiveBufferSize;
    newSocket->_38 = sendBufferSize;
    newSocket->_24 = callback;
    newSocket->_0C = fn_80336828(sizeof(Unk80349DB8 *), 32, 2, fn_8034CFB8, fn_8034CFD8, NULL);
    if (newSocket->_0C == NULL) {
        fn_80339338(newSocket);
        return UNK_8034D060_OUT_OF_MEMORY;
    }
    newSocket->_10 = fn_80335DB8(sizeof(Unk80349DB8 *), 4, fn_8034D00C);
    if (newSocket->_10 == NULL) {
        fn_803368CC(newSocket->_0C);
        fn_80339338(newSocket);
        return UNK_8034D060_OUT_OF_MEMORY;
    }
    newSocket->_00 = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    newSocket->_40 = prefix;
    if (prefix == UNK_80349DE8_NO_ADDRESS) {
        newSocket->_44 = 0;
    } else {
        newSocket->_44 = prefix;
    }
    if (newSocket->_00 == -1) {
        fn_803368CC(newSocket->_0C);
        fn_80335E54(newSocket->_10);
        fn_80339338(newSocket);
        return UNK_8034D060_SOCKET_ERROR;
    }

    memset(&socketAddress, 0, sizeof(socketAddress));
    socketAddress.family = SO_PF_INET;
    socketAddress.addr.addr = address;
    socketAddress.port = SOHtoNs(port);
    if (prefix != UNK_80349DE8_NO_ADDRESS) {
        prefix = fn_80337C64(newSocket->_00, &socketAddress, sizeof(socketAddress));
    }
    if (prefix == -1) {
        fn_80337BFC(newSocket->_00);
        fn_803368CC(newSocket->_0C);
        fn_80335E54(newSocket->_10);
        fn_80339338(newSocket);
        return UNK_8034D060_SOCKET_ERROR;
    }
    addressLength = sizeof(socketAddress);
    fn_80337F14(newSocket->_00, &socketAddress, &addressLength);
    newSocket->_04 = socketAddress.addr.addr;
    newSocket->_08 = SONtoHs(socketAddress.port);
    *socket = newSocket;
    return UNK_8034D060_SUCCESS;
}

// TODO Name: frees a socket, or leaves it to the function that is calling back
void fn_8034D29C(Unk80349DE8 *socket) {
    if (socket->_1C != 0) {
        socket->_14 = TRUE;
        return;
    }
    fn_80337BFC(socket->_00);
    fn_803368CC(socket->_0C);
    fn_80335E54(socket->_10);
    fn_80339338(socket);
    fn_80338FD4();
}

// TODO Name: sets the function that fn_80348B30 calls
void fn_8034D300(Unk80349DE8 *socket, Unk80349A88Callback callback) {
    socket->_20 = callback;
}

// TODO Name: makes a connection to an address and port
Unk8034D060Result fn_8034D308(Unk80349DE8 *socket, Unk80349DB8 **connection, u32 address, u16 port) {
    Unk80349DB8 *created = NULL;

    if (fn_8034D014(socket, address, port) != NULL) {
        return UNK_8034D060_EXISTS;
    }
    created = (Unk80349DB8 *)fn_80339314(sizeof(Unk80349DB8));
    if (created == NULL) {
        goto failed;
    }
    memset(created, 0, sizeof(Unk80349DB8));
    created->_00 = address;
    created->_04 = port;
    created->_08 = socket;
    created->_1C = fn_80338FD8();
    created->_88 = created->_1C;
    created->_64 = 0;
    created->_66 = 0;
    if (!fn_803488F8(&created->_44, socket->_3C)) {
        goto failed;
    }
    if (!fn_803488F8(&created->_50, socket->_38)) {
        goto failed;
    }
    created->_5C = fn_80335DB8(sizeof(Unk8034AD44), 64, NULL);
    if (created->_5C == NULL) {
        goto failed;
    }
    created->_60 = fn_80335DB8(sizeof(Unk8034CE0C), 64, NULL);
    if (created->_60 == NULL) {
        goto failed;
    }
    created->_98 = fn_80335DB8(sizeof(Unk80348F44Callback), 2, NULL);
    if (created->_98 == NULL) {
        goto failed;
    }
    created->_9C = fn_80335DB8(sizeof(Unk80348F44Callback), 2, NULL);
    if (created->_9C == NULL) {
        goto failed;
    }
    fn_803369D0(socket->_0C, &created);
    *connection = fn_8034D014(socket, address, port);
    if (*connection == NULL) {
        goto failed;
    }
    return UNK_8034D060_SUCCESS;

failed:
    if (created != NULL) {
        fn_80339338(created->_44.mData);
        fn_80339338(created->_50.mData);
        if (created->_5C != NULL) {
            fn_80335E54(created->_5C);
        }
        if (created->_60 != NULL) {
            fn_80335E54(created->_60);
        }
        if (created->_98 != NULL) {
            fn_80335E54(created->_98);
        }
        if (created->_9C != NULL) {
            fn_80335E54(created->_9C);
        }
        fn_80339338(created);
    }
    return UNK_8034D060_OUT_OF_MEMORY;
}

// TODO Name: takes a connection out of its socket, unless it is in use
void fn_8034D57C(Unk80349DB8 *connection) {
    if (connection->_14 || connection->_24 != 0) {
        return;
    }
    if (connection->_0C == UNK_80349DB8_CLOSED) {
        s32 count = fn_80335EE8(connection->_08->_10);
        for (s32 i = 0; i < count; i++) {
            if (connection == *(Unk80349DB8 **)fn_80335EF0(connection->_08->_10, i)) {
                fn_80336270(connection->_08->_10, i);
                return;
            }
        }
    } else {
        fn_80336A78(connection->_08->_0C, &connection);
    }
}

// TODO Name: sends a message from a socket to an address
BOOL fn_8034D648(Unk80349DE8 *socket, u32 address, u16 port, const void *message, s32 length) {
    SOSockAddrIn socketAddress;
    s32 error;

    fn_8034DDD4(&message, &length);
    if (socket->_40 != UNK_80349DE8_NO_ADDRESS) {
        if (!fn_80338894(socket->_00)) {
            return TRUE;
        }
    }
    memset(&socketAddress, 0, sizeof(socketAddress));
    socketAddress.family = SO_PF_INET;
    socketAddress.addr.addr = address;
    socketAddress.port = SOHtoNs(port);
    if (fn_80337E94(socket->_00, message, length, 0, &socketAddress, sizeof(socketAddress)) == -1) {
        error = fn_80337FA8(socket->_00);
        if (error == UNK_80337FA8_15) {
            if (!fn_8034BC4C(socket, address, port)) {
                return FALSE;
            }
        } else if (error == UNK_80337FA8_23) {
            if (!fn_8034BE64(socket, address, port, TRUE)) {
                return FALSE;
            }
        } else if (error == UNK_80337FA8_42 || error == UNK_80337FA8_6) {
            return TRUE;
        } else if (error != UNK_80337FA8_35) {
            fn_8034DABC(socket);
            return FALSE;
        }
    } else if (socket->_28 != NULL) {
        if (!fn_80349154(socket, fn_8034D014(socket, address, port), address, port, FALSE, message, length, TRUE)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: sends what is due on a connection, and takes it out of its socket when it is closed
BOOL fn_8034D864(void *element, void *param) {
    Unk80349DB8 *connection = *(Unk80349DB8 **)element;
    u32 time = *(u32 *)param;

    if (connection->_0C != UNK_80349DB8_CLOSED) {
        if (!fn_803496FC(connection, time)) {
            return FALSE;
        }
    }
    if (connection->_0C == UNK_80349DB8_CLOSED && !connection->_14 && connection->_24 == 0) {
        fn_8034D57C(connection);
    }
    return TRUE;
}

// TODO Name: calls fn_8034D864 for each connection until it returns FALSE
BOOL fn_8034D980(Unk80349DE8 *socket) {
    u32 time = fn_80338FD8();
    return fn_80336C28(socket->_0C, fn_8034D864, &time) == NULL;
}

// TODO Name: takes the closed connections out of a socket
void fn_8034D9CC(Unk80349DE8 *socket) {
    s32 i;

    for (i = fn_80335EE8(socket->_10) - 1; i >= 0; i--) {
        fn_8034D57C(*(Unk80349DB8 **)fn_80335EF0(socket->_10, i));
    }
}

// TODO Name: closes the connections of a socket after an error, reports it and frees the socket
void fn_8034DABC(Unk80349DE8 *socket) {
    if (socket->_18) {
        return;
    }
    socket->_18 = TRUE;
    fn_80349D70(socket);
    if (!fn_80348A9C(socket)) {
        return;
    }
    fn_8034D29C(socket);
}
