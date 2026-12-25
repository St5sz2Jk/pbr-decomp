#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <stdlib.h>
#include <string.h>

// TODO Handles a message that the server passes on, "\\bm\\".
Unk8033FC68Result fn_8033E350(Unk8033DB54 **connection, const char *text) {
    char buffer[4096];
    char string[256];
    char number[16];
    s32 type;
    s32 profileId;
    s32 date;
    char *position;
    Unk80345578 *profile;
    Unk8033FC68Result result;
    Unk8033CE74 callback;
    Unk8033DB54 *data = *connection;

    if (!fn_8034808C(text, "\\bm\\", buffer, sizeof(buffer))) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    type = atoi(buffer);
    if (!fn_8034808C(text, "\\f\\", buffer, sizeof(buffer))) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    profileId = atoi(buffer);
    if (fn_8034808C(text, "\\date\\", buffer, sizeof(buffer))) {
        date = atoi(buffer);
    } else {
        date = fn_80338B08(NULL);
    }
    switch (type) {
        case 1: {
            callback = data->_1A8[3];
            if (callback._0 != NULL) {
                Unk8033E4C0 *received = (Unk8033E4C0 *)fn_80339314(sizeof(Unk8033E4C0));
                if (received == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                if (!fn_8034808C(text, "\\msg\\", buffer, sizeof(buffer))) {
                    fn_80348408(connection,
                                UNK_80348408_UNEXPECTED_DATA,
                                "Unexpected data was received from the server.");
                    fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                    return UNK_8033FC68_SOCKET_ERROR;
                }
                received->_8 = (char *)fn_80339314(strlen(buffer) + 1);
                if (received->_8 == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                strcpy(received->_8, buffer);
                received->_0 = profileId;
                received->_4 = date;
                result = fn_8033FD28(connection, callback, received, NULL, UNK_8033FD28_2);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
            }
            break;
        }
        case 5: {
            callback = data->_1A8[4];
            if (callback._0 != NULL) {
                Unk8033E4C0 *received = (Unk8033E4C0 *)fn_80339314(sizeof(Unk8033E4C0));
                if (received == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                if (!fn_8034808C(text, "\\msg\\", buffer, sizeof(buffer))) {
                    fn_80348408(connection,
                                UNK_80348408_UNEXPECTED_DATA,
                                "Unexpected data was received from the server.");
                    fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                    return UNK_8033FC68_SOCKET_ERROR;
                }
                received->_8 = (char *)fn_80339314(strlen(buffer) + 1);
                if (received->_8 == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                strcpy(received->_8, buffer);
                received->_0 = profileId;
                received->_4 = date;
                result = fn_8033FD28(connection, callback, received, NULL, UNK_8033FD28_11);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
            }
            break;
        }
        case 2: {
            profile = fn_803457FC(connection, profileId);
            if (profile == NULL) {
                fn_80348458(connection, "Out of memory.");
                return UNK_8033FC68_OUT_OF_MEMORY;
            }
            if (!fn_8034808C(text, "\\msg\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            position = strstr(buffer, "|signed|");
            if (position == NULL) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            *position = '\0';
            if (strlen(position + 8) != 32) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            fn_80339338(profile->_10);
            profile->_10 = NULL;
            profile->_10 = fn_80338F04(position + 8);
            profile->_14++;
            callback = data->_1A8[1];
            if (callback._0 != NULL) {
                Unk8033E7E0 *received = (Unk8033E7E0 *)fn_80339314(sizeof(Unk8033E7E0));
                if (received == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                fn_80347F50(received->_8, buffer, sizeof(received->_8));
                received->_0 = profileId;
                received->_4 = date;
                result = fn_8033FD28(connection, callback, received, NULL, UNK_8033FD28_6);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
            }
            break;
        }
        case 4: {
            callback = data->_1A8[7];
            if (callback._0 != NULL) {
                Unk8033E8C8 *received = (Unk8033E8C8 *)fn_80339314(sizeof(Unk8033E8C8));
                if (received == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                received->_0 = profileId;
                received->_4 = date;
                result = fn_8033FD28(connection, callback, received, NULL, UNK_8033FD28_10);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
            }
            break;
        }
        case 6: {
            callback = data->_1A8[8];
            if (callback._0 != NULL) {
                Unk8033E8C8 *received = (Unk8033E8C8 *)fn_80339314(sizeof(Unk8033E8C8));
                if (received == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                received->_0 = profileId;
                received->_4 = date;
                result = fn_8033FD28(connection, callback, received, NULL, UNK_8033FD28_12);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
            }
            break;
        }
        case 100: {
            Unk8033F178 *state;
            profile = fn_803457FC(connection, profileId);
            if (profile == NULL) {
                fn_80348458(connection, "Out of memory.");
                return UNK_8033FC68_OUT_OF_MEMORY;
            }
            if (profile->_08 == NULL) {
                profile->_08 = (Unk8033F178 *)fn_80339314(sizeof(Unk8033F178));
                if (profile->_08 == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(profile->_08, 0, sizeof(Unk8033F178));
                profile->_08->_00 = data->_44C++;
            }
            state = profile->_08;
            if (!fn_8034808C(text, "\\msg\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (!fn_8034808C(buffer, "|s|", number, sizeof(number))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            state->_04 = atoi(number);
            fn_80339338(state->_08);
            state->_08 = NULL;
            if (!fn_8034808C(buffer, "|ss|", string, sizeof(string))) {
                string[0] = '\0';
            }
            state->_08 = fn_80338F04(string);
            if (state->_08 == NULL) {
                fn_80348458(connection, "Out of memory.");
                return UNK_8033FC68_OUT_OF_MEMORY;
            }
            fn_80339338(state->_0C);
            state->_0C = NULL;
            if (!fn_8034808C(buffer, "|ls|", string, sizeof(string))) {
                string[0] = '\0';
            }
            state->_0C = fn_80338F04(string);
            if (state->_0C == NULL) {
                fn_80348458(connection, "Out of memory.");
                return UNK_8033FC68_OUT_OF_MEMORY;
            }
            if (!fn_8034808C(buffer, "|ip|", number, sizeof(number))) {
                state->_10 = 0;
            } else {
                state->_10 = SOHtoNl(atoi(number));
            }
            if (!fn_8034808C(buffer, "|p|", number, sizeof(number))) {
                state->_14 = 0;
            } else {
                state->_14 = SOHtoNs((u16)atoi(number));
            }
            callback = data->_1A8[2];
            if (callback._0 != NULL) {
                Unk8033EB84 *received = (Unk8033EB84 *)fn_80339314(sizeof(Unk8033EB84));
                if (received == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                received->_0 = profileId;
                received->_8 = state->_00;
                received->_4 = date;
                result = fn_8033FD28(connection, callback, received, NULL, UNK_8033FD28_5);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
            }
            break;
        }
        case 101: {
            s32 id;
            if (!fn_8034808C(text, "\\msg\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            position = strstr(buffer, "|p|");
            if (position == NULL) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            position += 3;
            if (*position == '\0') {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            id = atoi(position);
            position = strstr(buffer, "|l|");
            if (position != NULL) {
                fn_80347F50(string, position + 3, sizeof(string));
            } else {
                string[0] = '\0';
            }
            callback = data->_1A8[5];
            if (callback._0 != NULL) {
                Unk8033ECF8 *received = (Unk8033ECF8 *)fn_80339314(sizeof(Unk8033ECF8));
                if (received == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                received->_0 = profileId;
                received->_4 = id;
                strcpy(received->_8, string);
                result = fn_8033FD28(connection, callback, received, NULL, UNK_8033FD28_NOTHING);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
            }
            break;
        }
        case 102:
            if (!fn_8034808C(text, "\\msg\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            fn_8033EED0(connection, profileId, 103, "1", 0);
            break;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a message to a profile through the server
Unk8033FC68Result fn_8033EDDC(Unk8033DB54 **connection, s32 profileId, s32 type, const char *message) {
    char text[3501];
    Unk8033DB54 *data = *connection;
    fn_80347F50(text, message, sizeof(text));
    fn_8033F4A0(connection, &data->_210, "\\bm\\");
    fn_8033F4FC(connection, &data->_210, type);
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\t\\");
    fn_8033F4FC(connection, &data->_210, profileId);
    fn_8033F4A0(connection, &data->_210, "\\msg\\");
    fn_8033F4A0(connection, &data->_210, text);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a message to a profile, directly if possible
Unk8033FC68Result fn_8033EED0(Unk8033DB54 **connection, s32 profileId, s32 type, const char *message, s32 arg4) {
    Unk80345578 *profile;
    Unk80344F40 *peer = fn_80344ED0(connection, profileId);
    if (peer == NULL) {
        if (!fn_803458D0(connection, profileId, &profile) || profile->_08 == NULL || profile->_08->_14 == 0) {
            if (arg4 == 0xB00) {
                return UNK_8033FC68_SOCKET_ERROR;
            }
            return fn_8033EDDC(connection, profileId, type, message);
        }
        peer = fn_80344F40(connection, profileId, TRUE);
        if (peer == NULL) {
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        if (profile->_18 == NULL) {
            Unk8033FC68Result result = fn_80345010(connection, peer);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
        } else {
            Unk8033FC68Result result = fn_80345098(connection, peer);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
        }
    }
    Unk8033FC68Result result = fn_80345290(connection, peer, type, message);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    return UNK_8033FC68_SUCCESS;
}

// Tells a player that they are a friend.
static inline Unk8033FC68Result sendAcceptance(Unk8033DB54 **connection, const Unk80345578 *profile) {
    Unk8033DB54 *data = *connection;

    fn_8033F4A0(connection, &data->_210, "\\authadd\\");
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\fromprofileid\\");
    fn_8033F4FC(connection, &data->_210, profile->_00);
    fn_8033F4A0(connection, &data->_210, "\\sig\\");
    fn_8033F4A0(connection, &data->_210, profile->_10);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Accepts a player who asked to be a friend.
Unk8033FC68Result fn_8033F008(Unk8033DB54 **connection, s32 profileId) {
    Unk80345578 *profile;
    Unk8033FC68Result result;
    Unk8033DB54 *data = *connection;

    if (!fn_803458D0(connection, profileId, &profile)) {
        fn_80348458(connection, "Invalid profile.");
        return UNK_8033FC68_2;
    }
    if (profile->_10 == NULL) {
        fn_80348458(connection, "Invalid profile.");
        return UNK_8033FC68_2;
    }
    result = sendAcceptance(connection, profile);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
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

// TODO Name: called by fn_8033F1A0 for each profile after it removed an index: lowers the indices above it
BOOL fn_8033F178(Unk8033DB54 **, Unk80345578 *profile, void *index) {
    Unk8033F178 *status = profile->_08;
    if (status != NULL && status->_00 > (s32)index) {
        status->_00--;
    }
    return TRUE;
}

// TODO Removes a friend.
Unk8033FC68Result fn_8033F1A0(Unk8033DB54 **connection, s32 profileId, BOOL send) {
    Unk80345578 *profile;
    Unk8033DB54 *data = *connection;

    if (!fn_803458D0(connection, profileId, &profile)) {
        fn_80348458(connection, "Invalid profile.");
        return UNK_8033FC68_2;
    }
    if (send == TRUE) {
        fn_8033F4A0(connection, &data->_210, "\\delbuddy\\");
        fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
        fn_8033F4FC(connection, &data->_210, data->_198);
        fn_8033F4A0(connection, &data->_210, "\\delprofileid\\");
        fn_8033F4FC(connection, &data->_210, profile->_00);
        fn_8033F4A0(connection, &data->_210, "\\final\\");
    }
    if (profile->_08 != NULL) {
        s32 index = profile->_08->_00;
        fn_80339338(profile->_08->_08);
        profile->_08->_08 = NULL;
        fn_80339338(profile->_08->_0C);
        profile->_08->_0C = NULL;
        fn_80339338(profile->_08);
        profile->_08 = NULL;
        if (fn_80345CC4(profile)) {
            fn_80345AB0(connection, profile);
        }
        data->_44C--;
        fn_80345BF0(connection, fn_8033F178, (void *)index);
    }
    return UNK_8033FC68_SUCCESS;
}
