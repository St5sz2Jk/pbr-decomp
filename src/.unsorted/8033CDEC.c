#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <string.h>

// 0 until fn_803394D4 ends. It stores 2 if bit 0 of the answer is set, else 3 if bit 1 is set, else 1. It also stores 1
// when it has no socket, or no answer 2000 ms after it sent its packet again.
extern s32 lbl_80640368;

// TODO Name: makes a connection
Unk8033FC68Result fn_8033CDEC(Unk8033DB54 **connection, s32 arg1, s32 arg2, s32 arg3) {
    if (lbl_80640368 != 1) {
        return UNK_8033FC68_2;
    }
    if (connection == NULL) {
        return UNK_8033FC68_2;
    }
    return fn_8033DB54(connection, arg1, arg2, arg3);
}

// TODO Name: ends a connection and frees it
void fn_8033CE18(Unk8033DB54 **connection) {
    if (connection == NULL || *connection == NULL) {
        return;
    }
    fn_8033DD18(connection);
}

// TODO Name: reads what the server and the peers sent, and makes the calls that wait
Unk8033FC68Result fn_8033CE38(Unk8033DB54 **connection) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    return fn_8033E1AC(connection, 0);
}

// TODO Name: sets one of the callbacks of a connection
Unk8033FC68Result fn_8033CE74(Unk8033DB54 **connection, s32 index, Unk8033CE74Callback callback, void *param) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (index < 0 || index >= (s32)ARRAY_LENGTH(data->_1A8)) {
        fn_80348458(connection, "Invalid func.");
        return UNK_8033FC68_2;
    }
    data->_1A8[index]._0 = callback;
    data->_1A8[index]._4 = param;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: starts the login with two texts that cannot be empty
Unk8033FC68Result fn_8033CEE4(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              s32 arg3,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (arg1 == NULL || arg1[0] == '\0') {
        return UNK_8033FC68_2;
    }
    if (arg2 == NULL || arg2[0] == '\0') {
        return UNK_8033FC68_2;
    }
    if (callback == NULL) {
        fn_80348458(connection, "No callback.");
        return UNK_8033FC68_2;
    }
    if (data->_108) {
        Unk80340D04 answer;
        memset(&answer, 0, sizeof(answer));
        callback(connection, &answer, param);
        return UNK_8033FC68_SUCCESS;
    }
    return fn_8034046C(connection, "", "", "", "", arg1, arg2, NULL, arg3, 0, wait, callback, param);
}

// TODO Starts the login of a new user. The linker stripped it.
Unk8033FC68Result connectNewUser(Unk8033DB54 **connection,
                                 const char *nick,
                                 const char *uniqueNick,
                                 const char *email,
                                 const char *password,
                                 s32 arg5,
                                 BOOL wait,
                                 Unk8033CE74Callback callback,
                                 void *param) {
    if (strlen(nick) >= 31) {
        fn_80348458(connection, "Nick too long.");
        return UNK_8033FC68_2;
    }
    if (strlen(uniqueNick) >= 21) {
        fn_80348458(connection, "Uniquenick too long.");
        return UNK_8033FC68_2;
    }
    if (strlen(email) >= 51) {
        fn_80348458(connection, "Email too long.");
        return UNK_8033FC68_2;
    }
    if (strlen(password) >= 31) {
        fn_80348458(connection, "Password too long.");
        return UNK_8033FC68_2;
    }
    return fn_8034046C(connection, nick, uniqueNick, email, password, "", "", NULL, arg5, 1, wait, callback, param);
}

// TODO Asks for a unique nick. The linker stripped it.
Unk8033FC68Result registerUniqueNick(Unk8033DB54 **connection, const char *uniqueNick) {
    if (strlen(uniqueNick) >= 21) {
        fn_80348458(connection, "Desirednick too long.");
        return UNK_8033FC68_2;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: closes a connection, which can then be used again
void fn_8033D010(Unk8033DB54 **connection) {
    if (connection == NULL || *connection == NULL) {
        return;
    }
    Unk8033DB54 *data = *connection;
    if (!data->_108) {
        fn_80341520(connection, TRUE);
        fn_8033DD88(connection);
    }
}

// TODO Name: starts a search for profiles with one of the texts
Unk8033FC68Result fn_8033D06C(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              const char *arg3,
                              const char *arg4,
                              const char *arg5,
                              s32 arg6,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (callback == NULL) {
        fn_80348458(connection, "No callback.");
        return UNK_8033FC68_2;
    }
    if (data->_108) {
        Unk80346AC0 answer;
        memset(&answer, 0, sizeof(answer));
        answer._8 = UNK_80346AC0_DONE;
        callback(connection, &answer, param);
        return UNK_8033FC68_SUCCESS;
    }
    return fn_80345FD0(connection, arg1, arg2, arg3, arg4, arg5, arg6, 0, wait, callback, param);
}

// TODO Name: asks for the profile of a player
Unk8033FC68Result
fn_8033D13C(Unk8033DB54 **connection, s32 profileId, s32 arg2, BOOL wait, Unk8033CE74Callback callback, void *param) {
    if (connection == NULL || *connection == NULL || profileId == 0) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (callback == NULL) {
        fn_80348458(connection, "No callback.");
        return UNK_8033FC68_2;
    }
    if (data->_108) {
        Unk80343854 answer;
        memset(&answer, 0, sizeof(answer));
        callback(connection, &answer, param);
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    return fn_80343854(connection, profileId, arg2, wait, callback, param);
}

// TODO Name: changes one text of the own profile
Unk8033FC68Result fn_8033D21C(Unk8033DB54 **connection, Unk80342440Info info, const char *value) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    return fn_80342C80(connection, info, value);
}

// TODO Checks the nick and the profile of a user. The linker stripped it.
Unk8033FC68Result checkUser(Unk8033DB54 **connection, const char *nick, s32 profileId) {
    if (nick == NULL || nick[0] == '\0') {
        fn_80348458(connection, "Invalid nick.");
        return UNK_8033FC68_2;
    }
    if (profileId <= 0) {
        fn_80348458(connection, "Invalid profile.");
        return UNK_8033FC68_2;
    }
    return UNK_8033FC68_SUCCESS;
}

// Replaces each backslash of a text, which separates the parts of a message.
static inline void replaceBackslashes(char *text) {
    for (; *text != '\0'; text++) {
        if (*text == '\\') {
            *text = '/';
        }
    }
}

// TODO Asks a player to be a friend.
Unk8033FC68Result fn_8033D28C(Unk8033DB54 **connection, s32 profileId, const char *reason) {
    char text[1025];
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    if (reason == NULL) {
        fn_80348458(connection, "Invalid reason.");
        return UNK_8033FC68_2;
    }
    fn_80347F50(text, reason, sizeof(text));
    replaceBackslashes(text);
    fn_8033F4A0(connection, &data->_210, "\\addbuddy\\");
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\newprofileid\\");
    fn_8033F4FC(connection, &data->_210, profileId);
    fn_8033F4A0(connection, &data->_210, "\\reason\\");
    fn_8033F4A0(connection, &data->_210, text);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: accepts the request of a profile to add this one to its friends
Unk8033FC68Result fn_8033D3FC(Unk8033DB54 **connection, s32 profileId) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    return fn_8033F008(connection, profileId);
}

// TODO Name: ends one use of what fn_8033E350 kept about a profile; the last one frees it
Unk8033FC68Result fn_8033D46C(Unk8033DB54 **connection, s32 profileId) {
    Unk80345578 *profile;
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    if (!fn_803458D0(connection, profileId, &profile)) {
        return UNK_8033FC68_SUCCESS;
    }
    profile->_14--;
    if (!data->_100 && profile->_14 <= 0) {
        fn_80339338(profile->_10);
        profile->_10 = NULL;
        if (fn_80345CC4(profile)) {
            fn_80345AB0(connection, profile);
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: number of friends
Unk8033FC68Result fn_8033D564(Unk8033DB54 **connection, s32 *count) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        *count = 0;
        return UNK_8033FC68_SUCCESS;
    }
    *count = data->_44C;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: status of a friend
Unk8033FC68Result fn_8033D5AC(Unk8033DB54 **connection, s32 index, Unk8033D5AC *status) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        memset(status, 0, sizeof(*status));
        return UNK_8033FC68_SUCCESS;
    }
    if (status == NULL) {
        fn_80348458(connection, "Invalid status.");
        return UNK_8033FC68_2;
    }
    s32 count = data->_44C;
    if (index < 0 || index >= count) {
        fn_80348458(connection, "Invalid index.");
        return UNK_8033FC68_2;
    }
    Unk80345578 *profile = fn_80345C68(connection, index);
    if (profile == NULL) {
        fn_80348458(connection, "Invalid index.");
        return UNK_8033FC68_2;
    }
    Unk8033F178 *source = profile->_08;
    status->_000 = profile->_00;
    status->_004 = source->_04;
    if (source->_08 != NULL) {
        fn_80347F50(status->_008, source->_08, sizeof(status->_008));
    } else {
        status->_008[0] = '\0';
    }
    if (source->_0C != NULL) {
        fn_80347F50(status->_108, source->_0C, sizeof(status->_108));
    } else {
        status->_108[0] = '\0';
    }
    status->_208 = source->_10;
    status->_20C = source->_14;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: index of a friend, -1 for another profile
Unk8033FC68Result fn_8033D6FC(Unk8033DB54 **connection, s32 profileId, s32 *index) {
    Unk80345578 *profile;
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        *index = 0;
        return UNK_8033FC68_SUCCESS;
    }
    if (fn_803458D0(connection, profileId, &profile) && profile->_08 != NULL) {
        *index = profile->_08->_00;
    } else {
        *index = -1;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: whether a profile is a friend
BOOL fn_8033D794(Unk8033DB54 **connection, s32 profileId) {
    Unk80345578 *profile;
    if (connection == NULL || *connection == NULL) {
        return FALSE;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return FALSE;
    }
    if (fn_803458D0(connection, profileId, &profile) && profile->_08 != NULL) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: removes a friend
Unk8033FC68Result fn_8033D80C(Unk8033DB54 **connection, s32 profileId) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    Unk8033FC68Result result = fn_8033F1A0(connection, profileId, TRUE);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Sends the own status to the friends if it changed.
Unk8033FC68Result
fn_8033D894(Unk8033DB54 **connection, s32 status, const char *statusString, const char *locationString) {
    char statusText[256];
    char locationText[256];
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    if (statusString == NULL) {
        fn_80348458(connection, "Invalid statusString.");
        return UNK_8033FC68_2;
    }
    if (locationString == NULL) {
        fn_80348458(connection, "Invalid locationString.");
        return UNK_8033FC68_2;
    }
    fn_80347F50(statusText, statusString, sizeof(statusText));
    replaceBackslashes(statusText);
    fn_80347F50(locationText, locationString, sizeof(locationText));
    replaceBackslashes(locationText);
    if (status == data->_230 && strcmp(statusText, data->_234) == 0 && strcmp(locationText, data->_334) == 0) {
        return UNK_8033FC68_SUCCESS;
    }
    data->_230 = status;
    fn_80347F50(data->_234, statusText, sizeof(data->_234));
    fn_80347F50(data->_334, locationText, sizeof(data->_334));
    fn_8033F4A0(connection, &data->_210, "\\status\\");
    fn_8033F4FC(connection, &data->_210, status);
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\statstring\\");
    fn_8033F4A0(connection, &data->_210, statusText);
    fn_8033F4A0(connection, &data->_210, "\\locstring\\");
    fn_8033F4A0(connection, &data->_210, locationText);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a message to a friend
Unk8033FC68Result fn_8033DABC(Unk8033DB54 **connection, s32 profileId, const char *message) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    if (message == NULL) {
        fn_80348458(connection, "Invalid message.");
        return UNK_8033FC68_2;
    }
    return fn_8033EED0(connection, profileId, 1, message, 0);
}

// TODO Invites a profile to a product. The linker stripped it.
Unk8033FC68Result inviteProfile(Unk8033DB54 **connection, s32 profileId, const s32 *productIds, s32 productCount) {
    s32 i;
    Unk8033DB54 *data = *connection;
    if (productCount < 0) {
        fn_80348458(connection, "Invalid numProductIDs.");
        return UNK_8033FC68_2;
    }
    if (productIds == NULL) {
        fn_80348458(connection, "Invalid productIDs.");
        return UNK_8033FC68_2;
    }
    fn_8033F4A0(connection, &data->_210, "\\inviteto\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\products\\");
    for (i = 0; i < productCount; i++) {
        fn_8033F4FC(connection, &data->_210, productIds[i]);
    }
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    fn_8033F4A0(connection, &data->_210, "\\pinvite\\");
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\profileid\\");
    fn_8033F4FC(connection, &data->_210, profileId);
    fn_8033F4A0(connection, &data->_210, "\\productid\\");
    fn_8033F4FC(connection, &data->_210, productIds[0]);
    fn_8033F4A0(connection, &data->_210, "\\location\\");
    fn_8033F4A0(connection, &data->_210, data->_110);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Takes back the permission of a profile. The linker stripped it.
Unk8033FC68Result revokeProfile(Unk8033DB54 **connection, s32 profileId) {
    Unk8033DB54 *data = *connection;
    fn_8033F4A0(connection, &data->_210, "\\revoke\\");
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\profileid\\");
    fn_8033F4FC(connection, &data->_210, profileId);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}
