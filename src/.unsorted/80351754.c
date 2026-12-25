#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

s32 lbl_80640388 = 0; // number of requests that were made
s32 lbl_8064038C = 0; // number of requests in use
s32 lbl_80640390 = 0; // number of elements of lbl_80640394
Unk80351284 **lbl_80640394 = NULL;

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

// TODO Name: ends all requests and frees them
void fn_80351DD8() {
    s32 i;

    if (lbl_80640394 == NULL) {
        return;
    }
    fn_80351C08(fn_80351A24);
    for (i = 0; i < lbl_80640390; i++) {
        fn_80339338(lbl_80640394[i]);
    }
    fn_80339338(lbl_80640394);
    lbl_80640394 = NULL;
    lbl_80640390 = 0;
    lbl_8064038C = 0;
}
