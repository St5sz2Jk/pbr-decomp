#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cstdlib>
#include <cstring>
#include <revolution/os.h>

extern "C" {

Unk8031F4AC *lbl_80640308;
s32 lbl_8064030C;

// TODO Gives data in base64 to fn_8031FC50, as the locationString of its message.
s32 fn_8031F2E4(const void *data, u32 size) {
    char text[0x100];
    s32 length;

    if (lbl_80640308 == NULL || !fn_80321BD4()) {
        return FALSE;
    }
    length = fn_8031C124(static_cast<const u8 *>(data), size, text, sizeof(text) - 1);
    if (length == -1) {
        return FALSE;
    }
    text[length] = '\0';
    return fn_8031FC50(-1, NULL, text) == 0;
}

// TODO Returns FALSE while fn_8031F57C goes through the friend list.
BOOL fn_8031F37C() {
    if (lbl_80640308 != NULL && (lbl_80640308->_22 == 1 || lbl_80640308->_22 == 2)) {
        return FALSE;
    }
    return TRUE;
}

// TODO DWC_DeleteBuddyFriendData, from the messages it prints.
void fn_8031F3AC(Unk803331D0 *friendData) {
    s32 profileId;

    if (lbl_80640308 != NULL && fn_80321BD4() && fn_803211B4() != NULL &&
        (profileId = fn_803336FC(fn_803211B4(), friendData)) != 0 && profileId != -1 &&
        fn_8033D794(lbl_80640308->_04, profileId)) {
        fn_8033D80C(lbl_80640308->_04, profileId);
        fn_8031CB34(DWC_DEBUG, "DWC_DeleteBuddyFriendData : Deleted buddy.\n");
    } else {
        fn_8031CB34(DWC_DEBUG, "DWC_DeleteBuddyFriendData : Only clear data.\n");
    }
    memset(friendData, 0, sizeof(Unk803331D0));
}

// TODO Sets a callback of the friend list; fn_80320704 and fn_80320BFC call it with an index of the list.
BOOL fn_8031F484(Unk8031F484Callback callback, void *param) {
    if (lbl_80640308 == NULL) {
        return FALSE;
    }
    lbl_80640308->_48 = callback;
    lbl_80640308->_4C = param;
    return TRUE;
}

// TODO Sets up lbl_80640308, the state of the friend list.
void fn_8031F4AC(
    Unk8031F4AC *control, Unk8033DB54 **arg1, const u16 *ingamesn, Unk803331D0 *friendList, s32 friendCount) {
    lbl_80640308 = control;
    lbl_80640308->_00 = 0;
    lbl_80640308->_04 = arg1;
    lbl_80640308->_08 = 0;
    lbl_80640308->_10 = 0;
    lbl_80640308->_18 = friendCount;
    lbl_80640308->_1C = friendList;
    lbl_80640308->_20 = 0;
    lbl_80640308->_21 = 0;
    lbl_80640308->_22 = 0;
    lbl_80640308->_23 = 0;
    lbl_80640308->_24 = 0;
    lbl_80640308->_28 = 0;
    lbl_80640308->_2C = ingamesn;
    lbl_80640308->_30 = NULL;
    lbl_80640308->_34 = NULL;
    lbl_80640308->_38 = NULL;
    lbl_80640308->_3C = NULL;
    lbl_80640308->_40 = NULL;
    lbl_80640308->_44 = NULL;
    lbl_80640308->_48 = NULL;
    lbl_80640308->_4C = NULL;
    lbl_80640308->_50 = NULL;
    lbl_80640308->_54 = NULL;
    lbl_80640308->_58 = 0;
    lbl_80640308->_5C = 0;
}

// TODO Updates the friend list every 300 ms and calls the update callback of fn_803223C4 once both parts are done.
void fn_8031F57C() {
    if (lbl_80640308 == NULL || lbl_80640308->_1C == NULL || fn_8031C56C()) {
        return;
    }
    if ((lbl_80640308->_24 != 0 || fn_8035858C()) && !fn_803585A4()) {
        fn_8031CB34(DWC_WARN, "Connection to the stats server was lost\n");
    }
    if (lbl_80640308->_04 != NULL && *lbl_80640308->_04 != NULL) {
        s32 result = 0;
        OSTime now = OSGetTime();

        if (OSTicksToMilliseconds(now - lbl_80640308->_10) >= 300) {
            lbl_80640308->_08++;
            result = fn_8033CE38(lbl_80640308->_04);
            now = OSGetTime();
            lbl_80640308->_10 = now;
        }
        if (result != 0) {
            return;
        }
        if (lbl_80640308->_1C != NULL && lbl_80640308->_22 != 3 && lbl_80640308->_08 > 7) {
            if (lbl_80640308->_22 <= 1) {
                fn_8031FD74(lbl_80640308->_1C, lbl_80640308->_18);
            }
            if (lbl_80640308->_20 >= lbl_80640308->_18) {
                lbl_80640308->_22 = 3;
                lbl_80640308->_23++;
            }
        }
    }
    if (lbl_80640308->_23 >= 2) {
        lbl_80640308->_23 = 0;
        lbl_80640308->_30(0, lbl_80640308->_21, lbl_80640308->_34);
        lbl_80640308->_00 = 2;
    }
}

// TODO Starts the update of the friend list with the callbacks of fn_803223C4; fn_803223C4 passes two texts it ignores.
void fn_8031F760(const char *arg0,
                 const char *arg1,
                 Unk803223C4UpdateCallback updateCallback,
                 void *updateParam,
                 Unk803223C4StatusCallback statusCallback,
                 void *statusParam,
                 Unk803223C4SameFriendCallback sameFriendCallback,
                 void *sameFriendParam) {
    lbl_80640308->_30 = updateCallback;
    lbl_80640308->_34 = updateParam;
    lbl_80640308->_38 = statusCallback;
    lbl_80640308->_3C = statusParam;
    lbl_80640308->_40 = sameFriendCallback;
    lbl_80640308->_44 = sameFriendParam;
    lbl_80640308->_21 = 0;
    lbl_80640308->_22 = 0;
    lbl_80640308->_23 = 0;
    lbl_80640308->_20 = 0;
    lbl_80640308->_00 = 1;
    if (lbl_80640308->_1C == NULL) {
        lbl_80640308->_23++;
    }
    lbl_80640308->_23++;
}

// TODO Stops the update of the friend list with an error.
void fn_8031F7F0(s32 error, s32 code) {
    if (lbl_80640308 == NULL || error == 0) {
        return;
    }
    fn_8031C580(error, code);
    if (lbl_80640308->_00 != 0 && lbl_80640308->_00 != 2) {
        lbl_80640308->_30(error, lbl_80640308->_21, lbl_80640308->_34);
    }
    if (lbl_80640308 != NULL) {
        lbl_80640308->_00 = 0;
        lbl_80640308->_22 = 0;
        lbl_80640308->_23 = 0;
    }
}

static inline void sendBuddyRequest(s32 profileId) {
    fn_803204BC(fn_8033D28C(lbl_80640308->_04, profileId, ""));
    fn_8031CB34(DWC_UPDATE_SV, "Send buddy request to %u\n", profileId);
}

// Clears a friend that is also in the list with another index, and calls _40.
static inline void deleteSameFriend(Unk803331D0 *friendData, s32 idx, s32 otherIdx) {
    if (lbl_80640308 == NULL) {
        return;
    }
    memset(friendData, 0, sizeof(Unk803331D0));
    if (lbl_80640308->_40 != NULL) {
        lbl_80640308->_40(idx, otherIdx, lbl_80640308->_44);
    }
}

// Goes on with the next friend.
static inline void nextFriend() {
    lbl_80640308->_20++;
    lbl_80640308->_22 = 1;
}

// Calls the callbacks for a friend that is now a buddy.
static inline void reportBuddy(s32 idx) {
    if (lbl_80640308->_48 != NULL && lbl_80640308->_00 != 1) {
        lbl_80640308->_48(idx, lbl_80640308->_4C);
    }
    if (lbl_80640308->_38 != NULL) {
        Unk8033D5AC status;
        u8 result = fn_8031F198(&lbl_80640308->_1C[idx], NULL, NULL, status._108);

        lbl_80640308->_38(idx, result, status._108, lbl_80640308->_3C);
    }
}

// TODO Buddy request callback, from the message it prints; looks the sender up with fn_80320A10 as the callback.
void fn_8031F888(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk8031F888 *request = static_cast<Unk8031F888 *>(arg1);

    fn_8031CB34(DWC_UPDATE_SV, "Received buddy request from %u\n", request->_000);
    if (lbl_80640308->_1C != NULL) {
        fn_8031CB34(DWC_UPDATE_SV, "Begin to search gpInfo.\n");
        fn_8033D13C(arg0, request->_000, 0, 0, fn_80320A10, NULL);
    }
}

// TODO Reads the message of a buddy that accepted the request. FALSE when it is another message.
BOOL fn_8031F918(Unk8033DB54 **arg0, Unk8031F918 *message) {
    if (strcmp(message->_8, "I have authorized your request to add me to your list") == 0) {
        fn_8031CB34(DWC_UPDATE_SV, "Received buddy authenticated message from %u.\n", message->_0);
        fn_8031CB34(DWC_UPDATE_SV, "Begin to search gpInfo.\n");
        fn_8033D13C(arg0, message->_0, 0, FALSE, fn_80320BFC, NULL);
        return TRUE;
    }
    return FALSE;
}

// TODO Tells the game about the new status of a friend.
void fn_8031F9C0(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk8031F9C0 *update = static_cast<Unk8031F9C0 *>(arg1);

    fn_8031CB34(DWC_UPDATE_SV, "RECV update friend status. p:%d\n", update->_0);
    if (lbl_80640308->_38 != NULL) {
        s32 idx = fn_8031FB48(update->_0);

        if (idx != -1) {
            Unk8033D5AC status;

            fn_8033D5AC(arg0, update->_8, &status);
            lbl_80640308->_38(idx, status._004, status._108, lbl_80640308->_3C);
        }
    }
}

// TODO Returns the profile ID of an entry of the friend list, or 0.
s32 fn_8031FADC(s32 idx) {
    s32 profileId;

    if (lbl_80640308->_1C == NULL) {
        return 0;
    }
    profileId = fn_803336FC(fn_803211B4(), &lbl_80640308->_1C[idx]);
    if (!profileId || profileId == -1) {
        return 0;
    }
    return profileId;
}

// TODO Returns the index of a profile ID in the friend list, or -1.
s32 fn_8031FB48(s32 profileId) {
    s32 i;

    if (lbl_80640308 == NULL || profileId == 0) {
        return -1;
    }
    for (i = 0; i < lbl_80640308->_18; i++) {
        if (profileId == fn_8031FADC(i)) {
            return i;
        }
    }
    return -1;
}

// TODO Restarts the delay of fn_8031F57C once the login is done.
void fn_8031FC10() {
    if (lbl_80640308 != NULL) {
        lbl_80640308->_08 = 0;
        lbl_80640308->_10 = OSGetTime();
    }
}

// TODO Changes the status that the friends see. -1 or NULL keeps a part of it.
s32 fn_8031FC50(s32 status, const char *statusString, const char *locationString) {
    if (lbl_80640308 == NULL || !fn_80321BD4()) {
        return 0;
    }
    if (status == -1) {
        status = (*lbl_80640308->_04)->_230;
    } else {
        fn_8031CB34(DWC_DEBUG, "Change GP status->status %d\n", status);
    }
    if (statusString == NULL) {
        statusString = (*lbl_80640308->_04)->_234;
    } else {
        fn_8031CB34(DWC_DEBUG, "Change GP status->statusString %s\n", statusString);
    }
    if (locationString == NULL) {
        locationString = (*lbl_80640308->_04)->_334;
    } else {
        fn_8031CB34(DWC_DEBUG, "Change GP status->locationString %s\n", locationString);
    }
    return fn_8033D894(lbl_80640308->_04, status, statusString, locationString);
}

// TODO Drops the state of the friend list; fn_80321E84 calls it.
void fn_8031FD68(void) {
    lbl_80640308 = NULL;
}

// TODO Compares the friend list with the buddies of the server: deletes the other buddies and sends the requests.
void fn_8031FD74(Unk803331D0 *friendList, s32 friendCount) {
    s32 count;
    s32 i;
    s32 idx;
    s32 profileId;
    char name[24];
    Unk8033D5AC status;

    if (lbl_80640308->_22 == 0) {
        fn_803204BC(fn_8033D564(lbl_80640308->_04, &count));
        fn_8031CB34(DWC_UPDATE_SV, "gpGetNumBuddies -> %d\n", count);
        for (idx = 0; idx < count; idx++) {
            fn_803204BC(fn_8033D5AC(lbl_80640308->_04, idx, &status));
            for (i = 0; i < friendCount; i++) {
                if (status._000 == fn_8031FADC(i)) {
                    if (!fn_80332B4C(&friendList[i])) {
                        fn_80333A5C(&friendList[i], status._000);
                        fn_80332B7C(&friendList[i]);
                        lbl_80640308->_21 = 1;
                    }
                    break;
                }
            }
            if (i == friendCount) {
                fn_8031CB34(DWC_UPDATE_SV, "Deleted buddy %u\n", status._000);
                fn_803204BC(fn_8033D80C(lbl_80640308->_04, status._000));
                count--;
                idx--;
            }
        }
        lbl_80640308->_22 = 1;
    }
    while (lbl_80640308->_20 < friendCount) {
        profileId = fn_8031FADC(lbl_80640308->_20);
        if (profileId != 0) {
            if (!fn_80320080(friendList, lbl_80640308->_20, profileId)) {
                fn_803204BC(fn_8033D6FC(lbl_80640308->_04, profileId, &idx));
                if (idx == -1) {
                    sendBuddyRequest(profileId);
                }
            }
        } else if (fn_803336FC(fn_803211B4(), &friendList[lbl_80640308->_20]) == -1) {
            fn_80333AC4(fn_803211B4(), &friendList[lbl_80640308->_20], name);
            fn_8033D06C(lbl_80640308->_04,
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        name,
                        0,
                        FALSE,
                        fn_80320704,
                        (void *)lbl_80640308->_20);
            fn_8031CB34(DWC_UPDATE_SV, "Called gpProfileSearch().\n");
            lbl_80640308->_22 = 2;
            break;
        }
        lbl_80640308->_20++;
    }
}

// TODO Clears a friend whose profile ID is also earlier in the list. FALSE when there is none.
BOOL fn_80320080(Unk803331D0 *friendList, s32 idx, s32 profileId) {
    s32 i;
    s32 otherProfileId;

    for (i = 0; i < idx; i++) {
        otherProfileId = fn_8031FADC(i);
        if (otherProfileId != 0 && otherProfileId == profileId) {
            fn_8031CB34(DWC_UPDATE_SV,
                        "Found same friend in the list [%d] & [%d], %d\n",
                        i,
                        idx,
                        fn_80332B70(&friendList[i]));
            if (fn_80332B4C(&friendList[idx]) && !fn_80332B4C(&friendList[i])) {
                deleteSameFriend(&friendList[i], i, idx);
            } else {
                deleteSameFriend(&friendList[idx], idx, i);
            }
            lbl_80640308->_21 = 1;
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Clears the friends that are in the list more than once. Returns the index of a profile ID, or -1.
s32 fn_8032020C(Unk803331D0 *friendList, s32 friendCount, s32 profileId) {
    s32 result = -1;
    s32 i;
    s32 j;
    s32 otherProfileId;

    for (i = 0; i < friendCount; i++) {
        otherProfileId = fn_8031FADC(i);
        if (otherProfileId != 0) {
            if (otherProfileId == profileId) {
                result = i;
            }
            for (j = i + 1; j < friendCount; j++) {
                if (otherProfileId == fn_8031FADC(j)) {
                    if (fn_80332B70(&friendList[i]) == 2 && fn_80332B70(&friendList[j]) == 3) {
                        fn_80333A5C(&friendList[i], otherProfileId);
                    }
                    if (fn_80332B4C(&friendList[j])) {
                        fn_80332B7C(&friendList[i]);
                    }
                    fn_8031CB34(DWC_UPDATE_SV,
                                "Found same friend in the list [%d] & [%d], %d\n",
                                i,
                                j,
                                fn_80332B70(&friendList[i]));
                    deleteSameFriend(&friendList[j], j, i);
                    lbl_80640308->_21 = 1;
                }
            }
        }
    }
    return result;
}

// TODO Reads the status of a friend; returns FALSE when the friend is not a buddy.
BOOL fn_803203F0(const Unk803331D0 *friendData, Unk8033D5AC *status) {
    s32 idx = 0;
    s32 profileId;
    u8 isRead;

    if (lbl_80640308 == NULL || !fn_80321BD4()) {
        return FALSE;
    }
    profileId = fn_803336FC(fn_803211B4(), friendData);
    if (profileId > 0 && fn_8033D6FC(lbl_80640308->_04, profileId, &idx) != 0) {
        return FALSE;
    }
    if (profileId <= 0 || idx == -1) {
        return FALSE;
    }
    isRead = fn_8033D5AC(lbl_80640308->_04, idx, status) == 0;
    return isRead;
}

// TODO Stops the update of the friend list for an error of the buddy server; returns the error.
s32 fn_803204BC(s32 error) {
    s32 type;
    s32 code;

    if (error == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Friend, GP error %d\n", error);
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
    fn_8031F7F0(type, code - 71000);
    return error;
}

// Sets the last error after a "persistent error", resets the state of the stats server and calls _50.
static inline void stopStats(s32 error, s32 code) {
    if (lbl_80640308 == NULL || error == 0) {
        return;
    }
    fn_8031C580(error, code);
    fn_80358364();
    lbl_8064030C = 0;
    if (lbl_80640308 != NULL) {
        lbl_80640308->_24 = 0;
    }
    if (lbl_80640308->_50 != NULL) {
        lbl_80640308->_50(error, lbl_80640308->_54);
    }
}

// TODO Converts a "persistent error" for stopStats when lbl_8064030C is 1; returns the error.
s32 fn_803205E4(s32 error) {
    s32 type;
    s32 code;

    if (error == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Friend, persistent error %d\n", error);
    switch (error) {
        case 1:
            type = 6;
            code = -50;
            break;
        case 2:
            type = 6;
            code = -30;
            break;
        case 3:
            type = 6;
            code = -20;
            break;
        case 5:
            type = 6;
            code = -40;
            break;
        case 7:
            type = 6;
            code = -70;
            break;
    }
    // The switch gives type and code no value for a result that it does not list, as in the game.
    if (lbl_8064030C == 1) {
        stopStats(type, code - 92000);
    }
    return error;
}

// TODO Gets the profiles that have the name of a friend; param is the index of the friend.
void fn_80320704(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk80320704 *search = static_cast<Unk80320704 *>(arg1);
    s32 friendIdx = (s32)param;
    s32 i;
    s32 idx;

    fn_8031CB34(DWC_DEBUG, "ProfileSearch: num:%d m:%x\n", search->_4, search->_8);
    if (search->_0 == 0 && search->_4 != 0 && fn_80332B70(&lbl_80640308->_1C[friendIdx]) != 0) {
        if (search->_4 > 1) {
            fn_8031CB34(DWC_UPDATE_SV, "Happned to find %d profiles.\n", search->_4);
        }
        if (lbl_80640308->_00 != 1) {
            return;
        }
        for (i = 0; i < search->_4; i++) {
            if (fn_80320080(lbl_80640308->_1C, friendIdx, search->_C[i]._00)) {
                nextFriend();
                search->_8 = 1537;
                return;
            }
        }
        for (i = 0; i < search->_4; i++) {
            fn_803204BC(fn_8033D6FC(arg0, search->_C[i]._00, &idx));
            if (idx == -1) {
                sendBuddyRequest(search->_C[i]._00);
            } else {
                fn_80333A5C(&lbl_80640308->_1C[friendIdx], search->_C[0]._00);
                fn_80332B7C(&lbl_80640308->_1C[friendIdx]);
                reportBuddy(friendIdx);
                nextFriend();
                search->_8 = 1537;
                lbl_80640308->_21 = 1;
                return;
            }
        }
        if (search->_8 != 1536) {
            nextFriend();
        } else {
            fn_8031CB34(DWC_DEBUG, "more profiles will come...\n");
        }
    } else if (search->_0 != 0) {
        if (fn_803204BC(search->_0) != 0) {
            return;
        }
    } else if (lbl_80640308->_00 == 1 || fn_80332B70(&lbl_80640308->_1C[friendIdx]) == 0) {
        nextFriend();
    }
}

// TODO Answers a buddy request once the profile of the sender is known.
void fn_80320A10(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk80320A10 *info = static_cast<Unk80320A10 *>(arg1);
    s32 i;
    BOOL isFriend = FALSE;
    char name[24];

    if (info->_00 != 0) {
        fn_8031CB34(DWC_LOGIN, " ERROR: GetInfo Req. why??? : %d\n", info->_00);
        return;
    }
    fn_8031CB34(DWC_DEBUG, "GetInfo Req: profileID %u, lastname '%s'.\n", info->_04, info->_8E);
    for (i = 0; i < lbl_80640308->_18; i++) {
        if (fn_80332B70(&lbl_80640308->_1C[i]) == 1) {
            fn_80333AC4(fn_803211B4(), &lbl_80640308->_1C[i], name);
            if (strcmp(name, info->_8E) == 0) {
                fn_8033D3FC(arg0, info->_04);
                fn_80333A5C(&lbl_80640308->_1C[i], info->_04);
                isFriend = TRUE;
                fn_8031CB34(DWC_UPDATE_SV, "Auth buddy request from %u, friend[%d]mp.\n", info->_04, i);
            }
        } else if (fn_80332B70(&lbl_80640308->_1C[i]) == 3 || fn_80332B70(&lbl_80640308->_1C[i]) == 2) {
            if (info->_04 == fn_803336FC(fn_803211B4(), &lbl_80640308->_1C[i])) {
                fn_8033D3FC(arg0, info->_04);
                isFriend = TRUE;
                fn_8031CB34(DWC_UPDATE_SV, "Auth buddy request from %u, friend[%d]gs.\n", info->_04, i);
            }
        }
    }
    if (isFriend) {
        sendBuddyRequest(info->_04);
    } else {
        fn_8033D46C(arg0, info->_04);
        fn_8031CB34(DWC_UPDATE_SV, "Denied buddy request from %u.\n", info->_04);
    }
}

// TODO Completes the friendship with the sender of the message of fn_8031F918 once its profile is known.
void fn_80320BFC(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk80320A10 *info = static_cast<Unk80320A10 *>(arg1);
    s32 i;
    BOOL isFriend = FALSE;
    BOOL isNew = TRUE;
    char name[24];

    if (info->_00 != 0) {
        fn_8031CB34(DWC_LOGIN, " ERROR: GetInfo Auth. why??? : %d\n", info->_00);
        return;
    }
    fn_8031CB34(DWC_DEBUG, "GetInfo Auth: profileID %u, lastname '%s'.\n", info->_04, info->_8E);
    for (i = 0; i < lbl_80640308->_18; i++) {
        if (fn_80332B70(&lbl_80640308->_1C[i]) == 1) {
            fn_80333AC4(fn_803211B4(), &lbl_80640308->_1C[i], name);
            if (strcmp(name, info->_8E) == 0) {
                fn_80333A5C(&lbl_80640308->_1C[i], info->_04);
                fn_80332B7C(&lbl_80640308->_1C[i]);
                isFriend = TRUE;
                fn_8031CB34(DWC_UPDATE_SV, "Established buddy with %u, friend[%d]mp.\n", info->_04, i);
            }
        } else if (fn_80332B70(&lbl_80640308->_1C[i]) == 3 || fn_80332B70(&lbl_80640308->_1C[i]) == 2) {
            if (fn_80332B4C(&lbl_80640308->_1C[i]) == TRUE) {
                fn_8031CB34(DWC_UPDATE_SV, "This profile is already my buddy.\n");
                isNew = FALSE;
            } else if (info->_04 == fn_803336FC(fn_803211B4(), &lbl_80640308->_1C[i])) {
                fn_80333A5C(&lbl_80640308->_1C[i], info->_04);
                fn_80332B7C(&lbl_80640308->_1C[i]);
                isFriend = TRUE;
                fn_8031CB34(DWC_UPDATE_SV, "Established buddy with %u, friend[%d]gs.\n", info->_04, i);
            }
        }
    }
    if (isFriend) {
        s32 idx = fn_8032020C(lbl_80640308->_1C, lbl_80640308->_18, info->_04);

        if (isNew) {
            reportBuddy(idx);
        }
        lbl_80640308->_21 = 1;
    } else {
        fn_8031CB34(DWC_UPDATE_SV, "Not Established buddy with %u.\n", info->_04);
    }
}

// TODO Names; the linker stripped these three callbacks of the stats server, only their messages are in the game.
void onStatsAuthentication(s32, s32, s32 success, const char *, void *) {
    if (!success) {
        fn_8031CB34(DWC_ERROR, "Stats server authentication failed.\n");
        fn_803205E4(5);
        return;
    }
    fn_8031CB34(DWC_INFO, "Stats server authentication succeeded.\n");
}

void onStatsLoaded(s32, s32, s32, s32, s32 success, s64, const char *data, s32 length, void *) {
    if (success) {
        if (length == 0) {
            fn_8031CB34(DWC_WARN, "Persitent, Specified key is not exist.\n");
        } else {
            fn_8031CB34(DWC_INFO, "Loaded data from persistent server. -> %s\n", data);
        }
    } else {
        fn_8031CB34(DWC_ERROR, "Failed to load persistent data.\n");
    }
}

void onStatsSaved(s32, s32, s32, s32, s32 success, s64, void *) {
    if (success) {
        fn_8031CB34(DWC_INFO, "Saved data to persistent server.\n");
    } else {
        fn_8031CB34(DWC_ERROR, "Failed to save persistent data.\n");
    }
}

} // extern "C"
