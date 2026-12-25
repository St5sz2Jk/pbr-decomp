#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

#define QUESTION_LENGTH 32
#define MESSAGE_TYPE_OFFSET 2
#define MESSAGE_NUMBER_OFFSET 3
#define MESSAGE_NEXT_NUMBER_OFFSET 5
#define MESSAGE_SHORT_HEADER_SIZE 3 // of a message without a number
#define MESSAGE_HEADER_SIZE 7

u8 lbl_8063E580[2] = {0xFE, 0xFE}; // two bytes 0xFE that start the messages

u8 lbl_80610C60[0x10000]; // message that was received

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

    assert(connection != NULL);
    assert(message != NULL);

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
    BOOL isClosing = connection->_0C == UNK_80349DB8_CLOSING;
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

// Sends the messages from a number to another again, if they are still in the buffer at 0x50.

// TODO Name: handles a message of type UNK_8034C1C4_MISSING: sends the messages again
BOOL fn_8034B340(Unk80349DB8 *connection, const u8 *numbers, s32 length) {
    Unk8034CE0C *message;
    u16 first;
    u16 last;
    s32 count;
    s32 i;

    assert(connection != NULL);
    assert(numbers != NULL);

    first = readShort(numbers);
    if (length == 2) {
        last = first;
    } else if (length == 4) {
        last = readShort(numbers + 2);
    } else {
        return closeConnection(connection, UNK_8034D060_BAD_MESSAGE, UNK_80348DCC_BAD_MESSAGE) != FALSE;
    }
    count = fn_80335EE8(connection->_60);
    for (i = 0; i < count; i++) {
        message = (Unk8034CE0C *)fn_80335EF0(connection->_60, i);
        if ((s16)(message->_8 - first) >= 0 && (s16)(message->_8 - last) <= 0) {
            if (!fn_8034CE0C(connection, message)) {
                return FALSE;
            }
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

// TODO Name: reads the messages of a socket
BOOL fn_8034BF94(Unk80349DE8 *socket) {
    SOSockAddrIn address;
    s32 addressLength;
    s32 length;
    s32 error;

    while (fn_8033884C(socket->_00)) {
        addressLength = sizeof(address);
        length = fn_80337E04(socket->_00, lbl_80610C60, sizeof(lbl_80610C60) - 1, 0, &address, &addressLength);
        if (length == -1) {
            error = fn_80337FA8(socket->_00);
            if (error == UNK_80337FA8_15) {
                if (!fn_8034BC4C(socket, address.addr.addr, SONtoHs(address.port))) {
                    return FALSE;
                }
            } else if (error == UNK_80337FA8_23) {
                if (!fn_8034BE64(socket, address.addr.addr, SONtoHs(address.port), FALSE)) {
                    return FALSE;
                }
            } else if (error != UNK_80337FA8_35) {
                fn_8034DABC(socket);
                return FALSE;
            }
        } else if (!fn_8034B7F0(socket, lbl_80610C60, length, address.addr.addr, SONtoHs(address.port))) {
            return FALSE;
        }
    }
    return TRUE;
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
BOOL fn_8034C558(Unk80349DB8 *connection, const u8 *question) {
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
