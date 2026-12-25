#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>

extern s32 lbl_8063E650;   // number of bytes to read at once when the speed is limited
extern s32 lbl_8063E654;   // time in ms between two reads when the speed is limited
extern char *lbl_80640384; // host to connect to for all requests
s32 lbl_80640398 = 0;      // number of calls of fn_80353EC8 minus those of fn_80353F18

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

// TODO Name: starts a request, and returns its index or -1. With wait, returns 0 once it is over
s32 fn_80353FB8(const char *address,
                const char *headers,
                char *data,
                s32 size,
                Unk80354240 *elements,
                BOOL limitSpeed,
                BOOL wait,
                Unk8035124CCallback dataCallback,
                Unk803511C4Callback callback,
                void *param) {
    Unk80351284 *request;
    BOOL success;

    if (address == NULL || address[0] == '\0') {
        return -1;
    }
    if (size < 0) {
        return -1;
    }
    if (data != NULL && size == 0) {
        return -1;
    }
    if (lbl_80640398 == 0) {
        fn_80353EC8();
    }
    request = fn_80351860();
    if (request == NULL) {
        return -1;
    }
    request->_00C = UNK_803567B0_KEEP;
    request->_014 = fn_80338F04(address);
    if (request->_014 == NULL) {
        fn_80351A24(request);
        return -1;
    }
    if (headers != NULL && headers[0] != '\0') {
        request->_02C = fn_80338F04(headers);
        if (request->_02C == NULL) {
            fn_80351A24(request);
            return -1;
        }
    }
    request->_160 = elements;
    request->_034 = wait;
    request->_040 = dataCallback;
    request->_044 = callback;
    request->_048 = param;
    request->_158 = limitSpeed;
    request->_108 = data != NULL;
    if (request->_108) {
        success = fn_80350970(request, &request->_0E4, data, size);
    } else {
        success = fn_80350874(request, &request->_0E4, 0x800, 0x800);
    }
    if (!success) {
        fn_80351A24(request);
        return -1;
    }
    if (elements != NULL && !fn_803547DC(request)) {
        fn_80351A24(request);
        return -1;
    }
    if (wait) {
        while (!fn_80353D2C(request)) {
            fn_80339024(10);
        }
        return 0;
    }
    return request->_004;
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
