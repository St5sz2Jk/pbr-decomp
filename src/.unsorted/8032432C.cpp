#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <revolution/os.h>

#define FIRST_KEY 100 // server keys below it have a fixed meaning
#define KEY_COUNT 154
#define FILTER_LENGTH 256 // of the servers that are searched
#define SB_COMMAND_VERSION 3
#define SERVER_LIMIT 6 // of a search

extern "C" {

void *lbl_80640320;
Unk80640324 *lbl_80640324;
Unk8032708C *lbl_80640328;
Unk8064032C lbl_8064032C;
Unk80324440 lbl_8060FD88[KEY_COUNT];
u8 lbl_806104C0[32];
extern const u8 lbl_8063E768[]; // six bytes that start the messages of the NAT negotiation

// TODO DWC_RegisterMatchingStatus, from the message it prints.
BOOL fn_8032432C() {
    fn_8031CB34(DWC_DEBUG, "!!DWC_RegisterMatchingStatus() was called!!\n");
    if (lbl_80640328 == NULL || lbl_80640328->_210 == 0 || fn_8031C56C()) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }
    return fn_80324B90(lbl_80640328->_210) == 0;
}

// TODO Gives the keys SCM, SCN and VER to fn_8031FC50 when _015 is 2. The linker stripped it.
s32 publishServerStatus() {
    char number[12];
    char text[32];

    if (lbl_80640328->_015 != 2) {
        return 0;
    }
    snprintf(number, sizeof(number), "%u", lbl_80640328->_016 + 1);
    fn_8031EDEC("SCM", number, text, '/');
    snprintf(number, sizeof(number), "%u", lbl_80640328->_00D + 1);
    fn_8031EE44("SCN", number, text, '/');
    snprintf(number, sizeof(number), "%u", SB_COMMAND_VERSION);
    fn_8031EE44("VER", number, text, '/');
    return fn_8031FC50(6, text, NULL);
}

static inline BOOL isAbleToCancel() {
    if (fn_8031C56C()) {
        return FALSE;
    }
    if (lbl_80640328 == NULL || fn_80322E74() != 5 || lbl_80640328->_1AD != 0) {
        return FALSE;
    }
    return TRUE;
}

// TODO Cancels the matching, from the message of fn_8032C540.
s32 fn_803243B0() {
    if (isAbleToCancel()) {
        fn_8032C540();
        return TRUE;
    }
    fn_8031CB34(DWC_DEBUG, "Now unable to cancel.\n");
    return FALSE;
}

// Returns a key of lbl_8060FD88 that is free, or 0.
static inline u8 findFreeKey() {
    u8 i;

    for (i = 0; i < KEY_COUNT; i++) {
        if (lbl_8060FD88[i]._0 == 0) {
            return i + FIRST_KEY;
        }
    }
    return 0;
}

// TODO DWC_AddMatchKeyInt, from the message it prints; returns the key, or 0.
u8 fn_80324440(u8 keyId, const char *name, const s32 *value) {
    if (name == NULL || value == NULL) {
        return 0;
    }
    if (keyId >= FIRST_KEY && lbl_8060FD88[keyId - FIRST_KEY]._0 != 0) {
        if (lbl_8060FD88[keyId - FIRST_KEY]._4 != NULL && strcmp(lbl_8060FD88[keyId - FIRST_KEY]._4, name) != 0) {
            return 0;
        }
    } else {
        keyId = findFreeKey();
        if (keyId == 0) {
            return 0;
        }
    }
    lbl_8060FD88[keyId - FIRST_KEY]._0 = keyId;
    lbl_8060FD88[keyId - FIRST_KEY]._1 = FALSE;
    lbl_8060FD88[keyId - FIRST_KEY]._2 = 0;
    if (lbl_8060FD88[keyId - FIRST_KEY]._4 != NULL) {
        fn_8031C988(4, lbl_8060FD88[keyId - FIRST_KEY]._4, 0);
    }
    lbl_8060FD88[keyId - FIRST_KEY]._4 = static_cast<char *>(fn_8031C8EC(4, strlen(name) + 1));
    if (lbl_8060FD88[keyId - FIRST_KEY]._4 == NULL) {
        fn_80326F00(9, -80001);
        return 0;
    }
    strcpy(lbl_8060FD88[keyId - FIRST_KEY]._4, name);
    fn_8031CB34(DWC_DEBUG, "DWC_AddMatchKeyInt: key='%s', value=%d\n", name, *value);
    lbl_8060FD88[keyId - FIRST_KEY]._8 = value;
    fn_803507CC(keyId, lbl_8060FD88[keyId - FIRST_KEY]._4);
    return keyId;
}

// TODO DWC_AddMatchKeyString, from its message. The linker stripped it.
u8 addMatchKeyString(u8 keyId, const char *name, const char *value) {
    if (name == NULL || value == NULL) {
        return 0;
    }
    lbl_8060FD88[keyId - FIRST_KEY]._0 = keyId;
    lbl_8060FD88[keyId - FIRST_KEY]._1 = TRUE;
    lbl_8060FD88[keyId - FIRST_KEY]._2 = 0;
    if (lbl_8060FD88[keyId - FIRST_KEY]._4 != NULL) {
        fn_8031C988(4, lbl_8060FD88[keyId - FIRST_KEY]._4, 0);
    }
    lbl_8060FD88[keyId - FIRST_KEY]._4 = static_cast<char *>(fn_8031C8EC(4, strlen(name) + 1));
    if (lbl_8060FD88[keyId - FIRST_KEY]._4 == NULL) {
        fn_80326F00(9, -80001);
        return 0;
    }
    strcpy(lbl_8060FD88[keyId - FIRST_KEY]._4, name);
    fn_8031CB34(DWC_DEBUG, "DWC_AddMatchKeyString: key='%s' value='%s'\n", name, value);
    lbl_8060FD88[keyId - FIRST_KEY]._8 = value;
    fn_803507CC(keyId, lbl_8060FD88[keyId - FIRST_KEY]._4);
    return keyId;
}

// TODO Returns the value of a key of a server that was found, such as those of fn_80324440.
s32 fn_80324800(s32 idx, const char *name, s32 defaultValue) {
    Unk8035D660 *server;

    if (lbl_80640328 == NULL || fn_8031C56C()) {
        return defaultValue;
    }
    server = fn_8035E8B0(lbl_80640328->_0E4, idx);
    if (server != NULL) {
        return fn_8035D660(server, name, defaultValue);
    }
    return defaultValue;
}

// TODO DWC_SetMatchingOption, from the message it prints.
s32 fn_8032488C(s32 option, const void *value, s32 size) {
    const Unk8032488C *source;

    fn_8031CB34(DWC_DEBUG, "!!DWC_SetMatchingOption() was called!! type %d\n", option);
    if (lbl_80640328 == NULL) {
        return 1;
    }
    if (value == NULL) {
        return 3;
    }
    switch (option) {
        case 0:
            if (lbl_80640328->_1A4 == 19) {
                return 1;
            }
            source = static_cast<const Unk8032488C *>(value);
            if (source->_0 != 0 && source->_1 <= 1) {
                return 3;
            }
            if (lbl_80640324 == NULL) {
                lbl_80640324 = static_cast<Unk80640324 *>(fn_8031C8EC(4, sizeof(Unk80640324)));
                if (lbl_80640324 == NULL) {
                    return 4;
                }
            }
            lbl_80640324->_00 = source->_0;
            lbl_80640324->_01 = source->_1;
            lbl_80640324->_02 = 0;
            lbl_80640324->_03 = 0;
            lbl_80640324->_04 = source->_4;
            lbl_80640324->_08 = 0;
            lbl_80640324->_0C = 0;
            lbl_80640324->_10 = OSGetTime();
            lbl_80640324->_18 = OSGetTime();
            return 0;
        case 1:
            lbl_8064032C._0 = *static_cast<const BOOL *>(value) != 0;
            lbl_8064032C._1 = 0;
            return 0;
        default: return 2;
    }
}

// TODO From its message. The linker stripped it.
void clearConnectBlock() {
    fn_8031CB34(DWC_DEBUG, "[OPT_SC_BLOCK] ClearMOSCConnectBlock\n");
    lbl_8064032C._1 = 0;
}

// Frees the keys of lbl_8060FD88.
static inline void clearKeys() {
    s32 i;

    for (i = 0; i < KEY_COUNT; i++) {
        if (lbl_8060FD88[i]._4 != NULL) {
            fn_8031C988(4, lbl_8060FD88[i]._4, 0);
        }
    }
    memset(lbl_8060FD88, 0, sizeof(lbl_8060FD88));
}

// TODO Sets up lbl_80640328, the state of the matching.
void fn_80324A0C(Unk8032708C *control,
                 Unk8033DB54 **arg1,
                 Unk80349DE8 **socket,
                 const Unk80349A8C *callbacks,
                 const char *arg4,
                 const char *arg5,
                 Unk803331D0 *friendList,
                 s32 friendCount) {
    lbl_80640328 = control;
    lbl_80640328->_000 = arg1;
    lbl_80640328->_004 = socket;
    lbl_80640328->_008 = callbacks;
    lbl_80640328->_010 = NULL;
    lbl_80640328->_01C = 0;
    lbl_80640328->_01A = 0;
    lbl_80640328->_0E4 = NULL;
    lbl_80640328->_1A4 = 0;
    lbl_80640328->_00F = 0;
    lbl_80640328->_019 = 0;
    lbl_80640328->_1B3 = 0;
    lbl_80640328->_1BA = 0;
    lbl_80640328->_1E8 = 0;
    lbl_80640328->_210 = 0;
    lbl_80640328->_304 = arg4;
    lbl_80640328->_308 = arg5;
    lbl_80640328->_30C = friendList;
    lbl_80640328->_310 = friendCount;
    memset(lbl_80640328->_314, 0, sizeof(lbl_80640328->_314));
    lbl_80640328->_354 = 0;
    lbl_80640328->_478 = NULL;
    lbl_80640328->_47C = NULL;
    lbl_80640328->_488 = NULL;
    lbl_80640328->_48C = NULL;
    lbl_80640328->_490 = NULL;
    lbl_80640328->_494 = NULL;
    lbl_80640328->_178 = 0;
    clearKeys();
    lbl_8064032C._0 = 0;
    lbl_8064032C._1 = 0;
    lbl_8064032C._2 = 0;
    fn_80327F64(0);
}

// TODO Sets QR2 up ("QR2 is already set up"); tries up to 5 times while the result is 3.
s32 fn_80324B90(s32 arg0) {
    s32 i;
    s32 result;

    if (lbl_80640328->_010 != NULL) {
        fn_8031CB34(DWC_MATCH_NN, "QR2 is already set up.\n");
        return 0;
    }
    lbl_80640328->_210 = arg0;
    for (i = 0; i < 5; i++) {
        Unk8032708C *control = lbl_80640328;

        result = fn_8034DE38(&control->_010,
                             fn_80349DE8(*control->_004),
                             fn_80349DC0(*control->_004),
                             control->_304,
                             control->_308,
                             1,
                             1,
                             fn_8032FBE8,
                             fn_8032FE1C,
                             fn_8032FE20,
                             fn_8032FE24,
                             fn_8032FF14,
                             fn_8032FF1C,
                             NULL);
        if (result == 0) {
            break;
        }
        if (result == 3 && i != 4) {
            continue;
        }
        fn_8032E6C4(result);
        return result;
    }
    lbl_80640328->_01C = 0;
    lbl_80640328->_01A = 0;
    fn_8034E2CC(lbl_80640328->_010, fn_8032FF84);
    fn_8034E2A4(lbl_80640328->_010, fn_8032FFE4);
    fn_8034E2B8(lbl_80640328->_010, fn_803300D0);
    fn_8034E5C0(lbl_80640328->_010);
    return result;
}

// Clears the state and sets the type of the matching, its number of clients, its callback and its server keys.
static inline void startMatching(u8 type, u8 count, Unk803225B8Callback callback, void *param) {
    fn_80327F64(0);
    lbl_80640328->_015 = type;
    lbl_80640328->_016 = count;
    lbl_80640328->_478 = callback;
    lbl_80640328->_47C = param;
    lbl_80640328->_181 = 0;
    lbl_80640328->_2E0[0] = 0;
    fn_803507CC(50, "dwc_pid");
    fn_803507CC(51, "dwc_mtype");
    fn_803507CC(52, "dwc_mresv");
    fn_803507CC(53, "dwc_mver");
    fn_803507CC(54, "dwc_eval");
}

// The state of the matching, where the result of a call goes into it or is given to its callback.
static inline Unk8032708C *getControl() {
    return lbl_80640328;
}

// Creates the list of the servers.
static inline void createBrowser() {
    if (getControl()->_0E4 == NULL) {
        getControl()->_0E4 = fn_8035E3B8(getControl()->_304,
                                         getControl()->_304,
                                         getControl()->_308,
                                         0,
                                         20,
                                         UNK_8035CC1C_BINARY,
                                         FALSE,
                                         fn_8032EF68,
                                         NULL);
    }
}

// TODO Starts the matching with anybody, type 0.
void fn_80324D14(u8 arg0,
                 const char *filter,
                 Unk803225B8Callback callback,
                 void *param,
                 Unk803224B0EvalCallback evalCallback,
                 void *evalParam) {
    if (lbl_80640320 != NULL) {
        fn_8031C988(4, lbl_80640320, 0);
        lbl_80640320 = NULL;
    }
    if (filter != NULL) {
        char text[FILTER_LENGTH];
        s32 length = snprintf(text,
                              sizeof(text),
                              "%s = %d and %s != %u and maxplayers = %d and numplayers < %d and %s = %d and %s != %s",
                              "dwc_mver",
                              SB_COMMAND_VERSION,
                              "dwc_pid",
                              -1,
                              32,
                              32,
                              "dwc_mtype",
                              3,
                              "dwc_mresv",
                              "dwc_pid");

        length = FILTER_LENGTH - length - strlen(" and ()");
        lbl_80640320 = fn_8031C8EC(4, length);
        if (lbl_80640320 == NULL) {
            fn_80326F00(9, -80001);
            return;
        }
        memcpy(lbl_80640320, filter, length);
        static_cast<char *>(lbl_80640320)[(u32)length - 1] = '\0';
    }
    startMatching(0, arg0, callback, param);
    lbl_80640328->_488 = evalCallback;
    lbl_80640328->_48C = evalParam;
    lbl_80640328->_1A4 = 2;
    createBrowser();
    if (lbl_80640328->_0E4 == NULL && fn_8032E498(UNK_8035F028_OUT_OF_MEMORY)) {
        return;
    }
    fn_8031FC50(3, "", NULL);
    if (fn_8032E498(fn_80328240(lbl_80640328->_210))) {
        return;
    }
    if (lbl_80640328->_010 == NULL) {
        fn_80324B90(lbl_80640328->_210);
    }
    if (lbl_80640324 != NULL && lbl_80640324->_00 != 0) {
        lbl_80640324->_08 = 0;
        lbl_80640324->_0C = 0;
        lbl_80640324->_02 = 0;
        lbl_80640324->_18 = OSGetTime();
        lbl_80640324->_10 = OSGetTime();
    }
}

// TODO Starts the matching with friends, type 1, which connectToFriendsAsync would call. The linker stripped it; only
// its strings are known.
void startFriendMatching(u8 arg0, Unk803225B8Callback callback, void *param) {
    char number[12];
    char text[32];

    startMatching(1, arg0, callback, param);
    snprintf(number, sizeof(number), "%u", SB_COMMAND_VERSION);
    fn_8031EDEC("VER", number, text, '/');
    snprintf(number, sizeof(number), "%u", lbl_80640328->_016);
    fn_8031EE44("FME", number, text, '/');
    snprintf(number, sizeof(number), "%u", 0);
    fn_8031EE44("MDF", number, text, '/');
    fn_8031FC50(4, text, NULL);
}

// TODO Starts the matching as the game server of the friends, type 2.
void fn_803250F8(u8 arg0,
                 Unk803225B8Callback callback,
                 void *param,
                 Unk803225B8NewClientCallback newClientCallback,
                 void *newClientParam) {
    startMatching(2, arg0, callback, param);
    lbl_80640328->_480 = newClientCallback;
    lbl_80640328->_484 = newClientParam;
    lbl_80640328->_0F8[0] = lbl_80640328->_210;
    lbl_80640328->_300 = 1;
    lbl_80640328->_00E = 0;
    lbl_8064032C._1 = 0;
    lbl_80640328->_1A4 = 10;
    if (fn_8032E290(fn_80327DB8())) {
        return;
    }
    if (lbl_80640328->_010 == NULL) {
        fn_80324B90(lbl_80640328->_210);
    }
}

// Gives the result of a call to fn_8032E498 when _015 is 0, and to fn_8032E290 otherwise.
static inline s32 reportResult(s32 result) {
    if (lbl_80640328->_015 == 0) {
        return fn_8032E498(result);
    }
    return fn_8032E290(result);
}

// TODO Starts the matching with the game server of a friend, type 3.
void fn_803252DC(s32 profileId,
                 Unk803225B8Callback callback,
                 void *param,
                 Unk803225B8NewClientCallback newClientCallback,
                 void *newClientParam) {
    startMatching(3, 0, callback, param);
    lbl_80640328->_480 = newClientCallback;
    lbl_80640328->_484 = newClientParam;
    lbl_80640328->_017 = 1;
    lbl_80640328->_020 = lbl_80640328->_210;
    lbl_80640328->_0F8[0] = profileId;
    lbl_80640328->_1A4 = 4;
    createBrowser();
    if (lbl_80640328->_0E4 == NULL && fn_8032E498(UNK_8035F028_OUT_OF_MEMORY)) {
        return;
    }
    if (fn_8032E290(fn_8031FC50(5, "", NULL))) {
        return;
    }
    if (lbl_80640328->_010 == NULL && fn_80324B90(lbl_80640328->_210)) {
        return;
    }
    if (reportResult(fn_8032AE08(lbl_80640328->_0F8[0], 0))) {
        return;
    }
}

// Closes all the connections; fn_80327860 does nothing while _1AC is 2.
static inline void closeConnections() {
    lbl_80640328->_1AC = 2;
    fn_80349D70(*lbl_80640328->_004);
    lbl_80640328->_1AC = 0;
}

// Closes all the connections and starts the matching again; not for the types 2 and 3.
static inline void restartFromTimeout() {
    if (lbl_80640328->_015 == 2 || lbl_80640328->_015 == 3) {
        fn_8031CB34(DWC_WARN, "DWCi_RestartFromTimeout() shouldn't be called.\n");
    } else {
        closeConnections();
        fn_8031CB34(DWC_MATCH_NN, "Closed all connections and restart matching.\n");
        fn_8032CB70(1);
    }
}

// Sends the last command again.
static inline s32 resendCommand(u8 command) {
    return fn_80328944(command,
                       lbl_80640328->_3E0._88,
                       lbl_80640328->_3E0._04,
                       lbl_80640328->_3E0._02,
                       lbl_80640328->_3E0._08,
                       lbl_80640328->_3E0._8C);
}

// Returns the time in ms since a time.
static inline s64 getElapsed(const OSTime *since) {
    return OSTicksToMilliseconds(OSGetTime() - *since);
}

// Returns the ticks since a time.
static inline OSTime getTicksSince() {
    return OSGetTime() - getControl()->_1D8;
}

// Handles QR2 and sends the state when it is ready.
static inline void processQr2() {
    Unk8034E5C0 *server = lbl_80640328->_010;

    if (server == NULL) {
        return;
    }
    fn_8034E2E0(server);
    if (server->_0B4 == 0) {
        switch (lbl_80640328->_015) {
            case 0:
            case 1:
                switch (lbl_80640328->_1A4) {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 6:
                    case 11: fn_8034E5C0(lbl_80640328->_010); break;
                }
                break;
            case 2:
                if (lbl_80640328->_1A4 == 11) {
                    fn_8034E5C0(lbl_80640328->_010);
                }
                break;
        }
    }
}

// TODO DWCi_MatchProcess, from the message it prints: follows the matching and its time limits.
void fn_803254A8(BOOL isActive) {
    if (lbl_80640328 == NULL || fn_8031C56C()) {
        return;
    }
    if (!isActive) {
        if (lbl_80640328->_010 != NULL) {
            fn_8034E2E0(lbl_80640328->_010);
        }
        if (lbl_80640328->_004 != NULL) {
            fn_80349A3C(*lbl_80640328->_004);
        }
        return;
    }
    if (lbl_80640328->_1A4 == 0) {
        return;
    }
    switch (lbl_80640328->_1A4) {
        case 4:
            if (lbl_80640328->_1D0 != 0 && OSTicksToMilliseconds(getTicksSince()) > lbl_80640328->_1D0) {
                lbl_80640328->_1D0 = 0;
                if (lbl_80640328->_015 == 3) {
                    fn_8031CB34(DWC_MATCH_NN, "Timeout: wait server response %d/%d.\n", lbl_80640328->_1AE, 5);
                    lbl_80640328->_1AE++;
                    if (lbl_80640328->_1AE > 5) {
                        fn_80326F00(6, -80430);
                        return;
                    }
                    if (reportResult(fn_8032AE08(lbl_80640328->_0F8[0], 0))) {
                        return;
                    }
                } else {
                    fn_8031CB34(DWC_MATCH_NN, "NN resv(with %u) timed out. Try next server.\n", lbl_80640328->_0F8[0]);
                    if (!fn_8032B278(0)) {
                        return;
                    }
                }
            }
            if (lbl_80640328->_1C0 != 0) {
                u32 limit = (u32)(lbl_80640328->_00D * 3000) + 3000;

                if (OSTicksToMilliseconds(OSGetTime() - getControl()->_1C8) >= limit) {
                    if (reportResult(fn_8032AE08(lbl_80640328->_0F8[0], 0))) {
                        return;
                    }
                }
            }
            break;
        case 2:
        case 3:
        case 5:
            if (lbl_80640328->_0E8 > 0) {
                u32 limit;

                if (lbl_80640328->_1A4 == 3) {
                    limit = (u32)(lbl_80640328->_00D * 3000) + 3000;
                } else {
                    limit = lbl_80640328->_0E8 == 1 ? 1000 : 3000;
                }
                if (OSTicksToMilliseconds(OSGetTime() - getControl()->_0F0) > limit) {
                    if (fn_8032E498(fn_80328240(lbl_80640328->_214))) {
                        return;
                    }
                    lbl_80640328->_0E8 = 0;
                }
            }
            break;
        case 7:
            if (lbl_80640328->_190 != 0) {
                if (getElapsed(&lbl_80640328->_190) > 25000) {
                    fn_8031CB34(DWC_MATCH_NN, "Timeout: wait gt2Connect().\n");
                    lbl_80640328->_190 = 0;
                    if (!fn_8032B854(lbl_80640328->_0F8[0])) {
                        return;
                    }
                }
            } else if (lbl_80640328->_3E0._00 == 6) {
                if (OSTicksToMilliseconds(OSGetTime() - getControl()->_3E0._90) > 6000) {
                    fn_8031CB34(DWC_DEBUG, "RTT Timeout with DWC_MATCH_STATE_CL_GT2.\n");
                    lbl_80640328->_3E0._01++;
                    if (lbl_80640328->_3E0._01 > 5) {
                        lbl_80640328->_3E0._00 = 0xFF;
                        lbl_80640328->_3E0._01 = 0;
                        fn_8031CB34(DWC_MATCH_NN, "Stop resending command %d.\n", 6);
                        if (!fn_8032B854(lbl_80640328->_0F8[0])) {
                            return;
                        }
                    } else if (reportResult(resendCommand(6))) {
                        return;
                    }
                }
            }
            break;
        case 11:
            if (lbl_80640328->_3E0._00 == 2) {
                if ((lbl_80640328->_015 == 0 && OSTicksToMilliseconds(OSGetTime() - getControl()->_3E0._90) > 6000) ||
                    (lbl_80640328->_015 != 0 && OSTicksToMilliseconds(OSGetTime() - getControl()->_3E0._90) > 19000)) {
                    fn_8031CB34(DWC_MATCH_NN, "Reservation timeout. Cancel reservation.\n");
                    lbl_80640328->_3E0._00 = 0xFF;
                    lbl_80640328->_3E0._01 = 0;
                    if (!fn_8032B4BC(lbl_80640328->_0F8[lbl_80640328->_00D + 1])) {
                        return;
                    }
                }
            }
            break;
        case 13:
            if (lbl_80640328->_3E0._00 == 8) {
                if (OSTicksToMilliseconds(OSGetTime() - getControl()->_3E0._90) > 30000) {
                    lbl_80640328->_3E0._01++;
                    if (lbl_80640328->_3E0._01 > 0) {
                        lbl_80640328->_3E0._00 = 0xFF;
                        lbl_80640328->_3E0._01 = 0;
                        fn_8031CB34(DWC_MATCH_NN, "Wait clients connecting timeout.\n");
                        if (lbl_80640328->_015 == 2) {
                            if (!fn_8032B4BC(lbl_80640328->_0F8[lbl_80640328->_00D])) {
                                return;
                            }
                        } else {
                            restartFromTimeout();
                        }
                    } else if (reportResult(resendCommand(8))) {
                        return;
                    }
                }
            }
            break;
        case 1:
            if (fn_80322E74() == 5) {
                if (OSTicksToMilliseconds(OSGetTime() - getControl()->_208) > 30000) {
                    fn_8031CB34(DWC_MATCH_NN, "No data from server %d/%d.\n", lbl_80640328->_1B1, 5);
                    if (lbl_80640328->_1B1 >= 5) {
                        fn_8031CB34(DWC_MATCH_NN, "Timeout: Connection to server was shut down.\n");
                        if (!fn_8032B854(lbl_80640328->_0F8[0])) {
                            return;
                        }
                    } else {
                        if (reportResult(fn_80328944(64,
                                                     lbl_80640328->_0F8[0],
                                                     lbl_80640328->_024[0],
                                                     lbl_80640328->_0A4[0],
                                                     NULL,
                                                     0))) {
                            return;
                        }
                        lbl_80640328->_1B1++;
                        lbl_80640328->_208 = OSGetTime() - OSMillisecondsToTicks((u64)24000);
                    }
                }
            }
            break;
    }
    if ((lbl_80640328->_1A4 == 11 || lbl_80640328->_1A4 == 6) && lbl_80640328->_188 != 0) {
        if (getElapsed(&lbl_80640328->_188) > 10000) {
            fn_8031CB34(DWC_MATCH_NN, "Timeout : wait NN retry.\n");
            fn_803302A0(1, 0, NULL, &lbl_80640328->_198);
        }
    }
    if (lbl_80640328->_0E4 != NULL) {
        fn_8035E7F8(lbl_80640328->_0E4);
        if (fn_8035E86C(lbl_80640328->_0E4) && lbl_80640328->_178 != 0 && OSGetTime() > getControl()->_178) {
            fn_80326F00(6, -85010);
            fn_8031CB34(DWC_SB_UPDATE, "ServerBrowserLimitUpdate timeout.\n");
        }
    }
    processQr2();
    fn_8035BADC();
    if (lbl_80640328->_004 != NULL) {
        fn_80349A3C(*lbl_80640328->_004);
    }
    if (lbl_80640328->_1A4 == 18) {
        if (OSTicksToMilliseconds(OSGetTime() - getControl()->_200) > 3000) {
            fn_8031CB34(DWC_DEBUG, "RTT Timeout with DWCi_MatchProcess.\n");
            fn_8031CB34(DWC_MATCH_NN, "Timeout : Wait prior profileID.\n");
            if (fn_8032CDC0()) {
                return;
            }
        }
    }
    if (!fn_8032D160()) {
        return;
    }
    if (!fn_8032D888()) {
        return;
    }
    fn_8032DBAC();
    if (lbl_80640328->_1B2 != 0 && lbl_80640328->_1A4 == 10) {
        lbl_80640328->_016 = lbl_80640328->_00D;
        fn_80327DB8();
        lbl_80640328->_1B2 = 0;
        if (lbl_80640328->_490 != NULL) {
            lbl_80640328->_490(lbl_80640328->_494);
        }
    }
}

// TODO Passes a message that is not for a connection to QR2 or the NAT negotiation, by its first bytes.
BOOL fn_8032639C(Unk80349DE8 *socket, u32 address, u16 port, void *message, s32 size) {
    const u8 *data = static_cast<const u8 *>(message);
    SOSockAddrIn from;

    if (size == 0 || message == NULL) {
        return FALSE;
    }
    memset(&from, 0, sizeof(from));
    from.family = SO_PF_INET;
    from.addr.addr = address;
    from.port = SOHtoNs(port);
    if ((data[0] == 0xFE && data[1] == 0xFD) || data[0] == 0x5C) {
        fn_8031CB34(DWC_MATCH_NN, "GT2 Unrecognized : Received QR2 data.\n");
        if (lbl_80640328->_010 != NULL) {
            fn_8034F81C(lbl_80640328->_010, static_cast<char *>(message), size, &from);
        } else {
            fn_8031CB34(DWC_MATCH_NN, "  ignore qr2 message.\n");
        }
    } else if (memcmp(message, lbl_8063E768, 6) == 0) {
        fn_8031CB34(DWC_MATCH_NN, "GT2 Unrecognized : Received NN data.\n");
        fn_8035C33C(static_cast<char *>(message), size, &from);
    } else if (data[0] == 0xFE && data[1] == 0xFE) {
        fn_8031CB34(DWC_MATCH_GT2, "GT2 Unrecognized : Not Connected gt2 data.\n");
        return FALSE;
    } else {
        fn_8031CB34(DWC_WARN, "GT2 Unrecognized : Received unrecognized data.\n");
        return FALSE;
    }
    return TRUE;
}

// TODO GT2 callback for a connection that another peer starts.
void fn_80326510(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 latency, void *message, s32 size) {
    s32 idx;
    Unk80349DB8 **entry;
    Unk803231FC *data;

    if (lbl_80640328 == NULL || lbl_80640328->_1A4 != 7 || lbl_80640328->_1AD != 0) {
        fn_80349A90(connection, "Init state", -1);
        fn_8031CB34(DWC_MATCH_GT2, "gt2Reject was called : Init state\n");
        return;
    }
    idx = fn_80323048();
    if (idx == -1) {
        fn_80349A90(connection, "Server full", -1);
        fn_8031CB34(DWC_MATCH_GT2, "gt2Reject was called : Server full\n");
        fn_80326F00(6, -87100);
        return;
    }
    if (address != getControl()->_220[getControl()->_00D] || SONtoHs(port) != getControl()->_2A0[getControl()->_00D]) {
        if (*static_cast<const u8 *>(message) != 0 &&
            getControl()->_0F8[getControl()->_00D] == strtoul(static_cast<const char *>(message), NULL, 10)) {
            fn_8031CB34(DWC_WARN, "gt2Connect() came before NN complete.\n");
            lbl_80640328->_220[lbl_80640328->_00D] = address;
            lbl_80640328->_2A0[lbl_80640328->_00D] = SONtoHs(port);
        } else {
            fn_80349A90(connection, "Unknown connect attempt", -1);
            fn_8031CB34(DWC_WARN,
                        "gt2Reject was called : Unknown connect attempt from %s\n",
                        fn_8034DB4C(address, port, NULL));
            return;
        }
    }
    lbl_80640328->_190 = 0;
    if (!fn_80349A8C(connection, lbl_80640328->_008)) {
        fn_8031CB34(DWC_WARN, "Unexpected failure to gt2Accept.\n");
        fn_80326F00(6, -80410);
        return;
    }
    fn_8031CB34(DWC_MATCH_GT2, "Accepted connection from %s (latency %d)\n", fn_8034DB4C(address, port, NULL), latency);
    lbl_80640328->_3E0._00 = 0xFF;
    lbl_80640328->_3E0._01 = 0;
    if (lbl_80640328->_00D == 0) {
        lbl_80640328->_1B4 = latency >> 1 < 0xFFFF ? latency >> 1 : 0xFFFF;
    }
    entry = fn_803230EC(idx);
    data = fn_803231FC(idx);
    *entry = connection;
    lbl_80640328->_00D++;
    data->_0 = idx;
    data->_1 = lbl_80640328->_2E0[lbl_80640328->_00D - 1];
    data->_2 = 0;
    data->_4 = 0;
    fn_80349DF8(connection, data);
    fn_8032BB1C(2);
}

// TODO GT2 callback with the result of a connection that fn_803302A0 starts.
void fn_80326A5C(Unk80349DB8 *connection, s32 result, void *message, s32 length) {
    const char *text = static_cast<const char *>(message);

    if (lbl_80640328 == NULL || (lbl_80640328->_1A4 != 7 && lbl_80640328->_1A4 != 12)) {
        fn_8031CB34(DWC_MATCH_GT2, "gt2ConnectedCallback: Already cancel\n");
        return;
    }
    if (result != UNK_8034D060_SUCCESS) {
        if (text == NULL) {
            text = "";
        }
        fn_8031CB34(DWC_MATCH_GT2, "GT2 connect failed %d: %s\n", result, text);
        if (result == UNK_8034D060_EXISTS) {
            return;
        }
        if (result == UNK_8034D060_NO_ANSWER) {
            lbl_80640328->_00C++;
            if (lbl_80640328->_00C > 5) {
                fn_8031CB34(DWC_MATCH_GT2, "gt2Connect() retry over.\n");
                lbl_80640328->_00C = 0;
                fn_8032B4BC(lbl_80640328->_0F8[lbl_80640328->_014]);
            } else {
                char number[12];
                Unk8034D060Result connectResult;

                fn_8031CB34(DWC_MATCH_GT2, "Retry to gt2Connect.\n");
                snprintf(number, sizeof(number), "%u", lbl_80640328->_210);
                connectResult = fn_80349A94(
                    *getControl()->_004,
                    NULL,
                    fn_8034DB4C(getControl()->_220[getControl()->_014], getControl()->_2A0[getControl()->_014], NULL),
                    number,
                    -1,
                    5000,
                    getControl()->_008,
                    FALSE);
                if (connectResult == UNK_8034D060_OUT_OF_MEMORY) {
                    fn_8032ED48(connectResult);
                } else if (connectResult != UNK_8034D060_SUCCESS) {
                    if (!fn_8032B4BC(lbl_80640328->_0F8[lbl_80640328->_014])) {
                        return;
                    }
                }
            }
        } else if (!fn_8032B4BC(lbl_80640328->_0F8[lbl_80640328->_00D + 1])) {
            return;
        }
    } else {
        s32 idx;
        Unk80349DB8 **entry;
        Unk803231FC *data;

        fn_8031CB34(DWC_MATCH_GT2, "GT2 connected.\n");
        idx = fn_80323048();
        if (idx == -1) {
            fn_8031CB34(DWC_WARN, "Don't continue matching without closing connections!!\n");
            fn_80326F00(6, -87100);
            return;
        }
        entry = fn_803230EC(idx);
        data = fn_803231FC(idx);
        *entry = connection;
        lbl_80640328->_00D++;
        data->_0 = idx;
        data->_2 = 0;
        data->_4 = 0;
        data->_1 = lbl_80640328->_2E0[lbl_80640328->_00D];
        fn_80349DF8(connection, data);
        if (lbl_80640328->_1A4 == 12) {
            fn_8032BB1C(0);
        } else {
            fn_8032BB1C(1);
        }
    }
}

// TODO Reads a received command ("RECV-0x%02x"): one byte, then numbers between separators.
void fn_80326E3C(Unk8033DB54 **arg0, s32 profileId, char *text) {
    char number[16];
    u32 values[128];
    s32 i;

    fn_8031CB34(DWC_MATCH_NN, "<GP> RECV-0x%02x <- [--------:-----] [pid=%u]\n", text[0], profileId);
    for (i = 0; i < 128; i++) {
        if (fn_80328CAC(number, &text[1], i) == -1) {
            break;
        }
        values[i] = strtoul(number, NULL, 10);
    }
    fn_80328D70(text[0], profileId, 0, 0, values, i);
}

// Closes the matching, from the message it prints.
static inline void closeMatching() {
    fn_8031CB34(DWC_MATCH_NN, " Close Matching....\n");
    if (lbl_80640328 == NULL) {
        return;
    }
    if (lbl_80640328->_0E4 != NULL) {
        fn_8035E49C(lbl_80640328->_0E4);
        lbl_80640328->_0E4 = NULL;
    }
    fn_8035ABB4();
    lbl_80640328->_1A4 = 0;
    if (lbl_80640320 != NULL) {
        fn_8031C988(4, lbl_80640320, 0);
        lbl_80640320 = NULL;
    }
    clearKeys();
    lbl_80640328->_018 = 1;
}

// TODO Closes the matching after an error and gives the error to the callback _478.
void fn_80326F00(s32 error, s32 code) {
    if (lbl_80640328 == NULL || error == 0) {
        return;
    }
    closeConnections();
    fn_8031C580(error, code);
    fn_8031FC50(1, "", NULL);
    getControl()->_478(error,
                       0,
                       getControl()->_21C == 0 ? TRUE : FALSE,
                       getControl()->_015 == 2 ? TRUE : FALSE,
                       fn_8031FB48(getControl()->_21C),
                       getControl()->_47C);
    closeMatching();
}

// TODO Resets _014, the "numHost nn" of fn_8032C540, and calls QR2, except in state 2.
void fn_8032708C() {
    if (lbl_80640328->_015 != 2) {
        lbl_80640328->_014 = 0;
        lbl_80640328->_016 = 0;
        fn_8034E5C0(lbl_80640328->_010);
    }
}

// TODO Handles a received SYN packet, from the message it prints; fn_8033145C calls it.
void fn_803270BC(u8 aid, u16 type, u8 *data) {
    fn_8031CB34(DWC_MATCH_GT2, "Received SYN %d packet from aid %d.\n", type - 2, aid);
    switch (type) {
        case 2:
            if (lbl_80640328->_1A4 == 1) {
                u8 idx;

                if (data[0] == 1) {
                    lbl_80640328->_21C = 0;
                }
                idx = data[1];
                lbl_80640328->_2E0[idx] = data[2];
                lbl_80640328->_0F8[idx] = lbl_80640328->_210;
                if (lbl_80640328->_015 == 0 || lbl_80640328->_015 == 1) {
                    lbl_80640328->_016 = lbl_80640328->_00D;
                }
                lbl_80640328->_1B1 = 0;
                lbl_80640328->_1A4 = 9;
            }
            fn_8032D05C(aid, 3);
            break;
        case 3:
            if (lbl_80640328->_1A4 == 16) {
                Unk8032708C *control;
                s32 latency;
                u32 aidMask;
                s32 i;

                lbl_80640328->_1E0 |= 1 << aid;
                control = lbl_80640328;
                latency = data[0] | data[1] << 8;
                if (latency > control->_1B4) {
                    control->_1B4 = latency;
                }
                aidMask = 0;
                for (i = 1; i <= lbl_80640328->_00D; i++) {
                    aidMask |= 1 << lbl_80640328->_2E0[i];
                }
                if (aidMask == lbl_80640328->_1E0) {
                    for (i = 1; i <= lbl_80640328->_00D; i++) {
                        fn_8032D05C(lbl_80640328->_2E0[i], 4);
                    }
                    lbl_80640328->_1A4 = 17;
                    fn_8031CB34(DWC_MATCH_GT2, "Wait max latency %d msec.\n", lbl_80640328->_1B4);
                }
            } else {
                fn_8032D05C(aid, 4);
            }
            break;
        case 4:
            if (lbl_80640328->_1A4 == 9) {
                fn_8032BB1C(4);
            }
            break;
    }
}

// Forgets the cookie of the NAT negotiation and stops it.
static inline void cancelNegotiation() {
    if (lbl_80640328->_198._8 != 0) {
        fn_8035B548(lbl_80640328->_198._8);
        lbl_80640328->_198._8 = 0;
    }
}

// TODO DWCi_ProcessMatchClosing, from the message it prints; FALSE when nothing was to do.
BOOL fn_80327434(s32 error, s32 code, s32 profileId) {
    if (fn_80322E74() != 5) {
        return FALSE;
    }
    if (lbl_80640328->_015 == 2) {
        fn_8031CB34(DWC_DEBUG, "DWCi_ProcessMatchClosing: SC_SV.\n");
        return TRUE;
    }
    if (error != 0) {
        fn_80326F00(error, code - 80000);
        return TRUE;
    }
    lbl_80640328->_2E0[0] = 0;
    if (lbl_80640328->_1AD == 1 || lbl_80640328->_1AC == 1 || lbl_80640328->_1AC == 2) {
        return TRUE;
    }
    cancelNegotiation();
    if (lbl_80640328->_00D != 0) {
        if (lbl_80640328->_1AC == 0) {
            lbl_80640328->_1AC = 3;
            fn_80349D70(*lbl_80640328->_004);
        }
    } else if (lbl_80640328->_015 == 3) {
        fn_80326F00(6, -80430);
    } else if (lbl_80640328->_218 != 0) {
        fn_8031CB34(DWC_MATCH_NN, "Reserve NN to %u.\n", lbl_80640328->_218);
        fn_8032CDC0();
    } else if (lbl_80640328->_1A4 == 1) {
        fn_8031CB34(DWC_MATCH_NN, "Wait prior profileID.\n");
        lbl_80640328->_1A4 = 18;
        lbl_80640328->_200 = OSGetTime();
    } else {
        fn_8031CB34(DWC_MATCH_NN, "Restart matching immediately.\n");
        fn_8032CB70(1);
    }
    return TRUE;
}

// TODO fn_80323E24 calls it when a connection closes.
void fn_80327860(s32 arg0) {
    if (lbl_80640328->_1AC != 2) {
        fn_8032B4BC(arg0);
    }
}

// Clears a client.
static inline void clearClient(u32 idx) {
    lbl_80640328->_024[idx] = 0;
    lbl_80640328->_0A4[idx] = 0;
    lbl_80640328->_0F8[idx] = 0;
    lbl_80640328->_220[idx] = 0;
    lbl_80640328->_2A0[idx] = 0;
    lbl_80640328->_2E0[idx] = 0;
}

// TODO Removes the client at an index and moves the later ones down; returns its profile ID.
s32 fn_80327878(s32 idx, s32 count) {
    s32 profileId;
    s32 i;

    if (lbl_80640328 == NULL) {
        return 0;
    }
    profileId = lbl_80640328->_0F8[idx];
    lbl_80640328->_300 &= ~(1 << lbl_80640328->_2E0[idx]);
    fn_80327BF8();
    if (idx < count - 1) {
        for (i = 0; i < count - idx - 1; i++) {
            lbl_80640328->_024[idx + i] = lbl_80640328->_024[idx + i + 1];
            lbl_80640328->_0A4[idx + i] = lbl_80640328->_0A4[idx + i + 1];
            lbl_80640328->_0F8[idx + i] = lbl_80640328->_0F8[idx + i + 1];
            lbl_80640328->_220[idx + i] = lbl_80640328->_220[idx + i + 1];
            lbl_80640328->_2A0[idx + i] = lbl_80640328->_2A0[idx + i + 1];
            lbl_80640328->_2E0[idx + i] = lbl_80640328->_2E0[idx + i + 1];
        }
    }
    if (count > 0) {
        clearClient(count - 1);
    }
    return profileId;
}

// TODO Returns the "numHost gt2" of fn_8032C540; fn_80322B9C uses it outside states 2 and 3.
s32 fn_80327BC0() {
    if (lbl_80640328 != NULL) {
        return lbl_80640328->_00D;
    }
    return 0;
}

// TODO Returns the count of fn_80327BF8; fn_80322B9C uses it in states 2 and 3.
s32 fn_80327BDC() {
    if (lbl_80640328 != NULL) {
        return lbl_80640328->_00E;
    }
    return 0;
}

// TODO Counts the aids of the bitmap _300, less one.
void fn_80327BF8() {
    s32 count = -1;
    s32 i;

    for (i = 0; i < 32; i++) {
        if (1 << i & lbl_80640328->_300) {
            count++;
        }
    }
    if (count == -1) {
        lbl_80640328->_00E = 0;
    } else {
        lbl_80640328->_00E = count;
    }
}

// TODO Gives the list of the aids; returns its length.
s32 fn_80327CD4(u8 **aidList) {
    if (lbl_80640328 == NULL) {
        return 0;
    }
    *aidList = lbl_80640328->_2E0;
    return lbl_80640328->_00D + 1;
}

// TODO fn_80327CD4 for the aids that are in the bitmap _300.
s32 fn_80327D00(u8 **aidList) {
    s32 i;

    if (lbl_80640328 == NULL) {
        return 0;
    }
    memset(lbl_806104C0, 0, sizeof(lbl_806104C0));
    for (i = 0; i <= lbl_80640328->_00E; i++) {
        if (!(lbl_80640328->_300 & 1 << lbl_80640328->_2E0[i])) {
            break;
        }
        lbl_806104C0[i] = lbl_80640328->_2E0[i];
    }
    *aidList = lbl_806104C0;
    return lbl_80640328->_00E + 1;
}

// TODO Gives the status of the game server to its buddies.
s32 fn_80327DB8() {
    return publishServerStatus();
}

// TODO Drops the state of the matching and frees its blocks; fn_80321E84 calls it.
void fn_80327E8C() {
    lbl_80640328 = NULL;
    if (lbl_80640320 != NULL) {
        fn_8031C988(4, lbl_80640320, 0);
        lbl_80640320 = NULL;
    }
    clearKeys();
    if (lbl_80640324 != NULL) {
        fn_8031C988(4, lbl_80640324, 0);
        lbl_80640324 = NULL;
    }
    lbl_8064032C._0 = 0;
    lbl_8064032C._1 = 0;
}

// TODO fn_80323E24 calls it when a connection closes.
BOOL fn_80327F54() {
    return lbl_80640328 == NULL;
}

// TODO Clears the state of the matching: all of it for 0, less for 1, the least for 2.
void fn_80327F64(s32 level) {
    lbl_80640328->_00C = 0;
    lbl_80640328->_180 = 0;
    Unk8032708C *control = lbl_80640328;

    control->_182 = fn_8031F02C(0x10000);
    lbl_80640328->_184 = 0;
    lbl_80640328->_188 = 0;
    lbl_80640328->_190 = 0;
    lbl_80640328->_1A8 = 0;
    lbl_80640328->_1AD = 0;
    lbl_80640328->_1AE = 0;
    lbl_80640328->_1AF = 0;
    lbl_80640328->_1B0 = 0;
    lbl_80640328->_1AB = 0;
    lbl_80640328->_1AC = 0;
    lbl_80640328->_1B6 = 0;
    lbl_80640328->_1B8 = 0;
    lbl_80640328->_1BC = 0;
    lbl_80640328->_1F0 = 0;
    lbl_80640328->_200 = 0;
    memset(&lbl_80640328->_3E0, 0, sizeof(lbl_80640328->_3E0));
    if (level == 2) {
        lbl_80640328->_014 = lbl_80640328->_00D;
        if (lbl_80640328->_015 == 3) {
            lbl_80640328->_1A4 = 1;
        } else if (lbl_80640328->_015 == 2) {
            lbl_80640328->_1A4 = 10;
        }
        return;
    }
    lbl_80640328->_00D = 0;
    lbl_80640328->_00E = 0;
    lbl_80640328->_014 = 0;
    lbl_80640328->_017 = 0;
    lbl_80640328->_020 = 0;
    lbl_80640328->_0E8 = 0;
    lbl_80640328->_1A9 = 0;
    lbl_80640328->_1B4 = 0;
    lbl_80640328->_1C0 = 0;
    lbl_80640328->_1C8 = 0;
    lbl_80640328->_1D0 = 0;
    lbl_80640328->_1D8 = 0;
    lbl_80640328->_1E0 = 0;
    lbl_80640328->_214 = 0;
    lbl_80640328->_218 = 0;
    lbl_80640328->_300 = 0;
    memset(lbl_80640328->_024, 0, sizeof(lbl_80640328->_024));
    memset(lbl_80640328->_0A4, 0, sizeof(lbl_80640328->_0A4));
    memset(lbl_80640328->_0F8, 0, sizeof(lbl_80640328->_0F8));
    memset(&lbl_80640328->_198, 0, sizeof(lbl_80640328->_198));
    memset(lbl_80640328->_220, 0, sizeof(lbl_80640328->_220));
    memset(lbl_80640328->_2A0, 0, sizeof(lbl_80640328->_2A0));
    memset(lbl_80640328->_2E0, 0, sizeof(lbl_80640328->_2E0));
    memset(lbl_80640328->_358, 0, sizeof(lbl_80640328->_358));
    if (level == 1) {
        if (lbl_80640328->_015 == 0) {
            lbl_80640328->_1A4 = 3;
        } else if (lbl_80640328->_015 == 1) {
            lbl_80640328->_1A4 = 4;
        }
        return;
    }
    lbl_80640328->_015 = 0;
    lbl_80640328->_016 = 0;
    lbl_80640328->_018 = 0;
    lbl_80640328->_21C = 0;
    lbl_80640328->_1AA = 0;
    lbl_80640328->_1B2 = 0;
    lbl_80640328->_1B1 = 0;
    lbl_80640328->_208 = 0;
    lbl_80640328->_480 = NULL;
    lbl_80640328->_484 = NULL;
}

// TODO DWCi_SBUpdateAsync, from the message it prints: searches the servers that the matching can use.
s32 fn_80328240(s32 profileId) {
    char filter[FILTER_LENGTH];
    u8 keys[7 + KEY_COUNT];
    s32 keyCount;
    s32 i;
    Unk8035F028Result result;

    keys[0] = 8;
    keys[1] = 10;
    keys[2] = 50;
    keys[3] = 51;
    keys[4] = 52;
    keys[5] = 53;
    keys[6] = 54;
    keyCount = 7;
    if (lbl_80640328->_015 == 0 || lbl_80640328->_015 == 1) {
        for (i = 0; i < KEY_COUNT; i++) {
            if (lbl_8060FD88[i]._0 != 0) {
                keys[keyCount] = lbl_8060FD88[i]._0;
                keyCount++;
            }
        }
    }
    switch (lbl_80640328->_1A4) {
        case 3:
            profileId = lbl_80640328->_218;
            if (profileId == 0) {
                u8 type = lbl_80640328->_015;
                u8 count = lbl_80640328->_016;
                s32 profileId = lbl_80640328->_210;

                snprintf(filter,
                         sizeof(filter),
                         "%s = %d and %s != %u and maxplayers = %d and numplayers < %d and %s = %d and %s != %s",
                         "dwc_mver",
                         SB_COMMAND_VERSION,
                         "dwc_pid",
                         profileId,
                         count,
                         count,
                         "dwc_mtype",
                         type,
                         "dwc_mresv",
                         "dwc_pid");
                if (lbl_80640320 != NULL) {
                    snprintf(filter, sizeof(filter), "%s and (%s)", filter, lbl_80640320);
                }
                break;
            }
        case 2:
        case 4:
        case 5:
            snprintf(filter, sizeof(filter), "%s = %u", "dwc_pid", profileId);
            lbl_80640328->_214 = profileId;
            break;
        default: fn_8031CB34(DWC_ERROR, "---DWCi_SBUpdateAsync() illegal state %d.\n", lbl_80640328->_1A4); break;
    }
    fn_8031CB34(DWC_MATCH_NN, "ServerBrowserFilter : %s\n", filter);
    fn_8035E82C(lbl_80640328->_0E4);
    for (i = 0; i < 5; i++) {
        result = fn_8035E620(lbl_80640328->_0E4, TRUE, FALSE, keys, keyCount, filter, SERVER_LIMIT);
        if (result == UNK_8035F028_SUCCESS) {
            break;
        }
        if (result != UNK_8035F028_NO_HOST) {
            break;
        }
        fn_8031CB34(DWC_SB_UPDATE, "Retry\n");
    }
    if (result == UNK_8035F028_SUCCESS) {
        lbl_80640328->_178 = OSGetTime() + OSMillisecondsToTicks((u64)30000);
    }
    return result;
}

// Tells whether an address is one of a private network.
static inline BOOL isPrivateAddress(u32 address) {
    u32 first = address >> 24;
    u32 second = address >> 16 & 0xFF;

    if (first == 10) {
        return TRUE;
    }
    if (first == 172 && second >= 16 && second <= 31) {
        return TRUE;
    }
    if (first == 192 && second == 168) {
        return TRUE;
    }
    return FALSE;
}

// Starts the NAT negotiation with a peer; the parent sends the cookie to it first.
static inline s32 startNegotiation(Unk803302A0 *peer) {
    s32 result;
    s32 i;

    if (peer->_0 == 0) {
        if (fn_8032E498(fn_8035E744(getControl()->_0E4, fn_8034DB4C(peer->_4, 0, NULL), peer->_2, peer->_8))) {
            return 2;
        }
        fn_8031CB34(DWC_MATCH_NN, "Send NN cookie = %x.\n", peer->_8);
    }
    for (i = 0; i < 5; i++) {
        result = fn_8035B22C(fn_80349DE8(*lbl_80640328->_004), peer->_8, peer->_0, fn_80330288, fn_803302A0, peer);
        if (result == 0) {
            break;
        }
        if (result != 3) {
            break;
        }
        fn_8031CB34(DWC_DEBUG, " dns error occurs when NatNegotiation begin... retry\n");
    }
    return result;
}

// TODO Connects to a server, with a NAT negotiation when one of both is behind a NAT.
s32 fn_8032854C(s32 arg0, s32 cookie, Unk8035D660 *server) {
    s32 idx = lbl_80640328->_014;
    BOOL isNeeded;
    s32 result = 0;

    if (arg0 == 0) {
        cookie = (lbl_80640328->_210 & 0xFFFF) | lbl_80640328->_182 << 16;
        if (fn_8035D83C(server)) {
            if (fn_8035D824(server) == fn_8035E940(lbl_80640328->_0E4)) {
                fn_8031CB34(DWC_MATCH_NN, "Server[%d] is behind same NAT as me.\n", idx);
                getControl()->_220[idx] = fn_8035D874(server);
                getControl()->_2A0[idx] = fn_8035D87C(server);
                isNeeded = FALSE;
            } else {
                fn_8031CB34(DWC_MATCH_NN, "Server[%d] is behind NAT.\n", idx);
                isNeeded = TRUE;
            }
        } else if (isPrivateAddress(SONtoHl(SOGetHostID()))) {
            fn_8031CB34(DWC_MATCH_NN, "Server[%d] is not behind NAT. But I'm behind NAT.\n", idx);
            isNeeded = TRUE;
        } else {
            fn_8031CB34(DWC_MATCH_NN, "Both I and Server[%d] are not behind NAT.\n", idx);
            getControl()->_220[idx] = fn_8035D824(server);
            getControl()->_2A0[idx] = fn_8035D82C(server);
            isNeeded = FALSE;
        }
        if (isNeeded) {
            getControl()->_182 = fn_8031F02C(0x10000);
            lbl_80640328->_198._8 = cookie;
        } else {
            u32 data[2];
            s32 sendResult;

            data[0] = SOGetHostID();
            data[1] = swap32(fn_80349DC0(*lbl_80640328->_004));
            sendResult = fn_80328944(6, getControl()->_0F8[idx], fn_8035D824(server), fn_8035D82C(server), data, 2);
            lbl_80640328->_3E0._01 = 0;
            if (sendResult != 0) {
                return 2;
            }
            lbl_80640328->_198._8 = 0;
        }
        lbl_80640328->_198._0 = 0;
        lbl_80640328->_198._1 = 0;
        getControl()->_198._2 = fn_8035D82C(server);
        getControl()->_198._4 = fn_8035D824(server);
    } else {
        lbl_80640328->_198._0 = 1;
        isNeeded = TRUE;
        lbl_80640328->_198._1 = 0;
        lbl_80640328->_198._2 = 0;
        lbl_80640328->_198._4 = 0;
        lbl_80640328->_198._8 = cookie;
    }
    if (isNeeded) {
        result = startNegotiation(&lbl_80640328->_198);
    } else {
        fn_803302A0(0, fn_80349DE8(*lbl_80640328->_004), NULL, &lbl_80640328->_198);
        lbl_80640328->_190 = 0;
    }
    return result;
}

// Sends a command of the matching as a buddy message: "GPCM", the version, 'v', "MAT", the command and its values.
static inline s32 sendBuddyMessage(Unk8033DB54 **connection, s32 profileId, u8 command, const char *text) {
    char message[0x200];
    s32 length = snprintf(message, sizeof(message), "%s%dv%s", "GPCM", SB_COMMAND_VERSION, "MAT");
    char *end = &message[1];
    s32 textLength;

    message[length] = command;
    end += length;
    end[0] = '\0';
    textLength = strlen(text);
    memcpy(end, text, textLength);
    end[textLength] = '\0';
    return fn_8033DABC(connection, profileId, message);
}

// TODO Sends a command with values, with fn_80328B6C or as a buddy message ("<GP> SEND-0x%02x").
s32 fn_80328944(u8 command, s32 profileId, u32 address, u16 port, const u32 *values, s32 count) {
    s32 length = 0;
    const u32 *value;
    s32 numberLength;
    s32 i;
    s32 result;
    OSTime now;

    if (lbl_80640328->_015 == 0 || ((lbl_80640328->_015 == 3 || lbl_80640328->_1AA != 0) && command == 6)) {
        result = fn_80328B6C(command, address, port, values, count);
    } else {
        char text[0x200];

        if (values != NULL && count != 0) {
            length = snprintf(text, sizeof(text), "%u", values[0]);
            value = &values[1];
            for (i = 1; i < count; i++) {
                char number[16];

                numberLength = snprintf(number, sizeof(number), "/%u", *value);
                memcpy(&text[length], number, numberLength);
                length += numberLength;
                value++;
            }
        }
        text[length] = '\0';
        result = sendBuddyMessage(lbl_80640328->_000, profileId, command, text);
        fn_8031CB34(DWC_MATCH_NN, "<GP> SEND-0x%02x -> [--------:-----] [pid=%u]\n", command, profileId);
    }
    if (command == 2 || command == 6 || command == 8 || command == 9) {
        lbl_80640328->_3E0._00 = command;
        lbl_80640328->_3E0._02 = port;
        lbl_80640328->_3E0._04 = address;
        lbl_80640328->_3E0._88 = profileId;
        lbl_80640328->_3E0._8C = count;
        now = OSGetTime();
        lbl_80640328->_3E0._90 = now;
        if (values != NULL && count != 0) {
            memcpy(lbl_80640328->_3E0._08, values, count * sizeof(u32));
        }
    }
    return result;
}

// TODO Sends a command to an address ("<SB> SEND-0x%02x"); tries up to 5 times while the result is 2.
s32 fn_80328B6C(u8 command, u32 address, u16 port, const void *data, s32 count) {
    Unk80328B6C packet;
    Unk8032708C *control;
    s32 i;
    s32 result;

    if (data != NULL && count != 0) {
        memcpy(packet._14, data, count * 4);
    } else {
        count = 0;
    }
    strcpy(packet._00, "SBCM");
    packet._04 = swap32(SB_COMMAND_VERSION);
    packet._08 = command;
    packet._09 = count * 4;
    packet._0A = swap16(lbl_80640328->_01A);
    packet._0C = lbl_80640328->_01C;
    packet._10 = swap32(lbl_80640328->_210);
    fn_8031CB34(DWC_MATCH_NN, "<SB> SEND-0x%02x -> [%08x:%d] [pid=--------]\n", command, address, port);
    for (i = 0; i < 5; i++) {
        control = lbl_80640328;
        result = fn_8035E6DC(control->_0E4,
                             fn_8034DB4C(address, 0, NULL),
                             port,
                             &packet,
                             offsetof(Unk80328B6C, _14) + packet._09);
        if (result == 0) {
            break;
        }
        if (result != 2) {
            break;
        }
    }
    return result;
}

// TODO Copies the number at an index of the text of fn_80326E3C; returns its length, or -1 when there is none.
s32 fn_80328CAC(char *dst, const char *text, s32 idx) {
    const char *end = strchr(text, '\0');
    const char *next;
    s32 length;
    s32 i;

    for (i = 0; i < idx; i++) {
        next = strchr(text, '/');
        if (next == NULL) {
            return -1;
        }
        text = next + 1;
    }
    next = strchr(text, '/');
    if (next == NULL) {
        next = end;
    }
    if (text == next) {
        return -1;
    }
    length = next - text;
    memcpy(dst, text, length);
    dst[length] = '\0';
    return length;
}

// Tells whether the profile ID of a friend is in _314.
static inline BOOL isInFriendIdxList(s32 profileId) {
    s32 i;

    if (lbl_80640328->_30C == NULL) {
        return FALSE;
    }
    for (i = 0; i < lbl_80640328->_354; i++) {
        s32 friendId = fn_8031FADC(lbl_80640328->_314[i]);

        if (friendId > 0 && friendId == profileId) {
            return TRUE;
        }
    }
    return FALSE;
}

// Tells whether all the profile IDs of a list, which has its length first, are friends in _314.
static inline BOOL areAllFriends(const u32 *data, u32 count) {
    u32 i;

    if (lbl_80640328->_1AA != 0 && lbl_80640328->_1A4 == 4) {
        return TRUE;
    }
    for (i = 0; i < count; i++) {
        if (!isInFriendIdxList(swap32(data[i + 1]))) {
            return FALSE;
        }
        if (lbl_80640328->_1AA != 0 && lbl_80640328->_1A4 == 1) {
            return TRUE;
        }
    }
    return TRUE;
}

// Keeps a server and its clients for command 10.
static inline void keepServerList(const u32 *data, s32 profileId) {
    // BUG: the number of the clients is used as it came, without swap32.
    u32 count = data[0] + 2;

    if (count > 2) {
        memcpy(&lbl_80640328->_358[2], &data[1], (count - 2) * sizeof(u32));
    }
    lbl_80640328->_358[0] = count - 1;
    lbl_80640328->_358[1] = profileId;
}

// Sends command 5 to a profile ID, and stops waiting for a reservation.
static inline s32 cancelReservation(s32 profileId) {
    s32 result = fn_80328944(5, profileId, lbl_80640328->_024[0], lbl_80640328->_0A4[0], NULL, 0);

    lbl_80640328->_214 = 0;
    return result;
}

// Sends command 12 to the profile ID of _020, unless it is the own one.
static inline s32 cancelNextProfile() {
    u32 data = 0;
    s32 result = 0;

    if (lbl_80640328->_017 != 0 && lbl_80640328->_020 != 0 && lbl_80640328->_020 != lbl_80640328->_210) {
        s32 idx = lbl_80640328->_00D + 1;

        result = fn_80328944(12, lbl_80640328->_020, lbl_80640328->_024[idx], lbl_80640328->_0A4[idx], &data, 1);
        lbl_80640328->_017 = 0;
        lbl_80640328->_020 = 0;
    }
    return result;
}

// Returns the aid of a profile ID, or 0xFF when there is none.
static inline u8 findAid(s32 profileId) {
    s32 i;

    for (i = 1; i <= lbl_80640328->_00D; i++) {
        if (profileId == lbl_80640328->_0F8[i]) {
            return lbl_80640328->_2E0[i];
        }
    }
    return 0xFF;
}

// Returns the time in ms since the start of the matching with the option of fn_8032488C.
static inline s64 getWaitTime() {
    OSTime now = OSGetTime();

    return OSTicksToMilliseconds(now - lbl_80640324->_10);
}

// Sends command 10 to all the clients and closes the connections to them.
static inline s32 leaveClients() {
    s32 i;

    for (i = 1; i <= lbl_80640328->_00D; i++) {
        s32 result = fn_80328944(10,
                                 lbl_80640328->_0F8[i],
                                 lbl_80640328->_024[i],
                                 lbl_80640328->_0A4[i],
                                 lbl_80640328->_358,
                                 lbl_80640328->_358[0] + 1);

        if (result != 0) {
            return result;
        }
    }
    lbl_80640328->_017 = 0;
    lbl_80640328->_020 = 0;
    lbl_80640328->_1AC = 1;
    fn_80349D70(*lbl_80640328->_004);
    lbl_80640328->_1AC = 0;
    fn_8031CB34(DWC_MATCH_NN, "Closed all connections. Begin NN to %u\n", lbl_80640328->_214);
    return 0;
}

// TODO Handles a received command of the matching; returns 0 after an error.
s32 fn_80328D70(u8 command, s32 profileId, u32 address, u16 port, const void *values, s32 count) {
    u32 receivedAddress;
    u16 receivedPort;
    u8 aid;
    const u32 *data = static_cast<const u32 *>(values);
    u32 reply[64];
    s32 replyCount = 0;
    s32 i;
    OSTime now;

    if (lbl_80640328 == NULL || lbl_80640328->_1A4 == 0) {
        return 1;
    }
    if (fn_80322E74() == 5 && lbl_80640328->_1A4 == 1 && profileId == lbl_80640328->_0F8[0]) {
        lbl_80640328->_1B1 = 0;
        now = OSGetTime();
        lbl_80640328->_208 = now;
    }
    switch (command) {
        case 1:
        case 11: {
            u8 answer;

            if (lbl_80640328->_015 != 0) {
                address = data[1];
                port = swap32(data[2]);
                fn_8031CB34(DWC_DEBUG, "friend IP:%x, port:%d\n", address, port);
            }
            answer = fn_8032A7A8(profileId, address, port, swap32(data[0]), command == 11 ? TRUE : FALSE);
            if (answer == 2) {
                lbl_80640328->_1E8 = 0;
                if (reportResult(fn_8032AAFC(profileId, address, port))) {
                    return 0;
                }
                if (lbl_80640328->_015 == 2 && getControl()->_480 != NULL) {
                    getControl()->_480(fn_8031FB48(profileId), getControl()->_484);
                }
                reply[0] = swap32(lbl_80640328->_014);
                for (replyCount = 1; replyCount <= lbl_80640328->_014; replyCount++) {
                    reply[replyCount] = swap32(lbl_80640328->_0F8[replyCount]);
                }
                reply[replyCount++] = lbl_80640328->_01C;
                reply[replyCount++] = swap32(lbl_80640328->_01A);
                lbl_80640328->_1A4 = 11;
            } else if (answer == 3 && lbl_80640328->_016 != 0 && lbl_80640328->_014 == lbl_80640328->_016 &&
                       lbl_80640328->_015 == 2) {
                reply[0] = swap32(16);
                replyCount = 1;
            }
            if (answer != 0xFF) {
                if (reportResult(fn_80328944(answer, profileId, address, port, reply, replyCount))) {
                    return 0;
                }
            }
            break;
        }
        case 2: {
            u32 clientCount = swap32(data[0]);

            if (lbl_80640328->_1A4 != 4) {
                break;
            }
            fn_8031CB34(DWC_MATCH_NN, "Succeeded NN reservation.\n");
            if (profileId != lbl_80640328->_214) {
                break;
            }
            lbl_80640328->_218 = 0;
            lbl_80640328->_1AB = 0;
            lbl_80640328->_1D0 = 0;
            lbl_80640328->_1C0 = 0;
            lbl_80640328->_024[0] = data[clientCount + 1];
            lbl_80640328->_0A4[0] = swap32(data[clientCount + 2]);
            lbl_80640328->_1BC = data[clientCount + 1];
            lbl_80640328->_1B8 = swap32(data[clientCount + 2]);
            fn_8031CB34(DWC_DEBUG, "Server IP:%x, port:%d\n", lbl_80640328->_1BC, lbl_80640328->_1B8);
            if (lbl_80640328->_015 == 1) {
                if (areAllFriends(data, clientCount)) {
                    if (lbl_80640328->_00D != 0) {
                        keepServerList(data, profileId);
                    }
                } else {
                    fn_8031CB34(DWC_MATCH_NN, "But some clients are not friends.\n");
                    if (reportResult(cancelReservation(profileId))) {
                        return 0;
                    }
                    if (reportResult(fn_8032AFF4(0, 0, profileId))) {
                        return 0;
                    }
                    break;
                }
            }
            if (lbl_80640328->_015 == 0) {
                if (lbl_80640328->_00D != 0) {
                    keepServerList(data, profileId);
                    if (reportResult(leaveClients())) {
                        return 0;
                    }
                }
                lbl_80640328->_1A4 = 6;
                if (fn_8032E940(fn_8032854C(0, 0, fn_8035E8B0(lbl_80640328->_0E4, 0)))) {
                    return 0;
                }
            } else {
                lbl_80640328->_1A4 = 5;
                if (fn_8032E498(fn_80328240(profileId))) {
                    return 0;
                }
            }
            break;
        }
        case 3:
            if (lbl_80640328->_1A4 == 4 && profileId == lbl_80640328->_214) {
                fn_8031CB34(DWC_MATCH_NN, "Reservation was denied by %u.\n", profileId);
                if (count > 0 && swap32(data[0]) == 16) {
                    fn_8031CB34(DWC_MATCH_NN, "Game server is fully occupied.\n");
                    fn_80326F00(13, 0);
                    return 0;
                }
                return fn_8032B278(lbl_80640328->_214);
            }
            break;
        case 4:
            if (lbl_80640328->_1A4 == 4 && profileId == lbl_80640328->_214) {
                now = OSGetTime();
                lbl_80640328->_1D8 = now;
                if ((lbl_80640328->_218 != 0 && lbl_80640328->_1AB < 16) || lbl_80640328->_015 == 3) {
                    lbl_80640328->_1C0 = 1;
                    now = OSGetTime();
                    lbl_80640328->_1C8 = now;
                    if (lbl_80640328->_015 != 3) {
                        lbl_80640328->_1AB++;
                    }
                } else {
                    lbl_80640328->_218 = 0;
                    lbl_80640328->_1AB = 0;
                    if (lbl_80640328->_015 == 0) {
                        lbl_80640328->_1A4 = 3;
                        lbl_80640328->_0E8 = 1;
                        now = OSGetTime();
                        lbl_80640328->_0F0 = now;
                    } else if (lbl_80640328->_015 == 1) {
                        fn_8032AFF4(1, 0, 0);
                    }
                }
            }
            break;
        case 5:
            if (lbl_80640328->_017 != 0 && profileId == lbl_80640328->_020) {
                if (lbl_80640328->_015 == 2 && lbl_80640328->_00D == 1 && profileId == lbl_80640328->_0F8[1]) {
                    fn_80349D70(*lbl_80640328->_004);
                }
                if (!fn_8032B4BC(profileId)) {
                    return 0;
                }
            }
            break;
        case 6: {
            SOSockAddrIn peerAddress;
            receivedAddress = data[0];
            receivedPort = swap32(data[1]);

            fn_8031CB34(DWC_MATCH_NN,
                        "NN parent is behind same NAT as me. Received IP %x & port %d\n",
                        receivedAddress,
                        receivedPort);
            if (lbl_80640328->_1A4 == 1) {
                lbl_80640328->_1A4 = 6;
            } else if ((lbl_80640328->_1A4 != 6 && lbl_80640328->_1A4 != 11) || profileId != lbl_80640328->_020) {
                fn_8031CB34(DWC_MATCH_NN, "But already canceled reservation.\n");
                break;
            }
            lbl_80640328->_3E0._00 = 0xFF;
            if (profileId != lbl_80640328->_0F8[lbl_80640328->_00D + 1]) {
                lbl_80640328->_0F8[lbl_80640328->_00D + 1] = profileId;
            }
            peerAddress.addr.addr = receivedAddress;
            peerAddress.port = SOHtoNs(receivedPort);
            lbl_80640328->_198._0 = 1;
            fn_803302A0(0, fn_80349DE8(*getControl()->_004), &peerAddress, &getControl()->_198);
            lbl_80640328->_190 = 0;
            break;
        }
        case 7: {
            u32 newId;

            if (lbl_80640328->_1A4 != 1 || profileId != lbl_80640328->_0F8[0]) {
                fn_8031CB34(DWC_DEBUG, "Ignore delayed NEW_PID_AID command.\n");
                break;
            }
            newId = swap32(data[0]);
            aid = swap32(data[1]);
            if (lbl_80640328->_015 == 1 && lbl_80640328->_1AA == 0) {
                reply[0] = swap32(isInFriendIdxList(newId));
                fn_8031CB34(DWC_MATCH_NN, "profileID %d is acceptable? - %d.\n", newId, reply[0]);
                if (reportResult(fn_80328944(32, profileId, address, port, reply, 1))) {
                    return 0;
                }
            }
            lbl_80640328->_0F8[lbl_80640328->_014 + 1] = newId;
            lbl_80640328->_2E0[lbl_80640328->_014 + 1] = aid;
            fn_8034E5C0(lbl_80640328->_010);
            if (getControl()->_480 != NULL) {
                getControl()->_480(fn_8031FB48(newId), getControl()->_484);
            }
            fn_8031CB34(DWC_MATCH_NN, "Received new client's profileID = %u & aid = %d.\n", newId, aid);
            break;
        }
        case 8: {
            s32 newId;
            u32 idx;

            if (lbl_80640328->_1A4 != 1 || profileId != lbl_80640328->_0F8[0]) {
                fn_8031CB34(DWC_DEBUG, "Ignore delayed LINK_CLS_REQ command.\n");
                break;
            }
            newId = swap32(data[0]);
            if (newId == 0) {
                idx = swap32(data[1]);
                getControl()->_2E0[idx] = swap32(data[2]);
                lbl_80640328->_0F8[idx] = lbl_80640328->_210;
                fn_8032BB1C(3);
                break;
            }
            idx = swap32(data[1]);
            aid = swap32(data[2]);
            if (newId == lbl_80640328->_0F8[idx] && idx == lbl_80640328->_00D - 1) {
                u32 sentId = swap32(newId);

                fn_8031CB34(DWC_MATCH_NN, "Resend command %d for delayed command %d.\n", 9, 8);
                if (reportResult(fn_80328944(9, profileId, lbl_80640328->_024[0], lbl_80640328->_0A4[0], &sentId, 1))) {
                    return 0;
                }
                break;
            }
            lbl_80640328->_0F8[idx] = newId;
            getControl()->_2E0[idx] = aid;
            lbl_80640328->_024[idx] = data[3];
            lbl_80640328->_0A4[idx] = swap32(data[4]);
            lbl_80640328->_1BC = data[3];
            lbl_80640328->_1B8 = swap32(data[4]);
            fn_8031CB34(DWC_DEBUG, "Client IP:%x, port:%d\n", lbl_80640328->_1BC, lbl_80640328->_1B8);
            lbl_80640328->_1A4 = 5;
            fn_8031CB34(DWC_MATCH_NN, "Next, try to connect to %u.\n", newId);
            if (fn_8032E498(fn_80328240(newId))) {
                return 0;
            }
            lbl_80640328->_1D0 = 0;
            lbl_80640328->_1C0 = 0;
            break;
        }
        case 9:
            if (lbl_80640328->_1A4 == 13 && swap32(data[0]) == getControl()->_0F8[getControl()->_1A8 + 1]) {
                lbl_80640328->_1A8++;
                fn_8032BB1C(0);
            } else {
                fn_8031CB34(DWC_MATCH_NN, "Ignore delayed command %d.\n", 9);
            }
            break;
        case 10:
            if (lbl_80640328->_1A4 != 1 && lbl_80640328->_1A4 != 18) {
                fn_8031CB34(DWC_DEBUG, "Ignore delayed CLOSE_LINK command.\n");
                break;
            }
            if (lbl_80640328->_015 == 0 || areAllFriends(data, swap32(data[0]))) {
                lbl_80640328->_218 = swap32(data[1]);
                lbl_80640328->_1AB = 0;
                fn_8031CB34(DWC_MATCH_NN, "Received close command. Next try to %u.\n", swap32(data[1]));
            } else {
                lbl_80640328->_218 = 0;
                fn_8031CB34(DWC_MATCH_NN,
                            "Received close command. Server %u or its clients are not friends.\n",
                            swap32(data[1]));
            }
            if (lbl_80640328->_00D != 0) {
                fn_80349D70(*lbl_80640328->_004);
            } else if (fn_8032CDC0()) {
                return 0;
            }
            break;
        case 12:
            if (profileId != lbl_80640328->_0F8[0]) {
                fn_8031CB34(DWC_DEBUG, "Ignore delayed CANCEL command.\n");
                break;
            }
            fn_8031CB34(DWC_MATCH_NN, "Received cancel command from %u data[0] = %d.\n", profileId, swap32(data[0]));
            fn_8031CB34(DWC_DEBUG,
                        "numHost nn=%d gt2=%d, state %d\n",
                        lbl_80640328->_014,
                        lbl_80640328->_00D,
                        lbl_80640328->_1A4);
            if (lbl_80640328->_015 == 0 || lbl_80640328->_015 == 1) {
                if (!fn_8032B854(profileId)) {
                    return 0;
                }
            } else if (lbl_80640328->_015 == 3) {
                lbl_80640328->_21C = profileId;
                closeConnections();
                fn_8032CB70(0);
            }
            break;
        case 13:
        case 14:
        case 15:
            if (!fn_8032D420(profileId, command, swap32(data[0]))) {
                return 0;
            }
            break;
        case 16:
            if (profileId != lbl_80640328->_0F8[0]) {
                return 1;
            }
            fn_8031CB34(DWC_DEBUG, "Close shutdown client.\n");
            for (i = 0; i < count; i++) {
                u8 aid = findAid(swap32(data[i]));

                if (aid != 0xFF) {
                    fn_80322A70(aid);
                }
            }
            break;
        case 17:
            if (lbl_80640324 != NULL && lbl_80640324->_00 != 0 && getWaitTime() >= lbl_80640324->_04) {
                reply[0] = swap32(1);
                fn_8031CB34(DWC_MATCH_GT2, "[OPT_MIN_COMP] time is %lu.\n", getWaitTime());
            } else {
                reply[0] = 0;
            }
            if (reportResult(fn_80328944(18, profileId, address, port, reply, 1))) {
                return 0;
            }
            break;
        case 18:
            if (lbl_80640328->_1A4 == 19) {
                u8 aid = findAid(profileId);

                if (aid != 0xFF) {
                    lbl_80640324->_08 |= 1 << aid;
                    if (swap32(data[0]) != 0) {
                        lbl_80640324->_0C |= 1 << aid;
                    }
                }
            }
            break;
        case 19: fn_80326F00(12, 0); return 0;
        case 32:
            if (lbl_80640328->_015 == 1 && lbl_80640328->_1AA == 0) {
                for (i = 1; i <= lbl_80640328->_00D; i++) {
                    if (profileId == lbl_80640328->_0F8[i]) {
                        fn_8031CB34(DWC_MATCH_NN, "New client was accepted? - %d.\n", swap32(data[0]));
                        if (swap32(data[0]) == 0) {
                            if (lbl_80640328->_1A4 == 11 || lbl_80640328->_1A4 == 12) {
                                if (reportResult(cancelNextProfile())) {
                                    return 0;
                                }
                            }
                            cancelNegotiation();
                            restartFromTimeout();
                        } else {
                            lbl_80640328->_1E8 |= 1 << findAid(profileId);
                        }
                        break;
                    }
                }
            }
            break;
        case 64:
            for (i = 1; i <= lbl_80640328->_00D; i++) {
                if (profileId == lbl_80640328->_0F8[i]) {
                    if (reportResult(fn_80328944(65, profileId, address, port, NULL, 0))) {
                        return 0;
                    }
                    break;
                }
            }
            break;
        case 65: break;
        default: fn_8031CB34(DWC_ERROR, "Received unexpected matching command 0x%02x.\n", command); break;
    }
    return 1;
}

// TODO Decides the answer to the reservation of a profile, which fn_80328D70 sends: 2 accepts it.
u8 fn_8032A7A8(s32 profileId, u32 address, u16 port, u32 type, BOOL arg4) {
    u8 answer;

    switch (lbl_80640328->_015) {
        case 1:
            if (!fn_8033D794(lbl_80640328->_000, profileId)) {
                answer = 0xFF;
                break;
            }
            if (!isInFriendIdxList(profileId)) {
                answer = 3;
                fn_8031CB34(DWC_MATCH_NN, "This friend doesn't exist in friendIdxList.\n");
                break;
            }
        case 0:
            if (type != lbl_80640328->_015 || lbl_80640328->_1AD != 0 || lbl_80640328->_014 == lbl_80640328->_016 ||
                (lbl_80640328->_017 != 0 && lbl_80640328->_020 == lbl_80640328->_210)) {
                answer = 3;
                if (lbl_80640328->_015 == 0 && lbl_80640328->_010->_0B4 == 0 && lbl_80640328->_017 != 0 &&
                    lbl_80640328->_020 == lbl_80640328->_210) {
                    fn_8034E5C0(lbl_80640328->_010);
                }
                break;
            }
            if ((lbl_80640328->_1A4 != 3 && lbl_80640328->_1A4 != 4) ||
                (lbl_80640328->_01C == 0 && lbl_80640328->_01A == 0) || (address == 0 && port == 0)) {
                answer = 4;
                break;
            }
            if (lbl_80640328->_214 != 0) {
                if (profileId == lbl_80640328->_214) {
                    if (arg4 != 0 || (lbl_80640328->_210 < profileId && profileId != lbl_80640328->_218)) {
                        answer = 2;
                        break;
                    }
                    answer = 0xFF;
                    break;
                }
                if (arg4 != 0 || (lbl_80640328->_210 < profileId && lbl_80640328->_218 == 0)) {
                    if (reportResult(cancelReservation(lbl_80640328->_214))) {
                        return 0xFF;
                    }
                    answer = 2;
                    break;
                }
                answer = 3;
                break;
            }
            answer = 2;
            break;
        case 2:
            if (!fn_8033D794(lbl_80640328->_000, profileId)) {
                answer = 0xFF;
                break;
            }
            if (type != 3 || lbl_80640328->_014 == lbl_80640328->_016) {
                answer = 3;
                break;
            }
            if (lbl_8064032C._0 == 1 && lbl_8064032C._1 == 1) {
                answer = 19;
                break;
            }
            if (lbl_80640328->_1A4 != 10 || (lbl_80640328->_01C == 0 && lbl_80640328->_01A == 0) ||
                (address == 0 && port == 0)) {
                answer = 4;
                break;
            }
            answer = 2;
            break;
    }
    // The switch gives answer no value when _015 is above 2, as in the game.
    return answer;
}

// Forgets the polls of the option of fn_8032488C.
static inline void resetOption() {
    if (lbl_80640324 != NULL && lbl_80640324->_00 != 0) {
        lbl_80640324->_08 = 0;
        lbl_80640324->_0C = 0;
        lbl_80640324->_02 = 0;
        lbl_80640324->_18 = OSGetTime();
    }
}

// Returns the index of an aid in _2E0, or _014 + 1 when no client has it.
static inline s32 findAidIndex(u8 aid) {
    s32 i;

    for (i = 0; i <= lbl_80640328->_014; i++) {
        if (aid == lbl_80640328->_2E0[i]) {
            break;
        }
    }
    return i;
}

// The profile ID becomes the client after the last one, with the first free aid. Command 7 sends both to the others.
// TODO Stores a profile ID with its address as a client.
s32 fn_8032AAFC(s32 profileId, u32 address, u16 port) {
    u32 data[2];
    s32 result;
    u8 aid;
    s32 i;

    if (lbl_80640328->_017 != 0 && profileId == lbl_80640328->_020) {
        return 0;
    }
    lbl_80640328->_017 = 1;
    lbl_80640328->_020 = profileId;
    lbl_80640328->_1C0 = 0;
    lbl_80640328->_1D0 = 0;
    fn_8034E5C0(lbl_80640328->_010);
    lbl_80640328->_214 = 0;
    lbl_80640328->_0F8[lbl_80640328->_014 + 1] = profileId;
    lbl_80640328->_024[lbl_80640328->_014 + 1] = address;
    lbl_80640328->_0A4[lbl_80640328->_014 + 1] = port;
    lbl_80640328->_1BC = address;
    lbl_80640328->_1B8 = port;
    for (aid = 0; aid < 32; aid++) {
        if (findAidIndex(aid) > lbl_80640328->_014) {
            break;
        }
    }
    lbl_80640328->_2E0[lbl_80640328->_014 + 1] = aid;
    data[0] = swap32(profileId);
    data[1] = swap32(lbl_80640328->_2E0[lbl_80640328->_014 + 1]);
    for (i = 1; i <= lbl_80640328->_014; i++) {
        result = fn_80328944(7, lbl_80640328->_0F8[i], lbl_80640328->_024[i], lbl_80640328->_0A4[i], data, 2);
        if (result != 0) {
            return result;
        }
    }
    resetOption();
    return 0;
}

// TODO Sends the reservation, command 1 or 11, to a profile ("Delay ResvCommand" when it has to wait).
s32 fn_8032AE08(s32 profileId, s32 arg1) {
    u32 data[3];
    s32 count;
    u8 command;
    OSTime now;

    if (arg1 != 0 || (lbl_80640328->_01C == 0 && lbl_80640328->_01A == 0)) {
        lbl_80640328->_1C0 = 1;
        now = OSGetTime();
        lbl_80640328->_1C8 = now;
        lbl_80640328->_0F8[0] = profileId;
        if (arg1 == 0) {
            fn_8031CB34(DWC_DEBUG, "Delay ResvCommand - qr2IP & qr2Port = 0.\n");
        }
        return 0;
    }
    if (lbl_80640328->_015 == 0) {
        Unk8035D660 *server = fn_8035E8B0(lbl_80640328->_0E4, 0);

        getControl()->_0F8[0] = fn_8035D660(server, "dwc_pid", 0);
        getControl()->_024[0] = fn_8035D824(server);
        getControl()->_0A4[0] = fn_8035D82C(server);
        count = 1;
        lbl_80640328->_214 = lbl_80640328->_0F8[0];
    } else {
        if (lbl_80640328->_015 == 1) {
            lbl_80640328->_0F8[0] = profileId;
        }
        count = 3;
        lbl_80640328->_214 = profileId;
        data[1] = lbl_80640328->_01C;
        data[2] = swap32(lbl_80640328->_01A);
    }
    lbl_80640328->_1D0 = 6000;
    now = OSGetTime();
    lbl_80640328->_1D8 = now;
    lbl_80640328->_1C0 = 0;
    command = lbl_80640328->_218 != 0 ? 11 : 1;
    data[0] = swap32(lbl_80640328->_015);
    return fn_80328944(command, profileId, lbl_80640328->_024[0], lbl_80640328->_0A4[0], data, count);
}

// TODO Looks for the next friend in _314 whose status has the values of this matching and gives it to fn_8032AE08.
s32 fn_8032AFF4(s32 arg0, s32 arg1, s32 arg2) {
    BOOL isFirst;
    s32 lastIdx;
    s32 profileId;
    BOOL isNext;
    s32 i;
    Unk8033D5AC status;
    char version[12];
    char fme[4];
    s32 buddyIdx;
    char mdf[4];
    OSTime now;

    if (arg1 != 0) {
        lastIdx = lbl_80640328->_1A9;
    } else {
        lastIdx = lbl_80640328->_1A9 < lbl_80640328->_354 - 1 ? lbl_80640328->_1A9 + 1 : 0;
    }
    isFirst = arg1 == 0;
    isNext = FALSE;
    while (TRUE) {
        s32 foundResult;
        s32 statusResult;
        s32 versionLength;
        s32 fmeLength;
        s32 mdfLength;

        if (isFirst || isNext) {
            lbl_80640328->_1A9++;
            if (lbl_80640328->_1A9 >= lbl_80640328->_354) {
                lbl_80640328->_1A9 = 0;
            }
        }
        if (isNext && lastIdx == lbl_80640328->_1A9) {
            lbl_80640328->_1D0 = 3000;
            now = OSGetTime();
            lbl_80640328->_1D8 = now;
            lbl_80640328->_1C0 = 0;
            return 0;
        }
        isNext = TRUE;
        profileId = fn_803336FC(fn_803211B4(), &lbl_80640328->_30C[lbl_80640328->_314[lbl_80640328->_1A9]]);
        if (profileId == 0 || profileId == -1) {
            continue;
        }
        if (!fn_803331E8(&lbl_80640328->_30C[lbl_80640328->_314[lbl_80640328->_1A9]])) {
            continue;
        }
        for (i = 1; i <= lbl_80640328->_00D; i++) {
            if (profileId == lbl_80640328->_0F8[i]) {
                break;
            }
        }
        if (i <= lbl_80640328->_00D) {
            continue;
        }
        foundResult = fn_8033D6FC(lbl_80640328->_000, profileId, &buddyIdx);
        statusResult = fn_8033D5AC(lbl_80640328->_000, buddyIdx, &status);
        if ((foundResult | statusResult) != 0) {
            continue;
        }
        if (status._004 != 4) {
            continue;
        }
        versionLength = fn_8031EED4("VER", version, status._008, '/');
        fmeLength = fn_8031EED4("FME", fme, status._008, '/');
        mdfLength = fn_8031EED4("MDF", mdf, status._008, '/');
        if (versionLength <= 0 || fmeLength <= 0 || mdfLength <= 0) {
            continue;
        }
        if (strtoul(version, NULL, 10) != SB_COMMAND_VERSION) {
            continue;
        }
        if (strtoul(fme, NULL, 10) != getControl()->_016) {
            continue;
        }
        break;
    }
    if (profileId == arg2) {
        arg0 = 1;
    }
    return fn_8032AE08(profileId, arg0);
}

// TODO Goes back to the reservation of a server; returns 0 after an error.
s32 fn_8032B278(s32 arg0) {
    OSTime now;

    lbl_80640328->_218 = 0;
    lbl_80640328->_214 = 0;
    lbl_80640328->_1AB = 0;
    now = OSGetTime();
    lbl_80640328->_1D8 = now;
    if (lbl_80640328->_015 == 0) {
        lbl_80640328->_1A4 = 3;
        if (fn_8032E498(fn_80328240(0))) {
            return 0;
        }
    } else if (lbl_80640328->_015 == 1) {
        if (reportResult(fn_8032AFF4(0, 0, arg0))) {
            return 0;
        }
    } else if (lbl_80640328->_015 == 3) {
        fn_80326F00(6, -80410);
        return 0;
    }
    return 1;
}

// Forgets the server that comes next; FALSE when this one is the client of the own reservation.
static inline BOOL cancelPreConnectedServer() {
    BOOL isServer;

    if (lbl_80640328->_017 != 0 && lbl_80640328->_020 == lbl_80640328->_210) {
        fn_8031CB34(DWC_DEBUG, "DWCi_CancelPreConnectedServerProcess : client\n");
        isServer = FALSE;
    } else {
        fn_8031CB34(DWC_DEBUG, "DWCi_CancelPreConnectedServerProcess : server\n");
        isServer = TRUE;
    }
    if (isServer) {
        lbl_80640328->_017 = 0;
        lbl_80640328->_020 = 0;
        fn_8034E5C0(lbl_80640328->_010);
    }
    return isServer;
}

// Removes the client with a profile ID.
static inline void removeClient(s32 profileId, s32 count) {
    s32 i;

    if (lbl_80640328 == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (profileId == lbl_80640328->_0F8[i]) {
            fn_80327878(i, count);
            break;
        }
    }
}

// Closes the connection to a profile ID, or removes it when it has none.
static inline void closeConnectionOf(s32 profileId) {
    Unk80349DB8 **connection = fn_80323100(profileId, lbl_80640328->_00D + 1);

    if (connection != NULL) {
        lbl_80640328->_1AC = 2;
        fn_80349D3C(*connection);
        lbl_80640328->_1AC = 0;
    } else {
        removeClient(profileId, lbl_80640328->_00D + 1);
    }
}

// Sends a CANCEL SYN command, from the message it prints.
static inline BOOL sendCancelSyn(s32 type, s32 profileId) {
    u32 data;
    s32 result;

    fn_8031CB34(DWC_MATCH_GT2, "Sent CANCEL SYN %d command to %u.\n", type, profileId);
    if (type == 0) {
        data = swap32(lbl_80640328->_21C);
        result = fn_80328944(13, profileId, 0, 0, &data, 1);
    } else if (type == 1) {
        result = fn_80328944(14, profileId, 0, 0, &data, 0);
    } else {
        result = fn_80328944(15, profileId, 0, 0, &data, 0);
    }
    if (reportResult(result)) {
        return FALSE;
    }
    lbl_80640328->_1F8 = OSGetTime();
    return TRUE;
}

// TODO Gives up the connection to a profile ID and goes on with the next; returns 0 after an error.
s32 fn_8032B4BC(s32 profileId) {
    BOOL isServer = cancelPreConnectedServer();
    s32 i;

    if (lbl_80640328->_00D < 31) {
        lbl_80640328->_0F8[lbl_80640328->_00D + 1] = 0;
    }
    lbl_80640328->_3E0._00 = 0xFF;
    cancelNegotiation();
    lbl_80640328->_014 = lbl_80640328->_00D;
    lbl_80640328->_214 = 0;
    if (!isServer) {
        if (lbl_80640328->_015 != 3) {
            restartFromTimeout();
        }
    } else if (lbl_80640328->_015 == 0) {
        lbl_80640328->_1A4 = 3;
        lbl_80640328->_0E8 = 2;
        lbl_80640328->_0F0 = OSGetTime();
    } else if (lbl_80640328->_015 == 1) {
        lbl_80640328->_1A4 = 4;
        fn_8032AFF4(1, 0, 0);
    } else if (lbl_80640328->_015 == 2) {
        lbl_80640328->_1A4 = 14;
        lbl_80640328->_1E4 = 0;
        lbl_80640328->_1B6 = 0;
        lbl_80640328->_21C = profileId;
        closeConnectionOf(profileId);
        for (i = 1; i <= lbl_80640328->_00D; i++) {
            if (!sendCancelSyn(0, lbl_80640328->_0F8[i])) {
                return 0;
            }
        }
        if (lbl_80640328->_00D == 0) {
            fn_8032CB70(2);
        }
    }
    return 1;
}

// TODO Starts again after a server left, from the messages it prints; returns 0 after an error.
s32 fn_8032B854(s32 profileId) {
    s32 result = 1;

    if (lbl_80640328->_015 == 3) {
        if (lbl_80640328->_00D != 0) {
            closeConnections();
        }
        fn_80326F00(6, -80430);
        return 0;
    }
    lbl_80640328->_014 = lbl_80640328->_00D;
    lbl_80640328->_218 = 0;
    cancelNegotiation();
    if (lbl_80640328->_00D != 0) {
        fn_8031CB34(DWC_MATCH_NN, "Close all connection and restart matching.\n");
        restartFromTimeout();
    } else {
        fn_8031CB34(DWC_MATCH_NN, "Cancel and restart client process.\n");
        lbl_80640328->_1A4 = 4;
        fn_8031CB34(DWC_MATCH_NN, "Cancel and retry to reserve.\n");
        result = fn_8032B278(0);
    }
    return result;
}

// Returns the bitmap of the aids of all the clients.
static inline u32 getClientMask() {
    u32 mask = 0;
    s32 i;

    for (i = 1; i <= lbl_80640328->_00D; i++) {
        mask |= 1 << lbl_80640328->_2E0[i];
    }
    return mask;
}

// TODO Goes on with the matching after a client connected; 4 is the end ("Completed matching!").
void fn_8032BB1C(s32 step) {
    OSTime now;
    u32 data[5];
    s32 count = 3;
    BOOL isSearchOver = FALSE;
    s32 i;

    switch (step) {
        case 0:
            if (lbl_80640328->_1A8 < lbl_80640328->_00D - 1) {
                fn_8031CB34(DWC_MATCH_NN, "Send client-client link request.\n");
                lbl_80640328->_1A4 = 13;
                data[0] = swap32(lbl_80640328->_0F8[lbl_80640328->_1A8 + 1]);
                data[1] = swap32(lbl_80640328->_1A8 + 1);
                data[2] = swap32(lbl_80640328->_2E0[lbl_80640328->_1A8 + 1]);
                data[3] = lbl_80640328->_024[lbl_80640328->_1A8 + 1];
                data[4] = swap32(lbl_80640328->_0A4[lbl_80640328->_1A8 + 1]);
                count = 5;
            } else {
                fn_8031CB34(DWC_MATCH_NN, "Tell new client completion of matching.\n");
                lbl_80640328->_017 = 0;
                lbl_80640328->_020 = 0;
                fn_8034E5C0(lbl_80640328->_010);
                if (lbl_80640328->_015 == 0) {
                    lbl_80640328->_1A4 = 3;
                } else if (lbl_80640328->_015 == 1) {
                    lbl_80640328->_1A4 = 4;
                } else {
                    lbl_80640328->_1A4 = 10;
                }
                lbl_80640328->_1A8 = 0;
                if (lbl_80640328->_015 == 2 || lbl_80640328->_00D == lbl_80640328->_016) {
                    if (lbl_80640328->_015 == 2) {
                        lbl_80640328->_21C = lbl_80640328->_0F8[lbl_80640328->_00D];
                    } else {
                        lbl_80640328->_21C = 0;
                        lbl_80640328->_0F8[0] = lbl_80640328->_210;
                    }
                    lbl_80640328->_1A4 = 16;
                    lbl_80640328->_1E0 = 0;
                    for (i = 1; i <= lbl_80640328->_00D; i++) {
                        fn_8032D05C(lbl_80640328->_2E0[i], 2);
                    }
                } else {
                    data[0] = 0;
                    data[1] = swap32(lbl_80640328->_00D);
                    data[2] = swap32(lbl_80640328->_2E0[lbl_80640328->_00D]);
                    if (lbl_80640328->_015 == 0) {
                        lbl_80640328->_0E8 = 2;
                        now = OSGetTime();
                        lbl_80640328->_0F0 = now;
                    } else if (lbl_80640328->_015 == 1) {
                        fn_8032AFF4(1, 0, 0);
                        if (lbl_80640328->_1AA == 0 && lbl_80640328->_00D >= 2) {
                            u32 mask = getClientMask();

                            if (lbl_80640328->_1E8 != (mask & ~(1 << lbl_80640328->_2E0[lbl_80640328->_00D]))) {
                                fn_8031CB34(DWC_MATCH_NN, "FRIEND_ACCEPT command droped.\n");
                                restartFromTimeout();
                                break;
                            }
                        }
                    }
                }
                if (lbl_80640328->_015 != 2) {
                    isSearchOver = TRUE;
                }
            }
            if (lbl_80640328->_1A4 != 16) {
                if (reportResult(fn_80328944(8,
                                             lbl_80640328->_0F8[lbl_80640328->_00D],
                                             lbl_80640328->_024[lbl_80640328->_00D],
                                             lbl_80640328->_0A4[lbl_80640328->_00D],
                                             data,
                                             count))) {
                    return;
                }
                lbl_80640328->_3E0._01 = 0;
            }
            break;
        case 1:
            lbl_80640328->_1A4 = 1;
            if (lbl_80640328->_015 == 3) {
                lbl_80640328->_21C = lbl_80640328->_0F8[lbl_80640328->_00D];
            }
            isSearchOver = TRUE;
            break;
        case 2:
            lbl_80640328->_1A4 = 1;
            if (lbl_80640328->_015 == 0 || lbl_80640328->_015 == 1) {
                lbl_80640328->_017 = 1;
                lbl_80640328->_020 = lbl_80640328->_210;
            }
            lbl_80640328->_1B1 = 0;
            now = OSGetTime();
            lbl_80640328->_208 = now;
            if (lbl_80640328->_00D > 1) {
                u32 profileId;

                profileId = swap32(getControl()->_0F8[getControl()->_00D - 1]);

                if (reportResult(fn_80328944(9,
                                             lbl_80640328->_0F8[0],
                                             lbl_80640328->_024[0],
                                             lbl_80640328->_0A4[0],
                                             &profileId,
                                             1))) {
                    return;
                }
            }
            break;
        case 3:
            lbl_80640328->_1A4 = 1;
            lbl_80640328->_1B1 = 0;
            now = OSGetTime();
            lbl_80640328->_208 = now;
            lbl_80640328->_21C = 0;
            isSearchOver = TRUE;
            break;
        case 4:
            fn_8031CB34(DWC_MATCH_NN, "Completed matching!\n");
            if (lbl_80640328->_015 != 2) {
                fn_8031FC50(2, "", NULL);
            }
            getControl()->_478(0,
                               0,
                               getControl()->_21C == 0 ? TRUE : FALSE,
                               0,
                               fn_8031FB48(getControl()->_21C),
                               getControl()->_47C);
            if (lbl_80640328->_015 == 0 || lbl_80640328->_015 == 1) {
                closeMatching();
            } else {
                if (lbl_80640328->_0E4 != NULL) {
                    fn_8035E49C(lbl_80640328->_0E4);
                    lbl_80640328->_0E4 = NULL;
                }
                fn_8035ABB4();
                if (lbl_80640328->_015 == 2) {
                    if (fn_8032E290(fn_80327DB8())) {
                        return;
                    }
                    if (lbl_8064032C._0 == 1) {
                        lbl_8064032C._1 = 1;
                        fn_8031CB34(DWC_DEBUG, "[OPT_SC_BLOCK] Connect block start!\n");
                    }
                    lbl_80640328->_1A4 = 10;
                } else {
                    lbl_80640328->_1A4 = 1;
                }
                lbl_80640328->_21C = 0;
            }
            lbl_80640328->_1AD = 0;
            break;
    }
    if (isSearchOver && lbl_80640328->_015 != 3) {
        fn_8035E82C(lbl_80640328->_0E4);
    }
}

// Closes the matching after a cancel and calls the callback of the matching.
static inline void finishCancel() {
    if (fn_8032E290(fn_8031FC50(1, "", NULL))) {
        return;
    }
    closeMatching();
    getControl()->_478(0,
                       1,
                       getControl()->_21C == 0 ? TRUE : FALSE,
                       getControl()->_21C != 0 ? TRUE : getControl()->_015 == 2,
                       fn_8031FB48(getControl()->_21C),
                       getControl()->_47C);
    lbl_80640328->_1AD = 0;
}

// TODO Cancels the matching, from the message it prints.
void fn_8032C540() {
    fn_8031CB34(DWC_DEBUG,
                "CANCEL! state %d, numHost nn=%d gt2=%d.\n",
                lbl_80640328->_1A4,
                lbl_80640328->_014,
                lbl_80640328->_00D);
    lbl_80640328->_21C = 0;
    if (lbl_80640328->_1A4 == 2) {
        finishCancel();
        return;
    }
    lbl_80640328->_1AD = 1;
    if (lbl_80640328->_015 == 3) {
        lbl_80640328->_1AD = 1;
        if (lbl_80640328->_00D != 0) {
            fn_80349D70(*lbl_80640328->_004);
        } else if (reportResult(cancelReservation(lbl_80640328->_0F8[0]))) {
            return;
        }
        finishCancel();
        return;
    }
    if (lbl_80640328->_1A4 == 4 || lbl_80640328->_1A4 == 5 || lbl_80640328->_1A4 == 6 || lbl_80640328->_1A4 == 7 ||
        lbl_80640328->_1A4 == 11 || lbl_80640328->_1A4 == 12) {
        if (lbl_80640328->_214 != 0 && reportResult(cancelReservation(lbl_80640328->_0F8[0]))) {
            return;
        }
        if (reportResult(cancelNextProfile())) {
            return;
        }
    }
    if (lbl_80640328->_198._8 != 0) {
        fn_8035B548(lbl_80640328->_198._8);
        lbl_80640328->_198._8 = 0;
    }
    if (lbl_80640328->_00D != 0) {
        lbl_80640328->_1AD = 1;
        fn_80349D70(*lbl_80640328->_004);
    }
    finishCancel();
}

// TODO DWCi_RestartFromCancel, from the message it prints; level 0 closes the matching.
void fn_8032CB70(s32 level) {
    if (level == 0) {
        finishCancel();
        return;
    }
    fn_80327F64(level);
    if (lbl_80640328->_015 == 2 || lbl_80640328->_015 == 3) {
        getControl()->_478(0,
                           1,
                           getControl()->_21C == 0 ? TRUE : FALSE,
                           0,
                           fn_8031FB48(getControl()->_21C),
                           getControl()->_47C);
    } else if (lbl_80640328->_015 == 0) {
        if (level == 1 && fn_8032E498(fn_80328240(0))) {
            return;
        }
    } else if (lbl_80640328->_015 == 1) {
        if (level == 1) {
            fn_8032AFF4(0, 0, 0);
        }
    } else {
        fn_8031CB34(DWC_ERROR, "ERROR - DWCi_RestartFromCancel : matchType %d, level %d\n", lbl_80640328->_015, level);
    }
}

// TODO Goes back to state 3 or 4 of _1A4 and calls the function for it.
s32 fn_8032CDC0() {
    s32 result;

    lbl_80640328->_017 = 0;
    lbl_80640328->_020 = 0;
    lbl_80640328->_1AC = 0;
    if (lbl_80640328->_218 != 0) {
        if (lbl_80640328->_015 == 0) {
            lbl_80640328->_1A4 = 3;
            result = fn_80328240(0);
            if (fn_8032E498(result)) {
                return result;
            }
        } else if (lbl_80640328->_015 == 1) {
            lbl_80640328->_1A4 = 4;
            result = fn_8032AE08(lbl_80640328->_218, 0);
            if (reportResult(result)) {
                return result;
            }
        }
    } else {
        fn_8032CB70(1);
    }
    return 0;
}

// TODO Sends command 16, with the profile IDs that a bitmap of aids leaves out, to the ones it holds.
s32 fn_8032CEA4(u32 aidMask) {
    u32 others[32];
    s32 selected[32];
    s32 i;
    s32 result;
    s32 otherCount = 0;
    s32 selectedCount = 0;

    for (i = 1; i <= lbl_80640328->_00D; i++) {
        if (aidMask & 1 << lbl_80640328->_2E0[i]) {
            selected[selectedCount] = lbl_80640328->_0F8[i];
            selectedCount++;
        } else {
            others[otherCount] = swap32(lbl_80640328->_0F8[i]);
            otherCount++;
        }
    }
    for (i = 0; i < selectedCount; i++) {
        result = fn_80328944(16, selected[i], 0, 0, others, otherCount);
        if (lbl_80640328->_015 == 0) {
            result = fn_8032E498(result);
        } else {
            result = fn_8032E290(result);
        }
        if (result) {
            return 0;
        }
    }
    lbl_80640328->_1AC = 2;
    for (i = 0; i < otherCount; i++) {
        u8 aid = findAid(others[i]);

        if (aid != 0xFF) {
            fn_80322A70(aid);
        }
    }
    lbl_80640328->_1AC = 0;
    return 1;
}

// TODO Sends a SYN packet to an aid, from the message it prints.
void fn_8032D05C(u8 aid, u16 type) {
    u8 data[4];
    u8 i;

    fn_8031CB34(DWC_MATCH_GT2, "Sent SYN %d packet to aid %d.\n", type - 2, aid);
    switch (type) {
        case 2:
            data[0] = aid == lbl_80640328->_2E0[lbl_80640328->_00D];
            for (i = 1; i <= lbl_80640328->_00D; i++) {
                if (aid == lbl_80640328->_2E0[i]) {
                    data[1] = i;
                    data[2] = aid;
                    break;
                }
            }
            break;
        case 3:
            data[0] = lbl_80640328->_1B4;
            data[1] = lbl_80640328->_1B4 >> 8 & 0xFF;
            break;
    }
    fn_80330B0C(type, aid, data, sizeof(data));
    lbl_80640328->_1F0 = OSGetTime();
}

// TODO Follows the time limits of the SYN packets, from the messages it prints; returns FALSE after an error.
BOOL fn_8032D160() {
    u64 elapsed;
    s32 i;

    if (lbl_80640328->_1A4 == 9 || lbl_80640328->_1A4 == 16 || lbl_80640328->_1A4 == 17) {
        elapsed = OSTicksToMilliseconds(OSGetTime() - getControl()->_1F0);
    } else {
        return TRUE;
    }
    switch (lbl_80640328->_1A4) {
        case 9:
            if (elapsed > 6000) {
                fn_8031CB34(DWC_MATCH_GT2, "[SYN] No ACK from server %d/%d.\n", lbl_80640328->_1B1, 5);
                if (fn_80322E74() == 5 && lbl_80640328->_1B1 >= 5) {
                    fn_8031CB34(DWC_MATCH_GT2, "Timeout: [SYN] Connection to server was shut down.\n");
                    if (!fn_8032B854(lbl_80640328->_0F8[0])) {
                        return FALSE;
                    }
                } else {
                    lbl_80640328->_1B1++;
                    fn_8032D05C(lbl_80640328->_2E0[0], 3);
                }
            }
            break;
        case 16:
            if (elapsed > 6000) {
                lbl_80640328->_1AF++;
                if (lbl_80640328->_1AF > 5) {
                    fn_8031CB34(DWC_MATCH_NN,
                                "Timeout: wait SYN-ACK (aidbitmap 0x%x). Restart matching.\n",
                                lbl_80640328->_1E0);
                    if (lbl_80640328->_015 == 0 || lbl_80640328->_015 == 1) {
                        closeConnections();
                        fn_8032CB70(1);
                    } else {
                        if (!fn_8032CEA4(lbl_80640328->_1E0)) {
                            return FALSE;
                        }
                        if (lbl_80640328->_00D != 0) {
                            lbl_80640328->_1AF = 0;
                            lbl_80640328->_1F0 = OSGetTime();
                        } else if (!fn_8032B4BC(lbl_80640328->_21C)) {
                            return FALSE;
                        }
                    }
                } else {
                    for (i = 1; i <= lbl_80640328->_00D; i++) {
                        if (!(lbl_80640328->_1E0 & 1 << lbl_80640328->_2E0[i])) {
                            fn_8032D05C(lbl_80640328->_2E0[i], 2);
                        }
                    }
                }
            }
            break;
        case 17:
            if (elapsed > lbl_80640328->_1B4) {
                fn_8032BB1C(4);
            }
            break;
    }
    return TRUE;
}

// Keeps the longest latency above 300 ms of the answers to the CANCEL SYN commands.
static inline void updateCancelTime() {
    OSTime now = OSGetTime();
    Unk8032708C *control = lbl_80640328;
    u64 latency = OSTicksToMilliseconds((u64)(now - control->_1F8)) / 2;

    if (latency > 300) {
        u64 wait = latency - 300;

        if (control->_1B6 < wait) {
            control->_1B6 = wait;
        }
    }
}

// TODO Handles a received CANCEL SYN command, from the message it prints; returns FALSE after an error.
BOOL fn_8032D420(s32 profileId, s32 command, s32 arg2) {
    s32 i;

    fn_8031CB34(DWC_MATCH_GT2, "Received CANCEL SYN %d command from %u.\n", command - 13, profileId);
    if (fn_80322E74() != 6) {
        fn_8031CB34(DWC_MATCH_GT2, "Ignore delayed CANCEL SYN.\n");
        return TRUE;
    }
    switch (command) {
        case 13:
            if (lbl_80640328->_1A4 != 8) {
                lbl_80640328->_1A4 = 8;
                lbl_80640328->_21C = arg2;
                closeConnectionOf(arg2);
            }
            if (!sendCancelSyn(1, profileId)) {
                return FALSE;
            }
            break;
        case 14:
            if (lbl_80640328->_1A4 == 14) {
                u8 aid;

                updateCancelTime();
                aid = findAid(profileId);
                if (aid != 0xFF) {
                    lbl_80640328->_1E4 |= 1 << aid;
                }
                if ((lbl_80640328->_300 & ~1) == lbl_80640328->_1E4) {
                    for (i = 1; i <= lbl_80640328->_00D; i++) {
                        if (!sendCancelSyn(2, lbl_80640328->_0F8[i])) {
                            return FALSE;
                        }
                    }
                    lbl_80640328->_1A4 = 15;
                    fn_8031CB34(DWC_MATCH_GT2, "Wait max latency %d msec.\n", lbl_80640328->_1B6);
                }
            } else if (!sendCancelSyn(2, profileId)) {
                return FALSE;
            }
            break;
        case 15:
            if (lbl_80640328->_1A4 == 8) {
                fn_8032CB70(2);
            }
            break;
    }
    return TRUE;
}

// TODO Follows the time limits of the CANCEL SYN commands, from the messages it prints.
s32 fn_8032D888() {
    u64 elapsed;
    s32 i;

    if (lbl_80640328->_1A4 == 8 || lbl_80640328->_1A4 == 14 || lbl_80640328->_1A4 == 15) {
        elapsed = OSTicksToMilliseconds(OSGetTime() - getControl()->_1F8);
    } else {
        return TRUE;
    }
    switch (lbl_80640328->_1A4) {
        case 8:
            if (elapsed > 6000 && !sendCancelSyn(1, lbl_80640328->_0F8[0])) {
                return FALSE;
            }
            break;
        case 14:
            if (elapsed > 6000) {
                lbl_80640328->_1B0++;
                if (lbl_80640328->_1B0 > 5) {
                    fn_8031CB34(DWC_MATCH_NN, "Timeout: wait cancel SYN-ACK (aidbitmap 0x%x).\n", lbl_80640328->_1E4);
                    if (!fn_8032CEA4(lbl_80640328->_1E4)) {
                        return FALSE;
                    }
                    if (lbl_80640328->_00D != 0) {
                        lbl_80640328->_1B0 = 0;
                        lbl_80640328->_1F8 = OSGetTime();
                    } else {
                        fn_8032CB70(2);
                    }
                } else {
                    for (i = 1; i <= lbl_80640328->_00D; i++) {
                        if (!(lbl_80640328->_1E4 & 1 << lbl_80640328->_2E0[i]) &&
                            !sendCancelSyn(0, lbl_80640328->_0F8[i])) {
                            return FALSE;
                        }
                    }
                }
            }
            break;
        case 15:
            if (elapsed > lbl_80640328->_1B6) {
                fn_8032CB70(2);
            }
            break;
    }
    return TRUE;
}

// Returns the time in ms since the last poll of the option of fn_8032488C.
static inline s64 getPollTime() {
    OSTime now = OSGetTime();

    return OSTicksToMilliseconds(now - lbl_80640324->_18);
}

// TODO Follows option 0 of fn_8032488C, with which a matching may end with fewer clients ("[OPT_MIN_COMP]").
void fn_8032DBAC() {
    OSTime now;
    s32 i;

    if (lbl_80640324 == NULL || lbl_80640324->_00 == 0 || lbl_80640328->_015 == 2 || lbl_80640328->_015 == 3) {
        return;
    }
    if (lbl_80640328->_1A4 == 19) {
        u32 mask = getClientMask();

        if (lbl_80640324->_08 == mask) {
            if (lbl_80640324->_0C == mask) {
                fn_8031CB34(DWC_MATCH_GT2, "[OPT_MIN_COMP] Timeout occured in all hosts.\n");
                lbl_80640328->_016 = lbl_80640328->_00D;
                lbl_80640328->_1A8 = lbl_80640328->_00D - 1;
                fn_8032BB1C(0);
            } else {
                fn_8031CB34(DWC_MATCH_GT2, "[OPT_MIN_COMP] Some clients is in time.\n");
                now = OSGetTime();
                lbl_80640324->_18 = now;
                lbl_80640324->_08 = 0;
                if (lbl_80640328->_015 == 0) {
                    lbl_80640328->_1A4 = 3;
                    lbl_80640328->_0E8 = 2;
                    now = OSGetTime();
                    lbl_80640328->_0F0 = now;
                } else {
                    lbl_80640328->_1A4 = 4;
                    fn_8032AFF4(1, 0, 0);
                }
            }
        } else if (getPollTime() >= lbl_80640324->_02 * 6000u) {
            fn_8031CB34(DWC_DEBUG, "[OPT_MIN_COMP] Timeout: wait poll-ACK %d/%d.\n", lbl_80640324->_02 - 1, 5);
            if (lbl_80640324->_02 > 5) {
                fn_8031CB34(DWC_DEBUG,
                            "[OPT_MIN_COMP] Timeout: aidbitmap 0x%x. Restart matching.\n",
                            lbl_80640324->_08);
                resetOption();
                closeConnections();
                fn_8032CB70(1);
            } else {
                for (i = 1; i <= lbl_80640328->_00D; i++) {
                    if (!(lbl_80640324->_08 & 1 << lbl_80640328->_2E0[i])) {
                        if (reportResult(fn_80328944(17,
                                                     lbl_80640328->_0F8[i],
                                                     lbl_80640328->_024[i],
                                                     lbl_80640328->_0A4[i],
                                                     NULL,
                                                     0))) {
                            return;
                        }
                    }
                }
                lbl_80640324->_02++;
            }
        }
    } else if ((lbl_80640328->_1A4 == 3 || lbl_80640328->_1A4 == 4) && lbl_80640328->_00D >= lbl_80640324->_01 - 1) {
        if ((lbl_80640324->_02 == 0 && getWaitTime() >= lbl_80640324->_04) ||
            (lbl_80640324->_02 != 0 && getPollTime() >= lbl_80640324->_04 / 4)) {
            if (lbl_80640328->_214 != 0 && reportResult(cancelReservation(lbl_80640328->_214))) {
                return;
            }
            lbl_80640328->_1A4 = 19;
            fn_8031CB34(DWC_MATCH_GT2, "[OPT_MIN_COMP] Poll timeout (my time is %lu).\n", getWaitTime());
            for (i = 1; i <= lbl_80640328->_00D; i++) {
                if (reportResult(fn_80328944(17,
                                             lbl_80640328->_0F8[i],
                                             lbl_80640328->_024[i],
                                             lbl_80640328->_0A4[i],
                                             NULL,
                                             0))) {
                    return;
                }
            }
            now = OSGetTime();
            lbl_80640324->_18 = now;
            lbl_80640324->_02 = 1;
        }
    }
}

// TODO Closes the matching after an error of the buddy server ("Match, GP error"); returns it.
s32 fn_8032E290(s32 result) {
    s32 error;
    s32 code;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Match, GP error %d\n", result);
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
    fn_80326F00(error, code - 81000);
    return result;
}

// TODO Closes the matching after an error of the server list ("Match, SB error"); returns it.
s32 fn_8032E498(s32 result) {
    s32 error;
    s32 code;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Match, SB error %d\n", result);
    switch (result) {
        case 1:
            error = 6;
            code = -50;
            break;
        case 2:
            error = 6;
            code = -30;
            break;
        case 3:
            error = 6;
            code = -20;
            break;
        case 4:
            error = 6;
            code = -40;
            break;
        case 5:
            error = 9;
            code = -1;
            break;
        case 6:
            error = 9;
            code = -2;
            break;
    }
    fn_80326F00(error, code - 85000);
    return result;
}

// TODO Closes what runs after an error of QR2 ("Match, QR2 error"); returns it.
s32 fn_8032E6C4(s32 result) {
    s32 error;
    s32 code;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Match, QR2 error %d\n", result);
    switch (result) {
        case 1:
            error = 6;
            code = -50;
            break;
        case 2:
            error = 6;
            code = -60;
            break;
        case 3:
            error = 6;
            code = -30;
            break;
        case 4:
            error = 6;
            code = -80;
            break;
        case 5:
            error = 6;
            code = -20;
            break;
    }
    switch (fn_80322E74()) {
        case 2:  fn_803211D0(error, code - 64000); break;
        case 4:  fn_8031F7F0(error, code - 74000); break;
        case 5:  fn_80326F00(error, code - 84000); break;
        default: fn_8031C580(error, code - 94000); break;
    }
    return result;
}

// TODO Closes the matching after an error of the NAT negotiation ("Match, NN error"); returns it.
s32 fn_8032E940(s32 result) {
    s32 error;
    s32 code;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Match, NN error %d\n", result);
    switch (result) {
        case 1:
            error = 9;
            code = -1;
            break;
        case 2:
            error = 6;
            code = -50;
            break;
        case 3:
            error = 6;
            code = -30;
            break;
        default: break;
    }
    fn_80326F00(error, code - 86000);
    return result;
}

// TODO Closes the matching after a bad result of the NAT negotiation ("Match, NN result"); returns it.
s32 fn_8032EB38(s32 result) {
    s32 error;
    s32 code;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_WARN, "Match, NN result %d\n", result);
    switch (result) {
        case 1: return 1;
        case 2: return 2;
        case 3:
            fn_8031CB34(DWC_WARN, "NN Ping Timeout\n");
            error = 6;
            code = -70;
            break;
        default:
            error = 6;
            code = -9;
            break;
    }
    if (error != 0) {
        fn_80326F00(error, code - 86000);
    }
    return result;
}

// TODO Closes the matching after an error of GT2 ("Match, GT2 error"); returns it.
s32 fn_8032ED48(s32 result) {
    s32 error;
    s32 code;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Match, GT2 error %d\n", result);
    switch (result) {
        case 1:
            error = 9;
            code = -1;
            break;
        case UNK_8034D060_REFUSED:
        case UNK_8034D060_EXISTS:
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
    if (error != 0) {
        fn_80326F00(error, code - 87000);
    }
    return result;
}

// Tells whether a server has the keys of this matching.
static inline BOOL isMatchingServer(Unk8035D660 *server) {
    if (fn_8035D660(server, "numplayers", -1) == -1) {
        return FALSE;
    }
    if (fn_8035D660(server, "maxplayers", -1) == -1) {
        return FALSE;
    }
    if (fn_8035D660(server, "dwc_mtype", -1) == -1) {
        return FALSE;
    }
    if (fn_8035D660(server, "dwc_mresv", -1) == -1 && fn_8035D660(server, "dwc_mresv", 0) == 0) {
        return FALSE;
    }
    if (fn_8035D660(server, "dwc_mver", -1) == -1) {
        return FALSE;
    }
    return fn_8035D660(server, "dwc_pid", 0);
}

// Sets the time at which fn_803254A8 stops waiting for the list of the servers.
static inline void setSearchLimit() {
    lbl_80640328->_178 = OSGetTime() + OSMillisecondsToTicks((u64)30000);
}

// Searches the servers again after a while.
static inline void searchLater() {
    OSTime now;

    lbl_80640328->_0E8 = 2;
    now = OSGetTime();
    lbl_80640328->_0F0 = now;
}

// TODO SBCallback, from the message it prints: goes on when the list of the servers is complete.
void fn_8032EF68(Unk8035E8B0 *browser, Unk8035E3B8Event event, Unk8035D660 *server, void *param) {
    s32 i;

    fn_8031CB34(DWC_MATCH_NN, "SBCallback : reason %d (state = %d)\n", event, lbl_80640328->_1A4);
    switch (event) {
        case UNK_8035E3B8_ERROR: break;
        case UNK_8035E3B8_ADDED:
            fn_8032F5D0(server);
            setSearchLimit();
            break;
        case UNK_8035E3B8_END:
            lbl_80640328->_178 = 0;
            for (i = 0; i < fn_8035E8B8(browser); i++) {
                server = fn_8035E8B0(browser, i);
                if (!isMatchingServer(server)) {
                    fn_8035E7B4(browser, server);
                    fn_8031CB34(DWC_SB_UPDATE, "Deleted server [%d].\n", i);
                    i--;
                }
            }
            switch (lbl_80640328->_1A4) {
                case 2:
                    for (i = 0; i < fn_8035E8B8(browser); i++) {
                        server = fn_8035E8B0(browser, i);
                        if (getControl()->_01C != 0 && getControl()->_01C == fn_8035D824(server) &&
                            getControl()->_01A != 0 && getControl()->_01A == fn_8035D82C(server)) {
                            break;
                        }
                    }
                    if (i < fn_8035E8B8(browser)) {
                        lbl_80640328->_1A4 = 3;
                        lbl_80640328->_214 = 0;
                        if (fn_8032E498(fn_80328240(lbl_80640328->_214))) {
                            return;
                        }
                    } else {
                        searchLater();
                    }
                    break;
                case 3:
                    fn_8032F848(TRUE);
                    fn_8032FA30();
                    if (fn_8035E8B8(browser) != 0) {
                        if (reportResult(fn_8032AE08(0, 0))) {
                            return;
                        }
                        lbl_80640328->_1A4 = 4;
                        lbl_80640328->_0E8 = 0;
                    } else {
                        searchLater();
                    }
                    break;
                case 5:
                    fn_8031CB34(DWC_DEBUG, "searchIP: %x, searchPort: %d\n", lbl_80640328->_1BC, lbl_80640328->_1B8);
                    while (fn_8035E8B8(browser) != 0) {
                        server = fn_8035E8B0(browser, 0);
                        if (fn_8035D824(server) == getControl()->_1BC && fn_8035D82C(server) == getControl()->_1B8) {
                            break;
                        }
                        fn_8035E7B4(browser, server);
                    }
                    if (fn_8035E8B8(browser) != 0) {
                        s32 profileId = fn_8035D660(fn_8035E8B0(browser, 0), "dwc_pid", 0);

                        if (lbl_80640328->_015 == 1 && profileId == lbl_80640328->_0F8[0]) {
                            if (fn_8032F848(FALSE)) {
                                if (lbl_80640328->_00D != 0 && reportResult(leaveClients())) {
                                    return;
                                }
                            } else {
                                if (reportResult(cancelReservation(lbl_80640328->_0F8[0]))) {
                                    return;
                                }
                                lbl_80640328->_1A4 = 4;
                                if (reportResult(fn_8032AFF4(0, 0, lbl_80640328->_0F8[0]))) {
                                    return;
                                }
                                break;
                            }
                        }
                        lbl_80640328->_1A4 = 6;
                        if (fn_8032E940(fn_8032854C(0, 0, fn_8035E8B0(browser, 0)))) {
                            return;
                        }
                    } else {
                        searchLater();
                    }
                    break;
                case 4:
                default: setSearchLimit(); break;
            }
            break;
    }
}

// TODO Prints the addresses and the keys of a server.
void fn_8032F5D0(Unk8035D660 *server) {
    s32 i;

    fn_8031CB34(DWC_SB_UPDATE, "SBServerGetPrivateAddress     = %s\n", fn_8035D848(server));
    fn_8031CB34(DWC_SB_UPDATE, "SBServerGetPrivateInetAddress = %x\n", fn_8035D874(server));
    fn_8031CB34(DWC_SB_UPDATE, "SBServerGetPrivateQueryPort   = %d\n", fn_8035D87C(server));
    fn_8031CB34(DWC_SB_UPDATE, "SBServerGetPublicAddress      = %s\n", fn_8035D7F8(server));
    fn_8031CB34(DWC_SB_UPDATE, "SBServerGetPublicInetAddres   = %x\n", fn_8035D824(server));
    fn_8031CB34(DWC_SB_UPDATE, "SBServerGetPublicQueryPort    = %d\n", fn_8035D82C(server));
    fn_8031CB34(DWC_SB_UPDATE, "SBServerHasPrivateAddress     = %d\n", fn_8035D83C(server));
    fn_8031CB34(DWC_SB_UPDATE, "numplayers  = %d\n", fn_8035D660(server, "numplayers", -1));
    fn_8031CB34(DWC_SB_UPDATE, "maxplayers  = %d\n", fn_8035D660(server, "maxplayers", -1));
    fn_8031CB34(DWC_SB_UPDATE, "%s     = %u\n", "dwc_pid", fn_8035D660(server, "dwc_pid", 0));
    fn_8031CB34(DWC_SB_UPDATE, "%s   = %u\n", "dwc_mresv", fn_8035D660(server, "dwc_mresv", -1));
    fn_8031CB34(DWC_SB_UPDATE, "%s   = %d\n", "dwc_mtype", fn_8035D660(server, "dwc_mtype", -1));
    fn_8031CB34(DWC_SB_UPDATE, "%s   = %d\n", "dwc_mver", fn_8035D660(server, "dwc_mver", -1));
    for (i = 0; i < KEY_COUNT; i++) {
        if (lbl_8060FD88[i]._0 != 0) {
            if (lbl_8060FD88[i]._1 != 0) {
                fn_8031CB34(DWC_SB_UPDATE,
                            "%s  = %s\n",
                            lbl_8060FD88[i]._4,
                            fn_8035D604(server, lbl_8060FD88[i]._4, "NONE"));
            } else {
                fn_8031CB34(DWC_SB_UPDATE,
                            "%s  = %d\n",
                            lbl_8060FD88[i]._4,
                            fn_8035D660(server, lbl_8060FD88[i]._4, -1));
            }
        }
    }
}

#define EVAL_LIMIT 0x7FFFFF

// Sets the key "dwc_eval" of a server from the callback _488, or deletes it when the value is not above 0.
static inline void evaluateServer(Unk8035D660 *server, s32 *idx, BOOL *isDeleted) {
    if (lbl_80640328->_488 != NULL) {
        s32 value = lbl_80640328->_488(*idx, lbl_80640328->_48C);

        if (value > 0) {
            if (value > EVAL_LIMIT) {
                value = EVAL_LIMIT;
            }
            fn_8035D594(server, "dwc_eval", value << 8 | fn_8031F02C(0x100));
        } else {
            fn_8035E7B4(lbl_80640328->_0E4, server);
            fn_8031CB34(DWC_SB_UPDATE, "Deleted server [%d] (eval point is %d).\n", *idx, value);
            *isDeleted = TRUE;
            (*idx)--;
        }
    } else {
        fn_8035D594(server, "dwc_eval", fn_8031F02C(0x80));
    }
}

// TODO Sets the key "dwc_eval" of each server from the callback _488; returns FALSE when no server stays.
BOOL fn_8032F848(BOOL isSorted) {
    BOOL isDeleted = FALSE;
    s32 i;
    Unk8035D660 *server;

    for (i = 0; i < fn_8035E8B8(lbl_80640328->_0E4); i++) {
        server = fn_8035E8B0(lbl_80640328->_0E4, i);
        if (lbl_80640328->_015 == 0) {
            s32 profileId = fn_8035D660(server, "dwc_pid", 0);
            BOOL isKnown = FALSE;
            s32 j;

            for (j = 1; j <= lbl_80640328->_00D; j++) {
                if (profileId == lbl_80640328->_0F8[j]) {
                    fn_8035E7B4(lbl_80640328->_0E4, server);
                    isKnown = TRUE;
                    i--;
                    break;
                }
            }
            if (isKnown) {
                continue;
            }
        }
        evaluateServer(server, &i, &isDeleted);
    }
    if (isSorted && fn_8035E8B8(lbl_80640328->_0E4) != 0) {
        fn_8035E8C0(lbl_80640328->_0E4, FALSE, "dwc_eval", UNK_8035ED94_INTEGER);
    }
    if (isDeleted && fn_8035E8B8(lbl_80640328->_0E4) == 0) {
        return FALSE;
    }
    return TRUE;
}

// TODO Draws a server by its place in the list and puts it first ("Server[%d] is selected").
void fn_8032FA30() {
    static const s32 weights[SERVER_LIMIT] = {3, 3, 2, 2, 1, 1};
    s32 thresholds[SERVER_LIMIT];
    u32 number;
    s32 highestValue = 0;
    s32 weightSum = 0;
    s32 i;

    if (fn_8035E8B8(lbl_80640328->_0E4) <= 1) {
        return;
    }
    for (i = 0; i < fn_8035E8B8(lbl_80640328->_0E4); i++) {
        s32 value = fn_8035D660(fn_8035E8B0(lbl_80640328->_0E4, i), "dwc_eval", -1);

        if (value > highestValue) {
            highestValue = value;
        }
        weightSum += weights[i];
    }
    number = fn_8031F02C(100);
    for (i = 0; i < fn_8035E8B8(lbl_80640328->_0E4); i++) {
        if (i == fn_8035E8B8(lbl_80640328->_0E4) - 1) {
            thresholds[i] = 100;
            break;
        }
        thresholds[i] = weights[i] * 100 / weightSum + (i > 0 ? thresholds[i - 1] : 0);
        if (number < thresholds[i]) {
            break;
        }
    }
    fn_8031CB34(DWC_MATCH_NN, "Server[%d] is selected (%d/100: rand %d)\n", i, thresholds[i], number);
    if (highestValue < 0x7FFFFFFF) {
        highestValue++;
    }
    fn_8035D594(fn_8035E8B0(lbl_80640328->_0E4, i), "dwc_eval", highestValue);
    fn_8035E8C0(lbl_80640328->_0E4, FALSE, "dwc_eval", UNK_8035ED94_INTEGER);
}

// TODO QR2 callback for the value of a server key ("Received ServerKeyReq").
void fn_8032FBE8(s32 keyId, Unk8034E714 *arg1, void *) {
    switch (keyId) {
        case 8:
            fn_8034E714(arg1, lbl_80640328->_014);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_014);
            break;
        case 10:
            fn_8034E714(arg1, lbl_80640328->_016);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_016);
            break;
        case 50:
            fn_8034E714(arg1, lbl_80640328->_210);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_210);
            break;
        case 51:
            fn_8034E714(arg1, lbl_80640328->_015);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_015);
            break;
        case 52:
            fn_8034E714(arg1, lbl_80640328->_020);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_020);
            break;
        case 53:
            fn_8034E714(arg1, SB_COMMAND_VERSION);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, SB_COMMAND_VERSION);
            break;
        case 54:
            fn_8034E714(arg1, 1);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, 1);
            break;
        default:
            keyId -= 100;
            if (keyId >= 0 && keyId < KEY_COUNT && lbl_8060FD88[keyId]._0 != 0) {
                if (lbl_8060FD88[keyId]._1 != 0) {
                    fn_8034E7B4(arg1, static_cast<const char *>(lbl_8060FD88[keyId]._8));
                } else {
                    fn_8034E714(arg1, *static_cast<const s32 *>(lbl_8060FD88[keyId]._8));
                }
            }
            break;
    }
}

// TODO QR2 callback that fn_80324B90 sets.
void fn_8032FE1C(s32, s32, Unk8034E714 *, void *) {}

// TODO QR2 callback that fn_80324B90 sets.
void fn_8032FE20(s32, s32, Unk8034E714 *, void *) {}

// TODO QR2 callback for the list of the keys ("Received KeyListReq").
void fn_8032FE24(Unk8034EEB4Type keyType, Unk8034E6D4 *keys, void *) {
    s32 i;

    switch (keyType) {
        case UNK_8034EEB4_SERVER:
            fn_8034E6D4(keys, 8);
            fn_8034E6D4(keys, 10);
            fn_8034E6D4(keys, 50);
            fn_8034E6D4(keys, 51);
            fn_8034E6D4(keys, 52);
            fn_8034E6D4(keys, 53);
            fn_8034E6D4(keys, 54);
            for (i = 0; i < KEY_COUNT; i++) {
                if (lbl_8060FD88[i]._0 != 0) {
                    fn_8034E6D4(keys, lbl_8060FD88[i]._0);
                }
            }
            break;
        case UNK_8034EEB4_INDEXED_1: break;
        case UNK_8034EEB4_INDEXED_2: break;
    }
    fn_8031CB34(DWC_QR2_REQ, "QR2, Received KeyListReq : keytype %d\n", keyType);
}

// TODO QR2 callback that fn_80324B90 sets.
s32 fn_8032FF14(Unk8034EEB4Type, void *) {
    return 0;
}

// TODO QR2 error callback, from the message it prints.
void fn_8032FF1C(s32 error, const char *message, void *) {
    fn_8031CB34(DWC_ERROR, "QR2 Failed query addition to master server %d\n", error);
    fn_8031CB34(DWC_ERROR, "%s\n", message);
    fn_8032E6C4(error);
}

// TODO QR2 callback; keeps the address and port that it prints.
void fn_8032FF84(u32 address, u16 port, void *) {
    fn_8031CB34(DWC_MATCH_NN, "Got my query IP %08x & port %d.\n", address, port);
    lbl_80640328->_01C = address;
    lbl_80640328->_01A = port;
}

// TODO QR2 callback for an NN request with its cookie ("Got NN request").
void fn_8032FFE4(s32 cookie, void *) {
    fn_8031CB34(DWC_MATCH_NN, "Got NN request, cookie = %x.\n", cookie);
    if (lbl_80640328->_1A4 == 1) {
        lbl_80640328->_1A4 = 6;
    } else if (lbl_80640328->_1A4 != 6 && lbl_80640328->_1A4 != 11) {
        fn_8031CB34(DWC_MATCH_NN, "But already canceled reservation.\n");
        return;
    }
    if (cookie == lbl_80640328->_184) {
        lbl_80640328->_180++;
    } else {
        lbl_80640328->_180 = 0;
        lbl_80640328->_184 = cookie;
    }
    lbl_80640328->_188 = 0;
    if (fn_8032E940(fn_8032854C(1, cookie, NULL)) == 0) {
        lbl_80640328->_3E0._00 = 0xFF;
    }
}

// TODO QR2 callback for a message with commands of the matching ("<SB> RECV-0x%02x").
void fn_803300D0(char *message, s32 length, void *) {
    Unk80328B6C packet;
    s32 position = 0;

    if (fn_80322E74() != 5 && (fn_80322E74() != 6 || (lbl_80640328->_015 != 2 && lbl_80640328->_015 != 3))) {
        fn_8031CB34(DWC_DEBUG, "Ignore delayed SB matching command.\n");
        return;
    }
    // BUG: each turn reads the first command again.
    for (; position + (s32)offsetof(Unk80328B6C, _14) <= length; position += packet._09 + offsetof(Unk80328B6C, _14)) {
        memcpy(&packet, message, offsetof(Unk80328B6C, _14));
        packet._04 = swap32(packet._04);
        packet._0A = swap16(packet._0A);
        packet._10 = swap32(packet._10);
        if (strncmp(packet._00, "SBCM", 4) != 0) {
            fn_8031CB34(DWC_WARN, "Got undefined SBcommand.\n");
            return;
        }
        if (packet._04 != SB_COMMAND_VERSION) {
            fn_8031CB34(DWC_WARN, "Got different version SBcommand.\n");
            return;
        }
        memcpy(packet._14, message + offsetof(Unk80328B6C, _14), packet._09);
        fn_8031CB34(DWC_MATCH_NN,
                    "<SB> RECV-0x%02x <- [%08x:%d] [pid=%u]\n",
                    packet._08,
                    packet._0C,
                    packet._0A,
                    packet._10);
        if (!fn_80328D70(packet._08, packet._10, packet._0C, packet._0A, packet._14, packet._09 >> 2)) {
            return;
        }
    }
}

// TODO Prints the state of the NN ("NN, Got state update").
void fn_80330288(s32 state, void *) {
    fn_8031CB34(DWC_MATCH_NN, "NN, Got state update: %d\n", state);
}

// Connects to the client at an index with GT2.
static inline Unk8034D060Result connectToClient(s32 idx) {
    char number[12];

    snprintf(number, sizeof(number), "%u", lbl_80640328->_210);
    return fn_80349A94(*getControl()->_004,
                       NULL,
                       fn_8034DB4C(getControl()->_220[idx], getControl()->_2A0[idx], NULL),
                       number,
                       -1,
                       5000,
                       getControl()->_008,
                       FALSE);
}

// Counts a failure of the NAT negotiation; returns FALSE after closing the matching, when there were too many.
static inline BOOL countFailure() {
    if (lbl_80640328->_015 != 3) {
        lbl_80640328->_181++;
        fn_8031CB34(DWC_MATCH_NN, "NN failure %d/%d.\n", lbl_80640328->_181, 5);
    }
    if (lbl_80640328->_015 == 3 || lbl_80640328->_181 >= 5) {
        fn_80326F00(6, -86420);
        return FALSE;
    }
    return TRUE;
}

// Stores the address of a client.
static inline void setClientAddress(u32 idx, const SOSockAddrIn *address) {
    lbl_80640328->_220[idx] = address->addr.addr;
    getControl()->_2A0[idx] = SONtoHs(address->port);
}

// TODO Callback for the end of a NAT negotiation, from the messages it prints; the parameter is the peer.
void fn_803302A0(s32 result, s32 socket, SOSockAddrIn *address, void *param) {
    s32 idx;
    Unk803302A0 *peer = static_cast<Unk803302A0 *>(param);

    fn_8031CB34(DWC_MATCH_NN, "NN, Complete NAT Negotiation. result : %d\n", result);
    if (peer != NULL) {
        fn_8031CB34(DWC_MATCH_NN, "NN cookie = %x.\n", peer->_8);
    }
    if ((lbl_80640328->_1A4 != 6 && lbl_80640328->_1A4 != 11) || peer == NULL) {
        fn_8031CB34(DWC_DEBUG, "Ignore delayed NN after cancel.\n");
        return;
    }
    if (result == 0) {
        if (address != NULL) {
            fn_8031CB34(DWC_MATCH_NN,
                        "NN, remote address : %s\n",
                        fn_8034DB4C(address->addr.addr, SONtoHs(address->port), NULL));
        }
        peer->_8 = 0;
        lbl_80640328->_014++;
        idx = lbl_80640328->_014;
        if (peer->_0 != 0) {
            Unk8034D060Result connectResult;

            lbl_80640328->_220[idx] = address->addr.addr;
            getControl()->_2A0[idx] = SONtoHs(address->port);
            fn_8031CB34(DWC_MATCH_NN, "NN child finished Nat Negotiation.\n");
            lbl_80640328->_180 = 0;
            lbl_80640328->_184 = 0;
            lbl_80640328->_188 = 0;
            if (lbl_80640328->_1A4 == 11) {
                lbl_80640328->_1A4 = 12;
            } else {
                lbl_80640328->_1A4 = 7;
            }
            lbl_80640328->_00C = 0;
            fn_8031CB34(DWC_MATCH_GT2,
                        "gt2Connect() to pidList[%d] (%s)\n",
                        idx,
                        fn_8034DB4C(lbl_80640328->_220[idx], lbl_80640328->_2A0[idx], NULL));
            connectResult = connectToClient(idx);
            if (connectResult == UNK_8034D060_OUT_OF_MEMORY) {
                fn_8032ED48(connectResult);
            } else if (connectResult != UNK_8034D060_SUCCESS) {
                if (!fn_8032B4BC(lbl_80640328->_0F8[idx])) {
                    return;
                }
            }
        } else {
            OSTime now;

            fn_8031CB34(DWC_MATCH_NN, "NN parent finished Nat Negotiation.\n");
            if (address != NULL) {
                setClientAddress(idx - 1, address);
            }
            now = OSGetTime();
            lbl_80640328->_190 = now;
            lbl_80640328->_1A4 = 7;
        }
    } else {
        s32 nextStep;

        if (peer->_8 == 0) {
            fn_8031CB34(DWC_DEBUG, "Ignore delayed NN error after cancel.\n");
            return;
        }
        nextStep = fn_8032EB38(result);
        if (nextStep != 2 && nextStep != 1) {
            return;
        }
        if (peer->_0 == 0) {
            fn_8031CB34(DWC_MATCH_NN, "Failed %d/%d NN send.\n", peer->_1, 1);
            if (nextStep == 1 || (nextStep == 2 && peer->_1 >= 1)) {
                fn_8031CB34(DWC_MATCH_NN, "Abort NN.\n");
                peer->_8 = 0;
                if (countFailure()) {
                    if (!fn_8032B854(lbl_80640328->_0F8[lbl_80640328->_00D])) {
                        return;
                    }
                }
            } else {
                peer->_1++;
                if (fn_8032E940(startNegotiation(peer))) {
                    return;
                }
            }
        } else {
            OSTime now;

            fn_8031CB34(DWC_MATCH_NN, "Failed %d/%d NN recv.\n", lbl_80640328->_180, 1);
            now = OSGetTime();
            lbl_80640328->_188 = now;
            if (nextStep == 1 || (nextStep == 2 && lbl_80640328->_180 >= 1)) {
                fn_8031CB34(DWC_MATCH_NN, "Abort NN.\n");
                peer->_8 = 0;
                if (lbl_80640328->_015 == 3 || lbl_80640328->_015 == 2 || countFailure()) {
                    lbl_80640328->_180 = 0;
                    lbl_80640328->_184 = 0;
                    lbl_80640328->_188 = 0;
                    if (!fn_8032B4BC(lbl_80640328->_0F8[lbl_80640328->_00D + 1])) {
                        return;
                    }
                }
            }
        }
    }
}

} // extern "C"
