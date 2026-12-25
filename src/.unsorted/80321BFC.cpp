#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#define GP_COMMAND_VERSION 3 // of the "GPCM" messages

extern "C" {

Unk80322E90 *lbl_80640318;
s32 lbl_8064031C;
Unk80349DB8 *lbl_8060FC08[32];
Unk803231FC lbl_8060FC88[32];
extern char lbl_80620DE8[256];
extern char lbl_80620EE8[256];

// TODO DWC_InitFriendsMatch, from the message it prints.
void fn_80321BFC(void *control,
                 Unk80333578 *loginIds,
                 s32 arg2,
                 const char *arg3,
                 const char *arg4,
                 s32 arg5,
                 s32 arg6,
                 Unk803331D0 *friendList,
                 s32 friendCount) {
    s32 length;

    fn_8031CB34(DWC_DEBUG, "!!DWC_InitFriendsMatch() was called!!\n");
    lbl_80640318 = static_cast<Unk80322E90 *>(fn_8031C8EC(4, sizeof(Unk80322E90)));
    memset(lbl_80640318, 0, sizeof(Unk80322E90));
    fn_8031C550();
    lbl_80640318->_000 = NULL;
    lbl_80640318->_004._0 = fn_80326A5C;
    lbl_80640318->_004._4 = fn_80323E20;
    lbl_80640318->_004._8 = fn_80323E24;
    lbl_80640318->_004._C = fn_80324278;
    lbl_80640318->_014 = arg5 != 0 ? arg5 : 0x2000;
    lbl_80640318->_018 = arg6 != 0 ? arg6 : 0x2000;
    lbl_80640318->_01C = NULL;
    lbl_80640318->_020 = loginIds;
    lbl_80640318->_024 = 0;
    lbl_80640318->_028 = 0;
    lbl_80640318->_02C = 0;
    lbl_80640318->_02D = 0;
    lbl_80640318->_064 = 0;
    lbl_80640318->_068 = lbl_80620DE8;
    lbl_80640318->_06C = lbl_80620EE8;
    lbl_80640318->_070 = NULL;
    lbl_80640318->_074 = NULL;
    lbl_80640318->_078 = NULL;
    lbl_80640318->_07C = NULL;
    lbl_80640318->_080 = NULL;
    lbl_80640318->_084 = NULL;
    lbl_80640318->_088 = NULL;
    lbl_80640318->_08C = NULL;
    lbl_80640318->_090 = NULL;
    lbl_80640318->_094 = NULL;
    memset(lbl_8060FC08, 0, sizeof(lbl_8060FC08));
    memset(lbl_8060FC88, 0, sizeof(lbl_8060FC88));
    fn_80320E98(&lbl_80640318->_098,
                loginIds,
                &lbl_80640318->_01C,
                arg2,
                loginIds->_24,
                lbl_80640318->_02E,
                fn_803234D4,
                NULL);
    fn_8031F4AC(&lbl_80640318->_300, &lbl_80640318->_01C, lbl_80640318->_02E, friendList, friendCount);
    fn_80324A0C(&lbl_80640318->_360,
                &lbl_80640318->_01C,
                &lbl_80640318->_000,
                &lbl_80640318->_004,
                lbl_80620DE8,
                lbl_80620EE8,
                friendList,
                friendCount);
    fn_80330FF4(&lbl_80640318->_7F8);
    length = strlen(arg4) < sizeof(lbl_80620EE8) ? strlen(arg4) : sizeof(lbl_80620EE8) - 1;
    memcpy(lbl_80620EE8, arg4, length);
    lbl_80620EE8[length] = '\0';
}

// Frees what fn_8034DE38 sets up for QR2 ("QR2 is already set up").
static inline void closeQR2() {
    if (lbl_80640318->_360._010 != NULL) {
        fn_8034E634(lbl_80640318->_360._010);
        lbl_80640318->_360._010 = NULL;
    }
    lbl_80640318->_360._018 = 0;
}

// TODO DWC_ShutdownFriendsMatch, from the message it prints.
void fn_80321E84() {
    fn_8031CB34(DWC_DEBUG, "!!DWC_ShutdownFriendsMatch() was called!! stpDwcCnt = 0x%x\n", lbl_80640318);
    if (lbl_80640318 == NULL) {
        return;
    }
    closeQR2();
    if (lbl_80640318->_360._0E4 != NULL) {
        fn_8035E49C(lbl_80640318->_360._0E4);
        lbl_80640318->_360._0E4 = NULL;
    }
    fn_8035ABB4();
    fn_80358364();
    if (lbl_80640318->_01C != NULL) {
        fn_8033CE74(&lbl_80640318->_01C, 0, NULL, NULL);
        fn_8033CE74(&lbl_80640318->_01C, 3, NULL, NULL);
        fn_8033CE74(&lbl_80640318->_01C, 1, NULL, NULL);
        fn_8033CE74(&lbl_80640318->_01C, 2, NULL, NULL);
        fn_8033CE38(&lbl_80640318->_01C);
        fn_8033CE18(&lbl_80640318->_01C);
        lbl_80640318->_01C = NULL;
    }
    fn_80321254();
    fn_8031FD68();
    fn_80327E8C();
    fn_80331450();
    if (lbl_80640318->_000 != NULL) {
        fn_803499F8(lbl_80640318->_000);
        lbl_80640318->_000 = NULL;
    }
    fn_8031C988(4, lbl_80640318, 0);
    lbl_80640318 = NULL;
}

// Changes the state and keeps the one before.
static inline void setState(s32 state) {
    lbl_80640318->_028 = lbl_80640318->_024;
    lbl_80640318->_024 = state;
}

// TODO Runs the part of the library that the state of lbl_80640318 calls for.
void fn_80321FEC() {
    if (lbl_80640318 == NULL || lbl_80640318->_024 == 0 || fn_8031C56C()) {
        return;
    }
    switch (lbl_80640318->_024) {
        case 1:
            switch (fn_803394D4()) {
                case 1:
                    fn_8031CB34(DWC_ACHECK, "Confirmed the backend of GameSpy server.\n");
                    if (fn_8032328C(fn_8033CDEC(&lbl_80640318->_01C, lbl_80640318->_098._08, 16, 11)) != 0) {
                        return;
                    }
                    if (fn_8032328C(fn_8033CE74(&lbl_80640318->_01C, 0, fn_80323834, NULL)) != 0) {
                        return;
                    }
                    if (fn_8032328C(fn_8033CE74(&lbl_80640318->_01C, 3, fn_80323CA4, NULL)) != 0) {
                        return;
                    }
                    if (fn_8032328C(fn_8033CE74(&lbl_80640318->_01C, 1, fn_8031F888, NULL)) != 0) {
                        return;
                    }
                    if (fn_8032328C(fn_8033CE74(&lbl_80640318->_01C, 2, fn_8031F9C0, NULL)) != 0) {
                        return;
                    }
                    setState(2);
                    if (!fn_80320FEC()) {
                        fn_803211D0(2, -20100);
                    }
                    break;
                case 2: fn_803211D0(3, -20110); return;
                case 3: fn_803211D0(4, -20101); return;
            }
            break;
        case 2: fn_80321038(); break;
        case 3:
        case 4:
            fn_8031F57C();
            fn_803254A8(FALSE);
            break;
        case 5:
            fn_803254A8(TRUE);
            fn_8031F57C();
            break;
        case 6:
            fn_803311C0();
            fn_8031F57C();
            if (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3) {
                fn_803254A8(TRUE);
            } else if (lbl_80640318->_000 != NULL) {
                fn_803254A8(FALSE);
            }
            break;
    }
    if (lbl_80640318->_360._018 == 1) {
        closeQR2();
    }
}

// TODO DWC_LoginAsync, from the message it prints.
s32 fn_80322260(const u16 *ingamesn, s32 arg1, Unk80322260Callback callback, void *param) {
    s32 length;

    fn_8031CB34(DWC_DEBUG, "!!DWC_LoginAsync() was called!!\n");
    if (ingamesn == NULL) {
        fn_8031CB34(DWC_WARN, "ingamesn is NULL!!\n");
        return FALSE;
    }
    if (fn_8031C56C() || lbl_80640318->_024 != 0) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }
    lbl_80640318->_070 = callback;
    lbl_80640318->_074 = param;
    if (ingamesn == NULL || ingamesn[0] == 0) {
        length = 0;
    } else {
        memset(lbl_80640318->_02E, 0, sizeof(lbl_80640318->_02E));
        length = fn_8031F174(ingamesn) <= ARRAY_LENGTH(lbl_80640318->_02E) - 1 ? fn_8031F174(ingamesn) :
                                                                                 ARRAY_LENGTH(lbl_80640318->_02E) - 1;
        memcpy(lbl_80640318->_02E, ingamesn, length * sizeof(u16));
    }
    lbl_80640318->_02E[length] = 0;
    setState(1);
    fn_80339358(lbl_80640318->_068);
    return TRUE;
}

// TODO DWC_UpdateServersAsync, from the message it prints.
s32 fn_803223C4(s32 arg0,
                Unk803223C4UpdateCallback updateCallback,
                void *updateParam,
                Unk803223C4StatusCallback statusCallback,
                void *statusParam,
                Unk803223C4SameFriendCallback sameFriendCallback,
                void *sameFriendParam) {
    fn_8031CB34(DWC_DEBUG, "!!DWC_UpdateServersAsync() was called!!\n");
    if (fn_8031C56C() || lbl_80640318->_024 < 3 || lbl_80640318->_024 == 4) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }
    lbl_80640318->_078 = updateCallback;
    lbl_80640318->_07C = updateParam;
    lbl_80640318->_028 = lbl_80640318->_024;
    lbl_80640318->_024 = 4;
    fn_8031F760(lbl_80640318->_098._04C,
                lbl_80640318->_098._14C,
                fn_80323574,
                NULL,
                statusCallback,
                statusParam,
                sameFriendCallback,
                sameFriendParam);
    return TRUE;
}

// TODO DWC_ConnectToAnybodyAsync, from the message it prints.
s32 fn_803224B0(u8 arg0,
                const char *filter,
                Unk803224B0Callback callback,
                void *param,
                Unk803224B0EvalCallback evalCallback,
                void *evalParam) {
    fn_8031CB34(DWC_DEBUG, "!!DWC_ConnectToAnybodyAsync() was called!!\n");
    if (fn_8031C56C() || lbl_80640318->_024 != 3) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return 0;
    }
    memset(lbl_8060FC08, 0, sizeof(lbl_8060FC08));
    memset(lbl_8060FC88, 0, sizeof(lbl_8060FC88));
    lbl_80640318->_080 = callback;
    lbl_80640318->_084 = param;
    lbl_80640318->_028 = lbl_80640318->_024;
    lbl_80640318->_024 = 5;
    fn_80324D14(arg0 - 1, filter, fn_803235A8, NULL, evalCallback, evalParam);
    return 1;
}

// TODO DWC_ConnectToFriendsAsync, from its message. The linker stripped it.
s32 connectToFriendsAsync(const u8 *, s32, Unk803224B0Callback callback, void *param) {
    fn_8031CB34(DWC_DEBUG, "!!DWC_ConnectToFriendsAsync() was called!!\n");
    if (fn_8031C56C() || lbl_80640318->_024 != 3) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return 0;
    }
    lbl_80640318->_080 = callback;
    lbl_80640318->_084 = param;
    setState(5);
    return 1;
}

// TODO DWC_SetupGameServer, from the message it prints.
s32 fn_803225B8(u8 arg0,
                Unk803225B8Callback callback,
                void *param,
                Unk803225B8NewClientCallback newClientCallback,
                void *newClientParam) {
    fn_8031CB34(DWC_DEBUG, "!!DWC_SetupGameServer() was called!!\n");
    if (fn_8031C56C() || lbl_80640318->_024 != 3) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return 0;
    }
    memset(lbl_8060FC08, 0, sizeof(lbl_8060FC08));
    memset(lbl_8060FC88, 0, sizeof(lbl_8060FC88));
    lbl_80640318->_088 = callback;
    lbl_80640318->_08C = param;
    lbl_80640318->_02C = 0;
    lbl_80640318->_028 = lbl_80640318->_024;
    lbl_80640318->_024 = 5;
    fn_803250F8(arg0 - 1, fn_803235A8, NULL, newClientCallback, newClientParam);
    return 1;
}

// TODO DWC_ConnectToGameServerAsync, from the message it prints.
s32 fn_803226C4(s32 idx,
                Unk803225B8Callback callback,
                void *param,
                Unk803225B8NewClientCallback newClientCallback,
                void *newClientParam) {
    Unk8033D5AC status;
    s32 buddyIdx = -1;
    s32 profileId;
    s32 error;

    fn_8031CB34(DWC_DEBUG, "!!DWC_ConnectToGameServerAsync() was called!!\n");
    if (fn_8031C56C() || lbl_80640318->_024 != 3) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return 0;
    }
    memset(lbl_8060FC08, 0, sizeof(lbl_8060FC08));
    memset(lbl_8060FC88, 0, sizeof(lbl_8060FC88));
    lbl_80640318->_088 = callback;
    lbl_80640318->_08C = param;
    setState(5);
    profileId = fn_8031FADC(idx);
    if (profileId == 0 || !fn_8033D794(&lbl_80640318->_01C, profileId)) {
        fn_8031CB34(DWC_ERROR, "pid %d is not buddy.\n", profileId);
        error = 11;
    } else {
        fn_8033D6FC(&lbl_80640318->_01C, profileId, &buddyIdx);
        fn_8033D5AC(&lbl_80640318->_01C, buddyIdx, &status);
        if (status._004 != 6) {
            fn_8031CB34(DWC_ERROR, "pid %d is not game server.\n", profileId);
            error = 11;
        } else {
            char value[4];
            u8 maxCount;
            u8 count;

            value[0] = '0';
            fn_8031EED4("SCM", value, status._008, '/');
            maxCount = strtoul(value, NULL, 10);
            fn_8031EED4("SCN", value, status._008, '/');
            count = strtoul(value, NULL, 10);
            if (count == maxCount) {
                fn_8031CB34(DWC_ERROR, "pid %d is fully occupied.\n", profileId);
                error = 13;
            } else {
                fn_803252DC(profileId, fn_803235A8, NULL, newClientCallback, newClientParam);
                return 1;
            }
        }
    }
    fn_8031C580(error, 0);
    lbl_80640318->_088(error, 0, 1, 0, 0, lbl_80640318->_08C);
    if (lbl_80640318 != NULL && lbl_80640318->_024 == 5) {
        setState(3);
        fn_8031FC50(1, "", NULL);
    }
    return 1;
}

// TODO DWC_CloseConnectionsAsync, from its message. The linker stripped it.
s32 closeConnectionsAsync() {
    fn_8031CB34(DWC_DEBUG, "!!DWC_CloseConnectionsAsync() was called!!\n");
    if (lbl_80640318->_360._00D == 0) {
        fn_8031CB34(DWC_TRANSPORT, "Closed 0 connection.\n");
        return 1;
    }
    return 0;
}

// TODO Sets a callback of lbl_80640318.
BOOL fn_80322950(Unk80322950Callback callback, void *param) {
    if (lbl_80640318 == NULL) {
        return FALSE;
    }
    lbl_80640318->_090 = callback;
    lbl_80640318->_094 = param;
    return TRUE;
}

// TODO DWC_CloseAllConnectionsHard, from the message it prints.
s32 fn_80322978() {
    fn_8031CB34(DWC_DEBUG, "!!DWC_CloseAllConnectionsHard() was called!!\n");
    if (lbl_80640318 == NULL || fn_8031C56C() || (lbl_80640318->_024 != 5 && lbl_80640318->_024 != 6)) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return -1;
    }
    if (lbl_80640318->_360._00D == 0) {
        fn_8031CB34(DWC_TRANSPORT, "Closed 0 connection.\n");
        fn_8031FC50(1, "", NULL);
        fn_8035ABB4();
        setState(3);
        return 1;
    }
    lbl_80640318->_02D = 1;
    fn_80349D70(lbl_80640318->_000);
    lbl_80640318->_02D = 0;
    return 0;
}

// TODO DWC_CloseConnectionHard, from the message it prints.
s32 fn_80322A70(u8 aid) {
    Unk80349DB8 *connection;

    fn_8031CB34(DWC_DEBUG, "!!DWC_CloseConnectionHard() was called!! aid = %d.\n", aid);
    if (lbl_80640318 == NULL || fn_8031C56C() || (lbl_80640318->_024 != 5 && lbl_80640318->_024 != 6)) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return -1;
    }
    connection = fn_80322F88(aid);
    if (connection == NULL) {
        fn_8031CB34(DWC_DEBUG, "No connection!\n");
        return -2;
    }
    fn_80349D3C(connection);
    return 0;
}

// TODO DWC_CloseConnectionHardBitmap, from its message. The linker stripped it.
s32 closeConnectionHardBitmap(u32 *bitmap) {
    fn_8031CB34(DWC_DEBUG, "!!DWC_CloseConnectionHardBitmap() was called!! AID bitmap = 0x%x\n", *bitmap);
    if (lbl_80640318 == NULL || fn_8031C56C()) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return -1;
    }
    return 0;
}

// TODO Returns the number of hosts ("numHost" in the message of fn_8032C540) plus one.
s32 fn_80322B9C() {
    if (lbl_80640318 == NULL) {
        return 0;
    }
    if (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3) {
        return fn_80327BDC() + 1;
    }
    return fn_80327BC0() + 1;
}

// TODO Returns the aid that fn_80330EEC does not ping.
u8 fn_80322BF8() {
    if (lbl_80640318 != NULL) {
        return lbl_80640318->_02C;
    }
    return 0;
}

// TODO Gives the list of the aids; returns its length.
s32 fn_80322C14(u8 **aidList) {
    if (lbl_80640318 == NULL) {
        return 0;
    }
    *aidList = lbl_80640318->_360._2E0;
    if (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3) {
        return fn_80327D00(aidList);
    }
    return fn_80327CD4(aidList);
}

// Returns the "AID bitmap" of a list, with the bit of each aid.
static inline u32 getAidBitmap(const u8 *aids, s32 count) {
    u32 bitmap = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        bitmap |= 1 << aids[i];
    }
    return bitmap;
}

// TODO Returns the "AID bitmap" of the list of the aids.
u32 fn_80322C58() {
    u8 *aidList;
    s32 count;

    if (lbl_80640318 == NULL) {
        return 0;
    }
    count = fn_80322C14(&aidList);
    return getAidBitmap(aidList, count);
}

// TODO Tells whether an aid is in the "AID bitmap" and has a connection.
s32 fn_80322DC8(u8 aid) {
    if (lbl_80640318 == NULL) {
        return FALSE;
    }
    if (!(lbl_80640318->_360._300 & 1 << aid)) {
        return FALSE;
    }
    return fn_80323210(aid);
}

// TODO Returns the state of lbl_80640318; fn_803243B0 cancels in state 5.
s32 fn_80322E74() {
    if (lbl_80640318 != NULL) {
        return lbl_80640318->_024;
    }
    return 0;
}

// TODO Opens the gt2 socket on a random port from 0xC000 to 0xFFFF.
s32 fn_80322E90() {
    u16 port;
    s32 result;

    if (lbl_80640318->_000 != NULL) {
        fn_8031CB34(DWC_WARN, "gt2Socket is already made.\n");
        return 0;
    }
    port = fn_8031F02C(0x4000) + 0xC000;
    fn_8031CB34(DWC_MATCH_NN, "--- Private port = %d ---\n", port);
    result = fn_803499F0(&lbl_80640318->_000,
                         fn_8034DB4C(0, port, NULL),
                         lbl_80640318->_014,
                         lbl_80640318->_018,
                         fn_803242D0);
    if (fn_80323404(result)) {
        return result;
    }
    fn_80349A88(lbl_80640318->_000, fn_80326510);
    fn_80349DF0(lbl_80640318->_000, fn_8032639C);
    return result;
}

// TODO Returns the connection to an aid.
Unk80349DB8 *fn_80322F88(u8 aid) {
    s32 i;

    if (lbl_80640318 == NULL) {
        return NULL;
    }
    for (i = 0; i < 32; i++) {
        if (lbl_8060FC08[i] != NULL && aid == fn_80349E00(lbl_8060FC08[i])->_1) {
            return lbl_8060FC08[i];
        }
    }
    return NULL;
}

// TODO Returns the aid of a connection.
u8 fn_80323024(Unk80349DB8 *connection) {
    return fn_80349E00(connection)->_1;
}

// TODO Returns the index of a free entry of lbl_8060FC08, or -1.
s32 fn_80323048() {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (lbl_8060FC08[i] == NULL) {
            return i;
        }
    }
    return -1;
}

// TODO Returns the entry of lbl_8060FC08 for a connection.
Unk80349DB8 **fn_803230EC(s32 idx) {
    return &lbl_8060FC08[idx];
}

// TODO Returns the entry of lbl_8060FC08 for the connection to a profile, or NULL.
Unk80349DB8 **fn_80323100(s32 profileId, s32 count) {
    u8 i;

    for (i = 0; i < count; i++) {
        if (profileId == lbl_80640318->_360._0F8[i]) {
            break;
        }
    }
    if (i >= count) {
        return NULL;
    }
    return fn_803230EC(fn_80349E00(fn_80322F88(lbl_80640318->_360._2E0[i]))->_0);
}

// TODO Returns the data attached to the connection with the same index in lbl_8060FC08.
Unk803231FC *fn_803231FC(s32 idx) {
    return &lbl_8060FC88[idx];
}

// TODO Tells whether there is a connection to an aid.
BOOL fn_80323210(u8 aid) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (lbl_8060FC08[i] != NULL && aid == fn_80349E00(lbl_8060FC08[i])->_1) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Turns a GP error into an error and a code for the state of lbl_80640318; returns the GP error.
s32 fn_8032328C(s32 result) {
    s32 code;
    s32 error;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Main, GP error %d\n", result);
    switch (result) {
        case 1:
            error = 9;
            code = -1;
            break;
        case 2:
            error = 9;
            code = -2;
            break;
        case 3:
            error = 6;
            code = -10;
            break;
        case 4:
            error = 6;
            code = -20;
            break;
    }
    switch (lbl_80640318->_024) {
        case 1:
            code -= 61000;
            fn_803211D0(error, code);
            break;
        case 2:
            code -= 61000;
            if (lbl_80640318->_098._04 < 1) {
                fn_803211D0(error, code);
            } else {
                fn_8031CB34(DWC_ERROR, "Not handle an error here.\n");
            }
            break;
        case 5:
            code -= 81000;
            fn_80326F00(error, code);
            break;
        case 4:  code -= 71000; break;
        case 3:
        default: code -= 91000; break;
    }
    fn_8031F7F0(error, code);
    return result;
}

// TODO Stops the login on a "GT2 error"; returns the error.
s32 fn_80323404(s32 result) {
    s32 error;
    s32 code;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Main, GT2 error %d\n", result);
    switch (result) {
        case 1:
            error = 9;
            code = -1;
            break;
        case 2:
        case 5:
            error = 0;
            code = 0;
            result = 0;
            break;
        case 3:
            error = 6;
            code = -10;
            break;
        case 4:
            error = 6;
            code = -30;
            break;
        case 6:
            error = 6;
            code = -70;
            break;
        case 7:
            error = 6;
            code = -80;
            break;
    }
    // The switch gives error and code no value for a result that it does not list, as in the game.
    if (error != 0) {
        fn_803211D0(error, code - 67000);
    }
    return result;
}

// TODO Login callback that fn_80321BFC sets.
void fn_803234D4(s32 error, s32 profileId, void *param) {
    if (error == 0) {
        lbl_80640318->_064 = profileId;
        lbl_80640318->_028 = lbl_80640318->_024;
        lbl_80640318->_024 = 3;
        fn_8031FC10();
    } else {
        lbl_80640318->_028 = lbl_80640318->_024;
        lbl_80640318->_024 = 0;
    }
    if (lbl_80640318->_070 != NULL) {
        lbl_80640318->_070(error, profileId, lbl_80640318->_074);
    }
}

// TODO Update callback that fn_803223C4 gives to fn_8031F760; goes back to the state before the update.
void fn_80323574(s32 error, s32 changed, void *param) {
    s32 state = lbl_80640318->_028;

    if (state != 4) {
        lbl_80640318->_028 = lbl_80640318->_024;
        lbl_80640318->_024 = state;
    }
    lbl_80640318->_078(error, changed, lbl_80640318->_07C);
}

// TODO Matching callback that fn_803224B0, fn_803225B8 and fn_803226C4 give; calls the callback of these functions.
void fn_803235A8(s32 result, s32 arg1, s32 arg2, s32 arg3, s32 idx, void *param) {
    s32 i;

    if (result == 0 && arg1 != 0) {
        if (lbl_80640318->_360._1A4 == 0) {
            fn_8032708C();
            setState(3);
        }
    } else if (result == 0) {
        setState(6);
        for (i = 0; i <= lbl_80640318->_360._00D; i++) {
            if (lbl_80640318->_064 == lbl_80640318->_360._0F8[i]) {
                lbl_80640318->_02C = lbl_80640318->_360._2E0[i];
                break;
            }
        }
    }
    lbl_80640318->_360._300 = getAidBitmap(lbl_80640318->_360._2E0, lbl_80640318->_360._00D + 1);
    fn_80327BF8();
    if (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3) {
        lbl_80640318->_088(result, arg1, arg2, arg3, idx, lbl_80640318->_08C);
    } else {
        lbl_80640318->_080(result, arg1, lbl_80640318->_084);
    }
    if (result != 0 && lbl_80640318 != NULL && lbl_80640318->_024 == 5) {
        setState(3);
    }
}

// TODO Error callback of the buddy server.
void fn_80323834(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk80323834 *error = static_cast<Unk80323834 *>(arg1);
    const char *code;
    const char *result;

    if (error->_4 == GP_ADDBUDDY_ALREADY_BUDDY || error->_4 == GP_BM_NOT_BUDDY || error->_4 == GP_DELBUDDY_NOT_BUDDY) {
        fn_8031CB34(DWC_DEBUG, "Ignore GP ALLREADY_BUDDY or NOT_BUDDY %d.\n", error->_4);
        return;
    }
    switch (error->_0) {
        case UNK_8033FC68_SUCCESS:       result = "GP_NO_ERROR"; break;
        case UNK_8033FC68_OUT_OF_MEMORY: result = "GP_MEMORY_ERROR"; break;
        case UNK_8033FC68_2:             result = "GP_PARAMETER_ERROR"; break;
        case UNK_8033FC68_SOCKET_ERROR:  result = "GP_NETWORK_ERROR"; break;
        case UNK_8033FC68_SERVER_ERROR:  result = "GP_SERVER_ERROR"; break;
        default:                         result = "Unknown result!\n"; break;
    }
    switch (error->_4) {
        case GP_GENERAL:                  code = "GP_GENERAL"; break;
        case GP_PARSE:                    code = "GP_PARSE"; break;
        case GP_NOT_LOGGED_IN:            code = "GP_NOT_LOGGED_IN"; break;
        case GP_BAD_SESSKEY:              code = "GP_BAD_SESSKEY"; break;
        case GP_DATABASE:                 code = "GP_DATABASE"; break;
        case GP_NETWORK:                  code = "GP_NETWORK"; break;
        case GP_FORCED_DISCONNECT:        code = "GP_FORCED_DISCONNECT"; break;
        case GP_CONNECTION_CLOSED:        code = "GP_CONNECTION_CLOSED"; break;
        case GP_LOGIN:                    code = "GP_LOGIN"; break;
        case GP_LOGIN_TIMEOUT:            code = "GP_LOGIN_TIMEOUT"; break;
        case GP_LOGIN_BAD_NICK:           code = "GP_LOGIN_BAD_NICK"; break;
        case GP_LOGIN_BAD_EMAIL:          code = "GP_LOGIN_BAD_EMAIL"; break;
        case GP_LOGIN_BAD_PASSWORD:       code = "GP_LOGIN_BAD_PASSWORD"; break;
        case GP_LOGIN_BAD_PROFILE:        code = "GP_LOGIN_BAD_PROFILE"; break;
        case GP_LOGIN_PROFILE_DELETED:    code = "GP_LOGIN_PROFILE_DELETED"; break;
        case GP_LOGIN_CONNECTION_FAILED:  code = "GP_LOGIN_CONNECTION_FAILED"; break;
        case GP_LOGIN_SERVER_AUTH_FAILED: code = "GP_LOGIN_SERVER_AUTH_FAILED"; break;
        case GP_NEWUSER:                  code = "GP_NEWUSER"; break;
        case GP_NEWUSER_BAD_NICK:         code = "GP_NEWUSER_BAD_NICK"; break;
        case GP_NEWUSER_BAD_PASSWORD:     code = "GP_NEWUSER_BAD_PASSWORD"; break;
        case GP_UPDATEUI:                 code = "GP_UPDATEUI"; break;
        case GP_UPDATEUI_BAD_EMAIL:       code = "GP_UPDATEUI_BAD_EMAIL"; break;
        case GP_NEWPROFILE:               code = "GP_NEWPROFILE"; break;
        case GP_NEWPROFILE_BAD_NICK:      code = "GP_NEWPROFILE_BAD_NICK"; break;
        case GP_NEWPROFILE_BAD_OLD_NICK:  code = "GP_NEWPROFILE_BAD_OLD_NICK"; break;
        case GP_UPDATEPRO:                code = "GP_UPDATEPRO"; break;
        case GP_UPDATEPRO_BAD_NICK:       code = "GP_UPDATEPRO_BAD_NICK"; break;
        case GP_ADDBUDDY:                 code = "GP_ADDBUDDY"; break;
        case GP_ADDBUDDY_BAD_FROM:        code = "GP_ADDBUDDY_BAD_FROM"; break;
        case GP_ADDBUDDY_BAD_NEW:         code = "GP_ADDBUDDY_BAD_NEW"; break;
        case GP_ADDBUDDY_ALREADY_BUDDY:   code = "GP_ADDBUDDY_ALREADY_BUDDY"; break;
        case GP_AUTHADD:                  code = "GP_AUTHADD"; break;
        case GP_AUTHADD_BAD_FROM:         code = "GP_AUTHADD_BAD_FROM"; break;
        case GP_AUTHADD_BAD_SIG:          code = "GP_AUTHADD_BAD_SIG"; break;
        case GP_STATUS:                   code = "GP_STATUS"; break;
        case GP_BM:                       code = "GP_BM"; break;
        case GP_BM_NOT_BUDDY:             code = "GP_BM_NOT_BUDDY"; break;
        case GP_GETPROFILE:               code = "GP_GETPROFILE"; break;
        case GP_GETPROFILE_BAD_PROFILE:   code = "GP_GETPROFILE_BAD_PROFILE"; break;
        case GP_DELBUDDY:                 code = "GP_DELBUDDY"; break;
        case GP_DELBUDDY_NOT_BUDDY:       code = "GP_DELBUDDY_NOT_BUDDY"; break;
        case GP_DELPROFILE:               code = "GP_DELPROFILE"; break;
        case GP_DELPROFILE_LAST_PROFILE:  code = "GP_DELPROFILE_LAST_PROFILE"; break;
        case GP_SEARCH:                   code = "GP_SEARCH"; break;
        case GP_SEARCH_CONNECTION_FAILED: code = "GP_SEARCH_CONNECTION_FAILED"; break;
        default:                          code = "Unknown error code!\n"; break;
    }
    if (error->_C) {
        fn_8031CB34(DWC_ERROR, "FATAL ERROR\n");
    } else {
        fn_8031CB34(DWC_ERROR, "ERROR\n");
    }
    fn_8031CB34(DWC_ERROR, "RESULT: %s (%d)\n", result, error->_0);
    fn_8031CB34(DWC_ERROR, "ERROR CODE: %s (0x%X)\n", code, error->_4);
    fn_8031CB34(DWC_ERROR, "ERROR STRING: %s\n", error->_8);
    fn_8032328C(UNK_8033FC68_SOCKET_ERROR);
}

// TODO Message callback of the buddy server: passes the "MAT" commands to fn_80326E3C.
void fn_80323CA4(Unk8033DB54 **arg0, void *arg1, void *param) {
    char version[12] = {0};
    char *message = static_cast<Unk8031F918 *>(arg1)->_8;
    u32 length;

    if (fn_8031F918(arg0, static_cast<Unk8031F918 *>(arg1))) {
        return;
    }
    if (memcmp(message, "GPCM", strlen("GPCM")) != 0) {
        fn_8031CB34(DWC_WARN, "Received undefined buddy message. '%s'\n", message);
        return;
    }
    message += strlen("GPCM");
    length = strchr(message, 'v') - message;
    strncpy(version, message, length);
    if (length > 10 || strtoul(version, NULL, 10) != GP_COMMAND_VERSION) {
        fn_8031CB34(DWC_WARN, "Received different version buddy message command. '%s'\n", message);
        return;
    }
    message += length + 1;
    if (memcmp(message, "MAT", strlen("MAT")) == 0) {
        if (lbl_80640318->_024 == 5 ||
            (lbl_80640318->_024 == 6 && (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3))) {
            message += strlen("MAT");
            fn_80326E3C(arg0, static_cast<Unk8031F918 *>(arg1)->_0, message);
        } else {
            fn_8031CB34(DWC_DEBUG, "Ignore delayed GP matching command.\n");
        }
    }
}

// TODO Received callback that fn_80321BFC sets.
void fn_80323E20(Unk80349DB8 *connection, void *message, s32 size, s32 arg3) {
    fn_8033102C(connection, message, size, arg3);
}

// Returns the index of an aid in a list, or the length of the list.
static inline s32 findAid(u8 aid, const u8 *aids, s32 count) {
    s32 i;

    for (i = 0; i < count; aids++, i++) {
        if (aid == *aids) {
            break;
        }
    }
    return i;
}

// Takes an aid out of the matching; returns its profile ID, or 0.
static inline s32 removeAid(u8 aid, const u8 *aids, s32 count) {
    s32 i = findAid(aid, aids, count);

    if (i == count) {
        return 0;
    }
    return fn_80327878(i, count);
}

// TODO Closed callback that fn_80321BFC sets.
void fn_80323E24(Unk80349DB8 *connection, s32 reason) {
    u8 *aidList;
    s32 count;
    Unk803231FC *data;
    u8 aid;
    s32 profileId = 0;
    s32 i;
    s32 code;
    BOOL isServerClosed = FALSE;
    BOOL isValid;
    s32 error;

    if (fn_80327F54()) {
        fn_8031CB34(DWC_WARN, "Called DWC_ShutdownFriendsMatch() with unexpected status.\n");
        return;
    }
    switch (reason) {
        case 0:
        case 1: error = 0; break;
        case 2:
        case 3:
            error = 6;
            code = -7600;
            break;
        case 4:
            error = 9;
            code = -7601;
            break;
    }
    fn_8031CB34(DWC_DEBUG, "Connection was closed (reason %d).\n", reason);
    if (error == 0) {
        data = fn_80349E00(connection);
        if (data == NULL) {
            return;
        }
        aid = data->_1;
        isValid = lbl_80640318->_360._300 & 1 << aid ? TRUE : FALSE;
        fn_803313D4(aid);
        fn_8031CB34(DWC_DEBUG, "aid = %d (validity %d).\n", aid, isValid);
        if ((lbl_80640318->_360._015 == 2 && reason == 0) || (lbl_80640318->_360._015 == 3 && aid == 0)) {
            isServerClosed = TRUE;
        }
        count = fn_80327CD4(&aidList);
        profileId = removeAid(aid, aidList, count);
        lbl_8060FC08[data->_0] = NULL;
        lbl_80640318->_360._00D--;
        lbl_80640318->_360._014--;
    }
    if (!lbl_80640318->_02D && lbl_80640318->_024 == 6 && !isValid) {
        if (lbl_80640318->_360._015 == 2 && error == 0) {
            fn_80327DB8();
            fn_80327860(profileId);
        }
        fn_8031CB34(DWC_DEBUG, "Closing process by matching SC.\n");
        return;
    }
    if (fn_80327434(error, code, profileId)) {
        fn_8031CB34(DWC_DEBUG, "Closing process by matching.\n");
        return;
    }
    if (error != 0) {
        fn_8031C580(error, code);
        return;
    }
    if (!lbl_80640318->_02D && (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3)) {
        if (lbl_80640318->_360._0F8[lbl_80640318->_360._00D + 2] != 0) {
            lbl_80640318->_360._2E0[lbl_80640318->_360._00D + 1] = lbl_80640318->_360._2E0[lbl_80640318->_360._00D + 2];
            fn_80327878(lbl_80640318->_360._00D + 1, lbl_80640318->_360._00D + 3);
        }
    }
    if (lbl_80640318->_360._015 == 2) {
        if (!lbl_80640318->_02D) {
            fn_80327DB8();
        } else if (lbl_80640318->_360._00D == 0) {
            fn_8031FC50(1, "", NULL);
        }
    } else if (lbl_80640318->_360._00D == 0) {
        fn_8031FC50(1, "", NULL);
    }
    for (i = 0; i < lbl_80640318->_360._00D + 1; i++) {
        fn_8031CB34(DWC_DEBUG,
                    "aid[%d] = %d, pid[%d] = %u\n",
                    i,
                    lbl_80640318->_360._2E0[i],
                    i,
                    lbl_80640318->_360._0F8[i]);
    }
    if (lbl_80640318->_360._015 == 0 || lbl_80640318->_360._015 == 1) {
        lbl_80640318->_360._016 = lbl_80640318->_360._014;
        fn_8034E5C0(lbl_80640318->_360._010);
    }
    if (lbl_80640318->_090 != NULL && isValid) {
        lbl_80640318->_090(error,
                           reason == 0 ? TRUE : FALSE,
                           isServerClosed,
                           aid,
                           fn_8031FB48(profileId),
                           lbl_80640318->_094);
    }
    if ((lbl_80640318->_02D || lbl_80640318->_360._015 != 2) && lbl_80640318->_360._00D == 0) {
        fn_8035ABB4();
        fn_8032708C();
        setState(3);
    }
}

// TODO Ping callback that fn_80321BFC sets.
void fn_80324278(Unk80349DB8 *connection, s32 latency) {
    fn_8031CB34(DWC_TRANSPORT, "Ping: %dms\n", latency);
    fn_80331168(connection, latency);
}

// TODO Error callback of the gt2 socket.
void fn_803242D0(Unk80349DE8 *socket) {
    lbl_8064031C = fn_80337FA8(fn_80349DE8(socket));
    fn_8031CB34(DWC_ERROR, "Socket fatal error! (%d)\n", lbl_8064031C);
    fn_8031C580(9, -97003);
    lbl_80640318->_000 = NULL;
}

} // extern "C"
