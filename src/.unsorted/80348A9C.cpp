#include ".unsorted/802ED204.hpp"
#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <revolution/os.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <revolution/so/SOOption.h>

#include "common.hpp"

#define BUFFER_GROWTH 0x4000
#define RECEIVE_LIMIT 0x20000 // number of bytes after which fn_8033F854 stops reading
#define PEER_TIME_LIMIT 300   // seconds

#define SOCKET_ERROR -1

#define QUESTION_LENGTH 32

// Times in ms after which fn_803496FC sends something.
#define SENT_TIME_LIMIT 30000   // since the last message
#define AGAIN_TIME_LIMIT 1000   // since a message without an answer
#define RECEIVED_TIME_LIMIT 100 // since UNK_8034C1C4_RECEIVED is due

// Start of a message of fn_8034C1C4: lbl_8063E580, type, number of the message and next number that is expected.
#define MESSAGE_TYPE_OFFSET 2
#define MESSAGE_NUMBER_OFFSET 3
#define MESSAGE_NEXT_NUMBER_OFFSET 5
#define MESSAGE_SHORT_HEADER_SIZE 3 // of a message without a number
#define MESSAGE_HEADER_SIZE 7

#define LOCAL_ADDRESS 0x7F000001 // 127.0.0.1

#define LOCAL_TIME_LIMIT 2000  // time in ms during which servers of the local network are searched
#define ANSWER_TIME_LIMIT 2500 // time in ms that a server has to send its keys

#define MASTER_SERVER_PORT 27900
#define OWN_ADDRESS_COUNT 5
#define ALL_KEYS 0xFF        // in place of a number of keys
#define ANSWER_HEADER_SIZE 5 // bytes at the start of each packet of an answer
#define LAST_PART 7

#define ENCRYPTED_HEADER_SIZE 5     // type, 3, 0 and length
#define DIGEST_SIZE 16              // hash at the end of what is encrypted
#define SECOND_DIGEST_SIZE 20       // hash of fn_8033C430
#define HASHES_MESSAGE_SIZE 40      // message of type UNK_80352BB0_HASHES
#define ENCRYPTED_SIZE_LIMIT 0x3F01 // number of bytes of an element that are encrypted at once

// What follows the key in the two steps of each hash with a key.
#define HASH_PADDING_1 "666666666666666666666666666666666666666666666666"
#define HASH_PADDING_2                                                                                                 \
    "\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\"
#define HASH_PADDING_SIZE 48
#define SECOND_HASH_PADDING_SIZE 40

#define NATNEG_MESSAGE_SIZE 21
#define ADDRESS_TIME_LIMIT 10000 // ms

#define SHORT_WORD_COUNT 32 // number of words up to which big numbers are multiplied word by word

#define KEY_COUNT 154
#define CRC32_POLYNOMIAL 0xEDB88320
#define CRC8_POLYNOMIAL 0x07
// Version of the SBCM commands ("Got different version SBcommand."), also the value of the keys VER and dwc_mver.
#define SB_COMMAND_VERSION 3

#define HOST_COUNT 31
#define HOST_TRY_COUNT 15

#define LOGIN_USER_SIZE 83
#define SEARCH_BUFFER_SIZE 4096

// Address of a host that fn_803380D8 asked for.
// size: 0x14
struct Unk803380D8 {
    /* 0x00 */ SOHostEnt _00;
    /* 0x10 */ char *_10; // name of the host
};

// Element of the answer of SOGetInterfaceOpt.
// size: 0xC
struct Unk80610988 {
    /* 0x0 */ u32 _0; // IP address
    /* 0x4 */ u32 _4;
    /* 0x8 */ u32 _8;
};

extern "C" {

extern u8 lbl_8063E580[2]; // two bytes 0xFE that start the messages
extern s32 lbl_80640370;   // buffer that fn_8034DB4C used last
extern char lbl_80620C60[2][22];
extern Unk8034E5C0 *lbl_8063E5A8; // lbl_8044B608
extern Unk8034E5C0 lbl_8044B608;
extern char lbl_8044BFF8[];                 // characters that fn_80354A68 sends as they are
extern u32 lbl_80620C90[OWN_ADDRESS_COUNT]; // own IP addresses
extern char lbl_80620CA8[64];               // host in place of "%s.master.gs.nintendowifi.net". No code writes it
extern s32 lbl_80640378;                    // number of addresses in lbl_80620C90
extern const char *lbl_8044BB78[254];       // names of the keys
extern char lbl_80620CE8[256];
extern s32 lbl_8063E650;   // number of bytes to read at once when the speed is limited
extern s32 lbl_8063E654;   // time in ms between two reads when the speed is limited
extern u16 lbl_80640380;   // port to connect to with lbl_80640384
extern char *lbl_80640384; // host to connect to for all requests
extern s32 lbl_80640388;   // number of requests that were made
extern s32 lbl_8064038C;   // number of requests in use
extern s32 lbl_80640390;   // number of elements of lbl_80640394
extern Unk80351284 **lbl_80640394;
extern s32 lbl_80640398; // number of calls of fn_80353EC8 minus those of fn_80353F18
// Lengths for fn_803543A0. Its first call sets them all, for the elements of that call. In front of the first element,
// the "\r\n" of lbl_806403A4 and lbl_806403A8 is not sent, and lbl_806403AC makes up for it.
extern s32 lbl_806403A0; // of "--Qr4G823s23d---<<><><<<>--7d118e0536", or 12
extern s32 lbl_806403A4; // of what is always in front of the data of an element of type UNK_803542DC_TEXT
extern s32 lbl_806403A8; // the same, for UNK_803542DC_FILE and UNK_803542DC_2
extern s32 lbl_806403AC; // of what follows the last element, less that "\r\n"
extern s32 lbl_806403B0; // the same as lbl_806403A4, for UNK_803542DC_BUFFER
// 0 until fn_803394D4 ends. It stores 2 if bit 0 of the answer is set, else 3 if bit 1 is set, else 1. It also stores 1
// when it has no socket, or no answer 2000 ms after it sent its packet again.
extern s32 lbl_80640368;
extern const Unk80402560 lbl_80402560[1];
extern const u8 lbl_80402570[9];   // nine bytes that fn_80352BB0 expects in front of the key
extern s32 lbl_806403B8;           // last integer of the functions from fn_80357438 to fn_80357CAC, and of fn_803580A0
extern f64 lbl_806403C0;           // last floating-point number of the same functions
extern Unk80336828 **lbl_806403C8; // table for the functions that get none. No code writes it
extern Unk80359D64 *lbl_806403D0;  // object for the functions that get none. No code writes it
extern char *lbl_806403D4;         // received text
extern s32 lbl_806403D8;           // size of its memory, without the end
extern s32 lbl_806403DC;           // its length
extern s32 lbl_8063E6F0;           // socket for "gamestats.gs.nintendowifi.net", or -1
extern const char *lbl_8063E6F4;   // characters for changeText
extern char lbl_8044C318[16];      // "\0rojectAphex"; no code writes the first letter
extern Unk80335EE8 *lbl_806403E4;  // Unk80359C10
extern s32 lbl_806403E8;           // buffer that getText used last
extern char lbl_80620FE8[2][256];
extern char lbl_806211E8[2][22];
extern s32 lbl_806403F0;          // buffer that fn_8035A44C used last
extern u8 lbl_80621218[0x200];    // what fn_8035A5CC receives
extern const u8 lbl_8063E768[];   // six bytes that start the messages of the NAT negotiation
extern BOOL lbl_8064040C;         // whether the answer 1 came
extern BOOL lbl_80640408;         // whether the answer 2 came
extern BOOL lbl_80640404;         // whether the answer 3 came
extern BOOL lbl_80640400;         // whether the address 0 came
extern BOOL lbl_806403F8;         // whether the address 1 came
extern BOOL lbl_806403F4;         // whether the address 2 came
extern BOOL lbl_806403FC;         // whether the address 3 came
extern Unk80335EE8 *lbl_80640410; // Unk8035B548
extern Unk8035A8F4 lbl_80621418;
extern s32 lbl_8063E770;                 // socket for fn_8035B128, or -1. No code stores another value
extern s32 lbl_8063E774;                 // the same
extern Unk8035A8F4Kind lbl_8063E778;     // from lbl_80621418, UNK_8035A8F4_UNKNOWN at the start
extern Unk8035A8F4Ports lbl_80640424;    // from lbl_80621418
extern u32 lbl_80640428;                 // time at which fn_8035B128 starts to count. No code writes it
extern Unk8035B128Callback lbl_8064042C; // No code writes it
extern Unk80336828 *lbl_80640440;        // Unk8035F12C
extern Unk8035D660 *lbl_80640448;
extern char *lbl_80640450;        // host to connect to in place of "%s.ms%d.gs.nintendowifi.net"
extern Unk8035F028 *lbl_80640454; // list that fn_8035ED94 sorts
s32 fn_801C9584(void *data, u32 size, u32 count, FILE *stream);
void fn_801CA0F4(FILE *stream);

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

// TODO Name: removes the messages before a number from the buffer at 0x50
BOOL fn_80349E08(Unk80349DB8 *connection, u16 number) {
    s32 count = fn_80335EE8(connection->_60);
    if (count == 0) {
        return TRUE;
    }

    s32 i;
    for (i = 0; i < count; i++) {
        const Unk8034CE0C *message = (const Unk8034CE0C *)fn_80335EF0(connection->_60, i);
        if ((s16)(message->_8 - number) >= 0) {
            break;
        }
    }
    if (i == 0) {
        return TRUE;
    }
    while (i--) {
        fn_80336270(connection->_60, i);
    }

    count = fn_80335EE8(connection->_60);
    if (count == 0) {
        connection->_50.mLength = 0;
        return TRUE;
    }

    s32 start = ((Unk8034CE0C *)fn_80335EF0(connection->_60, 0))->mStart;
    for (i = 0; i < count; i++) {
        Unk8034CE0C *message = (Unk8034CE0C *)fn_80335EF0(connection->_60, i);
        message->mStart -= start;
    }
    fn_80348A30(&connection->_50, 0, start);
    return TRUE;
}

// Closes a connection. The function at 0x28 gets the result if this side started the connection and it was not open
// yet, and the function at 0x30 gets the reason if it was open.
static inline BOOL closeConnection(Unk80349DB8 *connection, Unk8034D060Result result, Unk80348DCCReason reason) {
    if (connection->_0C < UNK_80349DB8_OPEN) {
        if (connection->_10) {
            fn_803498F0(connection);
            if (!fn_80348C18(connection, result, NULL, 0)) {
                return FALSE;
            }
        } else {
            if (connection->_0C == UNK_80349DB8_UNDECIDED) {
                connection->_14 = TRUE;
            }
            fn_803498F0(connection);
        }
    } else if (connection->_0C != UNK_80349DB8_CLOSED) {
        fn_803498F0(connection);
        if (!fn_80348DCC(connection, reason)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Closes a connection because of a message that cannot be right.
static inline BOOL closeForMessage(Unk80349DB8 *connection) {
    return closeConnection(connection, UNK_8034D060_BAD_MESSAGE, UNK_80348DCC_BAD_MESSAGE) != FALSE;
}

// Sends the last message of the buffer at 0x50.
static inline BOOL sendLastMessage(Unk80349DB8 *connection) {
    const Unk8034CE0C *message = (const Unk8034CE0C *)fn_80335EF0(connection->_60, fn_80335EE8(connection->_60) - 1);

    if (!fn_803495A4(connection, connection->_50.mData + message->mStart, message->mLength)) {
        return FALSE;
    }
    connection->_90 = FALSE;
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_ANSWER.
static inline BOOL sendAnswer(Unk80349DB8 *connection, const u8 *answer, const void *data, s32 length) {
    BOOL overflow;

    if (!fn_8034C1C4(connection,
                     UNK_8034C1C4_ANSWER,
                     length + connection->_08->_44 + MESSAGE_HEADER_SIZE + QUESTION_LENGTH,
                     &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    fn_803489A4(&connection->_50, answer, QUESTION_LENGTH);
    fn_803489A4(&connection->_50, data, length);
    return sendLastMessage(connection) != FALSE;
}

// TODO Name: handles a message of type UNK_8034C1C4_QUESTION_AND_ANSWER
BOOL fn_80349F38(Unk80349DB8 *connection, const u8 *message, s32 length) {
    u8 answer[QUESTION_LENGTH];

    if (connection->_0C != UNK_80349DB8_STARTED_HERE) {
        return closeForMessage(connection);
    }
    if (length < QUESTION_LENGTH * 2) {
        return closeForMessage(connection);
    }
    if (!fn_80348834(message, connection->_68)) {
        return closeForMessage(connection);
    }
    fn_80348644(answer, message + QUESTION_LENGTH);
    if (!sendAnswer(connection, answer, connection->_38, connection->_3C)) {
        return FALSE;
    }
    if (connection->_38 != NULL) {
        fn_80339338(connection->_38);
        connection->_38 = NULL;
    }
    connection->_0C = UNK_80349DB8_ANSWER_SENT;
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_NO_CONNECTION. fn_8034B7F0 and fn_8034C1C4 have the same code.
static inline BOOL sendNoConnection(Unk80349DE8 *socket, u32 address, u16 port) {
    u8 message[5];
    s32 length = 0;

    if (socket->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength = 3;
        memcpy(message, &dataLength, 2);
        length = 2;
    }
    memcpy(message + length, lbl_8063E580, 2);
    length += 2;
    message[length++] = UNK_8034C1C4_NO_CONNECTION;
    return fn_8034D648(socket, address, port, message, length) != FALSE;
}

// Tells the other side that it has no connection here.
static inline BOOL sendClosed(Unk80349DB8 *connection) {
    return sendNoConnection(connection->_08, connection->_00, connection->_04);
}

// TODO Name: handles a message of type UNK_8034C1C4_ANSWER
BOOL fn_8034A26C(Unk80349DB8 *connection, u8 *message, s32 length) {
    s32 time;

    if (connection->_0C != UNK_80349DB8_QUESTION_SENT) {
        return closeForMessage(connection);
    }
    if (length < QUESTION_LENGTH) {
        return closeForMessage(connection);
    }
    if (!fn_80348834(message, connection->_68)) {
        return closeForMessage(connection);
    }
    if (connection->_08->_20 == NULL) {
        if (!sendClosed(connection)) {
            return FALSE;
        }
        fn_803498F0(connection);
        return TRUE;
    }
    connection->_0C = UNK_80349DB8_UNDECIDED;
    time = fn_80338FD8() - connection->_8C;
    message += QUESTION_LENGTH;
    length -= QUESTION_LENGTH;
    return fn_80348B30(connection->_08, connection, connection->_00, connection->_04, time, message, length) != FALSE;
}

// Handles a message of type UNK_8034C1C4_DATA.
static inline BOOL receiveData(Unk80349DB8 *connection, u8 *message, s32 length) {
    if (connection->_0C != UNK_80349DB8_OPEN && connection->_0C != UNK_80349DB8_CLOSING) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
    } else {
        if (fn_80335EE8(connection->_9C) != 0) {
            if (!fn_8034904C(connection, 0, message, length, TRUE)) {
                return FALSE;
            }
            return TRUE;
        }
        if (!fn_80348CF4(connection, message, length, TRUE)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_QUESTION_AND_ANSWER.
static inline BOOL sendQuestionAndAnswer(Unk80349DB8 *connection, const u8 *answer, const u8 *question) {
    BOOL overflow;

    if (!fn_8034C1C4(connection,
                     UNK_8034C1C4_QUESTION_AND_ANSWER,
                     connection->_08->_44 + MESSAGE_HEADER_SIZE + QUESTION_LENGTH * 2,
                     &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    fn_803489A4(&connection->_50, answer, QUESTION_LENGTH);
    fn_803489A4(&connection->_50, question, QUESTION_LENGTH);
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    connection->_8C = connection->_88;
    return TRUE;
}

// Handles a message of type UNK_8034C1C4_QUESTION.
static inline BOOL receiveQuestion(Unk80349DB8 *connection, const u8 *message, s32 length) {
    u8 answer[QUESTION_LENGTH];
    u8 question[QUESTION_LENGTH];

    if (connection->_0C != UNK_80349DB8_STARTED_BY_PEER) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    if (length < QUESTION_LENGTH) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    fn_80348644(answer, message);
    fn_80348534(question);
    fn_80348644(connection->_68, question);
    if (!sendQuestionAndAnswer(connection, answer, question)) {
        return FALSE;
    }
    connection->_0C = UNK_80349DB8_QUESTION_SENT;
    return TRUE;
}

// Handles a message of type UNK_8034C1C4_ACCEPT.
static inline BOOL receiveAccept(Unk80349DB8 *connection) {
    if (connection->_0C != UNK_80349DB8_ANSWER_SENT) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    connection->_0C = UNK_80349DB8_OPEN;
    return fn_80348C18(connection, UNK_8034D060_SUCCESS, NULL, 0) != FALSE;
}

// Handles a message of type UNK_8034C1C4_REFUSE.
static inline BOOL receiveRefuse(Unk80349DB8 *connection, u8 *message, s32 length) {
    if (connection->_0C != UNK_80349DB8_ANSWER_SENT) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    fn_803498F0(connection);
    if (!sendClosed(connection)) {
        return FALSE;
    }
    if (!fn_80348C18(connection, UNK_8034D060_REFUSED, message, length)) {
        return FALSE;
    }
    return TRUE;
}

// Closes a connection that the other side does not have or has no more.
static inline BOOL closeForPeer(Unk80349DB8 *connection) {
    bool isClosing = connection->_0C == UNK_80349DB8_CLOSING;
    return closeConnection(connection,
                           UNK_8034D060_REFUSED,
                           isClosing ? UNK_80348DCC_OWN_END : UNK_80348DCC_OTHER_END) != FALSE;
}

// Handles a message of type UNK_8034C1C4_END.
static inline BOOL receiveEnd(Unk80349DB8 *connection) {
    if (!sendClosed(connection)) {
        return FALSE;
    }
    return closeForPeer(connection);
}

// TODO Name: handles a message with the number that is expected
BOOL fn_8034A574(Unk80349DB8 *connection, s32 type, u8 *message, s32 length) {
    connection->_66++;
    if (type == UNK_8034C1C4_DATA) {
        if (!receiveData(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_QUESTION) {
        if (!receiveQuestion(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_QUESTION_AND_ANSWER) {
        if (!fn_80349F38(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_ANSWER) {
        if (!fn_8034A26C(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_ACCEPT) {
        if (!receiveAccept(connection)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_REFUSE) {
        if (!receiveRefuse(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_END) {
        if (!receiveEnd(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: compares the numbers of two elements of the array at 0x5C of a connection
int fn_8034AD30(const void *element0, const void *element1) {
    const Unk8034AD44 *message0 = (const Unk8034AD44 *)element0;
    const Unk8034AD44 *message1 = (const Unk8034AD44 *)element1;
    return (s16)(message0->_C - message1->_C);
}

// TODO Name: keeps a message that came too early, and asks for those that are missing before it. overflow tells whether
// there is no space for it
BOOL fn_8034AD44(Unk80349DB8 *connection, s32 type, u16 number, const u8 *message, s32 length, BOOL *overflow) {
    Unk8034AD44 newMessage;
    s32 count = fn_80335EE8(connection->_5C);

    for (s32 i = 0; i < count; i++) {
        const Unk8034AD44 *other = (const Unk8034AD44 *)fn_80335EF0(connection->_5C, i);
        if (other->_C == number) {
            *overflow = FALSE;
            return TRUE;
        }
        if ((s16)(other->_C - number) > 0) {
            break;
        }
    }
    if (fn_80348950(&connection->_44) < length) {
        *overflow = TRUE;
        return TRUE;
    }
    newMessage.mStart = connection->_44.mLength;
    newMessage.mLength = length;
    newMessage._8 = type;
    newMessage._C = number;
    fn_80336044(connection->_5C, &newMessage, fn_8034AD30);
    if (fn_80335EE8(connection->_5C) != count + 1) {
        *overflow = TRUE;
        return TRUE;
    }
    fn_803489A4(&connection->_44, message, length);
    if (count == 0) {
        if (!fn_8034CB78(connection, connection->_66, number - 1)) {
            return FALSE;
        }
    } else {
        const Unk8034AD44 *last = (const Unk8034AD44 *)fn_80335EF0(connection->_5C, count);
        if (last->_C == number) {
            const Unk8034AD44 *previous = (const Unk8034AD44 *)fn_80335EF0(connection->_5C, count - 1);
            if ((u16)(number - previous->_C) > 1) {
                if (!fn_8034CB78(connection, previous->_C + 1, number - 1)) {
                    return FALSE;
                }
            }
        }
    }
    *overflow = FALSE;
    return TRUE;
}

// Remembers that a message of type UNK_8034C1C4_RECEIVED is due.
static inline void setReceived(Unk80349DB8 *connection) {
    if (!connection->_90) {
        connection->_90 = TRUE;
        connection->_94 = fn_80338FD8();
    }
}

// Takes a message out of the buffer at 0x44.
static inline void removeKept(Unk80349DB8 *connection, const Unk8034AD44 *message, s32 index) {
    s32 start = message->mStart;
    s32 length = message->mLength;
    s32 end = 0; // end of the last message, not used
    s32 count;
    s32 i;

    fn_80336270(connection->_5C, index);
    count = fn_80335EE8(connection->_5C);
    for (i = 0; i < count; i++) {
        Unk8034AD44 *other = (Unk8034AD44 *)fn_80335EF0(connection->_5C, i);
        if (other->mStart > start) {
            other->mStart -= length;
            s32 otherEnd = other->mStart + other->mLength;
            end = end > otherEnd ? end : otherEnd;
        }
    }
    fn_80348A30(&connection->_44, start, length);
}

// Handles the messages that came too early and whose number is now expected.
static inline BOOL receiveKept(Unk80349DB8 *connection) {
    s32 i;

restart:
    for (i = fn_80335EE8(connection->_5C) - 1; i >= 0; i--) {
        const Unk8034AD44 *message = (const Unk8034AD44 *)fn_80335EF0(connection->_5C, i);
        if (message->_C == connection->_66) {
            if (!fn_8034A574(connection, message->_8, connection->_44.mData + message->mStart, message->mLength)) {
                return FALSE;
            }
            removeKept(connection, message, i);
            goto restart;
        }
    }
    return TRUE;
}

// Closes a connection because a buffer has no space for a message.
static inline BOOL closeForSpace(Unk80349DB8 *connection) {
    if (!sendClosed(connection)) {
        return FALSE;
    }
    return closeConnection(connection, UNK_8034D060_OUT_OF_MEMORY, UNK_80348DCC_NO_SPACE);
}

// Reads a 16-bit value, high byte first.
static inline u16 readShort(const u8 *data) {
    return (data[0] << 8) | data[1];
}

// TODO Name: handles a message with a number
BOOL fn_8034AEF0(Unk80349DB8 *connection, s32 type, u8 *message, s32 length) {
    s32 headerSize = connection->_08->_44 + MESSAGE_HEADER_SIZE;
    s32 dataLength;
    u8 *data;
    u16 number;
    u16 nextNumber;
    BOOL overflow;

    if (length < headerSize) {
        return closeForMessage(connection);
    }
    number = readShort(message + connection->_08->_44 + MESSAGE_NUMBER_OFFSET);
    nextNumber = readShort(message + connection->_08->_44 + MESSAGE_NEXT_NUMBER_OFFSET);
    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT && type == UNK_8034C1C4_DATA) {
        // The length is put again before the data, over the next number.
        message[connection->_08->_44 + MESSAGE_NEXT_NUMBER_OFFSET] = message[0];
        s32 to = connection->_08->_44 + MESSAGE_NEXT_NUMBER_OFFSET + 1;
        message[to] = message[1];
        data = message + (headerSize - connection->_08->_44);
        dataLength = length - (headerSize - connection->_08->_44);
    } else {
        data = message + headerSize;
        dataLength = length - headerSize;
    }
    if (!fn_80349E08(connection, nextNumber)) {
        return FALSE;
    }
    if (number == connection->_66) {
        setReceived(connection);
        if (!fn_8034A574(connection, type, data, dataLength)) {
            return FALSE;
        }
        if (!receiveKept(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    if ((s16)(number - connection->_66) < 0) {
        setReceived(connection);
        return TRUE;
    }
    if (!fn_8034AD44(connection, type, number, data, dataLength, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        if (!closeForSpace(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Handles a message of type UNK_8034C1C4_RECEIVED.
static inline BOOL receiveReceived(Unk80349DB8 *connection, const u8 *data, s32 length) {
    if (length != 2) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    return fn_80349E08(connection, readShort(data)) != FALSE;
}

// Handles a message of type UNK_8034C1C4_TIME_BACK.
static inline BOOL receiveTime(Unk80349DB8 *connection, const u8 *data, s32 length) {
    u32 time;

    if (connection->_28._C == NULL) {
        return TRUE;
    }
    if (length != 4 + sizeof(time)) {
        return TRUE;
    }
    if (memcmp(data, "time", 4) != 0) {
        return TRUE;
    }
    memcpy(&time, data + 4, sizeof(time));
    return fn_80348E88(connection, fn_80338FD8() - time) != FALSE;
}

// Handles a message of type UNK_8034C1C4_NO_CONNECTION.
static inline BOOL receiveNoConnection(Unk80349DB8 *connection) {
    if (connection->_0C == UNK_80349DB8_CLOSED) {
        return TRUE;
    }
    return closeForPeer(connection);
}

// TODO Name: handles a message without a number
BOOL fn_8034B528(Unk80349DB8 *connection, s32 type, u8 *message, s32 length) {
    u8 *data = message + (connection->_08->_44 + MESSAGE_SHORT_HEADER_SIZE);
    s32 dataLength = length - (connection->_08->_44 + MESSAGE_SHORT_HEADER_SIZE);

    if (type == UNK_8034C1C4_RECEIVED) {
        if (!receiveReceived(connection, data, dataLength)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_MISSING) {
        if (!fn_8034B340(connection, data, dataLength)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_TIME) {
        message[MESSAGE_TYPE_OFFSET] = UNK_8034C1C4_TIME_BACK;
        if (!fn_803495A4(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_TIME_BACK) {
        if (!receiveTime(connection, data, dataLength)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_NO_CONNECTION) {
        if (!receiveNoConnection(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Handles a message that does not start with lbl_8063E580.
static inline BOOL receivePlain(Unk80349DB8 *connection, u8 *message, s32 length) {
    if (connection->_0C != UNK_80349DB8_OPEN && connection->_0C != UNK_80349DB8_CLOSING) {
        return TRUE;
    }
    if (fn_80335EE8(connection->_9C) != 0) {
        if (!fn_8034904C(connection, 0, message, length, FALSE)) {
            return FALSE;
        }
        return TRUE;
    }
    return fn_80348CF4(connection, message, length, FALSE) != FALSE;
}

// TODO Name: handles what a socket received from an address
BOOL fn_8034B7F0(Unk80349DE8 *socket, u8 *message, s32 length, u32 address, u16 port) {
    Unk80349DB8 *connection;
    BOOL hasHeader;
    s32 headerLength;
    BOOL handled;
    s32 type;
    u8 *header;

    header = message + socket->_44;
    headerLength = length - socket->_44;
    connection = fn_8034D014(socket, address, port);
    if (socket->_2C != NULL) {
        if (!fn_80349154(socket, connection, address, port, FALSE, message, length, FALSE)) {
            return FALSE;
        }
    }
    hasHeader = headerLength > 2 && memcmp(header, lbl_8063E580, 2) == 0;
    if (connection == NULL) {
        if (!fn_80349250(socket, address, port, message, length, &handled)) {
            return FALSE;
        }
        if (handled) {
            return TRUE;
        }
        if (!hasHeader || header[MESSAGE_TYPE_OFFSET] != UNK_8034C1C4_QUESTION) {
            if (!hasHeader || header[MESSAGE_TYPE_OFFSET] != UNK_8034C1C4_NO_CONNECTION) {
                if (!sendNoConnection(socket, address, port)) {
                    return FALSE;
                }
            }
            return TRUE;
        }
        if (socket->_20 == NULL) {
            return TRUE;
        }
        Unk8034D060Result result = fn_80349370(socket, &connection, address, port);
        if (result != UNK_8034D060_SUCCESS) {
            if (result != UNK_8034D060_EXISTS) {
                if (!sendNoConnection(socket, address, port)) {
                    return FALSE;
                }
            }
            return TRUE;
        }
    }
    if (connection->_0C == UNK_80349DB8_CLOSED) {
        if (!hasHeader || header[MESSAGE_TYPE_OFFSET] != UNK_8034C1C4_NO_CONNECTION) {
            if (!sendClosed(connection)) {
                return FALSE;
            }
        }
        return TRUE;
    }
    if (hasHeader && headerLength >= 4 && memcmp(header + 2, lbl_8063E580, 2) == 0) {
        hasHeader = FALSE;
        length -= 2;
        message[3] = message[1];
        message[2] = message[0];
        message = header;
        header += socket->_44;
    }
    if (!hasHeader) {
        return receivePlain(connection, message, length) != FALSE;
    }
    type = header[MESSAGE_TYPE_OFFSET];
    if (type < UNK_8034C1C4_NUMBERED_COUNT) {
        return fn_8034AEF0(connection, type, message, length) != FALSE;
    }
    return fn_8034B528(connection, type, message, length) != FALSE;
}

// TODO Name: closes the connection to an address after error -15 of the socket. In state UNK_80349DB8_STARTED_HERE, it
// is closed only if its time limit is over
BOOL fn_8034BC4C(Unk80349DE8 *socket, u32 address, u16 port) {
    Unk80349DB8 *connection = fn_8034D014(socket, address, port);

    if (socket->_2C != NULL) {
        if (!fn_80349154(socket, connection, address, port, TRUE, NULL, 0, FALSE)) {
            return FALSE;
        }
    }
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_0C == UNK_80349DB8_STARTED_HERE) {
        if (connection->_20 == 0 || fn_80338FD8() - connection->_1C < connection->_20) {
            return TRUE;
        }
        if (!closeConnection(connection, UNK_8034D060_NO_ANSWER, UNK_80348DCC_OTHER_END)) {
            return FALSE;
        }
    } else {
        if (!closeConnection(connection, UNK_8034D060_REFUSED, UNK_80348DCC_OTHER_END)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: closes the connection to an address after error -23 of the socket
BOOL fn_8034BE64(Unk80349DE8 *socket, u32 address, u16 port, BOOL sent) {
    Unk80349DB8 *connection = fn_8034D014(socket, address, port);

    if (socket->_2C != NULL) {
        if (!fn_80349154(socket, connection, address, port, TRUE, NULL, 0, sent)) {
            return FALSE;
        }
    }
    if (connection == NULL) {
        return TRUE;
    }
    return closeConnection(connection, UNK_8034D060_NO_ANSWER, UNK_80348DCC_OTHER_END) != FALSE;
}

// Adds a message to the array at 0x60.
static inline BOOL addMessage(Unk80349DB8 *connection, s32 length) {
    u16 number = connection->_64;
    Unk8034CE0C message;
    s32 count;

    memset(&message, 0, sizeof(message));
    message.mStart = connection->_50.mLength;
    message.mLength = length;
    message._8 = number;
    message._C = fn_80338FD8();
    count = fn_80335EE8(connection->_60);
    fn_80335F20(connection->_60, &message);
    return fn_80335EE8(connection->_60) == count + 1;
}

// TODO Name: puts the start of a message with a number in the buffer at 0x50. overflow tells whether there is no space
// for the message; the connection is then closed
BOOL fn_8034C1C4(Unk80349DB8 *connection, s32 type, s32 length, BOOL *overflow) {
    u16 dataLength = length - connection->_08->_44;

    if (fn_80348950(&connection->_50) < length) {
        if (!closeForSpace(connection)) {
            return FALSE;
        }
        *overflow = TRUE;
        return TRUE;
    }
    if (!addMessage(connection, length)) {
        if (!closeForSpace(connection)) {
            return FALSE;
        }
        *overflow = TRUE;
        return TRUE;
    }
    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        fn_803489A4(&connection->_50, &dataLength, connection->_08->_44);
    }
    fn_803489A4(&connection->_50, lbl_8063E580, 2);
    fn_80348960(&connection->_50, type);
    fn_80348978(&connection->_50, connection->_64++);
    fn_80348978(&connection->_50, connection->_66);
    *overflow = FALSE;
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_QUESTION
BOOL fn_8034C558(Unk80349DB8 *connection, const char *question) {
    BOOL overflow;

    if (!fn_8034C1C4(connection,
                     UNK_8034C1C4_QUESTION,
                     connection->_08->_44 + MESSAGE_HEADER_SIZE + QUESTION_LENGTH,
                     &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    fn_803489A4(&connection->_50, question, QUESTION_LENGTH);
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_ACCEPT
BOOL fn_8034C63C(Unk80349DB8 *connection) {
    BOOL overflow;

    if (!fn_8034C1C4(connection, UNK_8034C1C4_ACCEPT, connection->_08->_44 + MESSAGE_HEADER_SIZE, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_REFUSE
BOOL fn_8034C704(Unk80349DB8 *connection, const void *message, s32 length) {
    BOOL overflow;

    if (!fn_8034C1C4(connection, UNK_8034C1C4_REFUSE, length + connection->_08->_44 + MESSAGE_HEADER_SIZE, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    fn_803489A4(&connection->_50, message, length);
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_END
BOOL fn_8034C7F8(Unk80349DB8 *connection) {
    BOOL overflow;

    if (!fn_8034C1C4(connection, UNK_8034C1C4_END, connection->_08->_44 + MESSAGE_HEADER_SIZE, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_EMPTY
BOOL fn_8034C8C0(Unk80349DB8 *connection) {
    BOOL overflow;

    if (!fn_8034C1C4(connection, UNK_8034C1C4_EMPTY, connection->_08->_44 + MESSAGE_HEADER_SIZE, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message without a header. When it starts with lbl_8063E580, these bytes are sent twice
BOOL fn_8034C988(Unk80349DB8 *connection, const void *message, s32 length) {
    if (length < 2 || memcmp((const u8 *)message + connection->_08->_44, lbl_8063E580, 2) != 0) {
        if (!fn_803495A4(connection, message, length)) {
            return FALSE;
        }
        return TRUE;
    }

    s32 escapedLength = length + 2;
    if (fn_80348950(&connection->_50) < escapedLength) {
        return TRUE;
    }
    u8 *start = connection->_50.mData + connection->_50.mLength;
    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        fn_803489A4(&connection->_50, message, 2);
    }
    fn_803489A4(&connection->_50, lbl_8063E580, 2);
    fn_803489A4(&connection->_50, (const u8 *)message + connection->_08->_44, length - connection->_08->_44);
    if (!fn_803495A4(connection, start, escapedLength)) {
        return FALSE;
    }
    fn_80348A30(&connection->_50, -1, escapedLength);
    return TRUE;
}

// Writes a 16-bit value, high byte first.
static inline void writeShort(u8 *buffer, s32 position, u16 value) {
    buffer[position++] = (value >> 8) & 0xFF;
    buffer[position] = value;
}

// TODO Name: sends a message of type UNK_8034C1C4_RECEIVED
BOOL fn_8034CAB4(Unk80349DB8 *connection) {
    u8 message[7];
    s32 length = 0;

    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength = 5;
        memcpy(message, &dataLength, 2);
        length = 2;
    }
    memcpy(message + length, lbl_8063E580, 2);
    length += 2;
    message[length++] = UNK_8034C1C4_RECEIVED;
    writeShort(message, length, connection->_66);
    length += 2;
    if (!fn_803495A4(connection, message, length)) {
        return FALSE;
    }
    connection->_90 = FALSE;
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_MISSING
BOOL fn_8034CB78(Unk80349DB8 *connection, u16 first, u16 last) {
    u8 message[9];
    s32 length = 0;

    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength = 7;
        memcpy(message, &dataLength, 2);
        length = 2;
    }
    memcpy(message + length, lbl_8063E580, 2);
    length += 2;
    message[length++] = UNK_8034C1C4_MISSING;
    writeShort(message, length, first);
    length += 2;
    if (first != last) {
        writeShort(message, length, last);
        length += 2;
    }
    if (!fn_803495A4(connection, message, length)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_TIME
BOOL fn_8034CC6C(Unk80349DB8 *connection) {
    u8 message[13];
    s32 length = 0;

    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength = 11;
        memcpy(message, &dataLength, 2);
        length = 2;
    }
    memcpy(message + length, lbl_8063E580, 2);
    length += 2;
    message[length++] = UNK_8034C1C4_TIME;
    memcpy(message + length, "time", 4);
    length += 4;
    u32 time = fn_80338FD8();
    memcpy(message + length, &time, 4);
    length += 4;
    if (!fn_803495A4(connection, message, length)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_NO_CONNECTION
BOOL fn_8034CD54(Unk80349DB8 *connection) {
    return sendNoConnection(connection->_08, connection->_00, connection->_04);
}

// TODO Name: sends a message of the buffer at 0x50 again
BOOL fn_8034CE0C(Unk80349DB8 *connection, Unk8034CE0C *message) {
    writeShort(connection->_50.mData,
               message->mStart + connection->_08->_44 + MESSAGE_NEXT_NUMBER_OFFSET,
               connection->_66);
    if (!fn_803495A4(connection, connection->_50.mData + message->mStart, message->mLength)) {
        return FALSE;
    }
    message->_C = connection->_88;
    s32 position = message->mStart + connection->_08->_44 + MESSAGE_TYPE_OFFSET;
    s32 type = connection->_50.mData[position];
    if (type == UNK_8034C1C4_QUESTION_AND_ANSWER) {
        connection->_8C = connection->_88;
    }
    return TRUE;
}

// TODO Name: sends a message, with a header when numbered is TRUE
BOOL fn_8034CEC8(Unk80349DB8 *connection, const void *message, s32 length, BOOL numbered) {
    if (numbered) {
        BOOL overflow;

        if (!fn_8034C1C4(connection, UNK_8034C1C4_DATA, length + MESSAGE_HEADER_SIZE, &overflow)) {
            return FALSE;
        }
        if (overflow) {
            return TRUE;
        }
        fn_803489A4(&connection->_50, message, length);
        return sendLastMessage(connection) != FALSE;
    }
    return fn_8034C988(connection, message, length);
}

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

// TODO Name: calls fn_8034D864 for each connection until it returns FALSE
BOOL fn_8034D980(Unk80349DE8 *socket) {
    u32 time = fn_80338FD8();
    return fn_80336C28(socket->_0C, fn_8034D864, &time) == NULL;
}

// TODO Name: writes an IP address and a port, in one of two buffers when string is NULL
const char *fn_8034DB4C(u32 address, u16 port, char *string) {
    char *result;

    if (string != NULL) {
        result = string;
    } else {
        lbl_80640370 ^= 1;
        result = lbl_80620C60[lbl_80640370];
    }
    if (address != 0) {
        SOInAddr networkAddress;
        networkAddress.addr = address;
        if (port != 0) {
            sprintf(result, "%s:%d", SOInetNtoA(networkAddress), port);
        } else {
            sprintf(result, "%s", SOInetNtoA(networkAddress));
        }
    } else if (port != 0) {
        sprintf(result, ":%d", port);
    } else {
        result[0] = '\0';
    }
    return result;
}

// TODO Name: reads an IP address or host name and a port, both optional
BOOL fn_8034DC30(const char *string, u32 *address, u16 *port) {
    char host[256 + 1];
    u32 hostAddress = 0;
    u16 hostPort;

    if (string == NULL || string[0] == '\0') {
        hostAddress = 0;
        hostPort = 0;
    } else {
        const char *colon = strchr(string, ':');
        if (colon == NULL) {
            hostPort = 0;
        } else {
            if (colon == string) {
                string = NULL;
                hostAddress = 0;
            } else {
                s32 length = colon - string;
                memcpy(host, string, length);
                host[length] = '\0';
                string = host;
            }
            for (const char *digit = colon + 1; *digit != '\0'; digit++) {
                if (!isdigit(*digit)) {
                    return FALSE;
                }
            }
            s32 number = atoi(colon + 1);
            if (number < 0 || number > 0xFFFF) {
                return FALSE;
            }
            hostPort = number;
        }
        if (string != NULL) {
            hostAddress = fn_80337F70(string);
            if (hostAddress == 0xFFFFFFFF) {
                SOHostEnt *entry = fn_803380D8(string);
                if (entry == NULL) {
                    return FALSE;
                }
                hostAddress = ((const SOInAddr *)entry->addrList[0])->addr;
            }
        }
    }
    if (address != NULL) {
        *address = hostAddress;
    }
    if (port != NULL) {
        *port = hostPort;
    }
    return TRUE;
}

// TODO Name: replaces NULL with an empty message, and the length -1 with the size of the string
void fn_8034DDD4(const void **message, s32 *length) {
    if (*message == NULL) {
        *message = "";
        *length = 0;
    } else if (*length == -1) {
        *length = strlen((const char *)*message) + 1;
    }
}

// TODO Name: starts to report a server on a socket that is already open
Unk8034DE38Result fn_8034DE38(Unk8034E5C0 **result,
                              s32 socket,
                              s32 port,
                              const char *gameName,
                              const char *key,
                              BOOL reported,
                              BOOL arg6,
                              Unk8034DE38KeyCallback keyCallback,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback1,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback2,
                              Unk8034DE38KeyListCallback keyListCallback,
                              Unk8034DE38CountCallback countCallback,
                              Unk8034DE38ErrorCallback errorCallback,
                              void *param) {
    char host[64];
    Unk8034E5C0 *server;
    SOHostEnt *entry;
    BOOL found;
    s32 i;

    if (result == NULL) {
        server = &lbl_8044B608;
    } else {
        server = (Unk8034E5C0 *)fn_80339314(sizeof(*server));
        *result = server;
    }
    srand(fn_80338FD8());
    strcpy(server->_004, gameName);
    strcpy(server->_044, key);
    server->_0C0 = port;
    server->_0AC = 0;
    server->_0B0 = 0;
    server->_000 = socket;
    server->_0B8 = 1;
    server->_10C = param;
    server->_088 = keyCallback;
    server->_08C = indexedKeyCallback1;
    server->_090 = indexedKeyCallback2;
    server->_094 = keyListCallback;
    server->_098 = countCallback;
    server->_09C = errorCallback;
    server->_0A0 = NULL;
    server->_0A4 = NULL;
    server->_0D4 = NULL;
    server->_0BC = reported;
    server->_0C4 = FALSE;
    server->_0C8 = arg6;
    server->_104 = 0;
    server->_108 = 0;
    server->_0A8 = NULL;
    server->_0B4 = FALSE;
    server->_110 = 0;
    for (i = 0; i < (s32)ARRAY_LENGTH(server->_084); i++) {
        server->_084[i] = rand() % 255;
    }
    for (i = 0; i < (s32)ARRAY_LENGTH(server->_0D8); i++) {
        server->_0D8[i] = -1;
    }
    server->_100 = 0;
    memset(server->_114, 0, sizeof(server->_114));
    entry = fn_803388DC();
    if (entry != NULL) {
        for (lbl_80640378 = 0; lbl_80640378 < OWN_ADDRESS_COUNT; lbl_80640378++) {
            if (entry->addrList[lbl_80640378] == NULL) {
                break;
            }
            memcpy(&lbl_80620C90[lbl_80640378], entry->addrList[lbl_80640378], sizeof(lbl_80620C90[0]));
        }
    }
    if (reported) {
        BOOL hasHost = lbl_80620CA8[0];
        if (!hasHost) {
            sprintf(host, "%s.master.gs.nintendowifi.net", gameName);
        }
        found = fn_8034E84C(hasHost ? lbl_80620CA8 : host, MASTER_SERVER_PORT, &server->_0CC, NULL);
        if (found == TRUE) {
            SOInetNtoA(server->_0CC.addr); // the text is not used
        }
    } else {
        found = TRUE;
    }
    return found ? UNK_8034DE38_SUCCESS : UNK_8034DE38_NO_HOST;
}

// TODO Name: opens a socket on the first free port of a range of 100
Unk8034DE38Result fn_8034E0A8(s32 *socket, const char *ownAddress, s32 *port) {
    s32 newSocket;
    s32 endPort;
    s32 result = 0;
    s32 newPort = *port;
    SOSockAddrIn address;

    fn_80338FD0();
    newSocket = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    if (newSocket == -1) {
        return UNK_8034DE38_NO_SOCKET;
    }
    endPort = newPort + 100;
    for (; newPort < endPort; newPort++) {
        fn_8034E84C(ownAddress, newPort, &address, NULL);
        if (address.addr.addr == SOHtoNl(LOCAL_ADDRESS)) {
            address.addr.addr = 0;
        }
        result = fn_80337C64(newSocket, &address, sizeof(address));
        if (result == 0) {
            break;
        }
    }
    if (result != 0) {
        return UNK_8034DE38_SOCKET_ERROR;
    }
    if (newPort == 0) {
        s32 length = sizeof(address);
        if (fn_80337F14(newSocket, &address, &length) != 0) {
            return UNK_8034DE38_SOCKET_ERROR;
        }
        newPort = SONtoHs(address.port);
    }
    *socket = newSocket;
    *port = newPort;
    return UNK_8034DE38_SUCCESS;
}

// TODO Name: starts to report a server on a new socket
Unk8034DE38Result fn_8034E1CC(Unk8034E5C0 **result,
                              const char *ownAddress,
                              s32 port,
                              const char *gameName,
                              const char *key,
                              BOOL reported,
                              BOOL arg6,
                              Unk8034DE38KeyCallback keyCallback,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback1,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback2,
                              Unk8034DE38KeyListCallback keyListCallback,
                              Unk8034DE38CountCallback countCallback,
                              Unk8034DE38ErrorCallback errorCallback,
                              void *param) {
    s32 socket;
    Unk8034DE38Result error = fn_8034E0A8(&socket, ownAddress, &port);
    if (error != UNK_8034DE38_SUCCESS) {
        fn_80338FD4();
        return error;
    }
    error = fn_8034DE38(result,
                        socket,
                        port,
                        gameName,
                        key,
                        reported,
                        arg6,
                        keyCallback,
                        indexedKeyCallback1,
                        indexedKeyCallback2,
                        keyListCallback,
                        countCallback,
                        errorCallback,
                        param);
    if (result == NULL) {
        result = &lbl_8063E5A8;
    }
    (*result)->_0C4 = TRUE;
    return error;
}

// TODO Name: sets the function at 0xA0
void fn_8034E2A4(Unk8034E5C0 *server, Unk8034E2A4Callback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A0 = callback;
}

// TODO Name: sets the function at 0xA4
void fn_8034E2B8(Unk8034E5C0 *server, Unk8034E2B8Callback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A4 = callback;
}

// TODO Name: sets the function at 0xA8
void fn_8034E2CC(Unk8034E5C0 *server, Unk8034E2CCCallback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A8 = callback;
}

// TODO Name: reports to the master server, reads the socket and frees the old elements at 0x114
void fn_8034E2E0(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (server->_0BC) {
        fn_8034E4AC(server);
    }
    fn_8034E3F8(server);

    s32 i = 0;
    u32 now = fn_80338FD8();
    for (; i < 40; i++) {
        if (server->_114[i]._0.addr.addr != 0 && now - server->_114[i]._C > 4000) {
            server->_114[i]._0.addr.addr = 0;
        }
    }
}

// TODO Name: gives each message of the socket to fn_8034F81C
void fn_8034E3F8(Unk8034E5C0 *server) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);

    if (!server->_0C4) {
        return;
    }
    while (fn_8033884C(server->_000)) {
        s32 length = fn_80337E04(server->_000, lbl_80620CE8, sizeof(lbl_80620CE8) - 1, 0, &address, &addressLength);
        if (length != -1) {
            lbl_80620CE8[length] = '\0';
            fn_8034F81C(server, lbl_80620CE8, length, &address);
        }
    }
}

// TODO Name: reports to the master server when it is time to
void fn_8034E4AC(Unk8034E5C0 *server) {
    u32 now = fn_80338FD8();

    if (server->_000 == -1) {
        return;
    }
    if (server->_0B8 > 0 && now - server->_0AC > 10000) {
        if (server->_0B8 >= 4) {
            server->_0B8 = 0;
            server->_09C(5, "No challenge value was received from the master server.", server->_10C);
            return;
        }
        fn_8035008C(server, UNK_8035008C_START);
        server->_0B8++;
    } else if (server->_0B4 && now - server->_0AC > 10000) {
        fn_8035008C(server, UNK_8035008C_CHANGE);
    } else if (now - server->_0AC > 60000 || server->_0AC == 0 || now < server->_0AC) {
        fn_8035008C(server, UNK_8035008C_AGAIN);
    }
    if (fn_80338FD8() - server->_0B0 > 20000) {
        fn_80350018(server);
    }
}

// TODO Name: reports a change, 10 seconds after the last report at the earliest
void fn_8034E5C0(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (!server->_0BC) {
        return;
    }
    if (fn_80338FD8() - server->_0AC < 10000) {
        server->_0B4 = TRUE;
        return;
    }
    fn_8035008C(server, UNK_8035008C_CHANGE);
    server->_0B4 = FALSE;
}

// TODO Name: makes a last report, and closes the socket if it is its own
void fn_8034E634(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (server->_0BC) {
        fn_8035008C(server, UNK_8035008C_END);
    }
    if (server->_000 != -1 && server->_0C4) {
        fn_80337BFC(server->_000);
    }
    server->_000 = -1;
    server->_0AC = 0;
    if (server->_0C4) {
        fn_80338FD4();
    }
    if (server != &lbl_8044B608) {
        fn_80339338(server);
    }
}

// TODO Name: adds the number of a key to a list
BOOL fn_8034E6D4(Unk8034E6D4 *keys, s32 key) {
    if (keys->mLength >= 254) {
        return FALSE;
    }
    if (key < 1 || key > 254) {
        return FALSE;
    }
    keys->mData[keys->mLength++] = key;
    return TRUE;
}

// Adds a text to a message, cut if it is too long.
static inline BOOL addText(Unk8034E714 *message, const char *text) {
    s32 length = strlen(text) + 1;
    if (length > (s32)(sizeof(message->mData) - message->mLength)) {
        length = sizeof(message->mData) - message->mLength;
    }
    if (length <= 0) {
        return FALSE;
    }
    memcpy(message->mData + message->mLength, text, length);
    message->mLength += length;
    message->mData[message->mLength - 1] = '\0';
    return TRUE;
}

// TODO Name: adds a number to a message, as text
BOOL fn_8034E714(Unk8034E714 *message, s32 value) {
    char text[20];
    sprintf(text, "%d", value);
    return addText(message, text);
}

// TODO Name: adds a text to a message
BOOL fn_8034E7B4(Unk8034E714 *message, const char *text) {
    return addText(message, text);
}

// TODO Name: makes an address from an IP address or the name of a host
BOOL fn_8034E84C(const char *host, s32 port, SOSockAddrIn *address, SOHostEnt **hostEntry) {
    SOHostEnt *entry = NULL;

    address->family = SO_PF_INET;
    address->port = SOHtoNs(port);
    if (host == NULL) {
        address->addr.addr = 0;
    } else {
        address->addr.addr = fn_80337F70(host);
    }
    if (address->addr.addr == 0xFFFFFFFF && strcmp(host, "255.255.255.255") != 0) {
        entry = fn_803380D8(host);
        if (entry == NULL) {
            return FALSE;
        }
        address->addr.addr = ((const SOInAddr *)entry->addrList[0])->addr;
    }
    if (hostEntry != NULL) {
        *hostEntry = entry;
    }
    return TRUE;
}

// Returns the character of 6 bits in the alphabet A-Z, a-z, 0-9, + and /.
static inline u8 encode(u8 value) {
    if (value < 26) {
        return value + 'A';
    }
    if (value < 52) {
        return value - 26 + 'a';
    }
    if (value < 62) {
        return value - 52 + '0';
    }
    if (value == 62) {
        return '+';
    }
    if (value == 63) {
        return '/';
    }
    return 0;
}

// TODO Name: writes data in base 64. Zeros complete the last three bytes, and no '=' marks them
void fn_8034E930(const u8 *data, s32 length, char *text) {
    s32 i = 0;
    s32 j;
    u8 in[3];
    u8 out[4];
    while (i < length) {
        for (j = 0; j < 3; j++, i++) {
            if (i < length) {
                in[j] = *data++;
            } else {
                in[j] = 0;
            }
        }
        out[0] = in[0] >> 2;
        out[1] = ((in[0] & 0x03) << 4) + (in[1] >> 4);
        out[2] = ((in[1] & 0x0F) << 2) + (in[2] >> 6);
        out[3] = in[2] & 0x3F;
        for (j = 0; j < 4; j++) {
            *text++ = encode(out[j]);
        }
    }
    *text = '\0';
}

// TODO Name: encodes data in place with a key. fn_8034F81C calls it with _044 of the server, before fn_8034E930.
void fn_8034EAC8(const u8 *key, s32 keyLength, u8 *data, s32 length) {
    u8 idx;
    u8 swapIdx;
    u8 value;
    u8 sumIdx;
    s16 i;
    u8 state[256];

    for (i = 0; i < 256; i++) {
        state[i] = i;
    }
    idx = 0;
    swapIdx = 0;
    for (i = 0; i < 256; i++) {
        swapIdx = (swapIdx + state[i] + key[idx]) % 256;
        idx = (idx + 1) % keyLength;
        value = state[i];
        state[i] = state[swapIdx];
        state[swapIdx] = value;
    }
    idx = 0;
    swapIdx = 0;
    for (i = 0; i < length; i++) {
        idx = (idx + data[i] + 1) % 256;
        swapIdx = (state[idx] + swapIdx) % 256;
        value = state[idx];
        state[idx] = state[swapIdx];
        state[swapIdx] = value;
        sumIdx = (state[idx] + state[swapIdx]) % 256;
        data[i] ^= state[sumIdx];
    }
}

// TODO Name: adds the values of keys to a message
void fn_8034EEB4(Unk8034E5C0 *server, Unk8034E714 *message, Unk8034EEB4Type type, s32 count, const u8 *keys) {
    Unk8034E6D4 list;
    s32 elementCount;
    s32 length;
    s32 i;
    s32 j;

    list.mLength = 0;
    if (count == 0) {
        return;
    }
    if (type == UNK_8034EEB4_INDEXED_1 || type == UNK_8034EEB4_INDEXED_2) {
        if (sizeof(message->mData) - message->mLength < sizeof(u16)) {
            return;
        }
        elementCount = server->_098(type, server->_10C);
        u16 value = SOHtoNs(elementCount);
        memcpy(message->mData + message->mLength, &value, sizeof(value));
        message->mLength += sizeof(value);
    } else {
        elementCount = 1;
    }
    if (count == ALL_KEYS) {
        server->_094(type, &list, server->_10C);
        for (i = 0; i < list.mLength; i++) {
            const char *name = lbl_8044BB78[list.mData[i]];
            if (name == NULL) {
                name = "unknown";
            }
            addText(message, name);
            if (type == UNK_8034EEB4_SERVER) {
                length = message->mLength;
                server->_088(list.mData[i], message, server->_10C);
                if (length == message->mLength) {
                    addText(message, "");
                }
            }
        }
        if ((s32)sizeof(message->mData) - message->mLength < 1) {
            return;
        }
        message->mData[message->mLength++] = '\0';
        keys = list.mData;
        count = list.mLength;
        if (type == UNK_8034EEB4_SERVER) {
            return;
        }
    }
    for (j = 0; j < elementCount; j++) {
        for (i = 0; i < count; i++) {
            length = message->mLength;
            if (type == UNK_8034EEB4_SERVER) {
                server->_088(keys[i], message, server->_10C);
            } else if (type == UNK_8034EEB4_INDEXED_1) {
                server->_08C(keys[i], j, message, server->_10C);
            } else if (type == UNK_8034EEB4_INDEXED_2) {
                server->_090(keys[i], j, message, server->_10C);
            }
            if (length == message->mLength) {
                addText(message, "");
            }
        }
    }
}

// TODO Name: writes a part of a split answer. Returns whether to send it, and state->_000 is 3 after the last one
BOOL fn_8034F1C8(Unk8034E5C0 *server, Unk8034E714 *message, Unk8034F1C8 *state) {
    if (state->_000 < UNK_8034EEB4_SERVER || state->_000 >= UNK_8034EEB4_COUNT) {
        return FALSE;
    }
    if ((s32)(sizeof(message->mData) - message->mLength) < 32) {
        return FALSE;
    }
    addText(message, "splitnum");
    s32 position = message->mLength++;
    message->mData[position] = state->_004++;
    while (state->_000 < UNK_8034EEB4_COUNT) {
        if (state->_014.mLength == 0) {
            server->_094(state->_000, &state->_014, server->_10C);
        }
        if (state->_00C == 0 && state->_000 != UNK_8034EEB4_SERVER) {
            state->_00C = server->_098(state->_000, server->_10C);
        }
        if ((s32)(sizeof(message->mData) - message->mLength) < 100) {
            return TRUE;
        }
        message->mData[message->mLength++] = state->_000;
        while (state->_008 < state->_014.mLength) {
            u8 key = state->_014.mData[state->_008];
            const char *name = lbl_8044BB78[key];
            if (!addText(message, name)) {
                return TRUE;
            }
            if (state->_000 == UNK_8034EEB4_SERVER) {
                server->_088(key, message, server->_10C);
                if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                    return TRUE;
                }
            } else {
                if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                    return TRUE;
                }
                message->mData[message->mLength++] = state->_010;
                while (state->_010 < state->_00C) {
                    if (state->_000 == UNK_8034EEB4_INDEXED_1) {
                        server->_08C(key, state->_010, message, server->_10C);
                    } else if (state->_000 == UNK_8034EEB4_INDEXED_2) {
                        server->_090(key, state->_010, message, server->_10C);
                    }
                    if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                        return TRUE;
                    }
                    state->_010++;
                }
                if ((s32)(sizeof(message->mData) - message->mLength) > 0) {
                    message->mData[message->mLength++] = '\0';
                }
            }
            state->_010 = 0;
            state->_008++;
        }
        if ((s32)(sizeof(message->mData) - message->mLength) > 0) {
            message->mData[message->mLength++] = '\0';
        }
        state->_008 = 0;
        state->_000 = (Unk8034EEB4Type)(state->_000 + 1);
        state->_00C = 0;
        state->_010 = 0;
        state->_014.mLength = 0;
    }
    message->mData[position] |= 0x80;
    return TRUE;
}

// TODO Name: sends the values of the keys that a packet asks for
void fn_8034F518(Unk8034E5C0 *server, Unk8034E714 *message, const u8 *data, s32 length, const SOSockAddrIn *address) {
    u8 count0;
    u8 count1;
    u8 count2;
    u8 flags = 0;
    const u8 *keys0 = NULL;
    const u8 *keys1 = NULL;
    const u8 *keys2 = NULL;

    if (length < 3) {
        return;
    }
    count0 = *data++;
    length--;
    if (count0 != 0 && count0 != ALL_KEYS) {
        keys0 = data;
        data += count0;
        length -= count0;
    }
    if (length < 2) {
        return;
    }
    count1 = *data++;
    length--;
    if (count1 != 0 && count1 != ALL_KEYS) {
        keys1 = data;
        data += count1;
        length -= count1;
    }
    if (length < 1) {
        return;
    }
    count2 = *data++;
    length--;
    if (count2 != 0 && count2 != ALL_KEYS) {
        keys2 = data;
        data += count2;
        length -= count2;
    }
    if (length < 0) {
        return;
    }
    if (length > 0) {
        flags = *data;
    }
    if ((flags & UNK_8034F518_SPLIT) == UNK_8034F518_SPLIT) {
        Unk8034F1C8 state;
        state._004 = 0;
        state._000 = UNK_8034EEB4_SERVER;
        state._008 = 0;
        state._00C = 0;
        state._010 = 0;
        state._014.mLength = 0;
        while (fn_8034F1C8(server, message, &state) == TRUE) {
            fn_80337E94(server->_000, message->mData, message->mLength, 0, address, sizeof(*address));
            message->mLength = ANSWER_HEADER_SIZE;
            if (state._004 > LAST_PART) {
                break;
            }
        }
    } else {
        fn_8034EEB4(server, message, UNK_8034EEB4_SERVER, count0, keys0);
        fn_8034EEB4(server, message, UNK_8034EEB4_INDEXED_1, count1, keys1);
        fn_8034EEB4(server, message, UNK_8034EEB4_INDEXED_2, count2, keys2);
        fn_80337E94(server->_000, message->mData, message->mLength, 0, address, sizeof(*address));
    }
}

// TODO Name: gives the data of a message to the function at 0xA0 or 0xA4
void fn_8034F6D8(Unk8034E5C0 *server, char *data, s32 length) {
    u8 start[6] = {0xFD, 0xFC, 0x1E, 0x66, 0x6A, 0xB2}; // the bytes of lbl_8063E768
    BOOL found = TRUE;
    s32 cookie;

    if (length >= (s32)(sizeof(start) + sizeof(cookie))) {
        for (s32 i = 0; i < (s32)ARRAY_LENGTH(start); i++) {
            if (start[i] != (u8)data[i]) {
                found = FALSE;
                break;
            }
        }
    } else {
        found = FALSE;
    }
    if (found) {
        memcpy(&cookie, data + sizeof(start), sizeof(cookie));
        if (server->_0A0 != NULL) {
            server->_0A0(SONtoHl(cookie), server->_10C);
        }
    } else if (server->_0A4 != NULL) {
        server->_0A4(data, length, server->_10C);
    }
}

// TODO Name: sends a message of type 8 to the master server
void fn_80350018(Unk8034E5C0 *server) {
    Unk8034E714 message;

    message.mLength = 0;
    message.mData[0] = 8;
    memcpy(&message.mData[1], server->_084, sizeof(server->_084));
    message.mLength = 1 + sizeof(server->_084);
    fn_80337E94(server->_000, message.mData, message.mLength, 0, &server->_0CC, sizeof(server->_0CC));
    server->_0B0 = fn_80338FD8();
}

// TODO Name: gives a name to a key. The keys below 50 have theirs already
void fn_803507CC(s32 key, const char *name) {
    if (key < 50 || key > 254) {
        return;
    }
    lbl_8044BB78[key] = name;
}

// TODO Name: makes a buffer larger
BOOL fn_803507F4(Unk80350ABC *buffer, s32 growth) {
    if (buffer == NULL) {
        return FALSE;
    }
    if (growth <= 0) {
        return FALSE;
    }
    s32 size = buffer->mSize + growth;
    char *data = (char *)fn_80339324(buffer->mData, size);
    if (data == NULL) {
        return FALSE;
    }
    buffer->mData = data;
    buffer->mSize = size;
    return TRUE;
}

// TODO Name: makes an empty buffer in a memory that cannot grow
BOOL fn_80350970(Unk80351284 *request, Unk80350ABC *buffer, char *data, s32 size) {
    if (request == NULL) {
        return FALSE;
    }
    if (buffer == NULL) {
        return FALSE;
    }
    if (data == NULL) {
        return FALSE;
    }
    if (size <= 0) {
        return FALSE;
    }
    buffer->_00 = request;
    buffer->mData = data;
    buffer->mSize = size;
    buffer->mLength = 0;
    buffer->_10 = 0;
    buffer->_14 = 0;
    buffer->_18 = TRUE;
    buffer->_1C = TRUE;
    buffer->_20 = FALSE;
    buffer->mData[0] = '\0';
    return TRUE;
}

// TODO Name: makes a buffer of data that cannot change
BOOL fn_803509E8(Unk80351284 *request, Unk80350ABC *buffer, char *data, s32 size) {
    if (request == NULL) {
        return FALSE;
    }
    if (buffer == NULL) {
        return FALSE;
    }
    if (data == NULL) {
        return FALSE;
    }
    if (size <= 0) {
        return FALSE;
    }
    buffer->_00 = request;
    buffer->mData = data;
    buffer->mSize = size;
    buffer->_10 = 0;
    buffer->_14 = 0;
    buffer->_18 = TRUE;
    buffer->_1C = TRUE;
    buffer->_20 = TRUE;
    buffer->mLength = size;
    return TRUE;
}

// TODO Name: frees the data of a buffer
void fn_80350A5C(Unk80350ABC *buffer) {
    if (buffer != NULL && buffer->mData != NULL) {
        if (!buffer->_1C) {
            fn_80339338(buffer->mData);
        }
        memset(buffer, 0, sizeof(*buffer));
    }
}

// TODO Name: adds a header, "name: value"
BOOL fn_80350E04(Unk80350ABC *buffer, const char *name, const char *value) {
    if (!fn_80350ABC(buffer, name, 0)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, ": ", 2)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, value, 0)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, "\r\n", 2)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: adds a number, as text
BOOL fn_80350FE4(Unk80350ABC *buffer, s32 value) {
    char text[16];
    sprintf(text, "%d", value);
    return fn_80350ABC(buffer, text, 0);
}

// TODO Name: empties a buffer
void fn_80351030(Unk80350ABC *buffer) {
    buffer->mLength = 0;
    buffer->_10 = 0;
    if (!buffer->_20) {
        buffer->mData[0] = '\0';
    }
}

// TODO Name: sends the buffer at 0x54 until its end or until the socket is full
BOOL fn_80351054(Unk80351284 *request) {
    BOOL writable;
    BOOL failed;
    s32 result;

    do {
        result = fn_80337FB0(request->_04C, NULL, &writable, &failed);
        if (result == -1 || (result == 1 && failed)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            if (result == -1) {
                request->_050 = fn_80337FA8(request->_04C);
            } else {
                request->_050 = 0;
            }
            return FALSE;
        }
        if (result < 1 || !writable) {
            return TRUE;
        }
        result =
            fn_8035157C(request, request->_054.mData + request->_054._10, request->_054.mLength - request->_054._10);
        if (result == -1) {
            return FALSE;
        }
        request->_054._10 += result;
    } while (request->_054._10 < request->_054.mLength);
    return TRUE;
}

// TODO Name: reads bytes from a buffer
BOOL fn_80351148(Unk80350ABC *buffer, void *data, s32 length) {
    if (length == 0) {
        return TRUE;
    }
    if (buffer->mLength < length) {
        return FALSE;
    }
    memcpy(data, buffer->mData + buffer->_10, length);
    buffer->_10 += length;
    return TRUE;
}

// TODO Name: calls the function at 0x44. The data is not freed when it returns FALSE
void fn_803511C4(Unk80351284 *request) {
    if (request->_044 != NULL) {
        char *data;
        if (request->_00C == UNK_803567B0_KEEP) {
            data = request->_0E4.mData;
        } else {
            data = NULL;
        }
        BOOL freeData = request->_044(request->_004, request->_03C, data, request->_124, request->_048);
        if (data != NULL && !freeData) {
            request->_0E4._1C = TRUE;
        }
    }
}

// TODO Name: calls the function at 0x40
void fn_8035124C(Unk80351284 *request, const char *data, s32 length) {
    if (request->_040 != NULL) {
        request->_040(request->_004, request->_010, data, length, request->_124, request->_128, request->_048);
    }
}

// TODO Name: calls the function at 0x174
void fn_80351284(Unk80351284 *request) {
    if (request->_174 != NULL) {
        request->_174(request->_004,
                      request->_16C,
                      request->_170,
                      request->_168,
                      fn_80335EE8(request->_164),
                      request->_048);
    }
}

void fn_803512E4(void) {}

void fn_803512E8(void) {}

void fn_803512EC(void) {}

void fn_803512F0(void) {}

// TODO Name: decrypts the buffer at 0xC0 into the buffer at 0x9C
BOOL fn_803512F4(Unk80351284 *request) {
    s32 sourceLength = 0;
    s32 length = 0;
    Unk80350C2CResult result;

    do {
        do {
            const char *source = request->_0C0.mData + request->_0C0._10;
            sourceLength = request->_0C0.mLength - request->_0C0._10;
            char *destination = request->_09C.mData + request->_09C.mLength;
            length = request->_09C.mSize - request->_09C.mLength;
            result = request->_190._1C(request, &request->_190, source, &sourceLength, destination, &length);
            if (result == UNK_80350C2C_NO_SPACE) {
                if (!fn_803507F4(&request->_09C, request->_09C._14)) {
                    return FALSE;
                }
            } else if (result == UNK_80350C2C_FAILED) {
                return FALSE;
            }
        } while (result == UNK_80350C2C_NO_SPACE && length == 0);
        if (sourceLength > request->_0C0.mLength) {
            return FALSE;
        }
        request->_0C0._10 += sourceLength;
        request->_09C.mLength += length;
    } while (length > 0);

    if (request->_0C0._10 > 255) {
        s32 left = request->_0C0.mLength - request->_0C0._10;
        if (left == 0) {
            fn_80351030(&request->_0C0);
        } else {
            memmove(request->_0C0.mData, request->_0C0.mData + request->_0C0._10, left);
            request->_0C0.mLength = left;
            request->_0C0._10 = 0;
        }
    }
    return TRUE;
}

// TODO Name: reads the socket. The byte after the data is set to 0
Unk80351444Result fn_80351444(Unk80351284 *request, char *data, s32 *length) {
    s32 size = *length - 1;

    if (request->_158) {
        u32 now = fn_80338FD8();
        if (now < request->_15C + lbl_8063E654) {
            return UNK_80351444_NOTHING;
        }
        request->_15C = now;
        size = size < lbl_8063E650 ? size : lbl_8063E650;
    }

    s32 result = fn_80337DD0(request->_04C, data, size, 0);
    if (result == -1) {
        s32 error = fn_80337FA8(request->_04C);
        if (error == UNK_80337FA8_56) {
            request->_154 = TRUE;
            return UNK_80351444_CLOSED;
        }
        if (error == UNK_80337FA8_6 || error == UNK_80337FA8_26 || error == UNK_80337FA8_76) {
            return UNK_80351444_NOTHING;
        }
        request->_050 = error;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        request->_154 = TRUE;
        return UNK_80351444_FAILED;
    }
    if (result == 0) {
        request->_154 = TRUE;
        return UNK_80351444_CLOSED;
    }
    data[result] = '\0';
    *length = result;
    return UNK_80351444_DATA;
}

// TODO Name: writes to the socket and returns the number of bytes, or -1 after an error
s32 fn_8035157C(Unk80351284 *request, const char *data, s32 length) {
    if (data == NULL || length == 0) {
        return 0;
    }
    s32 sent = fn_80337E60(request->_04C, data, length, 0);
    if (sent == -1) {
        s32 error = fn_80337FA8(request->_04C);
        if (error == UNK_80337FA8_6 || error == UNK_80337FA8_26 || error == UNK_80337FA8_76) {
            return 0;
        }
        request->_050 = error;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        return -1;
    }
    if (request->_010 == UNK_80353D2C_SEND_ELEMENTS && !request->_17C) {
        request->_16C += sent;
    }
    return sent;
}

// TODO Name: sends data, encrypted if the connection is. What the socket does not take stays in the buffer at 0x54
Unk80351638Result fn_80351638(Unk80351284 *request, const char *data, s32 length) {
    s32 sent = 0;

    if (request->_190._04 && request->_190._0C == TRUE) {
        if (!fn_80350C2C(&request->_054, data, length)) {
            return UNK_80351638_FAILED;
        }
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 >= request->_054.mLength) {
            fn_80351030(&request->_054);
            return UNK_80351638_SENT;
        }
        return UNK_80351638_LATER;
    }
    if (request->_054._10 >= request->_054.mLength) {
        sent = fn_8035157C(request, data, length);
        if (sent == -1) {
            return UNK_80351638_FAILED;
        }
        if (sent == length) {
            return UNK_80351638_SENT;
        }
    }
    if (!fn_80350ABC(&request->_054, data + sent, length - sent)) {
        return UNK_80351638_FAILED;
    }
    return UNK_80351638_LATER;
}

// TODO Name: index of a free request. Adds 4 requests when there is none, and returns -1 without memory
s32 fn_80351754() {
    s32 i;

    for (i = 0; i < lbl_80640390; i++) {
        if (!lbl_80640394[i]->_000) {
            return i;
        }
    }

    s32 oldCount = lbl_80640390;
    s32 count = oldCount + 4;
    Unk80351284 **requests = (Unk80351284 **)fn_80339324(lbl_80640394, count * sizeof(*requests));
    if (requests == NULL) {
        return -1;
    }
    lbl_80640394 = requests;
    for (i = oldCount; i < count; i++) {
        lbl_80640394[i] = (Unk80351284 *)fn_80339314(sizeof(Unk80351284));
        if (lbl_80640394[i] == NULL) {
            for (i--; i >= oldCount; i--) {
                fn_80339338(lbl_80640394[i]);
            }
            return -1;
        }
        lbl_80640394[i]->_000 = FALSE;
    }
    lbl_80640390 = count;
    return oldCount;
}

// TODO Name: makes a request, or returns NULL without memory
Unk80351284 *fn_80351860() {
    fn_803512EC();
    s32 index = fn_80351754();
    if (index == -1) {
        fn_803512F0();
        return NULL;
    }

    Unk80351284 *request = lbl_80640394[index];
    memset(request, 0, sizeof(*request));
    request->_000 = TRUE;
    request->_004 = index;
    request->_008 = lbl_80640388++;
    request->_00C = UNK_803567B0_KEEP;
    request->_010 = UNK_80353D2C_START;
    request->_014 = NULL;
    request->_018 = NULL;
    request->_01C = 0;
    request->_020 = 0;
    request->_024 = NULL;
    request->_02C = NULL;
    request->_030 = 0;
    request->_034 = FALSE;
    request->_038 = FALSE;
    request->_03C = UNK_80353C6C_SUCCESS;
    request->_040 = NULL;
    request->_044 = NULL;
    request->_048 = NULL;
    request->_04C = -1;
    request->_050 = 0;
    request->_108 = FALSE;
    request->_10C = 0;
    request->_110 = 0;
    request->_114 = 0;
    request->_118 = 0;
    request->_11C = 0;
    request->_120 = FALSE;
    request->_124 = 0;
    request->_128 = -1;
    request->_12C = NULL;
    request->_130 = 0;
    request->_134 = FALSE;
    request->_150 = FALSE;
    request->_158 = FALSE;
    request->_15C = 0;
    request->_160 = NULL;
    request->_184 = 500;
    request->_18C = 80;
    request->_188 = NULL;
    request->_190._00 = NULL;
    request->_1B0 = NULL;

    BOOL success = fn_80350874(request, &request->_054, 0x800, 0x1000);
    if (success) {
        success = fn_80350874(request, &request->_078, 0x800, 0x400);
    }
    if (success) {
        success = fn_80350874(request, &request->_09C, 0x800, 0x800);
    }
    if (success) {
        success = fn_80350874(request, &request->_0C0, 0x800, 0x400);
    }
    if (!success) {
        fn_80351A24(request);
        fn_803512F0();
        return NULL;
    }
    lbl_8064038C++;
    fn_803512F0();
    return request;
}

// TODO Name: closes the socket of a request and frees its data
BOOL fn_80351A24(Unk80351284 *request) {
    if (request == NULL) {
        return FALSE;
    }
    if (!request->_000) {
        return FALSE;
    }
    if (request->_004 < 0) {
        return FALSE;
    }
    if (request->_004 >= lbl_80640390) {
        return FALSE;
    }
    fn_803512EC();
    fn_80339338(request->_014);
    fn_80339338(request->_018);
    fn_80339338(request->_024);
    fn_80339338(request->_02C);
    fn_80339338(request->_12C);
    fn_80339338(request->_188);
    if (request->_04C != -1) {
        fn_80337C30(request->_04C, 2);
        fn_80337BFC(request->_04C);
    }
    fn_80350A5C(&request->_054);
    fn_80350A5C(&request->_078);
    fn_80350A5C(&request->_09C);
    fn_80350A5C(&request->_0C0);
    fn_80350A5C(&request->_0E4);
    if (request->_164 != NULL) {
        fn_8035498C(request);
    }
    if (request->_160 != NULL && fn_80354240(request->_160)) {
        fn_80354248(request->_160);
        request->_160 = NULL;
    }
    if (request->_190._08) {
        if (request->_190._14 != NULL) {
            request->_190._14(request, &request->_190);
        }
        request->_190._08 = FALSE;
    }
    request->_000 = FALSE;
    lbl_8064038C--;
    fn_803512F0();
    return TRUE;
}

// TODO Name: request of an index, or NULL
Unk80351284 *fn_80351B98(s32 index) {
    fn_803512EC();
    if (index < 0 || index >= lbl_80640390) {
        fn_803512F0();
        return NULL;
    }
    Unk80351284 *request = lbl_80640394[index];
    if (!request->_000) {
        request = NULL;
    }
    fn_803512F0();
    return request;
}

// TODO Name: calls a function for each request
void fn_80351C08(Unk80351C08Callback callback) {
    if (lbl_8064038C <= 0) {
        return;
    }
    fn_803512EC();
    for (s32 i = 0; i < lbl_80640390; i++) {
        if (lbl_80640394[i]->_000) {
            callback(lbl_80640394[i]);
        }
    }
    fn_803512F0();
}

// TODO Name: starts a request again with the address at 0x12C
void fn_80351C94(Unk80351284 *request) {
    request->_010 = UNK_80353D2C_START;
    if (request->_1B0 != NULL) {
        fn_80338D48(request->_1B0);
        fn_80339338(request->_1B0);
        request->_1B0 = NULL;
    }
    fn_80339338(request->_014);
    request->_014 = request->_12C;
    request->_12C = NULL;
    fn_80339338(request->_018);
    request->_018 = NULL;
    request->_01C = 0;
    request->_020 = 0;
    fn_80339338(request->_024);
    request->_024 = NULL;
    fn_80337C30(request->_04C, 2);
    fn_80337BFC(request->_04C);
    request->_04C = -1;
    fn_80351030(&request->_054);
    fn_80351030(&request->_078);
    fn_80351030(&request->_09C);
    fn_80351030(&request->_0C0);
    request->_10C = 0;
    request->_110 = 0;
    request->_114 = 0;
    request->_118 = 0;
    request->_11C = 0;
    request->_154 = FALSE;
    if (request->_190._08) {
        if (request->_190._14 != NULL) {
            request->_190._14(request, &request->_190);
        }
        request->_190._08 = FALSE;
        if (strncmp("https://", request->_014, 8) != 0) {
            request->_190._04 = FALSE;
            request->_190._00 = NULL;
        }
    }
    request->_130++;
}

// TODO Name: sets whether a connection is encrypted. An encryption that has started cannot be removed, and
// "https://" needs one
BOOL fn_80351EA0(s32 index, BOOL encrypted) {
    Unk80351284 *request = fn_80351B98(index);

    if (request == NULL) {
        return FALSE;
    }
    if (request->_190._04 == encrypted) {
        return TRUE;
    }
    if (request->_190._00 != NULL && request->_190._04 != encrypted) {
        return FALSE;
    }
    if (!encrypted && strncmp(request->_014, "https://", 8) == 0) {
        return FALSE;
    }
    request->_190._04 = encrypted;
    if (!encrypted) {
        request->_190._00 = NULL;
        return TRUE;
    }
    request->_190._00 = NULL;
    request->_190._10 = fn_80352550;
    request->_190._14 = fn_80352724;
    request->_190._18 = fn_8035277C;
    request->_190._1C = fn_80352998;
    request->_190._08 = FALSE;
    request->_190._0C = FALSE;
    return TRUE;
}

// Reads a number of at most 4 bytes, highest byte first.
static inline BOOL readNumber(Unk80350ABC *buffer, u32 size, s32 *number) {
    if (size > sizeof(*number)) {
        return FALSE;
    }
    if (!fn_80351148(buffer, (char *)number + (sizeof(*number) - size), size)) {
        return FALSE;
    }
    *number = SOHtoNl(*number);
    return TRUE;
}

// TODO Name: reads the byte 0x30 and a length, which is in the next byte or in the bytes that it counts
BOOL fn_80351FA0(Unk80350ABC *buffer, s32 *length) {
    char byte = '\0';

    if (!fn_80351148(buffer, &byte, sizeof(byte))) {
        return FALSE;
    }
    if (byte != 0x30) {
        return FALSE;
    }
    if (!fn_80351148(buffer, &byte, sizeof(byte))) {
        return FALSE;
    }
    if ((byte & 0x80) == 0x80) {
        s32 number = 0;
        byte ^= 0x80;
        if (!readNumber(buffer, byte, &number)) {
            return FALSE;
        }
        if (number > buffer->mLength - buffer->_10) {
            return FALSE;
        }
        *length = number;
        return TRUE;
    }
    if (byte > buffer->mLength - buffer->_10) {
        return FALSE;
    }
    *length = byte;
    return TRUE;
}

// TODO Name: makes the keys of an encrypted connection from what both sides sent
void fn_803520FC(Unk80352550 *state) {
    Unk8033C430 firstHash;
    Unk80336CA4 hash;
    u8 keys[DIGEST_SIZE * 4];
    u8 digest[SECOND_DIGEST_SIZE];

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"A", 1);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"BB", 2);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4 + DIGEST_SIZE, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"CCC", 3);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4 + DIGEST_SIZE * 2, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"A", 1);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"BB", 2);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"CCC", 3);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE * 2, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"DDDD", 4);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE * 3, &hash);

    memcpy(state->_320, keys, DIGEST_SIZE);
    memcpy(state->_334, keys + DIGEST_SIZE, DIGEST_SIZE);
    memcpy(state->_348, keys + DIGEST_SIZE * 2, DIGEST_SIZE);
    memcpy(state->_358, keys + DIGEST_SIZE * 3, DIGEST_SIZE);
    state->_388 = DIGEST_SIZE;
    state->_38C = DIGEST_SIZE;
    state->_390 = DIGEST_SIZE;
    state->_394 = DIGEST_SIZE;
    fn_8033BF60(&state->_3A0, state->_348, state->_390);
    fn_8033BF60(&state->_4A2, state->_358, state->_394);
}

// TODO Name: starts the encryption of a connection: sends the first message
Unk80350C2CResult fn_80352550(Unk80351284 *request, Unk80350C2C *encryption) {
    Unk80352550Message message;
    u32 length;
    u32 innerLength;
    u32 zero;

    if (request->_054.mSize - request->_054.mLength < sizeof(message)) {
        return UNK_80350C2C_NO_SPACE;
    }
    encryption->_00 = fn_80339314(sizeof(Unk80352550));
    if (encryption->_00 == NULL) {
        return UNK_80350C2C_FAILED;
    }
    memset(encryption->_00, 0, sizeof(Unk80352550));
    Unk80352550 *state = (Unk80352550 *)encryption->_00;
    encryption->_08 = TRUE;
    encryption->_0C = FALSE;
    fn_80336CA4(&state->_5A4);
    fn_8033C430(&state->_5FC);
    message._00 = UNK_80352998_SETUP;
    message._01 = 3;
    message._02 = 0;
    length = SOHtoNl(sizeof(message) - offsetof(Unk80352550Message, _05));
    memcpy(message._03, (u8 *)&length + 2, sizeof(message._03));
    message._05 = 1;
    message._09 = 3;
    message._0A = 0;
    innerLength = SOHtoNl(sizeof(message) - offsetof(Unk80352550Message, _09));
    memcpy(message._06, (u8 *)&innerLength + 1, sizeof(message._06));
    zero = SOHtoNl(0);
    memcpy(message._0B, &zero, sizeof(message._0B));
    fn_80339060(fn_80338FD8());
    for (s32 i = 0; i < (s32)ARRAY_LENGTH(message._0F); i++) {
        message._0F[i] = fn_80339078(0, 255);
    }
    memcpy(state->_684, message._0B, sizeof(message._0B));
    memcpy(state->_684 + sizeof(message._0B), message._0F, sizeof(message._0F));
    message._2B = 0;
    message._2C = SOHtoNs(sizeof(message._2E));
    for (s32 i = 0; i < (s32)ARRAY_LENGTH(message._2E); i++) {
        message._2E[i] = SOHtoNs(lbl_80402560[i]._0);
    }
    message._30 = 1;
    message._31 = 0;
    fn_80336CE4(&state->_5A4, &message._05, sizeof(message) - offsetof(Unk80352550Message, _05));
    fn_8033C68C(&state->_5FC, &message._05, sizeof(message) - offsetof(Unk80352550Message, _05));
    return !fn_80350ABC(&request->_054, (char *)&message, sizeof(message)) ? UNK_80350C2C_NO_SPACE :
                                                                             UNK_80350C2C_SUCCESS;
}

// TODO Name: ends the encryption of a connection
Unk80350C2CResult fn_80352724(Unk80351284 *, Unk80350C2C *encryption) {
    if (encryption != NULL) {
        if (encryption->_00 != NULL) {
            fn_80339338(encryption->_00);
            encryption->_00 = NULL;
        }
        encryption->_08 = FALSE;
        encryption->_0C = FALSE;
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: encrypts data; adds a header of 5 bytes and the hash of the data
Unk80350C2CResult fn_8035277C(
    Unk80351284 *, Unk80350C2C *encryption, const char *source, s32 sourceLength, char *destination, s32 *length) {
    Unk80336CA4 hash;
    u8 digest[DIGEST_SIZE];
    u32 number;
    u16 shortLength;

    if (encryption != NULL) {
        Unk80352550 *state = (Unk80352550 *)encryption->_00;
        if (state == NULL || !encryption->_0C) {
            if (sourceLength > *length) {
                return UNK_80350C2C_NO_SPACE;
            }
            memcpy(destination, source, sourceLength);
            *length += sourceLength; // the other branch subtracts what it writes
        } else {
            shortLength = SOHtoNs(sourceLength);
            if (*length < sourceLength + ENCRYPTED_HEADER_SIZE) {
                return UNK_80350C2C_NO_SPACE;
            }
            destination[0] = UNK_80352998_DATA;
            destination[1] = 3;
            destination[2] = 0;
            fn_80336CA4(&hash);
            fn_80336CE4(&hash, state->_320, state->_388);
            fn_80336CE4(&hash, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336CE4(&hash, state->_310, sizeof(state->_310));
            fn_80336CE4(&hash, (const u8 *)"\x17", 1); // UNK_80352998_DATA
            fn_80336CE4(&hash, (u8 *)&shortLength, sizeof(shortLength));
            fn_80336CE4(&hash, (const u8 *)source, sourceLength);
            fn_80336DD0(digest, &hash);
            fn_80336CA4(&hash);
            fn_80336CE4(&hash, state->_320, state->_388);
            fn_80336CE4(&hash, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&hash, digest, sizeof(digest));
            fn_80336DD0(digest, &hash);
            fn_8033C2A4(&state->_3A0, (const u8 *)source, (u8 *)destination + ENCRYPTED_HEADER_SIZE, sourceLength);
            s32 position = sourceLength + ENCRYPTED_HEADER_SIZE;
            fn_8033C2A4(&state->_3A0, digest, (u8 *)destination + position, sizeof(digest));
            number = SOHtoNl(position + sizeof(digest) - ENCRYPTED_HEADER_SIZE);
            memcpy(destination + 3, (u8 *)&number + 2, 2);
            *length -= position + sizeof(digest);
            // Adds 1 to the number in _310, but goes on after the byte that does not overflow: the first byte is then
            // increased until it overflows too.
            s32 i = sizeof(state->_310) - 1;
            do {
                if (state->_310[i] == 0xFF) {
                    state->_310[i] = 0;
                    i--;
                } else {
                    state->_310[i]++;
                    i = 0;
                }
            } while (i >= 0);
        }
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: decrypts data
Unk80350C2CResult fn_80352998(Unk80351284 *request,
                              Unk80350C2C *encryption,
                              const char *source,
                              s32 *sourceLength,
                              char *destination,
                              s32 *length) {
    Unk80350ABC buffer;
    Unk80352550 *state;
    s32 position = 0;
    s32 written = 0;

    if (encryption == NULL || encryption->_00 == NULL) {
        memcpy(destination, source, *sourceLength);
        *length = *sourceLength;
        *sourceLength = 0;
        return UNK_80350C2C_SUCCESS;
    }
    state = (Unk80352550 *)encryption->_00;
    if (state == NULL) {
        return UNK_80350C2C_FAILED;
    }
    while (position < *sourceLength) {
        if ((u32)(*sourceLength - position) < ENCRYPTED_HEADER_SIZE) {
            break;
        }
        const u8 *header = (const u8 *)source + position;
        // SONtoHs changes nothing here, so the first byte is the low one. fn_8035277C writes the high one first.
        u16 size = SONtoHs(header[3] | (header[4] << 8));
        if (*sourceLength < position + size + ENCRYPTED_HEADER_SIZE) {
            break;
        }
        if (request->_190._0C && *length - written < size) {
            *sourceLength = position;
            *length = written;
            return written > 0 ? UNK_80350C2C_SUCCESS : UNK_80350C2C_NO_SPACE;
        }
        switch (header[0]) {
            case UNK_80352998_SETUP: {
                position += ENCRYPTED_HEADER_SIZE;
                if (request->_190._0C) {
                    u8 *data = (u8 *)source + position;
                    fn_8033C2A4(&state->_4A2, data, data, size);
                }
                fn_803509E8(request, &buffer, (char *)source + position, size);
                Unk80350C2CResult result = fn_80352BB0(request, encryption, &buffer);
                if (result != UNK_80350C2C_SUCCESS) {
                    return result;
                }
                break;
            }
            case UNK_80352998_DATA:
                position += ENCRYPTED_HEADER_SIZE;
                if (request->_190._0C) {
                    u8 *data = (u8 *)source + position;
                    fn_8033C2A4(&state->_4A2, data, data, size);
                }
                memcpy(destination + written, source + position, size - DIGEST_SIZE); // the hash is not checked
                written += size - DIGEST_SIZE;
                break;
            case UNK_80352998_ENCRYPTED:
                request->_190._0C = TRUE;
                position += ENCRYPTED_HEADER_SIZE;
                break;
            case UNK_80352998_SKIPPED: position += ENCRYPTED_HEADER_SIZE; break;
            default:                   return UNK_80350C2C_FAILED;
        }
        position += size;
    }
    *sourceLength = position;
    *length = written;
    if (*sourceLength < 0) {
        return UNK_80350C2C_FAILED;
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: handles messages of type UNK_80352998_SETUP. After UNK_80352BB0_LAST, sends the other messages of this
// side
Unk80350C2CResult fn_80352BB0(Unk80351284 *request, Unk80350C2C *encryption, Unk80350ABC *buffer) {
    Unk80352550 *state = (Unk80352550 *)encryption->_00;

    while (buffer->_10 < buffer->mLength) {
        s32 start = buffer->_10;
        char type = 0;

        if (!fn_80351148(buffer, &type, sizeof(type))) {
            return UNK_80350C2C_FAILED;
        }
        if (type == UNK_80352BB0_ANSWER) {
            s32 length = 0;
            s32 number = 0;
            char byte = 0;

            if (state->_000 != 0) {
                return UNK_80350C2C_FAILED;
            }
            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (length > buffer->mLength - buffer->_10) {
                return UNK_80350C2C_FAILED;
            }
            buffer->_10 += 2;
            if (!fn_80351148(buffer, state->_664, sizeof(state->_664))) {
                return UNK_80350C2C_FAILED;
            }
            if (!fn_80351148(buffer, &byte, sizeof(byte))) {
                return UNK_80350C2C_FAILED;
            }
            if (!fn_80351148(buffer, state->_004, byte)) {
                return UNK_80350C2C_FAILED;
            }
            state->_000 = byte;
            if (!readNumber(buffer, sizeof(state->_104), &number)) {
                return UNK_80350C2C_FAILED;
            }
            state->_104 = number;
            if (!fn_80351148(buffer, &byte, sizeof(byte))) {
                return UNK_80350C2C_FAILED;
            }
            if (byte != 0) {
                return UNK_80350C2C_FAILED;
            }
            s32 size = buffer->_10 - start;
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, size);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, size);
        } else if (type == UNK_80352BB0_KEY) {
            s32 length = 0;
            s32 listLength = 0;
            s32 count = 0;
            s32 end;

            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (!readNumber(buffer, 3, &listLength)) {
                return UNK_80350C2C_FAILED;
            }
            if (length != listLength + 3) {
                return UNK_80350C2C_FAILED;
            }
            end = buffer->_10 + listLength;
            if (listLength > buffer->mLength - buffer->_10) {
                return UNK_80350C2C_FAILED;
            }
            while (buffer->_10 < end) {
                s32 elementLength = 0;
                s32 elementStart;

                if (!readNumber(buffer, 3, &elementLength)) {
                    return UNK_80350C2C_FAILED;
                }
                elementStart = buffer->_10;
                if (elementLength > buffer->mLength - buffer->_10) {
                    return UNK_80350C2C_FAILED;
                }
                if (elementLength > 0xFFFF) {
                    return UNK_80350C2C_FAILED;
                }
                count++;
                // Only the first element is read. Each part of it is a type, a length and the data.
                if (count == 1) {
                    s32 partLength = 0;
                    s32 number;

                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mLength - buffer->_10 < 5) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0xA0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 3) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 1) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10++;
                    if ((u8)buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    number = (u8)buffer->mData[buffer->_10++];
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += number;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (partLength != 13) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 6) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != sizeof(lbl_80402570)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (memcmp(buffer->mData + buffer->_10, lbl_80402570, sizeof(lbl_80402570)) != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += sizeof(lbl_80402570);
                    if ((u8)buffer->mData[buffer->_10++] != 5) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (end - buffer->_10 < 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 3) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0x81) {
                        return UNK_80350C2C_FAILED;
                    }
                    // This is still the length of the part after the first one. The length at _10 is not read.
                    if (number > end - buffer->_10) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10++;
                    if ((u8)buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((buffer->mData[buffer->_10] & 0x80) == 0x80) {
                        s32 size = (u8)buffer->mData[buffer->_10++] & 0x7F;
                        if (size > 4) {
                            return UNK_80350C2C_FAILED;
                        }
                        number = 0;
                        while (size-- > 0) {
                            number = (number << 8) | (u8)buffer->mData[buffer->_10++];
                        }
                    } else {
                        number = (u8)buffer->mData[buffer->_10++];
                    }
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    number--;
                    // An Unk8033BF10 has only 0x100 bytes.
                    if (number > 0x800u) {
                        return UNK_80350C2C_FAILED;
                    }
                    state->_108._000._000 = number / 4;
                    memcpy((u8 *)state->_108._000._004 + (4 - number % 4) % 4, buffer->mData + buffer->_10, number);
                    fn_8033BF10(&state->_108._000);
                    buffer->_10 += number;
                    if (buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((buffer->mData[buffer->_10] & 0x80) == 0x80) {
                        s32 size = (u8)buffer->mData[buffer->_10++] & 0x7F;
                        if (size > 4) {
                            return UNK_80350C2C_FAILED;
                        }
                        number = 0;
                        while (size-- > 0) {
                            number = (number << 8) | (u8)buffer->mData[buffer->_10++];
                        }
                    } else {
                        number = (u8)buffer->mData[buffer->_10++];
                    }
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (number == 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (number > 0x800u) {
                        return UNK_80350C2C_FAILED;
                    }
                    state->_108._104._000 = (number - 1) / 4 + 1;
                    memcpy((u8 *)state->_108._104._004 + (4 - number % 4) % 4, buffer->mData + buffer->_10, number);
                    fn_8033BF10(&state->_108._104);
                    buffer->_10 += number;
                }
                buffer->_10 = elementStart + elementLength;
            }
            if (buffer->_10 != end) {
                return UNK_80350C2C_FAILED;
            }
            s32 size = buffer->_10 - start;
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, size);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, size);
        } else if (type == UNK_80352BB0_LAST) {
            s32 length = 0;
            u8 *message;
            u8 *lengthBytes;
            u8 digest[DIGEST_SIZE];
            u8 secondDigest[SECOND_DIGEST_SIZE];
            u8 header[7];

            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (length != 0) {
                return UNK_80350C2C_FAILED;
            }
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, buffer->_10 - start);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, buffer->_10 - start);
            length = state->_108._000._000 * 4 + 9;
            while (request->_054.mSize - request->_054.mLength < length) {
                if (!fn_803507F4(&request->_054, request->_054._14)) {
                    return UNK_80350C2C_FAILED;
                }
            }
            state->_6A4[0] = 3;
            state->_6A4[1] = 0;
            for (s32 i = 2; i < (s32)ARRAY_LENGTH(state->_6A4); i++) {
                fn_80339060(fn_80338FD8());
                state->_6A4[i] = fn_80339078(0, 256);
            }

            // UNK_80352BB0_ENCRYPTED_NUMBER
            message = (u8 *)request->_054.mData + request->_054.mLength;
            request->_054.mLength += 9;
            message[0] = UNK_80352998_SETUP;
            message[1] = 3;
            message[2] = 0;
            u32 messageLength = SOHtoNl(state->_108._000._000 * 4 + 4);
            memcpy(message + 3, (u8 *)&messageLength + 2, 2);
            message[5] = UNK_80352BB0_ENCRYPTED_NUMBER;
            u32 numberLength = SOHtoNl(state->_108._000._000 * 4);
            memcpy(message + 6, (u8 *)&numberLength + 1, 3);
            fn_80339694(&state->_108,
                        state->_6A4,
                        sizeof(state->_6A4),
                        (u8 *)request->_054.mData + request->_054.mLength);
            request->_054.mLength += state->_108._000._000 * 4;
            fn_80336CE4(&state->_5A4, message + ENCRYPTED_HEADER_SIZE, state->_108._000._000 * 4 + 4);
            fn_8033C68C(&state->_5FC, message + ENCRYPTED_HEADER_SIZE, state->_108._000._000 * 4 + 4);

            message = (u8 *)request->_054.mData + request->_054.mLength;
            message[0] = UNK_80352998_ENCRYPTED;
            message[1] = 3;
            message[2] = 0;
            message[3] = 0;
            message[4] = 1;
            request->_054.mLength += ENCRYPTED_HEADER_SIZE;
            request->_054.mData[request->_054.mLength++] = 1;
            fn_803520FC(state);

            // UNK_80352BB0_HASHES: the two hashes of all these messages, and the hash of the message, all encrypted.
            message = (u8 *)request->_054.mData + request->_054.mLength;
            message[0] = UNK_80352998_SETUP;
            message[1] = 3;
            message[2] = 0;
            message[3] = 0;
            message[4] = HASHES_MESSAGE_SIZE + DIGEST_SIZE;
            request->_054.mLength += ENCRYPTED_HEADER_SIZE;
            request->_054.mData[request->_054.mLength++] = UNK_80352BB0_HASHES;
            lengthBytes = (u8 *)request->_054.mData + request->_054.mLength;
            u32 hashesLength = SOHtoNl(DIGEST_SIZE + SECOND_DIGEST_SIZE);
            memcpy(lengthBytes, (u8 *)&hashesLength + 1, 3);
            request->_054.mLength += 3;
            fn_80336CE4(&state->_5A4, (const u8 *)"CLNT", 4);
            fn_80336CE4(&state->_5A4, state->_6D4, sizeof(state->_6D4));
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336DD0(digest, &state->_5A4);
            fn_8033C68C(&state->_5FC, (const u8 *)"CLNT", 4);
            fn_8033C68C(&state->_5FC, state->_6D4, sizeof(state->_6D4));
            fn_8033C68C(&state->_5FC, (const u8 *)HASH_PADDING_1, SECOND_HASH_PADDING_SIZE);
            fn_8033C49C(&state->_5FC, secondDigest);
            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_6D4, sizeof(state->_6D4));
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336DD0(digest, &state->_5A4);
            fn_8033C430(&state->_5FC);
            fn_8033C68C(&state->_5FC, state->_6D4, sizeof(state->_6D4));
            fn_8033C68C(&state->_5FC, (const u8 *)HASH_PADDING_2, SECOND_HASH_PADDING_SIZE);
            fn_8033C68C(&state->_5FC, secondDigest, sizeof(secondDigest));
            fn_8033C49C(&state->_5FC, secondDigest);
            memcpy(request->_054.mData + request->_054.mLength, digest, sizeof(digest));
            request->_054.mLength += sizeof(digest);
            memcpy(request->_054.mData + request->_054.mLength, secondDigest, sizeof(secondDigest));
            request->_054.mLength += sizeof(secondDigest);

            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_320, DIGEST_SIZE);
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, state->_310, sizeof(state->_310));
            header[0] = UNK_80352998_SETUP;
            header[1] = 0;
            header[2] = HASHES_MESSAGE_SIZE;
            header[3] = UNK_80352BB0_HASHES;
            header[4] = 0;
            header[5] = 0;
            header[6] = DIGEST_SIZE + SECOND_DIGEST_SIZE;
            fn_80336CE4(&state->_5A4, header, sizeof(header));
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336CE4(&state->_5A4, secondDigest, sizeof(secondDigest));
            fn_80336DD0(digest, &state->_5A4);
            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_320, DIGEST_SIZE);
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336DD0(digest, &state->_5A4);
            memcpy(request->_054.mData + request->_054.mLength, digest, sizeof(digest));
            request->_054.mLength += sizeof(digest);
            memset(state->_310, 0, sizeof(state->_310));
            u32 one = SOHtoNl(1);
            memcpy(state->_310 + 4, &one, 4);
            fn_8033C2A4(&state->_3A0,
                        message + ENCRYPTED_HEADER_SIZE,
                        message + ENCRYPTED_HEADER_SIZE,
                        HASHES_MESSAGE_SIZE + DIGEST_SIZE);
        } else if (type == UNK_80352BB0_HASHES) {
            // The hashes of the other side are not checked.
            buffer->_10 = buffer->mLength;
        } else {
            return UNK_80350C2C_FAILED;
        }
    }
    if (buffer->_10 == buffer->mLength) {
        return UNK_80350C2C_SUCCESS;
    }
    return UNK_80350C2C_FAILED;
}

// TODO Name: sets the result of a request from the status in the answer
void fn_80353C6C(Unk80351284 *request) {
    switch (request->_114 / 100) {
        case 1: return;
        case 2: return;
        case 3: return;
        case 4:
            switch (request->_114) {
                case 401: request->_03C = UNK_80353C6C_401; break;
                case 403: request->_03C = UNK_80353C6C_403; break;
                case 404:
                case 410: request->_03C = UNK_80353C6C_404; break;
                default:  request->_03C = UNK_80353C6C_4XX; break;
            }
            break;
        case 5: request->_03C = UNK_80353C6C_5XX; break;
    }
}

// TODO Name: continues a request, and returns whether it is over
BOOL fn_80353D2C(Unk80351284 *request) {
    if (request->_150) {
        return FALSE;
    }
    request->_150 = TRUE;
    if (request->_010 == UNK_80353D2C_START) {
        fn_80355AE8(request);
    }
    if (request->_010 == UNK_80353D2C_FIND_HOST) {
        fn_80355BA4(request);
    }
    if (request->_010 == UNK_80353D2C_WAIT_HOST) {
        fn_80355CA8(request);
    }
    if (request->_010 == UNK_80353D2C_CONNECT) {
        fn_80355D48(request);
    }
    if (request->_010 == UNK_80353D2C_ENCRYPT) {
        fn_80355F58(request);
    }
    if (request->_010 == UNK_80353D2C_SEND) {
        fn_80356090(request);
    }
    if (request->_010 == UNK_80353D2C_SEND_ELEMENTS) {
        fn_80356364(request);
    }
    if (request->_010 == UNK_80353D2C_WAIT_ANSWER) {
        fn_8035645C(request);
    }
    if (request->_010 == UNK_80353D2C_STATUS) {
        fn_8035662C(request);
    }
    if (request->_010 == UNK_80353D2C_HEADERS) {
        fn_80356B00(request);
    }
    if (request->_010 == UNK_80353D2C_DATA) {
        fn_80357074(request);
    }
    if (request->_12C != NULL) {
        fn_80351C94(request);
    }

    BOOL over = request->_120;
    if (request->_03C == UNK_80353C6C_18 && !over && !fn_8033884C(request->_04C)) {
        request->_120 = TRUE;
    }
    if (request->_120) {
        fn_80353C6C(request);
        fn_803511C4(request);
        fn_80351A24(request);
    } else {
        request->_150 = FALSE;
    }
    return over;
}

// TODO Name: starts the http library. Only the first call does more than count
void fn_80353EC8() {
    fn_803512EC();
    lbl_80640398++;
    if (lbl_80640398 == 1) {
        fn_803512E4();
        lbl_8063E650 = 125;
        lbl_8063E654 = 250;
    } else {
        fn_803512F0();
    }
}

// TODO Name: ends the http library, at the last of as many calls as fn_80353EC8 had
void fn_80353F18() {
    fn_803512EC();
    lbl_80640398--;
    if (lbl_80640398 == 0) {
        fn_80351DD8();
        if (lbl_80640384 != NULL) {
            fn_80339338(lbl_80640384);
            lbl_80640384 = NULL;
        }
        fn_803512F0();
        fn_803512E8();
    } else {
        fn_803512F0();
    }
}

// TODO Name: starts a request whose answer is kept in memory
s32 fn_80353F74(const char *address, BOOL wait, Unk803511C4Callback callback, void *param) {
    return fn_80353FB8(address, NULL, NULL, 0, NULL, FALSE, wait, NULL, callback, param);
}

// TODO Name: continues each request
void fn_803541D0() {
    fn_80351C08(fn_80353D2C);
}

// TODO Name: ends a request without a call of its functions
void fn_803541DC(s32 index) {
    Unk80351284 *request = fn_80351B98(index);
    if (request != NULL) {
        fn_80351A24(request);
    }
}

// TODO Name: sets the time after which fn_80357074 stops reading
void fn_80354208(s32 index, u32 time) {
    Unk80351284 *request = fn_80351B98(index);
    if (request != NULL) {
        request->_184 = time;
    }
}

// TODO Name: whether the elements to send are freed with the request
BOOL fn_80354240(const Unk80354240 *elements) {
    return elements->_18;
}

// TODO Name: frees the elements to send
void fn_80354248(Unk80354240 *elements) {
    fn_80335E54(elements->_00);
    fn_80339338(elements);
}

// Adds the bytes that make a length a multiple of 4.
static inline void addPadding(s32 *total, s32 length) {
    s32 padding = 4 - length % 4;
    if (padding != 4) {
        *total += padding;
    }
}

// TODO Name: number of bytes to send for the elements, joined by one byte each
s32 fn_803542DC(Unk80351284 *request) {
    const Unk80354240 *elements = request->_160;
    s32 i;
    s32 total = 0;
    s32 count = fn_80335EE8(elements->_00);

    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        const Unk803542DC *element = (const Unk803542DC *)fn_80335EF0(elements->_00, i);
        if (element->_00 == UNK_803542DC_TEXT) {
            total += strlen(element->_04);
            total += element->mText._0C;
            total += element->mText._14 * 2;
            total++;
        } else if (element->_00 == UNK_803542DC_BUFFER) {
            total += fn_8033CDE4((const Unk8033CDDC *)element->_08);
        }
    }
    return total + count - 1;
}

// TODO Name: number of bytes to send for the elements, with what comes before each one and after the last one
s32 fn_803543A0(Unk80351284 *request) {
    const Unk80354240 *elements = request->_160;
    s32 i;
    s32 length;
    s32 total = 0;
    s32 count;

    if (lbl_806403A0 == 0) {
        if (elements->_14) {
            lbl_806403A0 = 12;
            lbl_806403A4 = 12;
            lbl_806403A8 = 12;
            lbl_806403B0 = 12;
            lbl_806403AC = 0;
        } else {
            lbl_806403A0 = strlen("--Qr4G823s23d---<<><><<<>--7d118e0536");
            lbl_806403A4 = lbl_806403A0 + 47;
            lbl_806403A8 = lbl_806403A0 + 76;
            lbl_806403B0 = 0;
            lbl_806403AC = lbl_806403A0 + 4;
        }
    }
    count = fn_80335EE8(elements->_00);
    for (i = 0; i < count; i++) {
        const Unk803542DC *element = (const Unk803542DC *)fn_80335EF0(elements->_00, i);
        if (element->_00 == UNK_803542DC_TEXT) {
            total += lbl_806403A4;
            total += strlen(element->_04);
            total += element->mText._0C;
        } else if (element->_00 == UNK_803542DC_FILE) {
            total += lbl_806403A8;
            total += strlen(element->_04);
            total += strlen(element->mFile._10);
            length = ((const Unk80354720 *)fn_80335EF0(request->_164, i))->_C;
            total += length;
            if (!elements->_14) {
                total += strlen(element->mFile._0C);
            }
            if (elements->_14) {
                addPadding(&total, strlen(element->_04));
                addPadding(&total, strlen(element->mFile._10));
                addPadding(&total, length);
            }
        } else if (element->_00 == UNK_803542DC_2) {
            total += lbl_806403A8;
            total += strlen(element->_04);
            total += strlen(element->m2._14);
            total += element->m2._0C;
            if (!elements->_14) {
                total += strlen(element->m2._10);
            }
            if (elements->_14) {
                addPadding(&total, strlen(element->_04));
                addPadding(&total, strlen(element->m2._14));
                addPadding(&total, element->m2._0C);
            }
        } else if (element->_00 == UNK_803542DC_BUFFER) {
            total += lbl_806403B0;
            total += fn_8033CDE4((const Unk8033CDDC *)element->_08);
            addPadding(&total, fn_8033CDE4((const Unk8033CDDC *)element->_08));
            total += strlen("cid:id0");
            addPadding(&total, strlen("cid:id0"));
            total += strlen("http://schemas.xmlsoap.org/soap/envelope/");
            addPadding(&total, strlen("http://schemas.xmlsoap.org/soap/envelope/"));
        } else {
            return 0;
        }
    }
    return total + lbl_806403AC;
}

// TODO Name: prepares an element for sending. Finds the length of a file
BOOL fn_80354720(Unk80354720 *element) {
    Unk803542DCType type = element->_0->_00;

    element->_4 = -1;
    if (type != UNK_803542DC_TEXT) {
        if (type == UNK_803542DC_FILE) {
            if (element->_8 == NULL) {
                return FALSE;
            }
            if (fseek(element->_8, 0, SEEK_END) != 0) {
                return FALSE;
            }
            element->_C = ftell(element->_8);
            if (element->_C == -1) {
                return FALSE;
            }
            fn_801CA0F4(element->_8);
        } else if (type != UNK_803542DC_2 && type != UNK_803542DC_BUFFER) {
            return FALSE;
        }
    }
    return TRUE;
}

// Closes the file of an element.
static inline void closeElement(Unk80354720 *element) {
    if (element->_0->_00 == UNK_803542DC_TEXT) {
        return;
    }
    if (element->_0->_00 == UNK_803542DC_FILE) {
        if (element->_8 != NULL) {
            fclose(element->_8);
        }
        element->_8 = NULL;
    }
}

// Returns the number of bytes to send for the elements of a request.
static inline s32 getLength(Unk80351284 *request) {
    if (request->_160 == NULL) {
        return 0;
    }
    if (request->_160->_0C) {
        return fn_803543A0(request);
    }
    return fn_803542DC(request);
}

// TODO Name: prepares the elements of a request to be sent
BOOL fn_803547DC(Unk80351284 *request) {
    Unk80354720 element;
    s32 count;
    s32 i;

    if (request->_160 == NULL) {
        return FALSE;
    }
    request->_168 = 0;
    request->_16C = 0;
    request->_170 = 0;
    request->_180 = FALSE;
    request->_174 = request->_160->_04;
    request->_178 = request->_160->_08;
    count = fn_80335EE8(request->_160->_00);
    request->_164 = fn_80335DB8(sizeof(Unk80354720), count, NULL);
    if (request->_164 == NULL) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        Unk803542DC *source = (Unk803542DC *)fn_80335EF0(request->_160->_00, i);
        memset(&element, 0, sizeof(element));
        element._0 = source;
        if (!fn_80354720(&element)) {
            for (i--; i >= 0; i--) {
                closeElement((Unk80354720 *)fn_80335EF0(request->_164, i));
            }
            fn_80335E54(request->_164);
            request->_164 = NULL;
            return FALSE;
        }
        fn_80335F20(request->_164, &element);
    }
    request->_170 = getLength(request);
    request->_17C = TRUE;
    return TRUE;
}

// TODO Name: sends an element of type UNK_803542DC_TEXT. If _10 of the element is set, and neither _0C nor _10 of
// Unk80354240 is, a space becomes "+", and the characters that are not in lbl_8044BFF8 become "%" and two digits
Unk80351638Result fn_80354A68(Unk80354720 *element, Unk80351284 *request) {
    if (element->_0->mText._0C == 0) {
        return UNK_80351638_SENT;
    }
    if (!request->_160->_0C && !request->_160->_10 && element->_0->mText._10) {
        const char *text = (const char *)element->_0->_08;
        static char digits[] = "0123456789ABCDEF";
        char code[4] = "%00";
        s32 character;
        Unk80350ABC *buffer = !request->_190._04 ? &request->_054 : &request->_078;
        while ((character = *text) != '\0') {
            if (strchr(lbl_8044BFF8, character) != NULL) {
                fn_80350EAC(buffer, character);
            } else if (character == ' ') {
                fn_80350EAC(buffer, '+');
            } else {
                code[1] = digits[character / 16];
                code[2] = digits[character % 16];
                fn_80350ABC(buffer, code, 3);
            }
            text++;
        }
    } else {
        if (fn_80351638(request, (const char *)element->_0->_08, element->_0->mText._0C) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        return UNK_80351638_SENT;
    }
    if (!request->_190._04) {
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 == request->_054.mLength) {
            fn_80351030(&request->_054);
        }
        return UNK_80351638_SENT;
    }
    return UNK_80351638_SENT;
}

// TODO Name: sends an element of type UNK_803542DC_BUFFER
Unk80351638Result fn_80354C14(Unk80354720 *element, Unk80351284 *request) {
    s32 length;
    const Unk8033CDDC *buffer = (const Unk8033CDDC *)element->_0->_08;
    char padding[3] = {0};
    s32 count = 0;

    if (request->_160->_14) {
        count = 4 - fn_8033CDE4(buffer) % 4;
        if (count == 4) {
            count = 0;
        }
    }
    if (!request->_190._04) {
        length = fn_8033CDE4(buffer);
        if (fn_80351638(request, fn_8033CDDC(buffer), length) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        return UNK_80351638_SENT;
    }
    length = fn_8033CDE4(buffer);
    if (!fn_80350ABC(&request->_078, fn_8033CDDC(buffer), length) || !fn_80350ABC(&request->_078, padding, count) ||
        !fn_80350C2C(&request->_054, request->_078.mData, request->_078.mLength)) {
        return UNK_80351638_FAILED;
    }
    fn_80351030(&request->_078);
    if (!fn_80351054(request)) {
        return UNK_80351638_FAILED;
    }
    if (request->_054._10 == request->_054.mLength) {
        fn_80351030(&request->_054);
    }
    return UNK_80351638_SENT;
}

// TODO Name: sends an element of type UNK_803542DC_FILE
Unk80351638Result fn_80354DA8(Unk80354720 *element, Unk80351284 *request) {
    char data[0x1000];
    s32 size;
    Unk80351638Result result;

    do {
        size = fn_801C9584(data, 1, sizeof(data), element->_8);
        if (size <= 0) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_FILE_ERROR;
            return UNK_80351638_FAILED;
        }
        element->_4 += size;
        if (element->_4 > element->_C) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_FILE_ERROR;
            return UNK_80351638_FAILED;
        }
        result = fn_80351638(request, data, size);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (element->_4 == element->_C) {
            if (request->_160->_14) {
                char padding[3] = {0};
                s32 count = 4 - element->_C % 4;
                if (count != 4 && count > 0) {
                    if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                        return UNK_80351638_FAILED;
                    }
                }
            }
            return UNK_80351638_SENT;
        }
    } while (result == UNK_80351638_SENT);
    return UNK_80351638_LATER;
}

// TODO Name: sends an element of type UNK_803542DC_TEXT
Unk80351638Result fn_80354EE8(Unk80354720 *element, Unk80351284 *request) {
    s32 size;
    Unk80351638Result result;

    if (element->_0->mText._0C == 0) {
        return UNK_80351638_SENT;
    }
    if (!request->_190._04) {
        do {
            size = fn_8035157C(request, (char *)element->_0->_08 + element->_4, element->_0->mText._0C - element->_4);
            if (size == -1) {
                return UNK_80351638_FAILED;
            }
            element->_4 += size;
            if (element->_0->mText._0C == element->_4) {
                if (request->_160->_14) {
                    char padding[3] = {0};
                    s32 count = 4 - element->_0->mText._0C % 4;
                    if (count != 4 && count > 0) {
                        if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                            return UNK_80351638_FAILED;
                        }
                    }
                }
                return UNK_80351638_SENT;
            }
        } while (size != 0);
        return UNK_80351638_LATER;
    }
    do {
        size = ENCRYPTED_SIZE_LIMIT;
        if (size > element->_0->mText._0C - element->_4) {
            size = element->_0->mText._0C - element->_4;
        }
        result = fn_80351638(request, (char *)element->_0->_08 + element->_4, size);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        element->_4 += size;
        if (element->_0->mText._0C == element->_4) {
            if (request->_160->_14) {
                char padding[3] = {0};
                s32 count = 4 - element->_0->mText._0C % 4;
                if (count != 4 && count > 0) {
                    if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                        return UNK_80351638_FAILED;
                    }
                }
            }
            return UNK_80351638_SENT;
        }
    } while (result == UNK_80351638_SENT);
    return UNK_80351638_LATER;
}

// TODO Name: sends the elements of a request
Unk80351638Result fn_803556F0(Unk80351284 *request) {
    s32 count = fn_80335EE8(request->_164);
    Unk80351638Result result;

    if (request->_054._10 < request->_054.mLength) {
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 < request->_054.mLength) {
            return UNK_80351638_LATER;
        }
        fn_80351030(&request->_054);
        if (request->_17C) {
            return UNK_80351638_3;
        }
        if (request->_168 == count) {
            return UNK_80351638_SENT;
        }
    }
    if (request->_17C) {
        if (request->_160->_0C || request->_160->_10) {
            result = fn_80351638(request, "\r\n", strlen("\r\n"));
            if (result == UNK_80351638_FAILED) {
                return UNK_80351638_FAILED;
            }
            if (result == UNK_80351638_LATER) {
                return UNK_80351638_LATER;
            }
            if (request->_17C == TRUE) {
                return UNK_80351638_3;
            }
        } else {
            request->_17C = FALSE;
        }
    }
    for (; request->_168 < count; request->_168++) {
        Unk80354720 *element = (Unk80354720 *)fn_80335EF0(request->_164, request->_168);
        result = fn_803550E0(element, request, request->_168 == 0, request->_168 == fn_80335EE8(request->_164) - 1);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (result == UNK_80351638_LATER) {
            return UNK_80351638_LATER;
        }
    }
    if (request->_190._04 && request->_078.mLength > 0) {
        if (!fn_80350C2C(&request->_054, request->_078.mData, request->_078.mLength)) {
            return UNK_80351638_FAILED;
        }
        fn_80351030(&request->_078);
    }
    if (request->_160->_0C && !request->_160->_14) {
        if (fn_80351638(request,
                        "\r\n--Qr4G823s23d---<<><><<<>--7d118e0536--\r\n",
                        strlen("\r\n--Qr4G823s23d---<<><><<<>--7d118e0536--\r\n")) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
    }
    if (request->_054._10 < request->_054.mLength) {
        return UNK_80351638_LATER;
    }
    return UNK_80351638_SENT;
}

// TODO Name: finds the host, the port and the rest in the address of a request
BOOL fn_8035593C(Unk80351284 *request) {
    char *text;
    char *space;
    s32 length;
    char last;

    if (request == NULL) {
        return FALSE;
    }
    if (request->_014 == NULL) {
        return FALSE;
    }
    text = request->_014;
    if (strncmp(text, "http://", 7) == 0) {
        request->_028 = 0;
        text += 7;
    } else if (strncmp(text, "https://", 8) == 0) {
        request->_028 = 1;
        text += 8;
    } else {
        return FALSE;
    }
    length = strcspn(text, ":/");
    last = text[length];
    text[length] = '\0';
    request->_018 = fn_80338F04(text);
    if (request->_018 == NULL) {
        return FALSE;
    }
    text[length] = last;
    text += length;
    if (*text == ':') {
        text++;
        request->_020 = atoi(text);
        if (request->_020 == 0) {
            return FALSE;
        }
        do {
            text++;
        } while (*text != '\0' && *text != '/');
    } else if (request->_028 == 1) {
        request->_020 = 443;
    } else {
        request->_020 = 80;
    }
    if (*text == '\0') {
        text = "/";
    }
    request->_024 = fn_80338F04(text);
    while ((space = strchr(request->_024, ' ')) != NULL) {
        *space = '+';
    }
    return request->_024 != NULL;
}

// TODO Name: state UNK_80353D2C_START
void fn_80355AE8(Unk80351284 *request) {
    fn_8035124C(request, NULL, 0);
    fn_80338FD0();
    if (!fn_8035593C(request)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ADDRESS;
        return;
    }
    if (request->_028 == 1 && !request->_190._04) {
        fn_80351EA0(request->_004, TRUE);
    } else if (request->_028 != 1 && request->_190._04) {
        fn_80351EA0(request->_004, FALSE);
    }
    request->_010 = UNK_80353D2C_FIND_HOST;
    fn_8035124C(request, NULL, 0);
}

// TODO Name: state UNK_80353D2C_FIND_HOST
void fn_80355BA4(Unk80351284 *request) {
    const char *host;

    if (request->_1B0 != NULL) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
        return;
    }
    if (request->_188 != NULL) {
        host = request->_188;
    } else if (lbl_80640384 != NULL) {
        host = lbl_80640384;
    } else {
        host = request->_018;
    }
    request->_01C = fn_80337F70(host);
    if (request->_01C == 0xFFFFFFFF) {
        if (fn_80338C14(host, &request->_1B0) == -1) {
            request->_1B0 = NULL;
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_NO_HOST;
            return;
        }
    }
    if (request->_01C == 0xFFFFFFFF) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
        return;
    }
    request->_010 = UNK_80353D2C_CONNECT;
    fn_8035124C(request, NULL, 0);
}

// TODO Name: state UNK_80353D2C_WAIT_HOST
void fn_80355CA8(Unk80351284 *request) {
    request->_01C = fn_80338E10(request->_1B0);
    if (request->_01C == 0xFFFFFFFF) {
        request->_1B0 = NULL;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_NO_HOST;
    } else if (request->_01C == 0) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
    } else {
        request->_1B0 = NULL;
        request->_010 = UNK_80353D2C_CONNECT;
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: state UNK_80353D2C_CONNECT
void fn_80355D48(Unk80351284 *request) {
    if (request->_04C == -1) {
        request->_04C = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, SO_IPPROTO_TCP);
        if (request->_04C == -1) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            request->_050 = fn_80337FA8(request->_04C);
            return;
        }
        if (!fn_80338654(request->_04C, FALSE)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            request->_050 = fn_80337FA8(request->_04C);
            return;
        }
        if (request->_158) {
            fn_803386CC(request->_04C, lbl_8063E650);
        }

        SOSockAddrIn address;
        memset(&address, 0, sizeof(address));
        address.family = SO_PF_INET;
        if (request->_188 != NULL) {
            address.port = SOHtoNs(request->_18C);
        } else if (lbl_80640384 != NULL) {
            address.port = SOHtoNs(lbl_80640380);
        } else {
            address.port = SOHtoNs(request->_020);
        }
        address.addr.addr = request->_01C;
        if (fn_80337CDC(request->_04C, &address, sizeof(address)) == -1) {
            s32 error = fn_80337FA8(request->_04C);
            if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_NOT_CONNECTED;
                request->_050 = error;
                return;
            }
        }
    }

    BOOL writable;
    BOOL failed;
    s32 result = fn_80337FB0(request->_04C, NULL, &writable, &failed);
    if (result == -1 || (result == 1 && failed)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_NOT_CONNECTED;
        if (result == -1) {
            request->_050 = fn_80337FA8(request->_04C);
        } else {
            request->_050 = 0;
        }
        return;
    }
    if (result == 1 && writable) {
        if (!request->_190._04) {
            request->_010 = UNK_80353D2C_SEND;
        } else {
            request->_010 = UNK_80353D2C_ENCRYPT;
        }
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: state UNK_80353D2C_ENCRYPT
void fn_80355F58(Unk80351284 *request) {
    char data[1025];
    s32 length;

    if (!request->_190._08 && request->_190._10(request, &request->_190) == UNK_80350C2C_FAILED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_ENCRYPTION;
        return;
    }
    if (request->_054._10 < request->_054.mLength) {
        if (!fn_80351054(request)) {
            return;
        }
        if (request->_054._10 < request->_054.mLength) {
            return;
        }
        fn_80351030(&request->_054);
    }
    length = sizeof(data);
    Unk80351444Result result = fn_80351444(request, data, &length);
    if (result == UNK_80351444_CLOSED || result == UNK_80351444_FAILED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_ENCRYPTION;
        return;
    }
    if (result == UNK_80351444_DATA) {
        if (!fn_80350ABC(&request->_0C0, data, length)) {
            return;
        }
        if (!fn_803512F4(request)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_ENCRYPTION;
            return;
        }
        if (request->_190._0C) {
            request->_010 = UNK_80353D2C_SEND;
            fn_8035124C(request, NULL, 0);
        }
    }
}

// TODO Name: state UNK_80353D2C_SEND_ELEMENTS
void fn_80356364(Unk80351284 *request) {
    s32 sentBefore = request->_16C;
    Unk80351638Result result = fn_803556F0(request);

    if (result == UNK_80351638_FAILED) {
        BOOL readable = FALSE;
        fn_8035498C(request);
        if (fn_80337FB0(request->_04C, &readable, NULL, NULL) == 1 && readable) {
            request->_010 = UNK_80353D2C_STATUS;
            fn_8035124C(request, NULL, 0);
        }
    } else if (result == UNK_80351638_3) {
        request->_17C = FALSE;
    } else {
        if (sentBefore != request->_16C) {
            fn_80351284(request);
        }
        if (result == UNK_80351638_SENT) {
            fn_8035498C(request);
            request->_180 = TRUE;
            request->_010 = UNK_80353D2C_WAIT_ANSWER;
            fn_8035124C(request, NULL, 0);
        }
    }
}

// TODO Name: state UNK_80353D2C_WAIT_ANSWER
void fn_8035645C(Unk80351284 *request) {
    BOOL readable;
    BOOL failed;
    s32 result = fn_80337FB0(request->_04C, &readable, NULL, &failed);

    if (result == -1 || (result == 1 && failed)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        if (result == -1) {
            request->_050 = fn_80337FA8(request->_04C);
        } else {
            request->_050 = 0;
        }
        return;
    }
    if (result == 1 && readable) {
        request->_010 = UNK_80353D2C_STATUS;
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: reads the first line of the answer
BOOL fn_80356514(Unk80351284 *request) {
    s32 major;
    s32 minor;
    s32 status;
    s32 offset;

    if (sscanf(request->_09C.mData, "HTTP/%d.%d %d%n", &major, &minor, &status, &offset) != 3 || major < 1 ||
        status < 100 || status >= 600) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ANSWER;
        return FALSE;
    }

    char character;
    while ((character = request->_09C.mData[offset]) != '\0' && isspace(character)) {
        offset++;
    }
    request->_10C = major;
    request->_110 = minor;
    request->_114 = status;
    request->_118 = offset;
    return TRUE;
}

// TODO Name: state UNK_80353D2C_STATUS
void fn_8035662C(Unk80351284 *request) {
    char data[1024];
    s32 length = sizeof(data);
    Unk80351444Result result = fn_80351444(request, data, &length);

    if (result == UNK_80351444_FAILED) {
        return;
    }
    if (result == UNK_80351444_NOTHING) {
        return;
    }
    if (result == UNK_80351444_DATA) {
        if (request->_190._04) {
            if (!fn_80350ABC(&request->_0C0, data, length)) {
                return;
            }
            if (!fn_803512F4(request)) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_ENCRYPTION;
                return;
            }
        } else if (!fn_80350ABC(&request->_09C, data, length)) {
            return;
        }
    }

    char *lineEnd = strstr(request->_09C.mData, "\r\n");
    if (lineEnd != NULL) {
        *lineEnd = '\0';
        s32 lineLength = lineEnd - request->_09C.mData;
        if (!fn_80356514(request)) {
            return;
        }
        request->_11C = lineLength + 2;
        if (request->_114 == 100 && request->_17C) {
            request->_17C = FALSE;
            fn_80351030(&request->_09C);
            request->_010 = UNK_80353D2C_SEND_ELEMENTS;
            fn_8035124C(request, NULL, 0);
            return;
        }
        request->_010 = UNK_80353D2C_HEADERS;
        fn_8035124C(request, NULL, 0);
    } else if (result == UNK_80351444_CLOSED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ANSWER;
        request->_050 = fn_80337FA8(request->_04C);
    }
}

// TODO Name: keeps the data that comes, and gives it to the function at 0x40
BOOL fn_803567B0(Unk80351284 *request, const char *data, s32 length) {
    const char *givenData = NULL;
    s32 givenLength = 0;

    request->_124 += length;
    if (request->_124 == request->_128 || request->_154) {
        request->_120 = TRUE;
    }
    if (request->_00C == UNK_803567B0_KEEP) {
        if (!fn_80350ABC(&request->_0E4, data, length)) {
            return FALSE;
        }
        givenData = request->_0E4.mData;
        givenLength = request->_0E4.mLength;
    } else if (request->_00C == UNK_803567B0_1) {
        if (length != 0) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_13;
            return FALSE;
        }
        givenData = data;
        givenLength = length;
    } else if (request->_00C == UNK_803567B0_GIVE) {
        givenData = data;
        givenLength = length;
    }
    fn_8035124C(request, givenData, givenLength);
    return TRUE;
}

// Adds characters to the size of the next part, cut if there are too many.
static inline void addSizeText(Unk80351284 *request, const char *data, s32 length) {
    if (length != 0 && request->_144 < (s32)sizeof(request->_138) - 1) {
        if ((s32)sizeof(request->_138) - 1 - request->_144 < length) {
            length = (s32)sizeof(request->_138) - 1 - request->_144;
        }
        memcpy(request->_138 + request->_144, data, length);
        request->_144 += length;
        request->_138[request->_144] = '\0';
    }
}

// Returns the number that a text in hexadecimal starts with, or -1.
static inline s32 readSize(const char *text) {
    s32 size;
    if (sscanf(text, "%x", &size) != 1) {
        return -1;
    }
    return size;
}

// TODO Name: handles data that was received, in parts if the answer has "Transfer-Encoding: chunked"
BOOL fn_80356894(Unk80351284 *request, const char *data, s32 length) {
    s32 size;
    const char *end;

    if (request->_134) {
        while (length > 0) {
            if (request->_14C == UNK_80356894_SIZE) {
                end = strchr(data, '\n');
                if (end != NULL) {
                    addSizeText(request, data, end - data);
                    end++;
                    length -= end - data;
                    data = end;
                    request->_148 = readSize(request->_138);
                    if (request->_148 == -1) {
                        request->_120 = TRUE;
                        request->_03C = UNK_80353C6C_BAD_ANSWER;
                        return FALSE;
                    }
                    if (request->_148 == 0) {
                        request->_14C = UNK_80356894_END;
                    } else {
                        request->_14C = UNK_80356894_DATA;
                    }
                } else {
                    addSizeText(request, data, length);
                    return TRUE;
                }
            } else if (request->_14C == UNK_80356894_DATA) {
                size = request->_148 < length ? request->_148 : length;
                if (!fn_803567B0(request, data, size)) {
                    return FALSE;
                }
                data += size;
                length -= size;
                request->_148 -= size;
                if (request->_148 == 0) {
                    request->_14C = UNK_80356894_DATA_END;
                }
            } else if (request->_14C == UNK_80356894_DATA_END) {
                end = strchr(data, '\n');
                if (end == NULL) {
                    return TRUE;
                }
                end++;
                length -= end - data;
                data = end;
                request->_138[0] = '\0';
                request->_144 = 0;
                request->_148 = 0;
                request->_14C = UNK_80356894_SIZE;
            } else if (request->_14C == UNK_80356894_END) {
                request->_120 = TRUE;
                return TRUE;
            } else {
                return FALSE;
            }
        }
        return TRUE;
    }
    return fn_803567B0(request, data, length);
}

// TODO Name: state UNK_80353D2C_DATA
void fn_80357074(Unk80351284 *request) {
    char data[0x2000];
    s32 length;
    u32 start = fn_80338FD8();
    u32 elapsed = 0;

    while (!request->_120 && elapsed < request->_184) {
        length = sizeof(data);
        Unk80351444Result result = fn_80351444(request, data, &length);
        if (result == UNK_80351444_FAILED) {
            return;
        }
        if (result == UNK_80351444_NOTHING) {
            return;
        }
        if (result == UNK_80351444_CLOSED) {
            request->_120 = TRUE;
            if (request->_128 > 0 && request->_124 < request->_128) {
                request->_03C = UNK_80353C6C_INCOMPLETE;
            }
            return;
        }
        if (request->_190._04) {
            if (!fn_80350ABC(&request->_0C0, data, length)) {
                return;
            }
            request->_09C.mLength = request->_09C._10;
            if (!fn_803512F4(request)) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_ENCRYPTION;
                return;
            }
            s32 decryptedLength = request->_09C.mLength - request->_09C._10;
            if (decryptedLength != 0) {
                if (!fn_80356894(request, request->_09C.mData + request->_09C._10, decryptedLength)) {
                    return;
                }
            }
        } else if (!fn_80356894(request, data, length)) {
            return;
        }
        elapsed = fn_80338FD8() - start;
    }
}

// Copies a text, with '/' in place of '\\'.
static inline char *copyText(const char *text) {
    char *c;
    char *copy;
    if (text == NULL) {
        return NULL;
    }
    c = fn_80338F04(text);
    copy = c;
    while (*c != '\0') {
        if (*c == '\\') {
            *c = '/';
        }
        c++;
    }
    return copy;
}

static inline void setValue(Unk803571CC *element, const void *value) {
    if (element->_04 == UNK_803571CC_INTEGER) {
        element->_10.mInteger = *(const s32 *)value;
    } else if (element->_04 == UNK_803571CC_FLOAT) {
        element->_10.mFloat = *(const f64 *)value;
    } else if (element->_04 == UNK_803571CC_STRING) {
        if (element->_10.mString != NULL) {
            fn_80339338(element->_10.mString);
        }
        element->_10.mString = copyText((const char *)value);
    }
}

// Returns the string of an element, or the address of its number.
static inline void *getValue(Unk803571CC *element) {
    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_STRING) {
        return element->_10.mString;
    }
    return &element->_10;
}

static inline Unk803571CC *findElement(Unk80336828 **table, const char *name) {
    Unk803571CC key;
    if (table == NULL) {
        table = lbl_806403C8;
    }
    key._00 = (char *)name;
    return (Unk803571CC *)fn_80336B1C(*table, &key);
}

// TODO Name: adds a value to a table and returns its copy
void *fn_803571CC(Unk80336828 **table, const char *name, Unk803571CCType type, const void *value) {
    Unk803571CC element;

    if (table == NULL) {
        table = lbl_806403C8;
    }
    element._00 = fn_80338F04(name);
    element._04 = type;
    element._10.mString = NULL;
    element._08 = 1;
    setValue(&element, value);
    fn_803369D0(*table, &element);
    return getValue(findElement(table, name));
}

// TODO Name: changes a value of a table and returns its copy
void *fn_8035731C(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    element->_08 = 0;
    setValue(element, value);
    return getValue(element);
}

// Changes the value of an element, then returns what getValue gives for it.
static inline void *changeValue(Unk803571CC *element, const void *value) {
    setValue(element, value);
    return getValue(element);
}

// TODO Name: subtracts a number from a value of a table and returns the result
void *fn_803577DC(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)getValue(element) - *(const s32 *)value;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)getValue(element) - *(const f64 *)value;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: multiplies a value of a table by a number and returns the result
void *fn_80357A48(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)value * *(const s32 *)getValue(element);
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)value * *(const f64 *)getValue(element);
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: divides a value of a table by a number and returns the result
void *fn_80357CAC(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)getValue(element) / *(const s32 *)value;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)getValue(element) / *(const f64 *)value;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: adds text to the end of a value of a table and returns the result
void *fn_80357F18(Unk80336828 **table, const char *name, const char *text) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    const char *start = (const char *)getValue(element);
    char *both = (char *)fn_80339314(strlen(start) + strlen(text) + 1);
    strcpy(both, start);
    strcat(both, text);
    setValue(element, both);
    fn_80339338(both);
    return getValue(element);
}

// TODO Name: puts a number in the average that a value of a table holds
void *fn_803580A0(Unk80336828 **table, const char *name, void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        s32 sum = *(const s32 *)value + element->_08 * *(const s32 *)getValue(element);
        element->_08++;
        lbl_806403B8 = sum / element->_08;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        f64 sum = *(const f64 *)value + element->_08 * *(const f64 *)getValue(element);
        element->_08++;
        lbl_806403C0 = sum / element->_08;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// Combines each character of a text with one of lbl_8063E6F4.
static inline void changeText(char *text, s32 length) {
    s32 i;
    const char *position;

    position = lbl_8063E6F4;
    for (i = 0; i < length; i++) {
        text[i] ^= *position++;
        if (*position == '\0') {
            position = lbl_8063E6F4;
        }
    }
}

// Removes the requests after a call of their functions.
static inline void removeRequests() {
    if (lbl_806403E4 != NULL) {
        for (s32 i = fn_80335EE8(lbl_806403E4) - 1; i >= 0; i--) {
            char text[] =
                "\x13\x1D\x01\x04\0\0\0(\x1F\x06"
                "E4?\x01\x1B";
            lbl_8063E6F4 = lbl_8044C318;
            changeText(text, sizeof(text) - 1);
            fn_80359C10(i, 0, 0, text, 0);
        }
        fn_80335E54(lbl_806403E4);
        lbl_806403E4 = NULL;
    }
}

// TODO Name: closes the socket, removes the requests after a call of their functions, and frees the received text
void fn_80358364() {
    if (lbl_8063E6F0 != -1) {
        fn_80337C30(lbl_8063E6F0, 2);
        fn_80337BFC(lbl_8063E6F0);
    }
    lbl_8063E6F0 = -1;
    removeRequests();
    if (lbl_806403D4 != NULL) {
        fn_80339338(lbl_806403D4);
        lbl_806403D4 = NULL;
        lbl_806403D8 = 0;
        lbl_806403DC = 0;
    }
}

// TODO Name: whether the socket for "gamestats.gs.nintendowifi.net" exists
s32 fn_8035858C() {
    return lbl_8063E6F0 != -1;
}

// Returns the value of a key in a text, or NULL. It stays until the second call after this one.
static inline char *getText(const char *text, const char *name) {
    char key[256] = "\\";

    lbl_806403E8 ^= 1;
    strcat(key, name);
    strcat(key, "\\");
    const char *position = strstr(text, key);
    if (position == NULL) {
        return NULL;
    }
    position += strlen(key);

    char *result = lbl_80620FE8[lbl_806403E8];
    char *copy = result;
    while (*position != '\0' && *position != '\\') {
        *copy++ = *position++;
    }
    *copy = '\0';
    return result;
}

// Returns the value of a key in a text, or an empty text.
static inline const char *getTextOrEmpty(const char *text, const char *name) {
    const char *value = getText(text, name);
    return value != NULL ? value : "";
}

// Returns the index of a request in lbl_806403E4, or -1.
static inline s32 findRequest(Unk80359C10Type type, s32 localId, s32 profileId) {
    if (lbl_806403E4 == NULL) {
        return -1;
    }
    for (s32 i = 0; i < fn_80335EE8(lbl_806403E4); i++) {
        Unk80359C10 *request = (Unk80359C10 *)fn_80335EF0(lbl_806403E4, i);
        if (request->_00 == type && request->_04 == localId && request->_08 == profileId) {
            return i;
        }
    }
    return -1;
}

// TODO Name: handles an answer that starts with "\getpdr\"
void fn_80358A58(const char *text, s32) {
    s32 success = atoi(getTextOrEmpty(text, "getpdr"));
    s32 localId = atoi(getTextOrEmpty(text, "lid"));
    s32 profileId = atoi(getTextOrEmpty(text, "pid"));
    s64 time = atoi(getTextOrEmpty(text, "mod"));
    s32 request = findRequest(UNK_80359C10_GETPDR, localId, profileId);
    if (request != -1) {
        s32 length = atoi(getTextOrEmpty(text, "length"));
        const char *data = strstr(text, "\\data\\");
        if (data == NULL) {
            length = 0;
            data = "";
        } else {
            data += sizeof("\\data\\") - 1;
        }
        fn_80359C10(request, success, time, data, length);
    }
}

// TODO Name: calls the function of a request and removes the request
void fn_80359C10(s32 index, s32 success, s64 time, const char *data, s32 length) {
    if (index < 0 || index >= fn_80335EE8(lbl_806403E4)) {
        return;
    }
    Unk80359C10 *request = (Unk80359C10 *)fn_80335EF0(lbl_806403E4, index);
    if (request->_18.mAny != NULL) {
        switch (request->_00) {
            case UNK_80359C10_PAUTHR:
                request->_18.mPauthr(request->_04, request->_08, success, data, request->_14);
                break;
            case UNK_80359C10_GETPDR:
                request->_18.mGetpdr(request->_04,
                                     request->_08,
                                     request->_0C,
                                     request->_10,
                                     success,
                                     time,
                                     data,
                                     length,
                                     request->_14);
                break;
            case UNK_80359C10_SETPDR:
                request->_18.mSetpdr(request->_04,
                                     request->_08,
                                     request->_0C,
                                     request->_10,
                                     success,
                                     time,
                                     request->_14);
                break;
            case UNK_80359C10_GETPIDR: request->_18.mGetpidr(request->_04, request->_08, success, request->_14); break;
        }
    }
    fn_80336270(lbl_806403E4, index);
}

// TODO Name: returns what the callback finds for a name, or adds an integer
s32 fn_80359D64(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, s32 value) {
    const void *result;

    if (arg0 == NULL) {
        arg0 = lbl_806403D0;
    }
    if (arg0 == NULL) {
        result = &value;
    } else {
        result = callback(arg0->_0C, name, &value);
        if (result == NULL) {
            result = fn_803571CC(arg0->_0C, name, UNK_803571CC_INTEGER, &value);
        }
    }
    return *(const s32 *)result;
}

// TODO Name: the same with a floating point number
f64 fn_80359DF0(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, f64 value) {
    const void *result;

    if (arg0 == NULL) {
        arg0 = lbl_806403D0;
    }
    if (arg0 == NULL) {
        result = &value;
    } else {
        result = callback(arg0->_0C, name, &value);
        if (result == NULL) {
            result = fn_803571CC(arg0->_0C, name, UNK_803571CC_FLOAT, &value);
        }
    }
    return *(const f64 *)result;
}

// TODO Name: the same with a string
const char *fn_80359E7C(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, const char *value) {
    const void *result;

    if (arg0 == NULL) {
        arg0 = lbl_806403D0;
    }
    if (arg0 == NULL) {
        result = value;
    } else {
        result = callback(arg0->_0C, name, value);
        if (result == NULL) {
            result = fn_803571CC(arg0->_0C, name, UNK_803571CC_STRING, value);
        }
    }
    return (const char *)result;
}

// TODO Name: writes an IP address and a port, like fn_8034DB4C
const char *fn_8035A44C(u32 address, u16 port, char *string) {
    char *result;

    if (string != NULL) {
        result = string;
    } else {
        lbl_806403F0 ^= 1;
        result = lbl_806211E8[lbl_806403F0];
    }
    if (address != 0) {
        SOInAddr networkAddress;
        networkAddress.addr = address;
        if (port != 0) {
            sprintf(result, "%s:%d", SOInetNtoA(networkAddress), port);
        } else {
            sprintf(result, "%s", SOInetNtoA(networkAddress));
        }
    } else if (port != 0) {
        sprintf(result, ":%d", port);
    } else {
        result[0] = '\0';
    }
    return result;
}

// TODO Name: returns an own IP address: the first private one, else the last one
u32 fn_8035A530() {
    SOHostEnt *entry;
    SOInAddr *address;
    u32 result = 0;

    entry = fn_803388DC();
    if (entry == NULL) {
        return 0;
    }
    for (s32 i = 0;; i++) {
        address = (SOInAddr *)entry->addrList[i];
        if (address == NULL) {
            break;
        }
        if (address->addr != SOHtoNl(LOCAL_ADDRESS)) {
            result = address->addr;
            if (fn_80338A90(address)) {
                return result;
            }
        }
    }
    return result;
}

// Returns the port of a socket, or 0.
static inline u16 getPort(s32 socket) {
    SOSockAddrIn address;
    s32 length = sizeof(address);
    if (fn_80337F14(socket, &address, &length) == -1) {
        return 0;
    }
    return address.port;
}

// Writes the two addresses as text, which is not used.
static inline void formatAddresses(const Unk8035A8F4Addresses *addresses) {
    if (addresses != NULL) {
        fn_8035A44C(addresses->_0._0, addresses->_0._4, NULL);
        fn_8035A44C(addresses->_8._0, addresses->_8._4, NULL);
    }
}

// TODO Name: reads the answers and the addresses that come to a socket; returns whether some are still to come
BOOL fn_8035A5CC(s32 socket, Unk8035A8F4 *result) {
    s32 addressLength = sizeof(SOSockAddrIn);
    SOSockAddrIn address;
    Unk8035A5CC message;
    s32 length;

    if (lbl_8064040C && lbl_80640408 && lbl_80640404 && lbl_80640400 && lbl_806403FC && lbl_806403F8 && lbl_806403F4) {
        return FALSE;
    }
    if (socket != -1) {
        do {
            if (!fn_8033884C(socket)) {
                break;
            }
            length = fn_80337E04(socket, lbl_80621218, sizeof(lbl_80621218), 0, &address, &addressLength);
            if (length == -1) {
                fn_80337FA8(socket);
                break;
            }
            if (memcmp(lbl_80621218, lbl_8063E768, sizeof(message._00)) != 0) {
                return TRUE;
            }
            u8 type = lbl_80621218[offsetof(Unk8035A5CC, _07)];
            if (length < NATNEG_MESSAGE_SIZE) {
                return TRUE;
            }
            if (type == UNK_8035A5CC_ANSWER) {
                memcpy(&message, lbl_80621218, NATNEG_MESSAGE_SIZE);
                switch (message._0C) {
                    case 1:
                        lbl_8064040C = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                    case 2:
                        result->_80 = FALSE;
                        lbl_80640408 = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                    case 3:
                        result->_84 = FALSE;
                        lbl_80640404 = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                }
            } else if (type == UNK_8035A5CC_ADDRESS) {
                memcpy(&message, lbl_80621218, NATNEG_MESSAGE_SIZE);
                message._08 = SONtoHl(message._08);
                switch (message._08) {
                    case 0: lbl_80640400 = TRUE; break;
                    case 3: lbl_806403FC = TRUE; break;
                    case 1: lbl_806403F8 = TRUE; break;
                    case 2: lbl_806403F4 = TRUE; break;
                }
                result->_94[message._08]._0._0 = fn_8035A530();
                result->_94[message._08]._0._4 = SONtoHs(getPort(socket));
                result->_94[message._08]._8._0 = message._0F;
                result->_94[message._08]._8._4 = SONtoHs(message._13);
                fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                formatAddresses(&result->_94[message._08]);
            }
        } while (socket != -1);
    }
    return TRUE;
}

// TODO Name: calls fn_8035A5CC
BOOL fn_8035A8F0(s32 socket, Unk8035A8F4 *result) {
    return fn_8035A5CC(socket, result);
}

// TODO Name: compares the received addresses and ports with the own ones
BOOL fn_8035A8F4(Unk8035A8F4 *result) {
    const Unk8035A8F4Addresses *addresses = result->_94;

    result->_8C = UNK_8035A8F4_UNKNOWN;
    result->_88 = UNK_8035A8F4_ANSWERS_UNUSED;
    result->_D4 = TRUE;
    if (addresses[0]._8._0 == 0 || addresses[1]._8._0 == 0 || addresses[2]._8._0 == 0) {
        return FALSE;
    }
    if (!result->_84 && !result->_80 && addresses[0]._8._0 == addresses[0]._0._0) {
        result->_8C = UNK_8035A8F4_OWN_ADDRESS;
    } else if (addresses[0]._8._0 == addresses[0]._0._0) {
        result->_8C = UNK_8035A8F4_OWN_ADDRESS_NO_ANSWER;
    } else if (!result->_80 && !result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWERS_2_AND_3;
    } else if (result->_80 && !result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWER_3;
    } else if (!result->_80 && result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWER_2;
    } else if (result->_80 && result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_NO_ANSWER;
    } else if (result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT_NO_ANSWER_3;
    } else if (result->_80 && !result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT_NO_ANSWER_2;
    } else if (!result->_80 && !result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT;
    } else {
        result->_8C = UNK_8035A8F4_UNKNOWN;
    }
    if (addresses[0]._8._4 == addresses[0]._0._4 && addresses[1]._8._4 == addresses[1]._0._4 &&
        addresses[2]._8._4 == addresses[2]._0._4) {
        result->_90 = UNK_8035A8F4_PORTS_OWN;
    } else if (addresses[0]._8._4 == addresses[1]._8._4 && addresses[1]._8._4 == addresses[2]._8._4) {
        result->_90 = UNK_8035A8F4_PORTS_SAME;
    } else if (addresses[0]._8._4 == addresses[0]._0._4 && addresses[2]._8._4 - addresses[1]._8._4 == 1) {
        result->_90 = UNK_8035A8F4_PORTS_OWN_THEN_NEXT;
    } else if (addresses[2]._8._4 - addresses[1]._8._4 == 1) {
        result->_90 = UNK_8035A8F4_PORTS_NEXT;
    } else {
        result->_90 = UNK_8035A8F4_PORTS_UNKNOWN;
    }
    if (addresses[3]._8._4 != 0 && addresses[0]._8._4 != addresses[3]._8._4) {
        result->_D4 = FALSE;
    }
    return TRUE;
}

// TODO Name: frees lbl_80640410
void fn_8035ABB4() {
    if (lbl_80640410 != NULL) {
        fn_80335E54(lbl_80640410);
        lbl_80640410 = NULL;
    }
}

// TODO Name: the same as fn_8035A530
u32 fn_8035ABE8() {
    SOHostEnt *entry;
    SOInAddr *address;
    u32 result = 0;

    entry = fn_803388DC();
    if (entry == NULL) {
        return 0;
    }
    for (s32 i = 0;; i++) {
        address = (SOInAddr *)entry->addrList[i];
        if (address == NULL) {
            break;
        }
        if (address->addr != SOHtoNl(LOCAL_ADDRESS)) {
            result = address->addr;
            if (fn_80338A90(address)) {
                return result;
            }
        }
    }
    return result;
}

// TODO Name: reads messages for 10 seconds, then gives the result to lbl_8064042C
BOOL fn_8035B128(s32 socket) {
    BOOL waiting = TRUE;

    if (socket != -1) {
        if (fn_80338FD8() - lbl_80640428 < ADDRESS_TIME_LIMIT) {
            waiting = fn_8035A8F0(socket, &lbl_80621418);
        } else {
            waiting = FALSE;
        }
        if (!waiting) {
            BOOL success = fn_8035A8F4(&lbl_80621418);
            lbl_8064042C(success, lbl_80621418);
            lbl_8063E778 = lbl_80621418._8C;
            lbl_80640424 = lbl_80621418._90;
            if (lbl_8063E770 != -1) {
                fn_80337BFC(lbl_8063E770);
            }
            lbl_8063E770 = -1;
            if (lbl_8063E774 != -1) {
                fn_80337BFC(lbl_8063E774);
            }
            lbl_8063E774 = -1;
        }
    }
    return waiting;
}

static inline Unk8035B548 *findNegotiation(s32 id) {
    if (lbl_80640410 == NULL) {
        return NULL;
    }
    for (s32 i = 0; i < fn_80335EE8(lbl_80640410); i++) {
        Unk8035B548 *negotiation = (Unk8035B548 *)fn_80335EF0(lbl_80640410, i);
        if (negotiation->_08 == id) {
            return negotiation;
        }
    }
    return NULL;
}

// TODO Name: ends the negotiation with a number
void fn_8035B548(s32 id) {
    Unk8035B548 *negotiation = findNegotiation(id);

    if (negotiation == NULL) {
        return;
    }
    if (negotiation->_00 != -1) {
        fn_80337BFC(negotiation->_00);
    }
    negotiation->_00 = -1;
    negotiation->_10 = UNK_8035B548_END;
}

// TODO Name: calls fn_8035B5F4 for each negotiation
void fn_8035BADC() {
    if (lbl_80640410 == NULL || fn_80335EE8(lbl_80640410) == 0) {
        fn_8035B5F4(NULL);
        return;
    }
    for (s32 i = fn_80335EE8(lbl_80640410) - 1; i >= 0; i--) {
        fn_8035B5F4((Unk8035B548 *)fn_80335EF0(lbl_80640410, i));
    }
}

// TODO Name: returns a number from 0 to limit that depends on the key
u8 fn_8035C4F4(const u8 *table, u32 limit, const u8 *key, u32 keyLength, u8 *sum, u32 *position) {
    u32 tries;
    u32 mask;
    u32 value;

    if (limit == 0) {
        return 0;
    }
    tries = 0;
    mask = 1;
    while (mask < limit) {
        mask = (mask << 1) + 1;
    }
    do {
        *sum = table[*sum] + key[(*position)++];
        if (*position >= keyLength) {
            *position = 0;
            *sum += keyLength;
        }
        value = mask & *sum;
        if (++tries > 11) {
            value %= limit;
        }
    } while (value > limit);
    return value;
}

// Sets up a cipher without a key.
static inline void initCipher(Unk8035C848 *cipher) {
    s32 i;
    s32 j;
    cipher->_100 = 1;
    cipher->_101 = 3;
    cipher->_102 = 5;
    cipher->_103 = 7;
    cipher->_104 = 11;
    for (i = 0, j = 255; i < 256; i++, j--) {
        cipher->_000[i] = j;
    }
}

// TODO Name: sets up a cipher from a key
void fn_8035C59C(Unk8035C848 *cipher, const u8 *key, u32 keyLength) {
    s32 i;
    u32 position;
    u8 sum;
    u8 other;
    u8 value;

    if (keyLength < 1) {
        initCipher(cipher);
        return;
    }
    for (i = 0; i < 256; i++) {
        cipher->_000[i] = i;
    }
    position = 0;
    sum = 0;
    for (i = 255; i >= 0; i--) {
        other = fn_8035C4F4(cipher->_000, i, key, keyLength, &sum, &position);
        value = cipher->_000[i];
        cipher->_000[i] = cipher->_000[other];
        cipher->_000[other] = value;
    }
    cipher->_100 = cipher->_000[1];
    cipher->_101 = cipher->_000[3];
    cipher->_102 = cipher->_000[5];
    cipher->_103 = cipher->_000[7];
    cipher->_104 = cipher->_000[sum];
}

// TODO Name: decrypts data in place
void fn_8035C848(Unk8035C848 *cipher, u8 *data, s32 length) {
    for (s32 i = 0; i < length; i++, data++) {
        u8 encrypted = *data;
        cipher->_101 += cipher->_000[cipher->_100];
        cipher->_100++;
        u8 value = cipher->_000[cipher->_104];
        cipher->_000[cipher->_104] = cipher->_000[cipher->_101];
        cipher->_000[cipher->_101] = cipher->_000[cipher->_103];
        cipher->_000[cipher->_103] = cipher->_000[cipher->_100];
        cipher->_000[cipher->_100] = value;
        cipher->_102 += cipher->_000[value];
        cipher->_103 = encrypted ^ cipher->_000[(u8)(cipher->_000[cipher->_102] + cipher->_000[cipher->_100])] ^
                       cipher->_000[cipher->_000[(u8)(cipher->_000[cipher->_101] +
                                                      (cipher->_000[cipher->_103] + cipher->_000[cipher->_104]))]];
        cipher->_104 = encrypted;
        *data = cipher->_103;
    }
}

// TODO Name: takes a server out of a linked list; returns whether it was there
BOOL fn_8035C928(Unk8035C928 *servers, Unk8035D660 *server) {
    Unk8035D660 *current;
    Unk8035D660 *previous;

    for (current = servers->mFirst, previous = NULL; current != NULL; current = current->_24) {
        if (current == server) {
            if (previous != NULL) {
                previous->_24 = current->_24;
            }
            if (servers->mFirst == current) {
                servers->mFirst = current->_24;
            }
            if (servers->mLast == current) {
                servers->mLast = previous;
            }
            servers->mCount--;
            return TRUE;
        }
        previous = current;
    }
    return FALSE;
}

// Writes the request for UNK_8035CC1C_BINARY; returns its length.
static inline s32 writeBinaryRequest(Unk8035CC1C *query, Unk8035D660 *server, u8 *data) {
    s32 length = 0;

    if (server->_14 & UNK_8035D660_NUMBER_FIRST) {
        data[length++] = 0xFE;
        data[length++] = 0xFD;
        data[length++] = 9;
        memcpy(data + length, &server->_1C, sizeof(server->_1C));
        length += sizeof(server->_1C);
        return length;
    }
    u32 number = SOHtoNl(server->_20);
    data[length++] = 0xFE;
    data[length++] = 0xFD;
    data[length++] = 0;
    memcpy(data + length, &server->_1C, sizeof(server->_1C));
    length += sizeof(server->_1C);
    if (number != 0) {
        memcpy(data + length, &number, sizeof(number));
        length += sizeof(number);
    }
    if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
        data[length++] = query->_40;
        for (s32 i = 0; i < query->_40; i++) {
            data[length++] = query->_2C[i];
        }
        data[length++] = 0;
        data[length++] = 0;
        return length;
    }
    data[length++] = 0xFF;
    data[length++] = 0xFF;
    data[length++] = 0xFF;
    data[length++] = 1;
    return length;
}

// Adds a server at the end of a linked list.
static inline void appendServer(Unk8035C928 *servers, Unk8035D660 *server) {
    if (servers->mLast != NULL) {
        servers->mLast->_24 = server;
    }
    servers->mLast = server;
    server->_24 = NULL;
    if (servers->mFirst == NULL) {
        servers->mFirst = server;
    }
    servers->mCount++;
}

// TODO Name: asks a server for its keys and adds it to the servers that were asked
void fn_8035C99C(Unk8035CC1C *query, Unk8035D660 *server) {
    SOSockAddrIn address;
    u8 data[256];
    s32 length;
    BOOL sent = FALSE;

    address.family = SO_PF_INET;
    server->_1C = fn_80338FD8();
    if (!(server->_14 & UNK_8035D660_ASK_NOTHING)) {
        if (query->_00 == UNK_8035CC1C_BINARY) {
            length = writeBinaryRequest(query, server, data);
        } else if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
            memcpy(data, "\\basic\\\\info\\", 13);
            length = 13;
        } else {
            memcpy(data, "\\status\\", 8);
            length = 8;
        }
        if (server->_00 == query->_28 && (server->_15 & UNK_803605F0_PRIVATE_ADDRESS)) {
            address.addr.addr = server->_08;
            address.port = server->_0C;
        } else {
            address.addr.addr = server->_00;
            address.port = server->_04;
        }
        fn_80337E94(query->_20, data, length, 0, &address, sizeof(address));
        sent = TRUE;
    }
    if (sent) {
        appendServer(&query->_08, server);
    } else {
        server->_1C = 0;
    }
}

// Empties a linked list without freeing its servers.
static inline void emptyServers(Unk8035C928 *servers) {
    servers->mLast = NULL;
    servers->mFirst = NULL;
    servers->mCount = 0;
}

// TODO Name: does nothing unless lbl_80640368 is 1 or noCheck is set
void fn_8035CC1C(
    Unk8035CC1C *query, s32 limit, Unk8035CC1CKind kind, BOOL noCheck, Unk8035CC1CCallback callback, void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return;
    }
    fn_80338FD0();
    query->_00 = kind;
    query->_04 = limit;
    query->_40 = 0;
    query->_44 = callback;
    query->_48 = param;
    query->_28 = 0;
    query->_20 = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO
void fn_8035CCBC(Unk8035CC1C *query, u32 ownAddress) {
    query->_28 = ownAddress;
}

// TODO Name: forgets all servers
void fn_8035CCC4(Unk8035CC1C *query) {
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO Name: closes the socket and forgets all servers
void fn_8035CCE4(Unk8035CC1C *query) {
    fn_80337BFC(query->_20);
    query->_20 = -1;
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO Name: asks a server for its keys now, or later if too many servers were asked
void fn_8035CD38(Unk8035CC1C *query, Unk8035D660 *server, BOOL first, Unk8035CD38Type type, BOOL numberFirst) {
    server->_14 &= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    server->_28 = 0;
    server->_20 = 0;
    if (type == UNK_8035CD38_NOTHING) {
        return;
    }
    if (type == UNK_8035CD38_SOME_KEYS) {
        server->_14 |= UNK_8035D660_ASK_SOME_KEYS;
    } else if (type == UNK_8035CD38_ALL_KEYS) {
        server->_14 |= UNK_8035D660_ASK_ALL_KEYS;
    } else if (type == UNK_8035CD38_NOTHING) {
        server->_14 |= UNK_8035D660_ASK_NOTHING;
    } else {
        return;
    }
    if (numberFirst && (type == UNK_8035CD38_SOME_KEYS || type == UNK_8035CD38_ALL_KEYS)) {
        server->_14 |= UNK_8035D660_NUMBER_FIRST;
    }
    if (query->_08.mCount < query->_04) {
        fn_8035C99C(query, server);
        return;
    }
    if (first) {
        server->_24 = query->_14.mFirst;
        query->_14.mFirst = server;
        if (query->_14.mLast == NULL) {
            query->_14.mLast = server;
        }
        query->_14.mCount++;
    } else {
        appendServer(&query->_14, server);
    }
}

// Calls the function of a query for a server that answered.
static inline void endQuery(Unk8035CC1C *query, Unk8035D660 *server) {
    server->_14 &= (u8)~UNK_8035D660_ASK;
    server->_1C = fn_80338FD8() - server->_1C;
    fn_8035C928(&query->_08, server);
    query->_44(query, UNK_8035CC1C_ANSWER, server, query->_48);
}

// TODO Name: reads the answer of a server for UNK_8035CC1C_BINARY
void fn_8035CE34(Unk8035CC1C *query, Unk8035D660 *server, const char *data, s32 length) {
    if (data[0] != 0 && data[0] != 9) {
        return;
    }
    data += 5;
    length -= 5;
    if (server->_14 & UNK_8035D660_NUMBER_FIRST) {
        server->_14 &= ~UNK_8035D660_NUMBER_FIRST;
        if (length > 0) {
            server->_20 = atoi(data);
            fn_8035C928(&query->_08, server);
            fn_8035C99C(query, server);
            query->_44(query, UNK_8035CC1C_NUMBER, server, query->_48);
            return;
        }
    } else if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
        for (s32 i = 0; i < query->_40; i++) {
            s32 valueLength = fn_8035F214(data, length);
            if (valueLength < 0) {
                break;
            }
            fn_8035D538(server, lbl_8044BB78[query->_2C[i]], data);
            data += valueLength;
            length -= valueLength;
        }
        server->_14 |= UNK_8035D660_SOME_KEYS | UNK_8035D660_ANSWERED;
    } else if (data[0] != '\0' && strncmp("splitnum", data, 8) == 0) {
        fn_8035DC34(server, data, length);
        if (server->_28 != 0xFF) {
            return;
        }
        server->_14 |= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    } else {
        fn_8035DA50(server, data, length);
        server->_14 |= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    }
    endQuery(query, server);
}

// TODO Name: reads the answers that came. With discard, reads socket 0 in place of the socket of the query and does not
// use what it reads. The only caller does not set it.
void fn_8035D00C(Unk8035CC1C *query, BOOL discard) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);
    char data[2048];
    Unk8035D660 *server;
    s32 length;
    s32 socket = 0;

    if (!discard) {
        socket = query->_20;
    }
    while (fn_8033884C(socket)) {
        length = fn_80337E04(socket, data, sizeof(data) - 1, 0, &address, &addressLength);
        if (length == -1) {
            break;
        }
        data[length] = '\0';
        for (server = query->_08.mFirst; server != NULL; server = server->_24) {
            if ((discard && (server->_15 & UNK_803605F0_ADDRESS_10) && server->_10 == address.addr.addr) ||
                (server->_00 == address.addr.addr && (server->_04 == address.port || discard)) ||
                (server->_00 == query->_28 && (server->_15 & UNK_803605F0_PRIVATE_ADDRESS) &&
                 server->_08 == address.addr.addr && server->_0C == address.port)) {
                if (!discard) {
                    if (query->_00 == UNK_8035CC1C_BINARY) {
                        fn_8035CE34(query, server, data, length);
                    } else {
                        BOOL final = strstr(data, "\\final\\") != NULL;
                        fn_8035D894(server, data);
                        if (final) {
                            if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
                                server->_14 |= UNK_8035D660_SOME_KEYS | UNK_8035D660_ANSWERED;
                            } else {
                                server->_14 |= UNK_8035D660_ALL_KEYS | UNK_8035D660_ANSWERED;
                            }
                            endQuery(query, server);
                        }
                    }
                }
                break;
            }
        }
    }
}

// Takes the first server out of a linked list.
static inline Unk8035D660 *removeFirstServer(Unk8035C928 *servers) {
    Unk8035D660 *server = servers->mFirst;
    if (server != NULL) {
        servers->mFirst = server->_24;
        if (servers->mFirst == NULL) {
            servers->mLast = NULL;
        }
        servers->mCount--;
    }
    return server;
}

// TODO Name: reads the answers, gives up the servers that did not answer and asks the next ones
void fn_8035D1E8(Unk8035CC1C *query) {
    if (query->_08.mCount == 0) {
        return;
    }
    fn_8035D00C(query, FALSE);
    u32 now = fn_80338FD8();
    while (query->_08.mFirst != NULL) {
        if (now <= query->_08.mFirst->_1C + ANSWER_TIME_LIMIT) {
            break;
        }
        query->_08.mFirst->_15 |= UNK_8035D660_NO_ANSWER;
        query->_08.mFirst->_1C = ANSWER_TIME_LIMIT;
        query->_08.mFirst->_15 &= (u8)~UNK_8035D660_ANY_ASK;
        query->_44(query, UNK_8035CC1C_NO_ANSWER, query->_08.mFirst, query->_48);
        removeFirstServer(&query->_08);
    }
    if (query->_14.mCount > 0) {
        while (query->_08.mCount < query->_04 && query->_14.mCount > 0) {
            fn_8035C99C(query, removeFirstServer(&query->_14));
        }
    }
    if (query->_08.mCount == 0) {
        query->_44(query, UNK_8035CC1C_END, NULL, query->_48);
    }
}

// TODO Name: adds a key to ask for
void fn_8035D364(Unk8035CC1C *query, u8 key) {
    if (query->_40 >= 20) {
        return;
    }
    query->_2C[query->_40++] = key;
}

// TODO Name: stops asking a server
void fn_8035D384(Unk8035CC1C *query, Unk8035D660 *server) {
    if (!fn_8035C928(&query->_08, server)) {
        fn_8035C928(&query->_14, server);
    }
}

// TODO Name: hash of a string, whatever the case of its letters
s32 fn_8035D3D4(const void *element, s32 bucketCount) {
    return hashText(((const Unk8035F12C *)element)->_0) % bucketCount;
}

// TODO
int fn_8035D448(const void *element0, const void *element1) {
    return strcmpi(((const Unk8035F12C *)element0)->_0, ((const Unk8035F12C *)element1)->_0);
}

// TODO Name: frees the string that an element points to
void fn_8035D454(void *element) {
    fn_80339338(*(char **)element);
}

// TODO Name: table of the strings that are shared, created at the first call
Unk80336828 *fn_8035D45C(Unk8035F028 *) {
    if (lbl_80640440 == NULL) {
        lbl_80640440 = fn_80336828(sizeof(Unk8035F12C), 500, 4, fn_8035D3D4, fn_8035D448, fn_8035D454);
    }
    return lbl_80640440;
}

// TODO Name: frees the table of the strings that are shared if it is empty
void fn_8035D4B4(Unk8035F028 *) {
    if (lbl_80640440 != NULL && fn_80336948(lbl_80640440) == 0) {
        fn_803368CC(lbl_80640440);
        lbl_80640440 = NULL;
    }
}

// TODO Name: frees a server
void fn_8035D4F8(Unk8035D660 **element) {
    Unk8035D660 *server = *element;
    fn_803368CC(server->_18);
    server->_18 = NULL;
    fn_80339338(server);
}

// TODO Name: sets the value of a key
void fn_8035D538(Unk8035D660 *server, const char *name, const char *value) {
    Unk8035D538 key;
    key._0 = fn_8035F12C(NULL, name);
    key._4 = fn_8035F12C(NULL, value);
    fn_803369D0(server->_18, &key);
}

// TODO Name: value of a key
const char *fn_8035D604(Unk8035D660 *server, const char *name, const char *defaultValue) {
    Unk8035D538 key;
    const Unk8035D538 *found;

    if (server == NULL) {
        return NULL;
    }
    key._0 = name;
    found = (const Unk8035D538 *)fn_80336B1C(server->_18, &key);
    if (found == NULL) {
        return defaultValue;
    }
    return found->_4;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicAddress      = %s".
char *fn_8035D7F8(const Unk8035D660 *server) {
    SOInAddr address;
    address.addr = server->_00;
    return SOInetNtoA(address);
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicInetAddres   = %x".
u32 fn_8035D824(const Unk8035D660 *server) {
    return server->_00;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicQueryPort    = %d".
u16 fn_8035D82C(const Unk8035D660 *server) {
    return SONtoHs(server->_04);
}

// TODO Name: public port in network order
u16 fn_8035D834(const Unk8035D660 *server) {
    return server->_04;
}

// TODO fn_8032F5D0 prints the result with "SBServerHasPrivateAddress     = %d".
BOOL fn_8035D83C(const Unk8035D660 *server) {
    return (server->_15 & UNK_803605F0_PRIVATE_ADDRESS) != 0;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateAddress     = %s".
char *fn_8035D848(const Unk8035D660 *server) {
    SOInAddr address;
    address.addr = server->_08;
    return SOInetNtoA(address);
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateInetAddress = %x".
u32 fn_8035D874(const Unk8035D660 *server) {
    return server->_08;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateQueryPort   = %d".
u16 fn_8035D87C(const Unk8035D660 *server) {
    return SONtoHs(server->_0C);
}

// TODO
void fn_8035D884(Unk8035D660 *server, Unk8035D660 *next) {
    server->_24 = next;
}

// TODO
Unk8035D660 *fn_8035D88C(const Unk8035D660 *server) {
    return server->_24;
}

// TODO Name: gives back the two strings of a key
void fn_8035DEA0(void *element) {
    Unk8035D538 *key = (Unk8035D538 *)element;
    fn_8035F1B4(NULL, key->_0);
    fn_8035F1B4(NULL, key->_4);
}

// TODO Name: hash of the name of a key. The DOL holds this function twice, see fn_8035D3D4.
s32 fn_8035DEE0(const void *element, s32 bucketCount) {
    return hashText(((const Unk8035D538 *)element)->_0) % bucketCount;
}

// TODO
int fn_8035DF54(const void *element0, const void *element1) {
    const Unk8035D538 *key0 = (const Unk8035D538 *)element0;
    const Unk8035D538 *key1 = (const Unk8035D538 *)element1;

    if (key0->_0 == NULL || key1->_0 == NULL) {
        return 1;
    }
    return strcmpi(key0->_0, key1->_0);
}

// TODO Name: allocates a server
Unk8035D660 *fn_8035DF7C(Unk8035F028 *, u32 address, u16 port) {
    Unk8035D660 *server = (Unk8035D660 *)fn_80339314(sizeof(Unk8035D660));
    if (server == NULL) {
        return NULL;
    }
    server->_18 = fn_80336828(sizeof(Unk8035D538), 8, 4, fn_8035DEE0, fn_8035DF54, fn_8035DEA0);
    if (server->_18 == NULL) {
        fn_80339338(server);
        return NULL;
    }
    server->_14 = 0;
    server->_15 = 0;
    server->_24 = NULL;
    server->_1C = 0;
    server->_10 = 0;
    server->_00 = address;
    server->_04 = port;
    server->_08 = 0;
    server->_0C = 0;
    return server;
}

// TODO
void fn_8035E044(Unk8035D660 *server, u8 flags) {
    server->_15 = flags;
}

// TODO Name: sets the private address and port, in network order
void fn_8035E04C(Unk8035D660 *server, u32 address, u16 port) {
    server->_08 = address;
    server->_0C = port;
}

// TODO
void fn_8035E058(Unk8035D660 *server, u32 address) {
    server->_10 = address;
}

// TODO
void fn_8035E060(Unk8035D660 *server, u8 state) {
    server->_14 = state;
}

// TODO
u8 fn_8035E068(const Unk8035D660 *server) {
    return server->_14;
}

// TODO Name: whether fn_8035DF7C failed. No code writes lbl_80640448, which is NULL.
BOOL fn_8035E070(const Unk8035D660 *server) {
    return server == lbl_80640448;
}

// Clears _830 if a server has its address.
static inline void clearAddress(Unk8035E8B0 *browser, const Unk8035D660 *server) {
    if (server != NULL && server->_00 == browser->_830 && server->_04 == browser->_834) {
        browser->_830 = 0;
    }
}

// TODO Name: function that the list of servers calls
void fn_8035E084(Unk8035F028 *list, Unk8035F028Event event, Unk8035D660 *server, void *param) {
    Unk8035E8B0 *browser = (Unk8035E8B0 *)param;

    switch (event) {
        case UNK_8035F028_ADDED:
            browser->_838(browser, UNK_8035E3B8_ADDED, server, browser->_83C);
            if ((!(server->_14 & UNK_8035D660_KEYS) || !(server->_14 & UNK_8035D660_ANSWERED)) &&
                !(server->_14 & UNK_8035D660_ANY_ASK) && !browser->_82C) {
                Unk8035CD38Type type;
                if (server->_15 & UNK_803605F0_1) {
                    if (browser->_04C._000 == UNK_8035F028_LOCAL || browser->_000._40 == 0) {
                        type = UNK_8035CD38_ALL_KEYS;
                    } else {
                        type = UNK_8035CD38_SOME_KEYS;
                    }
                } else {
                    type = UNK_8035CD38_NOTHING;
                }
                if (list->_7D0 & UNK_8035F028_NUMBER_FIRST) {
                    fn_8035CD38(&browser->_000, server, FALSE, type, TRUE);
                } else {
                    fn_8035CD38(&browser->_000, server, FALSE, type, FALSE);
                }
            }
            break;
        case UNK_8035F028_UPDATED:
            if (!(server->_14 & (UNK_8035D660_KEYS | UNK_8035D660_ANSWERED))) {
                browser->_838(browser, UNK_8035E3B8_NO_KEYS, server, browser->_83C);
            } else {
                browser->_838(browser, UNK_8035E3B8_KEYS, server, browser->_83C);
            }
            break;
        case UNK_8035F028_REMOVED:
            if (server->_14 & UNK_8035D660_ANY_ASK) {
                fn_8035D384(&browser->_000, server);
            }
            browser->_838(browser, UNK_8035E3B8_REMOVED, server, browser->_83C);
            break;
        case UNK_8035F028_END:
            if (browser->_828) {
                fn_80360044(list);
            }
            if (fn_80335EE8(list->_004) == 0 || browser->_000._08.mCount == 0) {
                browser->_838(browser, UNK_8035E3B8_END, NULL, browser->_83C);
            }
            break;
        case UNK_8035F028_ERROR:        browser->_838(browser, UNK_8035E3B8_ERROR, NULL, browser->_83C); break;
        case UNK_8035F028_OWN_ADDRESS:  fn_8035CCBC(&browser->_000, browser->_04C._6A4); break;
        case UNK_8035F028_DISCONNECTED:
        case UNK_8035F028_7:            break;
    }
    clearAddress(browser, server);
}

// TODO Name: function that is called when servers send their keys
void fn_8035E2BC(Unk8035CC1C *, Unk8035CC1CEvent event, Unk8035D660 *server, void *param) {
    Unk8035E8B0 *browser = (Unk8035E8B0 *)param;

    switch (event) {
        case UNK_8035CC1C_NO_ANSWER: browser->_838(browser, UNK_8035E3B8_NO_KEYS, server, browser->_83C); break;
        case UNK_8035CC1C_ANSWER:    browser->_838(browser, UNK_8035E3B8_KEYS, server, browser->_83C); break;
        case UNK_8035CC1C_END:       browser->_838(browser, UNK_8035E3B8_END, server, browser->_83C); break;
        case UNK_8035CC1C_NUMBER:    browser->_838(browser, UNK_8035E3B8_NUMBER, server, browser->_83C); return;
    }
    clearAddress(browser, server);
}

// TODO Name: allocates a search for servers; returns NULL unless lbl_80640368 is 1 or noCheck is set
Unk8035E8B0 *fn_8035E3B8(const char *arg0,
                         const char *arg1,
                         const char *arg2,
                         s32 arg3,
                         s32 limit,
                         Unk8035CC1CKind kind,
                         BOOL noCheck,
                         Unk8035E3B8Callback callback,
                         void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return NULL;
    }
    Unk8035E8B0 *browser = (Unk8035E8B0 *)fn_80339314(sizeof(Unk8035E8B0));
    if (browser == NULL) {
        return NULL;
    }
    browser->_838 = callback;
    browser->_83C = param;
    browser->_82C = FALSE;
    fn_8035F24C(&browser->_04C, arg0, arg1, arg2, arg3, noCheck, fn_8035E084, browser);
    fn_8035CC1C(&browser->_000, limit, kind, noCheck, fn_8035E2BC, browser);
    return browser;
}

// TODO Name: frees a search for servers
void fn_8035E49C(Unk8035E8B0 *browser) {
    fn_803601B0(&browser->_04C);
    fn_8035CCE4(&browser->_000);
    fn_80339338(browser);
}

// TODO Name: asks for the list of servers; without async, returns when it is complete and all servers were asked
Unk8035F028Result fn_8035E4DC(Unk8035E8B0 *browser,
                              BOOL async,
                              BOOL disconnect,
                              const u8 *keys,
                              s32 keyCount,
                              const char *filter,
                              s32 options,
                              s32 limit) {
    char names[256] = {0};
    const char *name;
    s32 length = 0;
    Unk8035F028Result result;

    browser->_828 = disconnect;
    browser->_000._40 = 0;
    for (s32 i = 0; i < keyCount; i++) {
        name = lbl_8044BB78[keys[i]];
        s32 nameLength = strlen(name);
        if (length + nameLength + 1 >= 256) {
            break;
        }
        length += sprintf(names + length, "\\%s", name);
        fn_8035D364(&browser->_000, keys[i]);
    }
    result = fn_8035F880(&browser->_04C, names, filter, options, limit);
    if (result != UNK_8035F028_SUCCESS) {
        return result;
    }
    if (!async) {
        while (browser->_04C._000 == UNK_8035F028_LIST ||
               (browser->_000._08.mCount > 0 && result == UNK_8035F028_SUCCESS)) {
            fn_80339024(10);
            fn_8035D1E8(&browser->_000);
            result = fn_80362518(&browser->_04C);
        }
    }
    return result;
}

// TODO
Unk8035F028Result fn_8035E620(
    Unk8035E8B0 *browser, BOOL async, BOOL disconnect, const u8 *keys, s32 keyCount, const char *filter, s32 limit) {
    return fn_8035E4DC(browser, async, disconnect, keys, keyCount, filter, UNK_8035E4DC_LIMIT, limit);
}

// TODO Name: searches servers in the local network, on the ports from firstPort to lastPort
Unk8035F028Result fn_8035E62C(Unk8035E8B0 *browser, BOOL async, u16 firstPort, u16 lastPort) {
    Unk8035F028Result result = UNK_8035F028_SUCCESS;

    fn_80360044(&browser->_04C);
    fn_8035CCC4(&browser->_000);
    fn_8035FD80(&browser->_04C, firstPort, lastPort, browser->_000._00);
    if (!async) {
        while (browser->_04C._000 == UNK_8035F028_LOCAL ||
               (browser->_000._08.mCount > 0 && result == UNK_8035F028_SUCCESS)) {
            fn_80339024(10);
            fn_8035D1E8(&browser->_000);
            result = fn_80362518(&browser->_04C);
        }
    }
    return result;
}

// TODO Name: sends data to a server through the server that gives the list
Unk8035F028Result fn_8035E6DC(Unk8035E8B0 *browser, const char *address, u16 port, const void *data, s32 size) {
    return fn_803621E4(&browser->_04C, fn_80337F70(address), SOHtoNs(port), data, size);
}

// TODO Name: sends a number to a server through the server that gives the list
Unk8035F028Result fn_8035E744(Unk8035E8B0 *browser, const char *address, u16 port, u32 cookie) {
    return fn_803622E8(&browser->_04C, fn_80337F70(address), SOHtoNs(port), cookie);
}

// TODO Name: removes a server from the list; fn_8032F848 then prints "Deleted server [%d]"
void fn_8035E7B4(Unk8035E8B0 *browser, Unk8035D660 *server) {
    s32 index = fn_8035EF00(&browser->_04C, server);
    if (index != -1) {
        fn_8035EF88(&browser->_04C, index);
    }
}

// TODO Name: reads what came from the servers and for the list
Unk8035F028Result fn_8035E7F8(Unk8035E8B0 *browser) {
    fn_8035D1E8(&browser->_000);
    return fn_80362518(&browser->_04C);
}

// TODO Name: stops and removes all servers
void fn_8035E82C(Unk8035E8B0 *browser) {
    fn_80360044(&browser->_04C);
    fn_8035CCC4(&browser->_000);
    fn_8035F050(&browser->_04C);
}

// TODO
Unk8035E86CState fn_8035E86C(Unk8035E8B0 *browser) {
    if (browser->_000._08.mCount > 0) {
        return UNK_8035E86C_SERVERS;
    }
    if (browser->_04C._000 == UNK_8035F028_LIST || browser->_04C._000 == UNK_8035F028_LOCAL) {
        return UNK_8035E86C_LIST;
    }
    if (browser->_04C._000 == UNK_8035F028_CLOSED) {
        return UNK_8035E86C_CLOSED;
    }
    return UNK_8035E86C_OPEN;
}

// TODO Returns a server of the list; fn_8032F848 prints its index ("Deleted server [%d]").
Unk8035D660 *fn_8035E8B0(Unk8035E8B0 *browser, s32 index) {
    return fn_8035F028(&browser->_04C, index);
}

// TODO Name: number of servers
s32 fn_8035E8B8(Unk8035E8B0 *browser) {
    return fn_8035F020(&browser->_04C);
}

// TODO Name: sorts the servers by the value of a key
void fn_8035E8C0(Unk8035E8B0 *browser, BOOL ascending, const char *name, Unk8035ED94Type type) {
    Unk8035ED94 key;
    key._100 = type;
    strcpy(key._000, name);
    fn_8035ED94(&browser->_04C, ascending, key);
}

// TODO
u32 fn_8035E940(Unk8035E8B0 *browser) {
    return browser->_04C._6A4;
}

// Sign of a number, as 1, 0 or -1.
static inline s32 getSign(f32 value) {
    if (value > 0.0f) {
        return 1;
    }
    return value < 0.0f ? -1 : 0;
}

// TODO Name: compares two servers by the second key
s32 fn_8035E948(Unk8035D660 *server0, Unk8035D660 *server1) {
    const Unk8035ED94 *key = &lbl_80640454->_59C;
    s32 result;
    f64 difference;

    switch (key->_100) {
        case UNK_8035ED94_INTEGER:
            result = fn_8035D660(server0, key->_000, 0) - fn_8035D660(server1, key->_000, 0);
            break;
        case UNK_8035ED94_FLOAT:
            difference = fn_8035D784(server0, key->_000, 0.0) - fn_8035D784(server1, key->_000, 0.0);
            if (!lbl_80640454->_6A0) {
                difference = -difference;
            }
            return getSign(difference);
        case UNK_8035ED94_STRING:
            result = strcmp(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));
            break;
        case UNK_8035ED94_STRING_CASE_INSENSITIVE:
            result = strcmpi(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));
            break;
        default: return 0;
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_INTEGER
int fn_8035EAD8(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = fn_8035D660(server0, key->_000, 0) - fn_8035D660(server1, key->_000, 0);

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_FLOAT
int fn_8035EB74(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    f64 difference = fn_8035D784(server0, key->_000, 0.0) - fn_8035D784(server1, key->_000, 0.0);

    if (!((f32)difference > 0.0f) && !((f32)difference < 0.0f)) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        difference = -difference;
    }
    return getSign(difference);
}

// TODO Name: UNK_8035ED94_STRING
int fn_8035EC4C(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = strcmp(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_STRING_CASE_INSENSITIVE
int fn_8035ECF0(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = strcmpi(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: index of a server, -1 if it is not in the list
s32 fn_8035EF00(Unk8035F028 *list, const Unk8035D660 *server) {
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        if (server == *(Unk8035D660 **)fn_80335EF0(list->_004, i)) {
            return i;
        }
    }
    return -1;
}

// Adds a server to those that freeRemovedServers frees.
static inline void addRemovedServer(Unk8035F028 *list, Unk8035D660 *server) {
    if (list->_7D8 == NULL) {
        fn_8035D884(server, NULL);
    } else {
        fn_8035D884(server, list->_7D8);
    }
    list->_7D8 = server;
}

// TODO Name: removes a server
void fn_8035EF88(Unk8035F028 *list, s32 index) {
    Unk8035D660 *server = *(Unk8035D660 **)fn_80335EF0(list->_004, index);
    list->_488(list, UNK_8035F028_REMOVED, server, list->_494);
    fn_80336270(list->_004, index);
    addRemovedServer(list, server);
}

// TODO Name: number of servers
s32 fn_8035F020(Unk8035F028 *list) {
    return fn_80335EE8(list->_004);
}

// TODO
Unk8035D660 *fn_8035F028(Unk8035F028 *list, s32 index) {
    return *(Unk8035D660 **)fn_80335EF0(list->_004, index);
}

// Frees the servers that addRemovedServer kept.
static inline void freeRemovedServers(Unk8035F028 *list) {
    Unk8035D660 *server;
    Unk8035D660 *next;

    if (list->_7D8 == NULL) {
        return;
    }
    for (server = list->_7D8; server != NULL; server = next) {
        next = fn_8035D88C(server);
        fn_8035D4F8(&server);
    }
    list->_7D8 = NULL;
}

// TODO Name: removes and frees all servers
void fn_8035F050(Unk8035F028 *list) {
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        addRemovedServer(list, *(Unk8035D660 **)fn_80335EF0(list->_004, i));
    }
    fn_80336708(list->_004);
    freeRemovedServers(list);
}

// TODO Name: copy of a string that is shared by all that ask for it
const char *fn_8035F12C(Unk8035F028 *list, const char *string) {
    Unk8035F12C shared;
    Unk8035F12C *found;

    shared._0 = string;
    found = (Unk8035F12C *)fn_80336B1C(fn_8035D45C(list), &shared);
    if (found != NULL) {
        found->_4++;
        return found->_0;
    }
    shared._0 = fn_80338F04(string);
    shared._4 = 1;
    fn_803369D0(fn_8035D45C(list), &shared);
    return shared._0;
}

// TODO Name: gives back a string from fn_8035F12C
void fn_8035F1B4(Unk8035F028 *list, const char *string) {
    Unk8035F12C shared;
    Unk8035F12C *found;

    shared._0 = string;
    found = (Unk8035F12C *)fn_80336B1C(fn_8035D45C(list), &shared);
    if (found != NULL) {
        found->_4--;
        if (found->_4 == 0) {
            fn_80336A78(fn_8035D45C(list), &shared);
        }
    }
}

// TODO Name: length of a string with its last zero, -1 if the zero is not in the data
s32 fn_8035F214(const char *data, s32 length) {
    for (s32 i = 0; i < length; i++) {
        if (data[i] == '\0') {
            return i + 1;
        }
    }
    return -1;
}

// TODO Name: does nothing unless lbl_80640368 is 1 or noCheck is set
void fn_8035F24C(Unk8035F028 *list,
                 const char *arg1,
                 const char *arg2,
                 const char *arg3,
                 s32 arg4,
                 BOOL noCheck,
                 Unk8035F028Callback callback,
                 void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return;
    }
    list->_000 = UNK_8035F028_CLOSED;
    list->_004 = fn_80335DB8(sizeof(Unk8035D660 *), 100, NULL);
    list->_7D8 = NULL;
    fn_8035D45C(list);
    strcpy(list->_00C, arg1);
    strcpy(list->_030, arg2);
    strcpy(list->_054, arg3);
    list->_488 = callback;
    list->_48C = NULL;
    list->_494 = param;
    list->_6A4 = 0;
    list->_6B4 = -1;
    list->_07C = NULL;
    list->_080 = 0;
    list->_008 = NULL;
    list->_484 = -1;
    list->_480 = 0;
    list->_6A8 = 0;
    list->_6BC = arg4;
    strcpy(list->_498._000, "");
    strcpy(list->_59C._000, "");
    list->_6B0 = "";
    list->_7D4 = NULL;
    list->_7D0 = UNK_8035F028_NUMBER_FIRST;
    srand(fn_80338FD8());
    fn_80338FD0();
}

// TODO Name: connects to the server that gives the list; the name of the game gives the number in its host
Unk8035F028Result fn_8035F364(Unk8035F028 *list) {
    SOSockAddrIn address;
    char host[128];
    s32 number = hashText(list->_00C) % 20;
    if (lbl_80640450 != NULL) {
        strcpy(host, lbl_80640450);
    } else {
        sprintf(host, "%s.ms%d.gs.nintendowifi.net", list->_00C, number);
    }
    address.family = SO_PF_INET;
    address.port = SOHtoNs(28910);
    address.addr.addr = fn_80337F70(host);
    if (address.addr.addr == 0xFFFFFFFF) {
        SOHostEnt *hostEntry = fn_803380D8(host);
        if (hostEntry == NULL) {
            return UNK_8035F028_NO_HOST;
        }
        memcpy(&address.addr, hostEntry->addrList[0], sizeof(address.addr));
    }
    if (list->_6B4 == -1) {
        list->_6B4 = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, SO_IPPROTO_TCP);
        if (list->_6B4 == -1) {
            return UNK_8035F028_NO_SOCKET;
        }
    }
    if (fn_80337CDC(list->_6B4, &address, sizeof(address)) != 0) {
        fn_80337BFC(list->_6B4);
        list->_6B4 = -1;
        return UNK_8035F028_CONNECTION_FAILED;
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads what fn_8036190C or fn_803608C0 found: a server and its keys; returns the length of what was read
s32 fn_803605F0(Unk8035F028 *list, Unk8035D660 *server, const char *data, s32 length, BOOL indexed) {
    u32 address;
    u16 value;
    u16 port;
    s32 start = length;
    u8 flags = data[0];

    fn_8035E044(server, flags);
    data += 5;
    length -= 5;
    if (flags & UNK_803605F0_PORT) {
        data += 2;
        length -= 2;
    }
    if (flags & UNK_803605F0_PRIVATE_ADDRESS) {
        memcpy(&address, data, sizeof(address));
        data += 4;
        length -= 4;
    } else {
        address = 0;
    }
    if (flags & UNK_803605F0_PRIVATE_PORT) {
        memcpy(&port, data, sizeof(port));
        data += 2;
        length -= 2;
    } else {
        port = list->_6AC;
    }
    fn_8035E04C(server, address, port);
    if (flags & UNK_803605F0_ADDRESS_10) {
        memcpy(&address, data, sizeof(address));
        data += 4;
        length -= 4;
        fn_8035E058(server, address);
    }
    if (flags & UNK_803605F0_SOME_KEYS) {
        s32 count = fn_80335EE8(list->_008);
        for (s32 i = 0; i < count; i++) {
            const Unk8035F028Key *key = (const Unk8035F028Key *)fn_80335EF0(list->_008, i);
            switch (key->_4) {
                case 1:
                    fn_8035D594(server, key->_0, (u8)data[0]);
                    data++;
                    length--;
                    break;
                case 2:
                    memcpy(&value, data, sizeof(value));
                    fn_8035D594(server, key->_0, SONtoHs(value));
                    data += 2;
                    length -= 2;
                    break;
                case 0: {
                    s32 index;
                    if (indexed) {
                        index = (u8)data[0];
                        data++;
                        length--;
                    } else {
                        index = 0xFF;
                    }
                    if (index == 0xFF) {
                        fn_8035D538(server, key->_0, data);
                        s32 size = strlen(data) + 1;
                        data += size;
                        length -= size;
                    } else {
                        fn_8035D538(server, key->_0, list->_084[index]);
                    }
                    break;
                }
            }
        }
        fn_8035E060(server, fn_8035E068(server) | UNK_8035D660_SOME_KEYS);
    }
    if (flags & UNK_803605F0_ALL_KEYS) {
        while (data[0] != '\0' && length > 0) {
            const char *name = data;
            s32 size = strlen(data) + 1;
            data += size;
            length -= size;
            fn_8035D538(server, name, data);
            size = strlen(data) + 1;
            data += size;
            length -= size;
        }
        length--;
        fn_8035E060(server, fn_8035E068(server) | UNK_8035D660_ALL_KEYS);
    }
    u8 state = fn_8035E068(server);
    if (!(flags & (UNK_803605F0_SOME_KEYS | UNK_803605F0_ALL_KEYS)) && (state & UNK_8035D660_KEYS)) {
        fn_8035E060(server, state & ~UNK_8035D660_KEYS);
    }
    return start - length;
}

// Reads the public address and port of a server. Leaves them as they are if data is missing.
static inline void readAddress(Unk8035F028 *list, const char *data, s32 length, u32 *address, u16 *port) {
    if (length < 5) {
        return;
    }
    u8 flags = data[0];
    memcpy(address, data + 1, sizeof(*address));
    if (flags & UNK_803605F0_PORT) {
        if (length - 5 < 2) {
            return;
        }
        memcpy(port, data + 5, sizeof(*port));
    } else {
        *port = list->_6AC;
    }
}

// Adds a server to the list.
static inline void addServer(Unk8035F028 *list, Unk8035D660 *server) {
    fn_80335F20(list->_004, &server);
    list->_488(list, UNK_8035F028_ADDED, server, list->_494);
}

// TODO Name: reads a server of the list; returns the length of what was read, 0 if data is missing, -1 at the end of
// the list and -2 without memory
s32 fn_803608C0(Unk8035F028 *list, const char *data, s32 length) {
    u32 address;
    u16 port;

    if (length < 1) {
        return 0;
    }
    u8 flags = data[0];
    s32 size = 5;
    if (flags & UNK_803605F0_PRIVATE_ADDRESS) {
        size += 4;
    }
    if (flags & UNK_803605F0_ADDRESS_10) {
        size += 4;
    }
    if (flags & UNK_803605F0_PORT) {
        size += 2;
    }
    if (flags & UNK_803605F0_PRIVATE_PORT) {
        size += 2;
    }
    if (length < size) {
        return 0;
    }
    if ((flags & UNK_803605F0_SOME_KEYS) && !fn_803604B8(list, data + size, length - size)) {
        return 0;
    }
    if ((flags & UNK_803605F0_ALL_KEYS) && !fn_803603E0(data + size, length - size)) {
        return 0;
    }
    if (memcmp(data + 1, "\xFF\xFF\xFF\xFF", 4) == 0) {
        return -1;
    }
    readAddress(list, data, length, &address, &port);
    Unk8035D660 *server = fn_8035DF7C(list, address, port);
    if (fn_8035E070(server)) {
        return -2;
    }
    s32 read = fn_803605F0(list, server, data, length, TRUE);
    addServer(list, server);
    return read;
}

// Index of the server that has an address and a port, both in network order; -1 if there is none.
static inline s32 findServer(Unk8035F028 *list, u32 address, u16 port) {
    Unk8035D660 *server;
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        server = *(Unk8035D660 **)fn_80335EF0(list->_004, i);
        if (address == fn_8035D824(server) && port == fn_8035D834(server)) {
            return i;
        }
    }
    return -1;
}

// TODO Name: reads a server that was added or that changed
Unk8035F028Result fn_8036190C(Unk8035F028 *list, const char *data, s32 length) {
    u32 address;
    u16 port;
    Unk8035D660 *server;

    if (length < 5) {
        return UNK_8035F028_BAD_DATA;
    }
    readAddress(list, data, length, &address, &port);
    s32 index = findServer(list, address, port);
    if (index == -1) {
        server = fn_8035DF7C(list, address, port);
        if (fn_8035E070(server)) {
            return UNK_8035F028_OUT_OF_MEMORY;
        }
    } else {
        server = *(Unk8035D660 **)fn_80335EF0(list->_004, index);
    }
    if (fn_803605F0(list, server, data, length, FALSE) < 0) {
        return UNK_8035F028_BAD_DATA;
    }
    if (index == -1) {
        addServer(list, server);
    }
    list->_488(list, UNK_8035F028_UPDATED, server, list->_494);
    return UNK_8035F028_SUCCESS;
}

// TODO Name: sends data to a server through the server that gives the list. The address and the port are in network
// order.
Unk8035F028Result fn_803621E4(Unk8035F028 *list, u32 address, u16 port, const void *data, s32 size) {
    char message[9];
    u16 length;

    if (list->_000 == UNK_8035F028_CLOSED) {
        fn_8035F880(list, NULL, NULL, 2, 0);
    }
    if (list->_000 == UNK_8035F028_CLOSED) {
        return UNK_8035F028_CONNECTION_FAILED;
    }
    length = SOHtoNs(size + sizeof(message));
    memcpy(message, &length, sizeof(length));
    message[2] = 2;
    memcpy(message + 3, &address, sizeof(address));
    memcpy(message + 7, &port, sizeof(port));
    Unk8035F028Result result = fn_8035F4F0(list, message, sizeof(message));
    if (result != UNK_8035F028_SUCCESS) {
        return result;
    }
    if (fn_80337E60(list->_6B4, data, size, 0) < 0) {
        return UNK_8035F028_CONNECTION_FAILED;
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: sends a number to a server through the server that gives the list
Unk8035F028Result fn_803622E8(Unk8035F028 *list, u32 address, u16 port, u32 cookie) {
    u8 message[10];

    message[0] = 0xFD;
    message[1] = 0xFC;
    message[2] = 0x1E;
    message[3] = 0x66;
    message[4] = 0x6A;
    message[5] = 0xB2;
    cookie = SOHtoNl(cookie);
    memcpy(message + 6, &cookie, sizeof(cookie));
    return fn_803621E4(list, address, port, message, sizeof(message));
}

// TODO Name: UNK_8035F028_LOCAL, adds each server that answers
Unk8035F028Result fn_80362390(Unk8035F028 *list) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);
    char data[1500];

    while (fn_8033884C(list->_6B4)) {
        if (fn_80337E04(list->_6B4, data, sizeof(data) - 1, 0, &address, &addressLength) == -1) {
            continue;
        }
        if (findServer(list, address.addr.addr, address.port) == -1) {
            Unk8035D660 *server = fn_8035DF7C(list, address.addr.addr, address.port);
            if (fn_8035E070(server)) {
                return UNK_8035F028_OUT_OF_MEMORY;
            }
            fn_8035E044(server, UNK_803605F0_1 | UNK_803605F0_PORT);
            addServer(list, server);
        }
    }
    if (fn_80338FD8() - list->_6B8 > LOCAL_TIME_LIMIT) {
        fn_80337BFC(list->_6B4);
        list->_6B4 = -1;
        list->_000 = UNK_8035F028_CLOSED;
        list->_488(list, UNK_8035F028_END, lbl_80640448, list->_494);
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads what came for the list
Unk8035F028Result fn_80362518(Unk8035F028 *list) {
    freeRemovedServers(list);
    switch (list->_000) {
        case UNK_8035F028_OPEN:
        case UNK_8035F028_LIST:  return fn_80361F0C(list);
        case UNK_8035F028_LOCAL: return fn_80362390(list);
        default:                 return UNK_8035F028_SUCCESS;
    }
}

} // extern "C"
