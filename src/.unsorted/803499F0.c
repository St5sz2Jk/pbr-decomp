#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

// TODO Name: opens a socket whose messages have nothing in front
Unk8034D060Result fn_803499F0(Unk80349DE8 **socket,
                              const char *ownAddress,
                              s32 sendBufferSize,
                              s32 receiveBufferSize,
                              Unk803499F0Callback callback) {
    return fn_8034D060(socket, ownAddress, sendBufferSize, receiveBufferSize, callback, 0);
}

// TODO Name: closes a socket and its connections
void fn_803499F8(Unk80349DE8 *socket) {
    fn_80336BBC(socket->_0C, fn_80349D64, NULL);
    fn_8034D29C(socket);
}

// TODO Name: calls fn_8034BF94, fn_8034D980 and fn_8034D9CC until one of them reports that the socket is gone
void fn_80349A3C(Unk80349DE8 *socket) {
    if (fn_8034BF94(socket) && fn_8034D980(socket)) {
        fn_8034D9CC(socket);
    }
}

// TODO Name: forwards to fn_8034D300
void fn_80349A88(Unk80349DE8 *socket, Unk80349A88Callback callback) {
    fn_8034D300(socket, callback);
}

// TODO Name: forwards to fn_80349498
BOOL fn_80349A8C(Unk80349DB8 *connection, const Unk80349A8C *callbacks) {
    return fn_80349498(connection, callbacks);
}

// TODO Name: forwards to fn_8034953C
void fn_80349A90(Unk80349DB8 *connection, const void *message, s32 length) {
    fn_8034953C(connection, message, length);
}

// TODO Name: starts a connection to an address. With wait, returns once it is open or closed
Unk8034D060Result fn_80349A94(Unk80349DE8 *socket,
                              Unk80349DB8 **connection,
                              const char *address,
                              const void *message,
                              s32 length,
                              u32 timeLimit,
                              const Unk80349A8C *callbacks,
                              BOOL wait) {
    Unk80349DB8 *created;
    u32 ip;
    u16 port;
    Unk8034D060Result result;
    BOOL isDone;

    if (!fn_8034DC30(address, &ip, &port) || ip == 0 || port == 0) {
        return UNK_8034D060_BAD_ADDRESS;
    }
    if ((SONtoHl(ip) & 0xE0000000) == 0xE0000000) {
        return UNK_8034D060_BAD_ADDRESS;
    }
    result = fn_8034931C(socket, &created, ip, port);
    if (result != UNK_8034D060_SUCCESS) {
        return result;
    }
    created->_20 = timeLimit;
    result = fn_803493C4(created, message, length, callbacks);
    if (result != UNK_8034D060_SUCCESS) {
        fn_8034D57C(created);
        return result;
    }
    if (!wait) {
        if (connection != NULL) {
            *connection = created;
        }
        return UNK_8034D060_SUCCESS;
    }
    created->_24++;
    do {
        fn_80349A3C(socket);
        isDone = created->_0C >= UNK_80349DB8_OPEN;
        if (!isDone) {
            fn_80339024(1);
        }
    } while (!isDone);
    created->_24--;
    if (created->_0C == UNK_80349DB8_OPEN) {
        *connection = created;
    }
    return created->_18;
}

// TODO Name: sends a message, or gives it to function 0 of the array at 0x98 when there is one
Unk8034D060Result fn_80349C3C(Unk80349DB8 *connection, const void *message, s32 length, BOOL numbered) {
    if (connection->_0C != UNK_80349DB8_OPEN) {
        return UNK_8034D060_NOT_OPEN;
    }
    fn_8034DDD4(&message, &length);
    if (numbered && connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength;
        memcpy(&dataLength, message, sizeof(dataLength));
        if (length != dataLength + connection->_08->_44) {
            return UNK_8034D060_BAD_LENGTH;
        }
    }
    if (fn_80335EE8(connection->_98) != 0) {
        fn_80348F44(connection, 0, message, length, numbered);
        return UNK_8034D060_SUCCESS;
    }
    if (!fn_8034CEC8(connection, message, length, numbered)) {
        return UNK_8034D060_SEND_FAILED;
    }
    return UNK_8034D060_SUCCESS;
}

// TODO Name: forwards to fn_8034CC6C
BOOL fn_80349D38(Unk80349DB8 *connection) {
    return fn_8034CC6C(connection);
}

// TODO Name: closes a connection without a message of type UNK_8034C1C4_END
void fn_80349D3C(Unk80349DB8 *connection) {
    fn_80349848(connection, TRUE);
}

// TODO Name: called by fn_80349D50 for each connection
void fn_80349D44(void *element, void *) {
    fn_80349848(*(Unk80349DB8 **)element, FALSE);
}

// TODO Name: sends a message of type UNK_8034C1C4_END to each connection of a socket
void fn_80349D50(Unk80349DE8 *socket) {
    fn_80336BBC(socket->_0C, fn_80349D44, NULL);
}

// TODO Name: called by fn_80349D70 and fn_803499F8 for each connection
void fn_80349D64(void *element, void *) {
    fn_80349848(*(Unk80349DB8 **)element, TRUE);
}

// TODO Name: closes each connection of a socket without a message of type UNK_8034C1C4_END
void fn_80349D70(Unk80349DE8 *socket) {
    fn_80336BBC(socket->_0C, fn_80349D64, NULL);
}

// TODO Name: state of a connection
Unk80349D84State fn_80349D84(const Unk80349DB8 *connection) {
    if (connection->_0C < UNK_80349DB8_OPEN) {
        return UNK_80349D84_STARTING;
    }
    if (connection->_0C == UNK_80349DB8_OPEN) {
        return UNK_80349D84_OPEN;
    }
    if (connection->_0C == UNK_80349DB8_CLOSING) {
        return UNK_80349D84_CLOSING;
    }
    return UNK_80349D84_CLOSED;
}

// TODO Name: IP address of the other side of a connection
u32 fn_80349DB8(const Unk80349DB8 *connection) {
    return connection->_00;
}

// TODO Name: port of a socket
u16 fn_80349DC0(const Unk80349DE8 *socket) {
    return socket->_08;
}

// TODO Name: free space of the buffer at 0x44 of a connection
s32 fn_80349DC8(const Unk80349DB8 *connection) {
    return connection->_44.mSize - connection->_44.mLength;
}

// TODO Name: free space of the buffer at 0x50 of a connection
s32 fn_80349DD8(const Unk80349DB8 *connection) {
    return connection->_50.mSize - connection->_50.mLength;
}

// TODO Name: number that fn_80337BC4 gave to a socket
s32 fn_80349DE8(const Unk80349DE8 *socket) {
    return socket->_00;
}

// TODO Name: sets the function that fn_80349250 calls
void fn_80349DF0(Unk80349DE8 *socket, Unk80349DF0Callback callback) {
    socket->_30 = callback;
}

// TODO Name: sets the data that fn_80349E00 returns
void fn_80349DF8(Unk80349DB8 *connection, Unk803231FC *data) {
    connection->_40 = data;
}

// TODO Name: data set by fn_80349DF8
Unk803231FC *fn_80349E00(const Unk80349DB8 *connection) {
    return connection->_40;
}
