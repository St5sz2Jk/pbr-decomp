#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// TODO Name: whether a day, a month and a year are a date from 1900 to 6 June 2079, or are all 0. The day may also be 0
// alone, or with the month
BOOL fn_803416CC(s32 day, s32 month, s32 year) {
    if (day == 0 && month == 0 && year == 0) {
        return TRUE;
    }
    if (day < 0 || month < 0 || year < 0) {
        return FALSE;
    }
    switch (month) {
        case 0:
            if (day != 0) {
                return FALSE;
            }
            break;
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            if (day > 31) {
                return FALSE;
            }
            break;
        case 4:
        case 6:
        case 9:
        case 11:
            if (day > 30) {
                return FALSE;
            }
            break;
        case 2:
            if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
                if (day > 29) {
                    return FALSE;
                }
            } else if (day > 28) {
                return FALSE;
            }
            break;
        default: return FALSE;
    }
    if (year < 1900) {
        return FALSE;
    }
    if (year > 2079) {
        return FALSE;
    }
    if (year == 2079) {
        if (month > 6) {
            return FALSE;
        }
        if (month == 6 && day > 6) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: copies what is known about a profile to the answer to a request of type UNK_80343EDC_PROFILE
void fn_80341830(const Unk80343A90 *source, Unk80343854 *destination) {
    if (source->_00 != NULL) {
        fn_80347F50(destination->_008, source->_00, sizeof(destination->_008));
    } else {
        destination->_008[0] = '\0';
    }
    if (source->_04 != NULL) {
        fn_80347F50(destination->_027, source->_04, sizeof(destination->_027));
    } else {
        destination->_027[0] = '\0';
    }
    if (source->_08 != NULL) {
        fn_80347F50(destination->_03C, source->_08, sizeof(destination->_03C));
    } else {
        destination->_03C[0] = '\0';
    }
    if (source->_0C != NULL) {
        fn_80347F50(destination->_06F, source->_0C, sizeof(destination->_06F));
    } else {
        destination->_06F[0] = '\0';
    }
    if (source->_10 != NULL) {
        fn_80347F50(destination->_08E, source->_10, sizeof(destination->_08E));
    } else {
        destination->_08E[0] = '\0';
    }
    if (source->_14 != NULL) {
        fn_80347F50(destination->_0AD, source->_14, sizeof(destination->_0AD));
    } else {
        destination->_0AD[0] = '\0';
    }
    destination->_0FC = source->_18;
    fn_80347F50(destination->_100, source->_1C, sizeof(destination->_100));
    fn_80347F50(destination->_10B, source->_27, sizeof(destination->_10B));
    destination->_110 = source->_2C;
    destination->_114 = source->_30;
    if (source->_34 != NULL) {
        fn_80347F50(destination->_118, source->_34, sizeof(destination->_118));
    } else {
        destination->_118[0] = '\0';
    }
    destination->_198 = source->_B4;
    destination->_19C = source->_B8;
    destination->_1A0 = source->_BC;
    destination->_1A4 = source->_C0;
    destination->_1A8 = source->_C4;
    if (source->_C8 != NULL) {
        fn_80347F50(destination->_1AC, source->_C8, sizeof(destination->_1AC));
    } else {
        destination->_1AC[0] = '\0';
    }
    destination->_0FC = source->_18;
    destination->_110 = source->_2C;
    destination->_114 = source->_30;
    destination->_198 = source->_B4;
    destination->_19C = source->_B8;
    destination->_1A0 = source->_BC;
    destination->_1A4 = source->_C0;
    destination->_1A8 = source->_C4;
    destination->_1E0 = source->_CC;
    destination->_1E4 = source->_D0;
    destination->_1E8 = source->_D4;
    destination->_1EC = source->_D8;
    destination->_1F0 = source->_DC;
    destination->_1F4 = source->_E0;
    destination->_1F8 = source->_E4;
    destination->_1FC = source->_E8;
    destination->_200 = source->_EC;
}

// Reads a date, 0xDDMMYYYY.
static inline Unk8033FC68Result readDate(Unk8033DB54 **connection, s32 date, s32 *day, s32 *month, s32 *year) {
    s32 newDay = date >> 24 & 0xFF;
    s32 newMonth = date >> 16 & 0xFF;
    s32 newYear = date & 0xFFFF;

    if (!fn_803416CC(newDay, newMonth, newYear)) {
        fn_80348458(connection, "Invalid date.");
        return UNK_8033FC68_2;
    }
    *day = newDay;
    *month = newMonth;
    *year = newYear;
    return UNK_8033FC68_SUCCESS;
}

// Keeps what the server gave about a profile.
static inline void keepInfo(Unk8033DB54 **connection, Unk80345578 *profile, const Unk80343A90 *info) {
    Unk8033DB54 *data = *connection;

    if (data->_100) {
        fn_80343A90(profile);
        profile->_0C = (Unk80343A90 *)fn_80339314(sizeof(Unk80343A90));
        if (profile->_0C != NULL) {
            *profile->_0C = *info;
            profile->_0C->_00 = fn_80338F04(info->_00);
            profile->_0C->_04 = fn_80338F04(info->_04);
            profile->_0C->_08 = fn_80338F04(info->_08);
            profile->_0C->_0C = fn_80338F04(info->_0C);
            profile->_0C->_10 = fn_80338F04(info->_10);
            profile->_0C->_14 = fn_80338F04(info->_14);
            profile->_0C->_C8 = fn_80338F04(info->_C8);
        }
    }
}

// TODO Handles the answer to "\\getprofile\\".
Unk8033FC68Result fn_80341A6C(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    Unk80343A90 info;
    char homepage[76];
    char buffer[64];
    char email[51];
    char aim[51];
    char nick[31];
    char uniqueNick[21];
    char firstName[31];
    char lastName[31];
    Unk8033CE74 callback;
    Unk80344F40 *peer;
    BOOL isNeeded;
    Unk8033DB54 *data = *connection;
    Unk80345578 *profile;
    s32 profileId;
    Unk8033FC68Result result;

    if (fn_80347F94(connection, text, TRUE)) {
        return UNK_8033FC68_SERVER_ERROR;
    }
    if (strncmp(text, "\\pi\\", 4) != 0) {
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
    fn_803458D0(connection, profileId, &profile);
    memset(&info, 0, sizeof(info));
    info._00 = nick;
    info._04 = uniqueNick;
    info._08 = email;
    info._0C = firstName;
    info._10 = lastName;
    info._14 = homepage;
    info._C8 = aim;
    if (!fn_8034808C(text, "\\nick\\", info._00, sizeof(nick))) {
        info._00[0] = '\0';
    }
    if (!fn_8034808C(text, "\\uniquenick\\", info._04, sizeof(uniqueNick))) {
        info._04[0] = '\0';
    }
    if (!fn_8034808C(text, "\\email\\", info._08, sizeof(email))) {
        info._08[0] = '\0';
    }
    if (!fn_8034808C(text, "\\firstname\\", info._0C, sizeof(firstName))) {
        info._0C[0] = '\0';
    }
    if (!fn_8034808C(text, "\\lastname\\", info._10, sizeof(lastName))) {
        info._10[0] = '\0';
    }
    if (!fn_8034808C(text, "\\icquin\\", buffer, sizeof(buffer))) {
        info._18 = -1;
    } else {
        info._18 = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\homepage\\", info._14, sizeof(homepage))) {
        info._14[0] = '\0';
    }
    if (!fn_8034808C(text, "\\zipcode\\", info._1C, sizeof(info._1C))) {
        info._1C[0] = '\0';
    }
    if (!fn_8034808C(text, "\\countrycode\\", info._27, sizeof(info._27))) {
        info._27[0] = '\0';
    }
    if (!fn_8034808C(text, "\\lon\\", buffer, sizeof(buffer))) {
        info._2C = 0.0f;
    } else {
        info._2C = atof(buffer);
    }
    if (!fn_8034808C(text, "\\lat\\", buffer, sizeof(buffer))) {
        info._30 = 0.0f;
    } else {
        info._30 = atof(buffer);
    }
    if (!fn_8034808C(text, "\\loc\\", info._34, sizeof(info._34))) {
        info._34[0] = '\0';
    }
    if (!fn_8034808C(text, "\\birthday\\", buffer, sizeof(buffer))) {
        info._B4 = 0;
        info._B8 = 0;
        info._BC = 0;
    } else {
        result = readDate(connection, atoi(buffer), &info._B4, &info._B8, &info._BC);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    if (!fn_8034808C(text, "\\sex\\", buffer, sizeof(buffer))) {
        info._C0 = 0x502;
    } else if (buffer[0] == '0') {
        info._C0 = 0x500;
    } else if (buffer[0] == '1') {
        info._C0 = 0x501;
    } else {
        info._C0 = 0x502;
    }
    if (!fn_8034808C(text, "\\pmask\\", buffer, sizeof(buffer))) {
        info._C4 = -1;
    } else {
        info._C4 = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\aim\\", info._C8, sizeof(aim))) {
        info._C8[0] = '\0';
    }
    if (!fn_8034808C(text, "\\pic\\", buffer, sizeof(buffer))) {
        info._CC = 0;
    } else {
        info._CC = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\occ\\", buffer, sizeof(buffer))) {
        info._D0 = 0;
    } else {
        info._D0 = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\ind\\", buffer, sizeof(buffer))) {
        info._D4 = 0;
    } else {
        info._D4 = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\inc\\", buffer, sizeof(buffer))) {
        info._D8 = 0;
    } else {
        info._D8 = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\mar\\", buffer, sizeof(buffer))) {
        info._DC = 0;
    } else {
        info._DC = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\chc\\", buffer, sizeof(buffer))) {
        info._E0 = 0;
    } else {
        info._E0 = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\i1\\", buffer, sizeof(buffer))) {
        info._E4 = 0;
    } else {
        info._E4 = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\o1\\", buffer, sizeof(buffer))) {
        info._E8 = 0;
    } else {
        info._E8 = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\conn\\", buffer, sizeof(buffer))) {
        info._EC = 0;
    } else {
        info._EC = atoi(buffer);
    }
    if (!fn_8034808C(text, "\\sig\\", buffer, sizeof(buffer))) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    isNeeded = data->_100;
    for (peer = data->_450; peer != NULL; peer = peer->_40) {
        if (peer->_0C == profileId && peer->_00 == UNK_80344F40_PROFILE_REQUESTED) {
            if (profile == NULL) {
                profile = fn_803457FC(connection, profileId);
            }
            peer->_00 = UNK_80344F40_102;
            isNeeded = TRUE;
        }
    }
    if (profile == NULL && data->_100) {
        profile = fn_803457FC(connection, profileId);
    }
    if (isNeeded) {
        fn_80339338(profile->_18);
        profile->_18 = NULL;
        profile->_18 = fn_80338F04(buffer);
    }
    if (data->_100) {
        keepInfo(connection, profile, &info);
    }
    callback = request->_0C;
    if (callback._0 != NULL) {
        Unk80343854 *answer = (Unk80343854 *)fn_80339314(sizeof(Unk80343854));
        if (answer == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        fn_80341830(&info, answer);
        answer->_000 = UNK_8033FC68_SUCCESS;
        answer->_004 = profileId;
        result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_NOTHING);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    fn_8034405C(connection, request);
    return UNK_8033FC68_SUCCESS;
}

// TODO Adds what changed in the own profile to the text to be sent.
Unk8033FC68Result fn_8034232C(Unk8033DB54 **connection, Unk8033F31C *buffer) {
    Unk8033DB54 *data = *connection;

    if (data->_45C.mLength > 0) {
        fn_8033F4A0(connection, buffer, "\\updatepro\\\\sesskey\\");
        fn_8033F4FC(connection, buffer, data->_198);
        fn_8033F4A0(connection, buffer, data->_45C.mData);
        fn_8033F4A0(connection, buffer, "\\partnerid\\");
        fn_8033F4FC(connection, buffer, data->_1A4);
        fn_8033F4A0(connection, buffer, "\\final\\");
        data->_45C.mLength = 0;
    }
    if (data->_46C.mLength > 0) {
        fn_8033F4A0(connection, buffer, "\\updateui\\\\sesskey\\");
        fn_8033F4FC(connection, buffer, data->_198);
        fn_8033F4A0(connection, buffer, data->_46C.mData);
        fn_8033F4A0(connection, buffer, "\\final\\");
        data->_46C.mLength = 0;
    }
    return UNK_8033FC68_SUCCESS;
}

// Adds a value of the profile to what fn_8034232C sends.
static inline Unk8033FC68Result addInfo(Unk8033DB54 **connection, const char *key, const char *value) {
    Unk8033FC68Result result;
    Unk8033DB54 *data = *connection;

    result = fn_8033F4A0(connection, &data->_45C, key);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4A0(connection, &data->_45C, value);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    return UNK_8033FC68_SUCCESS;
}

// Adds a value of the user to what fn_8034232C sends.
static inline Unk8033FC68Result addPrivateInfo(Unk8033DB54 **connection, const char *key, const char *value) {
    Unk8033FC68Result result;
    Unk8033DB54 *data = *connection;

    result = fn_8033F4A0(connection, &data->_46C, key);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4A0(connection, &data->_46C, value);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Sets a number of the own profile.
Unk8033FC68Result fn_80342440(Unk8033DB54 **connection, Unk80342440Info info, s32 value) {
    char text[16];
    Unk8033FC68Result result;

    switch (info) {
        case UNK_80342440_ZIPCODE:
            if (value < 0) {
                fn_80348458(connection, "Invalid zipcode.");
                return UNK_8033FC68_2;
            }
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\zipcode\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_SEX:
            switch (value) {
                case 0x500:
                    result = addInfo(connection, "\\sex\\", "0");
                    if (result != UNK_8033FC68_SUCCESS) {
                        return result;
                    }
                    break;
                case 0x501:
                    result = addInfo(connection, "\\sex\\", "1");
                    if (result != UNK_8033FC68_SUCCESS) {
                        return result;
                    }
                    break;
                case 0x502:
                    result = addInfo(connection, "\\sex\\", "2");
                    if (result != UNK_8033FC68_SUCCESS) {
                        return result;
                    }
                    break;
                default: fn_80348458(connection, "Invalid sex."); return UNK_8033FC68_2;
            }
            break;
        case UNK_80342440_ICQUIN:
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\icquin\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_CPUBRANDID:
            sprintf(text, "%d", value);
            result = addPrivateInfo(connection, "\\cpubrandid\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_CPUSPEED:
            sprintf(text, "%d", value);
            result = addPrivateInfo(connection, "\\cpuspeed\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_MEMORY:
            sprintf(text, "%d", value / 16);
            result = addPrivateInfo(connection, "\\memory\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_VIDEOCARD1RAM:
            sprintf(text, "%d", value / 4);
            result = addPrivateInfo(connection, "\\videocard1ram\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_VIDEOCARD2RAM:
            sprintf(text, "%d", value / 4);
            result = addPrivateInfo(connection, "\\videocard2ram\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_CONNECTIONID:
            sprintf(text, "%d", value);
            result = addPrivateInfo(connection, "\\connectionid\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_CONNECTIONSPEED:
            sprintf(text, "%d", value);
            result = addPrivateInfo(connection, "\\connectionspeed\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_HASNETWORK:
            if (value != 0) {
                value = 1;
            }
            sprintf(text, "%d", value);
            result = addPrivateInfo(connection, "\\hasnetwork\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_PIC:
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\pic\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_OCC:
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\occ\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_IND:
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\ind\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_INC:
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\inc\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_MAR:
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\mar\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_CHC:
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\chc\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_I1:
            sprintf(text, "%d", value);
            result = addInfo(connection, "\\i1\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        default: fn_80348458(connection, "Invalid info."); return UNK_8033FC68_2;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Sets a text of the own profile, or a number given as a text.
Unk8033FC68Result fn_80342C80(Unk8033DB54 **connection, Unk80342440Info info, const char *value) {
    char text[256];
    char password[45];
    char sex;
    Unk8033FC68Result result;
    Unk8033DB54 *data = *connection;

    if (value == NULL) {
        fn_80348458(connection, "Invalid value.");
        return UNK_8033FC68_2;
    }
    switch (info) {
        case UNK_80342440_NICK:
            if (value[0] == '\0') {
                fn_80348458(connection, "Invalid value.");
                return UNK_8033FC68_2;
            }
            fn_80347F50(text, value, sizeof(data->_110));
            fn_80347F50(data->_110, text, sizeof(data->_110));
            result = addInfo(connection, "\\nick\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_UNIQUENICK:
            if (value[0] == '\0') {
                fn_80348458(connection, "Invalid value.");
                return UNK_8033FC68_2;
            }
            fn_80347F50(text, value, sizeof(data->_12F));
            fn_80347F50(data->_12F, text, sizeof(data->_12F));
            result = addInfo(connection, "\\uniquenick\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_EMAIL:
            if (value[0] == '\0') {
                fn_80348458(connection, "Invalid value.");
                return UNK_8033FC68_2;
            }
            fn_80347F50(text, value, sizeof(data->_144));
            fn_80338F74(text);
            fn_80347F50(data->_144, text, sizeof(data->_144));
            result = addPrivateInfo(connection, "\\email\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_PASSWORD:
            if (value[0] == '\0') {
                fn_80348458(connection, "Invalid value.");
                return UNK_8033FC68_2;
            }
            fn_80347F50(text, value, sizeof(data->_177));
            fn_80347F50(data->_177, text, sizeof(data->_177));
            fn_80348494(data->_177, password);
            result = addPrivateInfo(connection, "\\passwordenc\\", password);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_FIRSTNAME:
            fn_80347F50(text, value, 31);
            result = addInfo(connection, "\\firstname\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_LASTNAME:
            fn_80347F50(text, value, 31);
            result = addInfo(connection, "\\lastname\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_HOMEPAGE:
            fn_80347F50(text, value, 76);
            result = addInfo(connection, "\\homepage\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_ZIPCODE:
            fn_80347F50(text, value, 11);
            result = addInfo(connection, "\\zipcode\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_COUNTRYCODE:
            if (strlen(value) != 2) {
                fn_80348458(connection, "Invalid countrycode.");
                return UNK_8033FC68_2;
            }
            fn_80347F50(text, value, 3);
            result = addInfo(connection, "\\countrycode\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_SEX:
            sex = toupper(value[0]);
            if (sex == 'M') {
                strcpy(text, "0");
            } else if (sex == 'F') {
                strcpy(text, "1");
            } else {
                strcpy(text, "2");
            }
            result = addInfo(connection, "\\sex\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_ICQUIN:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\icquin\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_CPUSPEED:
            result = fn_80342440(connection, UNK_80342440_CPUSPEED, atoi(value));
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_MEMORY:
            result = fn_80342440(connection, UNK_80342440_MEMORY, atoi(value));
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_VIDEOCARD1STRING:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\videocard1string\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_VIDEOCARD1RAM:
            result = fn_80342440(connection, UNK_80342440_VIDEOCARD1RAM, atoi(value));
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_VIDEOCARD2STRING:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\videocard2string\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_VIDEOCARD2RAM:
            result = fn_80342440(connection, UNK_80342440_VIDEOCARD2RAM, atoi(value));
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_CONNECTIONSPEED:
            result = fn_80342440(connection, UNK_80342440_CONNECTIONSPEED, atoi(value));
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_HASNETWORK:
            result = fn_80342440(connection, UNK_80342440_HASNETWORK, atoi(value));
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_OSSTRING:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\osstring\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_AIM:
            fn_80347F50(text, value, 51);
            result = addInfo(connection, "\\aim\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_PIC:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\pic\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_OCC:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\occ\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_IND:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\ind\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_INC:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\inc\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_MAR:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\mar\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_CHC:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\chc\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80342440_I1:
            fn_80347F50(text, value, sizeof(text));
            result = addInfo(connection, "\\i1\\", text);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        default: fn_80348458(connection, "Invalid info."); return UNK_8033FC68_2;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Sets which parts of the own profile others see, from the string it leaves. The linker stripped it.
Unk8033FC68Result setPublicMask(Unk8033DB54 **connection, s32 mask) {
    char text[16];

    sprintf(text, "%d", mask);
    return addInfo(connection, "\\publicmask\\", text);
}

// TODO Name: asks for a profile
Unk8033FC68Result fn_80343790(Unk8033DB54 **connection, s32 profileId, s32 id) {
    Unk8033DB54 *data = *connection;
    fn_8033F4A0(connection, &data->_210, "\\getprofile\\\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\profileid\\");
    fn_8033F4FC(connection, &data->_210, profileId);
    fn_8033F4A0(connection, &data->_210, "\\id\\");
    fn_8033F4FC(connection, &data->_210, id);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Asks for a profile, or gives what is known about it if arg2 is 1.
Unk8033FC68Result
fn_80343854(Unk8033DB54 **connection, s32 profileId, s32 arg2, BOOL wait, Unk8033CE74Callback callback, void *param) {
    Unk80345578 *profile;
    s32 id;
    Unk8033FC68Result result;
    Unk8033DB54 *data = *connection;
    Unk80343EDC *request = NULL;
    BOOL isKnown = arg2 == 1;
    if (!data->_100) {
        isKnown = FALSE;
    }
    if (callback != NULL && isKnown && fn_803458D0(connection, profileId, &profile) && profile->_0C != NULL) {
        Unk8033CE74 call;
        Unk80343854 *answer = (Unk80343854 *)fn_80339314(sizeof(Unk80343854));
        if (answer == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        fn_80341830(profile->_0C, answer);
        answer->_000 = UNK_8033FC68_SUCCESS;
        answer->_004 = profileId;
        call._0 = callback;
        call._4 = param;
        result = fn_80343EDC(connection, UNK_80343EDC_PROFILE, NULL, &request, TRUE, callback, param);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        id = request->_18;
        result = fn_8033FD28(connection, call, answer, request, UNK_8033FD28_NOTHING);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        fn_8034405C(connection, request);
    } else {
        result = fn_80343EDC(connection, UNK_80343EDC_PROFILE, NULL, &request, wait, callback, param);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        id = request->_18;
        result = fn_80343790(connection, profileId, id);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    if (wait) {
        result = fn_8033E1AC(connection, id);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: frees what "\pi\" gave about a profile
void fn_80343A90(Unk80345578 *profile) {
    if (profile->_0C == NULL) {
        return;
    }
    fn_80339338(profile->_0C->_00);
    profile->_0C->_00 = NULL;
    fn_80339338(profile->_0C->_04);
    profile->_0C->_04 = NULL;
    fn_80339338(profile->_0C->_08);
    profile->_0C->_08 = NULL;
    fn_80339338(profile->_0C->_0C);
    profile->_0C->_0C = NULL;
    fn_80339338(profile->_0C->_10);
    profile->_0C->_10 = NULL;
    fn_80339338(profile->_0C->_14);
    profile->_0C->_14 = NULL;
    fn_80339338(profile->_0C->_C8);
    profile->_0C->_C8 = NULL;
    fn_80339338(profile->_0C);
    profile->_0C = NULL;
}
