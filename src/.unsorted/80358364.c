#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The first letter of each is missing. No code writes it, so the encrypted texts of the game are not what the server
// expects.
char lbl_8044C308[16] = "\0ameSpy3D";
char lbl_8044C318[16] = "\0rojectAphex";
char lbl_8044C328[16] = "\0final\\";
char lbl_8044C338[64] = "gamestats.gs.nintendowifi.net";

s32 lbl_8063E6F0 = -1;                   // socket for lbl_8044C338, or -1
const char *lbl_8063E6F4 = lbl_8044C308; // characters for changeText

Unk80359D64 *lbl_806403D0 = NULL; // object for the functions that get none. No code writes it
char *lbl_806403D4 = NULL;        // received text
s32 lbl_806403D8 = 0;             // size of its memory, without the end
s32 lbl_806403DC = 0;             // its length
s32 lbl_806403E0 = 0;             // state of the connection, 5 when it can be used. No code writes it
Unk80335EE8 *lbl_806403E4 = NULL; // Unk80359C10
s32 lbl_806403E8 = 0;             // buffer that getText used last
char lbl_80620FE8[2][256];

// for each kind of change to a value
void *lbl_8044C378[7] = {fn_8035731C, fn_80357438, fn_803577DC, fn_80357A48, fn_80357CAC, fn_80357F18, fn_803580A0};
// for the server, a team and a player, and for each type of value
void *lbl_8044C394[3][3] = {
    {fn_80359D64, fn_80359DF0, fn_80359E7C},
    {fn_80359F0C, fn_80359FF0, fn_8035A0D0},
    {fn_8035A1AC, fn_8035A290, fn_8035A370},
};

static const char *getTextOrEmpty(const char *text, const char *name);
static void removeRequests();

// The templates of local arrays are not in .rodata.
#pragma section const_type ".data"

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

// Returns the position of "\final\" in a text, or NULL.
static inline char *findEnd(char *text, s32 length) {
    char *position;

    for (position = text; position - text < length - 6; position++) {
        if (position[0] == '\\' && position[1] == 'f' && position[2] == 'i' && position[3] == 'n' &&
            position[4] == 'a' && position[5] == 'l' && position[6] == '\\') {
            return position;
        }
    }
    return NULL;
}

// Handles all answers in a text, and returns the length of what was handled.
static inline s32 handleAnswers(char *text, s32 length) {
    s32 total = length;
    char *end;

    end = findEnd(text, length);
    while (length > 0 && end != NULL) {
        s32 size = end - text;
        lbl_8063E6F4 = lbl_8044C308;
        changeText(text, size);
        fn_80358F84(text, size);
        text = end + 7;
        length -= size + 7;
        if (length > 0) {
            end = findEnd(text, length);
        }
    }
    return total - length;
}

// TODO Name: receives and handles answers, and returns whether the socket still exists
s32 fn_803585A4() {
    if (lbl_8063E6F0 == -1) {
        return FALSE;
    }
    if (lbl_806403E0 != 5) {
        return FALSE;
    }
    while (fn_8033884C(lbl_8063E6F0)) {
        s32 received;
        s32 handled;

        if (lbl_806403D8 - lbl_806403DC < 128) {
            lbl_806403D8 = lbl_806403D8 < 256 ? 256 : lbl_806403D8 * 2;
            lbl_806403D4 = (char *)fn_80339324(lbl_806403D4, lbl_806403D8 + 1);
            if (lbl_806403D4 == NULL) {
                return FALSE;
            }
        }
        received = fn_80337DD0(lbl_8063E6F0, lbl_806403D4 + lbl_806403DC, lbl_806403D8 - lbl_806403DC, 0);
        if (received <= 0) {
            fn_80358364();
            return FALSE;
        }
        lbl_806403DC += received;
        lbl_806403D4[lbl_806403DC] = '\0';

        handled = handleAnswers(lbl_806403D4, lbl_806403DC);
        if (handled == lbl_806403DC) {
            lbl_806403DC = 0;
        } else {
            memmove(lbl_806403D4, lbl_806403D4 + handled, lbl_806403DC - handled);
            lbl_806403DC -= handled;
        }
    }
    return fn_8035858C();
}

// TODO Makes the answer to a challenge. The linker stripped it.
char *makeAnswer(const char *challenge, const char *password, char *answer) {
    if (strlen(password) + strlen(challenge) + 20 >= 512) {
        strcpy(answer, "CD Key or challenge too long");
        return answer;
    }
    strcpy(answer, password);
    strcat(answer, challenge);
    return answer;
}

// TODO Sends the answer to the challenge in a text. The linker stripped it.
BOOL sendAnswer(const char *text, const char *password, s32 port) {
    char name[16];
    char format[64];
    char answer[512];
    char message[512];
    s32 length;

    memcpy(name, "\0hallenge", 10);
    name[0] = 'c';
    makeAnswer(getTextOrEmpty(text, name), password, answer);
    // "\auth\\gamename\%s\response\%s\port\%d\id\1"
    strcpy(format,
           "\x0C\x13\x1A\x1E\x0D\x3F\x28\x26\x11\x05\x00\x16\x31\x1F\x0A\x36\x40\x10\x28\x33\x15\x1B"
           "\x15\x17\x3E\x01\x0A\x36\x40\x10\x28\x31\x1F\x1A\x11\x24\x75\x16\x33\x03\x01\x3F\x45");
    lbl_8063E6F4 = lbl_8044C318;
    changeText(format, 43);
    length = sprintf(message, format, "", answer, port);
    return fn_80337DD0(lbl_8063E6F0, message, length, 0) > 0;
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
static const char *getTextOrEmpty(const char *text, const char *name) {
    const char *value = getText(text, name);
    return value != NULL ? value : "";
}

// TODO Ends the requests of a user without an answer. The linker stripped it.
void endRequests(s32 localId) {
    s32 i;

    for (i = fn_80335EE8(lbl_806403E4) - 1; i >= 0; i--) {
        if (((Unk80359C10 *)fn_80335EF0(lbl_806403E4, i))->_04 == localId) {
            // "Connection Lost"
            char text[] =
                "\x13\x1D\x01\x04\0\0\0(\x1F\x06"
                "E4?\x01\x1B";
            lbl_8063E6F4 = lbl_8044C318;
            changeText(text, sizeof(text) - 1);
            fn_80359C10(i, 0, 0, text, 0);
        }
    }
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
    assert(request != -1);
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

static inline void handlePauthr(const char *text) {
    s32 profileId = atoi(getTextOrEmpty(text, "pauthr"));
    s32 localId = atoi(getTextOrEmpty(text, "lid"));
    const char *message = getTextOrEmpty(text, "errmsg");
    s32 request = findRequest(UNK_80359C10_PAUTHR, localId, 0);
    if (request != -1) {
        ((Unk80359C10 *)fn_80335EF0(lbl_806403E4, request))->_08 = profileId;
        fn_80359C10(request, profileId > 0, 0, message, 0);
    }
}

static inline void handleGetpidr(const char *text) {
    s32 profileId = atoi(getTextOrEmpty(text, "getpidr"));
    s32 localId = atoi(getTextOrEmpty(text, "lid"));
    s32 request = findRequest(UNK_80359C10_GETPIDR, localId, 0);
    if (request != -1) {
        ((Unk80359C10 *)fn_80335EF0(lbl_806403E4, request))->_08 = profileId;
        fn_80359C10(request, profileId > 0, 0, NULL, 0);
    }
}

static inline void handleSetpdr(const char *text) {
    s32 success = atoi(getTextOrEmpty(text, "setpdr"));
    s32 profileId = atoi(getTextOrEmpty(text, "pid"));
    s32 localId = atoi(getTextOrEmpty(text, "lid"));
    s32 time = atoi(getTextOrEmpty(text, "mod"));
    s32 request = findRequest(UNK_80359C10_SETPDR, localId, profileId);
    if (request != -1) {
        fn_80359C10(request, success, time, NULL, 0);
    }
}

// TODO Name: handles an answer
void fn_80358F84(char *text, s32 length) {
    text[length] = '\0';
    if (strncmp(text, "\\pauthr\\", 8) == 0) {
        handlePauthr(text);
    } else if (strncmp(text, "\\getpidr\\", 9) == 0) {
        handleGetpidr(text);
    } else if (strncmp(text, "\\getpidr\\", 9) == 0) {
        // BUG: the same text again.
        handleGetpidr(text);
    } else if (strncmp(text, "\\getpdr\\", 8) == 0) {
        fn_80358A58(text, length);
    } else if (strncmp(text, "\\setpdr\\", 8) == 0) {
        handleSetpdr(text);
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

// Returns a number for a team, for the names of its values.
static inline s32 getTeamNumber(Unk80359D64 *arg0, s32 team) {
    if (arg0 == NULL) {
        arg0 = lbl_806403D0;
    }
    if (arg0 == NULL) {
        return team;
    }
    return *(const s32 *)fn_80335EF0(arg0->_20, team);
}

// Returns a number for a player, for the names of its values.
static inline s32 getPlayerNumber(Unk80359D64 *arg0, s32 player) {
    if (arg0 == NULL) {
        arg0 = lbl_806403D0;
    }
    if (arg0 == NULL) {
        return player;
    }
    return *(const s32 *)fn_80335EF0(arg0->_1C, player);
}

// TODO Name: fn_80359D64 for a team
s32 fn_80359F0C(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, s32 value, s32 team) {
    char text[64];
    sprintf(text, "%s_t%d", name, getTeamNumber(arg0, team));
    return fn_80359D64(arg0, text, callback, value);
}

// TODO Name: fn_80359DF0 for a team
f64 fn_80359FF0(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, f64 value, s32 team) {
    char text[64];
    sprintf(text, "%s_t%d", name, getTeamNumber(arg0, team));
    return fn_80359DF0(arg0, text, callback, value);
}

// TODO Name: fn_80359E7C for a team
const char *
fn_8035A0D0(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, const char *value, s32 team) {
    char text[64];
    sprintf(text, "%s_t%d", name, getTeamNumber(arg0, team));
    return fn_80359E7C(arg0, text, callback, value);
}

// TODO Name: fn_80359D64 for a player
s32 fn_8035A1AC(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, s32 value, s32 player) {
    char text[64];
    sprintf(text, "%s_%d", name, getPlayerNumber(arg0, player));
    return fn_80359D64(arg0, text, callback, value);
}

// TODO Name: fn_80359DF0 for a player
f64 fn_8035A290(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, f64 value, s32 player) {
    char text[64];
    sprintf(text, "%s_%d", name, getPlayerNumber(arg0, player));
    return fn_80359DF0(arg0, text, callback, value);
}

// TODO Name: fn_80359E7C for a player
const char *
fn_8035A370(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, const char *value, s32 player) {
    char text[64];
    sprintf(text, "%s_%d", name, getPlayerNumber(arg0, player));
    return fn_80359E7C(arg0, text, callback, value);
}

// Removes the requests after a call of their functions.
static void removeRequests() {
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
