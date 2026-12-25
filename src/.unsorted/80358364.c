#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdlib.h>
#include <string.h>

extern Unk80359D64 *lbl_806403D0; // object for the functions that get none. No code writes it
extern char *lbl_806403D4;        // received text
extern s32 lbl_806403D8;          // size of its memory, without the end
extern s32 lbl_806403DC;          // its length
extern s32 lbl_8063E6F0;          // socket for "gamestats.gs.nintendowifi.net", or -1
extern const char *lbl_8063E6F4;  // characters for changeText
extern char lbl_8044C318[16];     // "\0rojectAphex"; no code writes the first letter
extern Unk80335EE8 *lbl_806403E4; // Unk80359C10
extern s32 lbl_806403E8;          // buffer that getText used last
extern char lbl_80620FE8[2][256];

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
