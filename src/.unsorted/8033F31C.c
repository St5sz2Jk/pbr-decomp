#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_GROWTH 0x4000
#define RECEIVE_LIMIT 0x20000 // number of bytes after which fn_8033F854 stops reading

// TODO Name: appends a character to a buffer
Unk8033FC68Result fn_8033F31C(Unk8033DB54 **connection, Unk8033F31C *buffer, char value) {
    int length;
    s32 size;
    char *data;

    assert(connection != NULL);
    assert(buffer != NULL);
    length = buffer->mLength;
    size = buffer->mSize;
    data = buffer->mData;
    if (size == length) {
        size += BUFFER_GROWTH;
        data = (char *)fn_80339324(data, size + 1);
        if (data == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
    }
    data[length] = value;
    data[length + 1] = '\0';
    buffer->mSize = size;
    buffer->mLength++;
    buffer->mData = data;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: appends text to a buffer
Unk8033FC68Result fn_8033F3C4(Unk8033DB54 **connection, Unk8033F31C *buffer, const char *source, int sourceLength) {
    if (source == NULL) {
        return UNK_8033FC68_SUCCESS;
    }
    int length = buffer->mLength;
    s32 size = buffer->mSize;
    char *data = buffer->mData;

    if (size - length < sourceLength) {
        size += (sourceLength < BUFFER_GROWTH) ? BUFFER_GROWTH : sourceLength;
        data = (char *)fn_80339324(data, size + 1);
        if (data == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
    }
    memcpy(data + length, source, sourceLength);
    data[length + sourceLength] = '\0';
    buffer->mSize = size;
    buffer->mLength += sourceLength;
    buffer->mData = data;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: appends a string to a buffer
Unk8033FC68Result fn_8033F4A0(Unk8033DB54 **connection, Unk8033F31C *buffer, const char *string) {
    return fn_8033F3C4(connection, buffer, string, strlen(string));
}

// TODO Adds a number to a text.
Unk8033FC68Result fn_8033F4FC(Unk8033DB54 **connection, Unk8033F31C *buffer, s32 value) {
    char text[16];

    sprintf(text, "%d", value);
    return fn_8033F3C4(connection, buffer, text, strlen(text));
}

// TODO Name: sends data. For "PR", an error does not reach the callback of fn_8033FC68
Unk8033FC68Result fn_8033F55C(
    Unk8033DB54 **connection, s32 socket, const char *data, s32 length, BOOL *closed, s32 *sent, const char *kind) {
    s32 count = fn_80337E60(socket, data, length, 0);
    if (count == -1) {
        s32 error = fn_80337FA8(socket);
        if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
            if (kind[0] == 'P' && kind[1] == 'R') {
                return UNK_8033FC68_SOCKET_ERROR;
            }
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error sending on a socket.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_FALSE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        *sent = 0;
        *closed = FALSE;
    } else if (count == 0) {
        *sent = 0;
        *closed = TRUE;
    } else {
        *sent = count;
        *closed = FALSE;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a character to a peer, or appends it to what is to be sent
Unk8033FC68Result fn_8033F660(Unk8033DB54 **connection, Unk80344F40 *peer, char value) {
    if (peer->_2C.mLength - peer->_2C._C == 0 && fn_80335EE8(peer->_3C) == 0) {
        BOOL closed;
        s32 sent;
        Unk8033FC68Result result = fn_8033F55C(connection, peer->_08, &value, 1, &closed, &sent, "PT");
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        if (sent != 0) {
            return UNK_8033FC68_SUCCESS;
        }
    }
    return fn_8033F31C(connection, &peer->_2C, value);
}

// TODO Name: sends data to a peer, and appends what is left to what is to be sent
Unk8033FC68Result fn_8033F70C(Unk8033DB54 **connection, Unk80344F40 *peer, const char *data, s32 length) {
    BOOL closed;
    s32 sent;
    s32 total = 0;
    s32 left = length;
    if (left == 0) {
        return UNK_8033FC68_SUCCESS;
    }
    if (peer->_2C.mLength - peer->_2C._C == 0 && fn_80335EE8(peer->_3C) == 0) {
        do {
            Unk8033FC68Result result = fn_8033F55C(connection, peer->_08, data + total, left, &closed, &sent, "PT");
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            if (sent != 0) {
                total += sent;
                left -= sent;
            }
        } while (sent != 0 && left != 0);
    }
    if (left != 0) {
        Unk8033FC68Result result = fn_8033F3C4(connection, &peer->_2C, data + total, left);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a string to a peer
Unk8033FC68Result fn_8033F7F8(Unk8033DB54 **connection, Unk80344F40 *peer, const char *string) {
    return fn_8033F70C(connection, peer, string, strlen(string));
}

// TODO Name: appends what a socket received to a buffer
Unk8033FC68Result
fn_8033F854(Unk8033DB54 **connection, s32 socket, Unk8033F31C *buffer, s32 *received, BOOL *closed, const char *) {
    char *data = buffer->mData;
    s32 length = buffer->mLength;
    s32 size = buffer->mSize;
    s32 total = 0;
    BOOL end = FALSE;
    s32 count;

    do {
        if (length + BUFFER_GROWTH > size) {
            size = length + BUFFER_GROWTH;
            data = (char *)fn_80339324(data, size + 1);
            if (data == NULL) {
                fn_80348458(connection, "Out of memory.");
                return UNK_8033FC68_OUT_OF_MEMORY;
            }
        }
        count = fn_80337DD0(socket, data + length, size - length, 0);
        if (count == -1) {
            s32 error = fn_80337FA8(socket);
            if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
                fn_80348458(connection, "There was an error reading from a socket.");
                return UNK_8033FC68_SOCKET_ERROR;
            }
        } else if (count == 0) {
            end = TRUE;
        } else {
            length += count;
            total += count;
        }
        data[length] = '\0';
    } while (count >= 0 && !end && total < RECEIVE_LIMIT);

    buffer->mData = data;
    buffer->mLength = length;
    buffer->mSize = size;
    *received = total;
    *closed = end;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends what is left of a buffer. The bytes that were sent are removed when remove is TRUE, or counted in _C
Unk8033FC68Result
fn_8033F994(Unk8033DB54 **connection, s32 socket, Unk8033F31C *buffer, BOOL *closed, BOOL remove, const char *kind) {
    BOOL end;
    s32 sent;
    s32 total = 0;
    s32 left;
    char *data;
    s32 start;
    s32 length;

    length = buffer->mLength;
    start = buffer->_C;
    data = buffer->mData;
    left = length - start;

    if (left == 0) {
        return UNK_8033FC68_SUCCESS;
    }
    do {
        Unk8033FC68Result result = fn_8033F55C(connection, socket, data + (start + total), left, &end, &sent, kind);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        if (sent != 0) {
            total += sent;
            left -= sent;
        }
    } while (sent != 0 && left != 0);

    if (remove) {
        if (total > 0) {
            memmove(data, data + total, left + 1);
            length -= total;
        }
    } else {
        start += total;
    }
    buffer->mLength = length;
    buffer->_C = start;
    if (closed != NULL) {
        *closed = end;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: finds the next message of a peer; message stays NULL when it is not complete
Unk8033FC68Result fn_8033FA94(Unk8033DB54 **, Unk8033F31C *buffer, char **message, s32 *type, s32 *length) {
    char value[16];
    *message = NULL;
    if (buffer->mLength < 5) {
        return UNK_8033FC68_SUCCESS;
    }
    char *end = strchr(buffer->mData, '\n');
    if (end != NULL) {
        if (strncmp(end - 5, "\\msg\\", 5) != 0) {
            return UNK_8033FC68_SOCKET_ERROR;
        }
        *end = '\0';
        if (!fn_8034808C(buffer->mData, "\\m\\", value, sizeof(value))) {
            return UNK_8033FC68_SOCKET_ERROR;
        }
        *type = atoi(value);
        if (!fn_8034808C(buffer->mData, "\\len\\", value, sizeof(value))) {
            return UNK_8033FC68_SOCKET_ERROR;
        }
        int count = atoi(value);
        if (buffer->mLength > (end - buffer->mData) + count + 1) {
            if (end[count + 1] != '\0') {
                return UNK_8033FC68_SOCKET_ERROR;
            }
            *message = end + 1;
            *length = count;
            buffer->_C = (end - buffer->mData) + count + 2;
        } else {
            *end = '\n';
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: removes the bytes of a buffer that were read
Unk8033FC68Result fn_8033FBE8(Unk8033DB54 **, Unk8033F31C *buffer) {
    if (buffer == NULL || buffer->mData == NULL || buffer->_C == 0) {
        return UNK_8033FC68_SUCCESS;
    }
    buffer->mLength -= buffer->_C;
    if (buffer->mLength != 0) {
        memmove(buffer->mData, buffer->mData + buffer->_C, buffer->mLength);
    }
    buffer->mData[buffer->mLength] = '\0';
    buffer->_C = 0;
    return UNK_8033FC68_SUCCESS;
}
