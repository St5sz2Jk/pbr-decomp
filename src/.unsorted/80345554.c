#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <stdlib.h>
#include <string.h>

char lbl_8044B070[260] = "gp.info"; // name of a file with profiles, for functions that the linker stripped

// TODO Name: hash of a profile
s32 fn_80345554(const void *element, s32 bucketCount) {
    return ((const Unk80345578 *)element)->_00 % bucketCount;
}

// TODO Name: compares the ids of two profiles
int fn_80345568(const void *element0, const void *element1) {
    return ((const Unk80345578 *)element0)->_00 - ((const Unk80345578 *)element1)->_00;
}

// TODO Name: frees the members of a profile
void fn_80345578(void *element) {
    Unk80345578 *profile = (Unk80345578 *)element;
    if (profile->_08 != NULL) {
        fn_80339338(profile->_08->_08);
        profile->_08->_08 = NULL;
        fn_80339338(profile->_08->_0C);
        profile->_08->_0C = NULL;
        fn_80339338(profile->_08);
        profile->_08 = NULL;
    }
    fn_80343A90(profile);
    fn_80339338(profile->_10);
    profile->_10 = NULL;
    fn_80339338(profile->_18);
    profile->_18 = NULL;
}

// TODO Name: makes the table of the profiles
BOOL fn_8034560C(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    data->_44C = 0;
    data->_448 = 0;
    data->_444 = fn_8033680C(sizeof(Unk80345578), 32, fn_80345554, fn_80345568, fn_80345578);
    return data->_444 != NULL;
}

// TODO Handles the answer to "\\newprofile\\".
Unk8033FC68Result fn_80345674(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    char buffer[16];
    s32 profileId;

    if (fn_80347F94(connection, text, TRUE)) {
        return UNK_8033FC68_SERVER_ERROR;
    }
    if (strncmp(text, "\\npr\\", 5) != 0) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    if (!fn_8034808C(text, "\\profileid\\", buffer, sizeof(buffer))) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    profileId = atoi(buffer);
    Unk8033CE74 callback = request->_0C;
    if (callback._0 != NULL) {
        Unk80345674 *answer = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
        if (answer == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        answer->_4 = profileId;
        answer->_0 = UNK_8033FC68_SUCCESS;
        Unk8033FC68Result result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_NOTHING);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    fn_8034405C(connection, request);
    return UNK_8033FC68_SUCCESS;
}

// TODO Asks for a new profile. The linker stripped it.
Unk8033FC68Result newProfile(Unk8033DB54 **connection, const char *nick, BOOL replace, const char *oldNick) {
    Unk8033DB54 *data = *connection;
    if (nick == NULL || nick[0] == '\0') {
        fn_80348458(connection, "Invalid nick.");
        return UNK_8033FC68_2;
    }
    if (replace && (oldNick == NULL || oldNick[0] == '\0')) {
        fn_80348458(connection, "Invalid replace.");
        return UNK_8033FC68_2;
    }
    fn_8033F4A0(connection, &data->_210, "\\newprofile\\");
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\nick\\");
    fn_8033F4A0(connection, &data->_210, nick);
    if (replace) {
        fn_8033F4A0(connection, &data->_210, "\\replace\\");
        fn_8033F4A0(connection, &data->_210, "\\oldnick\\");
        fn_8033F4A0(connection, &data->_210, oldNick);
    }
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Asks to delete the own profile. The linker stripped it.
Unk8033FC68Result deleteProfile(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    fn_8033F4A0(connection, &data->_210, "\\delprofile\\");
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// Shared by the functions below that look for a profile by its id.
static inline Unk80345578 *findProfile(Unk8033DB54 **connection, s32 profileId) {
    Unk8033DB54 *data = *connection;
    Unk80345578 key;
    key._00 = profileId;
    return (Unk80345578 *)fn_80336B1C(data->_444, &key);
}

// TODO Name: finds a profile, or adds it
Unk80345578 *fn_803457FC(Unk8033DB54 **connection, s32 profileId) {
    Unk8033DB54 *data = *connection;
    if (profileId <= 0) {
        return NULL;
    }
    Unk80345578 *profile = findProfile(connection, profileId);
    if (profile != NULL) {
        return profile;
    }
    Unk80345578 created;
    memset(&created, 0, sizeof(created));
    created._00 = profileId;
    created._04 = 0;
    created._0C = NULL;
    created._10 = NULL;
    created._18 = NULL;
    created._14 = 0;
    fn_803369D0(data->_444, &created);
    data->_448++;
    profile = findProfile(connection, profileId);
    if (profile != NULL) {
        return profile;
    }
    return NULL;
}

// TODO Name: finds a profile
BOOL fn_803458D0(Unk8033DB54 **connection, s32 profileId, Unk80345578 **profile) {
    Unk80345578 *found = findProfile(connection, profileId);
    if (profile != NULL) {
        *profile = found;
    }
    return found != NULL;
}

// TODO Name: reads the answer "\dpr\"
Unk8033FC68Result fn_80345924(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    Unk8033DB54 *data = *connection;
    if (fn_80347F94(connection, text, TRUE)) {
        return UNK_8033FC68_SERVER_ERROR;
    }
    if (strncmp(text, "\\dpr\\", 5) != 0) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    Unk8033CE74 callback = request->_0C;
    if (callback._0 != NULL) {
        Unk80345674 *result = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
        if (result == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        result->_4 = data->_1A0;
        result->_0 = UNK_8033FC68_SUCCESS;
        Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
        if (queued != UNK_8033FC68_SUCCESS) {
            return queued;
        }
    }
    fn_8034405C(connection, request);
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: removes a profile by its id
void fn_80345A64(Unk8033DB54 **connection, s32 profileId) {
    Unk8033DB54 *data = *connection;
    Unk80345578 *profile = findProfile(connection, profileId);
    if (profile != NULL) {
        fn_80336A78(data->_444, profile);
    }
}

// TODO Name: removes a profile
void fn_80345AB0(Unk8033DB54 **connection, Unk80345578 *profile) {
    fn_80336A78((*connection)->_444, profile);
}

// TODO Name: called by fn_80345B48 for each profile; FALSE when two strings are those of the profile
BOOL fn_80345ABC(Unk8033DB54 **, Unk80345578 *profile, void *param) {
    Unk80345ABC *search = (Unk80345ABC *)param;
    Unk80343A90 *info = profile->_0C;
    if (info != NULL && strcmp(search->_0, info->_00) == 0 && strcmp(search->_4, info->_08) == 0) {
        *search->_8 = profile;
        search->_C = TRUE;
        return FALSE;
    }
    return TRUE;
}

// TODO Finds a profile by nick and email address.
Unk8033FC68Result fn_80345B48(Unk8033DB54 **connection, const char *nick, const char *email, Unk80345578 **profile) {
    Unk80345ABC search;

    search._0 = nick;
    search._4 = email;
    search._8 = profile;
    search._C = FALSE;
    fn_80345BF0(connection, fn_80345ABC, &search);
    if (!search._C) {
        *profile = NULL;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: called by fn_80336C28 for each profile
BOOL fn_80345BD0(void *element, void *param) {
    Unk80345BD0 *call = (Unk80345BD0 *)param;
    return call->_4(call->_0, (Unk80345578 *)element, call->_8);
}

// TODO Name: calls a function for each profile until it returns FALSE; TRUE when it never does
BOOL fn_80345BF0(Unk8033DB54 **connection, Unk80345BF0Callback callback, void *param) {
    Unk8033DB54 *data = *connection;
    Unk80345BD0 call;
    call._0 = connection;
    call._4 = callback;
    call._8 = param;
    return fn_80336C28(data->_444, fn_80345BD0, &call) == NULL;
}

// TODO Name: called by fn_80345C68 for each profile; FALSE when the index is that of the profile
BOOL fn_80345C38(Unk8033DB54 **, Unk80345578 *profile, void *param) {
    Unk80345C38 *search = (Unk80345C38 *)param;
    if (profile->_08 != NULL && search->_0 == profile->_08->_00) {
        search->_4 = profile;
        return FALSE;
    }
    return TRUE;
}

// TODO Finds a profile by the index of its state.
Unk80345578 *fn_80345C68(Unk8033DB54 **connection, s32 index) {
    Unk80345C38 search;

    search._0 = index;
    search._4 = NULL;
    fn_80345BF0(connection, fn_80345C38, &search);
    return search._4;
}

// TODO Name: whether nothing is known about a profile but its id
Unk80345CC4Bool fn_80345CC4(const Unk80345578 *profile) {
    return (profile != NULL && profile->_0C == NULL && profile->_08 == NULL && profile->_18 == NULL &&
            profile->_10 == NULL) ?
               UNK_80345CC4_TRUE :
               UNK_80345CC4_FALSE;
}
