#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define SOCKET_ERROR -1

// TODO Name: strncpy that always ends the string
void fn_80347F50(char *destination, const char *source, s32 size) {
    strncpy(destination, source, size);
    destination[size - 1] = '\0';
}

// TODO Name: whether the server sent "\error\". Stores the number and the text of the error
BOOL fn_80347F94(Unk8033DB54 **connection, const char *text, BOOL report) {
    char value[16];
    Unk8033DB54 *data = *connection;
    if (strncmp(text, "\\error\\", 7) == 0) {
        if (fn_8034808C(text, "\\err\\", value, sizeof(value))) {
            data->_434 = atoi(value);
        }
        if (!fn_8034808C(text, "\\errmsg\\", data->_000, sizeof(data->_000))) {
            data->_000[0] = '\0';
        }
        if (report) {
            BOOL fatal = strstr(text, "\\fatal\\") != NULL;
            fn_8033FC68(connection, UNK_8033FC68_SERVER_ERROR, fatal ? UNK_80345CC4_TRUE : UNK_80345CC4_FALSE);
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Name: copies the value that follows a key
BOOL fn_8034808C(const char *text, const char *key, char *value, s32 size) {
    char separator;
    const char *found;
    s32 i;
    char c;

    assert(text != NULL);
    assert(key != NULL);
    assert(value != NULL);
    assert(size > 0);
    separator = key[0];
    found = strstr(text, key);
    if (found == NULL) {
        return FALSE;
    }
    found += strlen(key);
    for (i = 0; i < size - 1 && (c = found[i]) != '\0' && c != separator; i++) {
        value[i] = c;
    }
    value[i] = '\0';
    return TRUE;
}

// TODO Finds whether a socket is connected.
Unk8033FC68Result fn_80348138(Unk8033DB54 **connection, s32 socket, Unk80348138State *state) {
    BOOL writable = FALSE;
    BOOL failed = FALSE;
    s32 count = fn_80337FB0(socket, NULL, &writable, &failed);

    if (count == SOCKET_ERROR) {
        fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error checking for a completed connection.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    if (count > 0) {
        if (failed) {
            *state = UNK_80348138_FAILED;
            return UNK_8033FC68_SUCCESS;
        }
        if (writable) {
            *state = UNK_80348138_CONNECTED;
            return UNK_8033FC68_SUCCESS;
        }
    }
    *state = UNK_80348138_WAITING;
    return UNK_8033FC68_SUCCESS;
}

// TODO Reads the next key and its value, both of at most 511 characters.
Unk8033FC68Result fn_80348224(Unk8033DB54 **connection, const char *text, s32 *index, char *key, char *value) {
    s32 i;
    char c;
    const char *start;
    text += *index;
    start = text;
    if (*text++ != '\\') {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Parse Error.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    for (i = 0; (c = *text++) != '\\'; i++) {
        if (c == '\0') {
            fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Parse Error.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        if (i == 511) {
            fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Parse Error.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        *key++ = c;
    }
    *key = '\0';
    for (i = 0; (c = *text++) != '\\' && c != '\0'; i++) {
        if (i == 511) {
            fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Parse Error.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        *value++ = c;
    }
    *value = '\0';
    *index += text - start - 1;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: stores the number and the text of an error
void fn_80348408(Unk8033DB54 **connection, s32 errorCode, const char *text) {
    Unk8033DB54 *data = *connection;
    strncpy(data->_000, text, sizeof(data->_000));
    data->_000[sizeof(data->_000) - 1] = '\0';
    data->_434 = errorCode;
}

// TODO Name: stores the text of an error
void fn_80348458(Unk8033DB54 **connection, const char *text) {
    Unk8033DB54 *data = *connection;
    strncpy(data->_000, text, sizeof(data->_000));
    data->_000[sizeof(data->_000) - 1] = '\0';
}

// TODO Name: hides a string: combines it with numbers of fn_80339078 and encodes the result
void fn_80348494(const char *source, char *destination) {
    char text[32];
    u32 i;
    u32 length = strlen(source);

    fn_80339060(0x79707367);
    for (i = 0; i < length; i++) {
        char value = fn_80339078(0, 0xFF);
        text[i] = value ^ source[i];
    }
    text[i] = '\0';
    fn_803390EC(text, destination, length, 1);
}
