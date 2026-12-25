#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <cstring>
#include <revolution/os.h>

extern "C" {

Unk80320E98 *lbl_80640310;

// TODO Sets up lbl_80640310, the state of the login ("Login Init").
void fn_80320E98(Unk80320E98 *control,
                 Unk80333578 *loginIds,
                 Unk8033DB54 **arg2,
                 s32 arg3,
                 u32 gameCode,
                 const u16 *arg5,
                 Unk80322260Callback callback,
                 void *param) {
    fn_8031CB34(DWC_LOGIN, "Login Init\n");
    lbl_80640310 = control;
    memset(control, 0, sizeof(Unk80320E98));
    lbl_80640310->_00 = arg2;
    lbl_80640310->_04 = 0;
    lbl_80640310->_08 = arg3;
    lbl_80640310->_0C = gameCode;
    lbl_80640310->_10 = arg5;
    lbl_80640310->_14 = callback;
    lbl_80640310->_18 = param;
    lbl_80640310->_1C = loginIds;
    fn_8031CB34(DWC_LOGIN, "******************************************\n");
    fn_8031CB34(DWC_LOGIN, "  pseudo    UserID   : %016llx\n", fn_80332B0C(&loginIds->_04));
    fn_8031CB34(DWC_LOGIN, "  pseudo    PlayerID : %08x\n", fn_80332B1C(&loginIds->_04));
    fn_8031CB34(DWC_LOGIN, "  authentic UserID   : %016llx\n", fn_80332B0C(&loginIds->_10));
    fn_8031CB34(DWC_LOGIN, "  authentic PlayerID : %08x\n", fn_80332B1C(&loginIds->_10));
    fn_8031CB34(DWC_LOGIN, "******************************************\n");
}

static inline void connectToBuddyServer(s32 state) {
    OSTime time = OSGetTime();

    lbl_80640310->_38 = time;
    lbl_80640310->_30 = TRUE;
    if (fn_80321288(
            fn_8033CEE4(lbl_80640310->_00, lbl_80640310->_04C, lbl_80640310->_14C, 1, FALSE, fn_8032139C, NULL)) == 0) {
        lbl_80640310->_04 = state;
    }
}

// TODO Starts the login of lbl_80640310 when fn_80321554 accepts it.
BOOL fn_80320FEC() {
    if (fn_80321554()) {
        lbl_80640310->_04 = 1;
        lbl_80640310->_30 = 0;
        return TRUE;
    }
    return FALSE;
}

// TODO Runs the login; it stops after 60 seconds without an answer.
void fn_80321038() {
    if (lbl_80640310 == NULL || fn_8031C56C()) {
        return;
    }
    switch (lbl_80640310->_04) {
        case 1: fn_80321720(); break;
        case 2:
        case 3:
        case 4:
            if (lbl_80640310->_00 != NULL && *lbl_80640310->_00 != NULL) {
                fn_8033CE38(lbl_80640310->_00);
            }
            if (lbl_80640310->_30) {
                OSTime time = OSGetTime();

                if (OSTicksToMilliseconds(time - lbl_80640310->_38) > 60000) {
                    fn_803211D0(6, -61070);
                    lbl_80640310->_30 = FALSE;
                }
            }
            break;
        case 0:
        case 5:
        default: fn_8031CB34(DWC_DEBUG, "Ignore invalid login state.\n"); break;
    }
}

// TODO Returns the ids that fn_80321BFC gives to the login.
Unk80333578 *fn_803211B4() {
    if (lbl_80640310 != NULL) {
        return lbl_80640310->_1C;
    }
    return NULL;
}

// TODO Stops the login with an error.
void fn_803211D0(s32 error, s32 code) {
    if (lbl_80640310 == NULL || error == 0) {
        return;
    }
    fn_8031C580(error, code);
    if (lbl_80640310->_14 != NULL) {
        lbl_80640310->_14(error, 0, lbl_80640310->_18);
    }
    if (lbl_80640310 != NULL) {
        lbl_80640310->_04 = 0;
        lbl_80640310->_30 = 0;
    }
}

// TODO Drops lbl_80640310, the state of the login.
void fn_80321254() {
    if (!fn_803349C8()) {
        fn_80334238();
    }
    lbl_80640310 = NULL;
}

// TODO Stops the login for an error of the buddy server; returns the error.
s32 fn_80321288(s32 error) {
    s32 type;
    s32 code;

    if (error == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Login, GP error %d\n", error);
    switch (error) {
        case UNK_8033FC68_OUT_OF_MEMORY:
            type = 9;
            code = -1;
            break;
        case UNK_8033FC68_2:
            type = 9;
            code = -2;
            break;
        case UNK_8033FC68_SOCKET_ERROR:
            type = 6;
            code = -10;
            break;
        case UNK_8033FC68_SERVER_ERROR:
            type = 6;
            code = -20;
            break;
    }
    fn_803211D0(type, code - 61000);
    return error;
}

// TODO Gets the result of the connection to the buddy server.
void fn_8032139C(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk8032139C *result = static_cast<Unk8032139C *>(arg1);

    fn_8031CB34(DWC_LOGIN, "Finished connecting to GP server, result = %d\n", result->_0);
    lbl_80640310->_30 = FALSE;
    if (result->_0 == 0) {
        if (lbl_80640310->_04 == 2) {
            if (lbl_80640310->_1C->_1C == result->_4) {
                fn_8031CB34(DWC_LOGIN, "  gs profile id is valid.\n");
                lbl_80640310->_04 = 5;
                if (fn_80321288(fn_8031FC50(1, "", NULL)) != 0) {
                    return;
                }
                lbl_80640310->_14(0, result->_4, lbl_80640310->_18);
                if (fn_80322E90() != 0 || fn_80324B90(result->_4) != 0) {
                    return;
                }
                return;
            } else {
                fn_8031CB34(DWC_LOGIN, "  gs profile id is invalid.\n");
                fn_803211D0(6, -60000);
            }
        } else if (lbl_80640310->_04 == 3) {
            if (fn_80321288(fn_8033D13C(arg0, result->_4, 0, FALSE, fn_8032196C, NULL)) != 0) {
                return;
            }
        }
    } else {
        fn_80321288(result->_0);
    }
}

// TODO Starts the authentication with the authentic id, or with a temporary one ("Start Remote Auth").
s32 fn_80321554() {
    u64 id;
    OSTime time;

    fn_8031CB34(DWC_LOGIN, "Start Remote Auth\n");
    if (fn_803331B8(lbl_80640310->_1C)) {
        fn_8031CB34(DWC_LOGIN, "  Hmm.. you already have authentic login id.\n");
        fn_80332CA8(&lbl_80640310->_1C->_10, lbl_80640310->_1C->_24, lbl_80640310->_24C);
        id = fn_80332B0C(&lbl_80640310->_1C->_10);
    } else {
        fn_8031CB34(DWC_LOGIN, "  Hmm.. you need to create authentic login id.\n");
        if (!fn_803331A0(&lbl_80640310->_40)) {
            fn_8031CB34(DWC_LOGIN, "    Hmm.. you are the first time to get authentic login id.");
            if (fn_80333150(&lbl_80640310->_1C->_04)) {
                fn_8031CB34(DWC_LOGIN, "- copy temp loginid from pseudo login id\n");
                lbl_80640310->_40 = lbl_80640310->_1C->_04;
            } else {
                fn_8031CB34(DWC_LOGIN, "- create temp loginid from console user id\n");
                fn_80333088(&lbl_80640310->_40);
            }
        } else {
            fn_8031CB34(DWC_LOGIN, "    Hmm.. you are NOT the first times to get authentic login id.\n");
            time = OSGetTime();
            fn_80332B44(&lbl_80640310->_40, (time * 0x5D588B656C078965LL + 0x269EC3) >> 32);
        }
        fn_80332CA8(&lbl_80640310->_40, lbl_80640310->_0C, lbl_80640310->_24C);
        id = 0;
    }
    return fn_8033408C(lbl_80640310->_10, &lbl_80640310->_24C[9], id, fn_8031C8EC, fn_8031C988);
}

// TODO Waits for the authentication, then connects to the buddy server.
void fn_80321720() {
    fn_80334340();
    if (fn_803349C8()) {
        if (fn_80334A04()) {
            fn_8031CB34(DWC_LOGIN, " *** Auth Done\n");
            fn_80334A28(lbl_80640310->_04C, lbl_80640310->_14C);
            if (fn_803331B8(lbl_80640310->_1C)) {
                fn_8031CB34(DWC_LOGIN, "Succeeded to remote authentication.\n");
                connectToBuddyServer(2);
            } else {
                fn_80332B24(&lbl_80640310->_40, fn_80334A74());
                fn_8031CB34(DWC_LOGIN, "Succeeded to remote authentication.\n");
                connectToBuddyServer(3);
            }
        } else {
            s32 error = fn_80334A1C();

            fn_8031CB34(DWC_LOGIN, " *** Auth Error [%d]\n", error);
            if (error <= -29000) {
                fn_803211D0(9, error);
            } else {
                fn_803211D0(2, error);
            }
        }
    }
}

// TODO Gets the own profile: sets its "lastname" to the temporary id, or makes that id the authentic one.
void fn_8032196C(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk80320A10 *info = static_cast<Unk80320A10 *>(arg1);

    if (info->_00 == 0) {
        if (lbl_80640310->_04 == 3) {
            if (info->_8E[0] == '\0') {
                char name[24];

                fn_8031CB34(DWC_LOGIN, "    login id is authenticated. set lastname field.\n");
                fn_80332CA8(&lbl_80640310->_1C->_04, lbl_80640310->_0C, name);
                if (fn_80321288(fn_8033D21C(arg0, UNK_80342440_LASTNAME, name)) != 0) {
                    return;
                }
                lbl_80640310->_04 = 4;
                if (fn_80321288(fn_8033D13C(arg0, info->_04, 0, FALSE, fn_8032196C, NULL)) != 0) {
                    return;
                }
                fn_8031CB34(DWC_LOGIN, "    call gpSetInfos\n");
            } else {
                fn_8031CB34(DWC_LOGIN, "    this login id is used by anybody.... retry.\n");
                fn_8033D010(arg0);
                fn_80321554();
                lbl_80640310->_04 = 1;
            }
        } else if (lbl_80640310->_04 == 4) {
            char name[24];

            fn_80332CA8(&lbl_80640310->_1C->_04, lbl_80640310->_0C, name);
            if (strcmp(info->_8E, name) == 0) {
                char temporaryName[24];

                fn_80332CA8(&lbl_80640310->_40, lbl_80640310->_0C, temporaryName);
                fn_8031CB34(DWC_LOGIN, "    Account is created : %s(%s) - %d.\n", temporaryName, name, info->_04);
                fn_803333E8(lbl_80640310->_1C, &lbl_80640310->_40, info->_04);
                fn_8033D010(arg0);
                fn_8031CB34(DWC_LOGIN, "Succeeded to remote authentication.\n");
                connectToBuddyServer(2);
            } else {
                fn_8031CB34(DWC_LOGIN,
                            "    Login but gpSetInfo failed... %s : %d retry gpGetInfo.\n",
                            info->_8E,
                            info->_04);
                if (fn_80321288(fn_8033D13C(arg0, info->_04, 0, FALSE, fn_8032196C, NULL)) != 0) {
                    return;
                }
            }
        }
    } else {
        fn_8031CB34(DWC_LOGIN, " ERROR: gpGetInfo. why??? : %d\n", info->_00);
    }
}

// TODO Tells whether the login is done.
BOOL fn_80321BD4() {
    if (lbl_80640310 != NULL && lbl_80640310->_04 == 5) {
        return TRUE;
    }
    return FALSE;
}

} // extern "C"
