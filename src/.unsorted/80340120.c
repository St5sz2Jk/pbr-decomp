#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/so/SOOption.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SOCKET_ERROR -1
#define LOGIN_USER_SIZE 83

extern char lbl_80610AF8[64];                       // name of the game
char lbl_8044A820[64] = "gpcm.gs.nintendowifi.net"; // host of the server

// TODO Opens the socket for the peers and starts the connection to the server.
Unk8033FC68Result fn_80340120(Unk8033DB54 **connection, Unk80343EDC *request) {
    Unk8033DB54 *data = *connection;
    SOSockAddrIn address;
    s32 length;
    SOHostEnt *host;

    if (!data->_10C) {
        data->_220 = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, 0);
        if (data->_220 == SOCKET_ERROR) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error creating a socket.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        if (!fn_80338654(data->_220, FALSE)) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error making a socket non-blocking.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        memset(&address, 0, sizeof(address));
        address.family = SO_PF_INET;
        if (fn_80337C64(data->_220, &address, sizeof(address)) == SOCKET_ERROR) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error binding a socket.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        if (fn_80337D40(data->_220, 5) == SOCKET_ERROR) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error listening on a socket.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        length = sizeof(address);
        if (fn_80337F14(data->_220, &address, &length) == SOCKET_ERROR) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error getting a socket's addres.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        data->_224 = address.port;
    } else {
        data->_220 = SOCKET_ERROR;
        data->_224 = 0;
    }
    data->_1F0 = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, 0);
    if (data->_1F0 == SOCKET_ERROR) {
        fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error creating a socket.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    if (!fn_80338654(data->_1F0, FALSE)) {
        fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error making a socket non-blocking.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    memset(&address, 0, sizeof(address));
    address.family = SO_PF_INET;
    if (fn_80337F70(lbl_8044A820) == 0xFFFFFFFF) {
        host = fn_803380D8(lbl_8044A820);
        if (host == NULL) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "Could not resolve connection mananger host name.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        address.addr.addr = *(u32 *)host->addrList[0];
    } else {
        address.addr.addr = fn_80337F70(lbl_8044A820);
    }
    address.port = SOHtoNs(29900);
    if (fn_80337CDC(data->_1F0, &address, sizeof(address)) == SOCKET_ERROR) {
        s32 error = fn_80337FA8(data->_1F0);
        if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error connecting a socket.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
    }
    request->_14 = 1;
    data->_1F4 = UNK_80341390_CONNECTING;
    return UNK_8033FC68_SUCCESS;
}

// TODO Starts a login.
Unk8033FC68Result fn_8034046C(Unk8033DB54 **connection,
                              const char *nick,
                              const char *uniqueNick,
                              const char *email,
                              const char *password,
                              const char *token,
                              const char *challenge,
                              const char *cdKey,
                              s32 firewall,
                              BOOL isNewUser,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    Unk8034046C *login;
    Unk80343EDC *request;
    Unk8033FC68Result result;
    Unk8033DB54 *data = *connection;

    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        result = fn_8033DD88(connection);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    if (data->_1F4 != UNK_80341390_CLOSED) {
        fn_80348458(connection, "Invalid connection.");
        return UNK_8033FC68_2;
    }
    switch (firewall) {
        case 1:  data->_10C = TRUE; break;
        case 0:  data->_10C = FALSE; break;
        default: fn_80348458(connection, "Invalid firewall."); return UNK_8033FC68_2;
    }
    fn_80347F50(data->_110, nick, sizeof(data->_110));
    fn_80347F50(data->_12F, uniqueNick, sizeof(data->_12F));
    fn_80347F50(data->_144, email, sizeof(data->_144));
    fn_80347F50(data->_177, password, sizeof(data->_177));
    fn_80338F74(data->_144);
    login = (Unk8034046C *)fn_80339314(sizeof(Unk8034046C));
    if (login == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    memset(login, 0, sizeof(Unk8034046C));
    login->_304 = isNewUser;
    if (token[0] != '\0' && challenge[0] != '\0') {
        fn_80347F50(login->_0C2, token, sizeof(login->_0C2));
        fn_80347F50(login->_1C2, challenge, sizeof(login->_1C2));
    }
    if (cdKey != NULL) {
        fn_80347F50(login->_2C2, cdKey, sizeof(login->_2C2));
    }
    result = fn_80343EDC(connection, UNK_80343EDC_LOGIN, login, &request, wait, callback, param);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_80340120(connection, request);
    if (result != UNK_8033FC68_SUCCESS) {
        request->_1C = result;
        fn_80343B64(connection, request);
        fn_80341520(connection, FALSE);
        return result;
    }
    if (request->_08) {
        result = fn_8033E1AC(connection, request->_18);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Sends "\\login\\" with the answer to the challenge of the server.
Unk8033FC68Result fn_803406C0(Unk8033DB54 **connection, Unk8034046C *login) {
    char buffer[512];
    char userText[LOGIN_USER_SIZE];
    char response[33];
    char partner[12];
    Unk8033DB54 *data = *connection;
    Unk80345578 *profile;
    const char *user;
    s32 i;
    const char *password;

    for (i = 0; i < 32; i++) {
        login->_080[i] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"[(u32)rand() % 62];
    }
    login->_080[i] = '\0';
    if (login->_1C2[0] != '\0') {
        password = login->_1C2;
    } else {
        password = data->_177;
    }
    fn_80337A0C(password, strlen(password), login->_0A1);
    if (data->_1A4 != 0) {
        sprintf(partner, "%d@", data->_1A4);
    } else {
        strcpy(partner, "");
    }
    if (login->_0C2[0] != '\0') {
        user = login->_0C2;
    } else if (data->_12F[0] != '\0') {
        sprintf(userText, "%s%s", partner, data->_12F);
        user = userText;
    } else {
        sprintf(userText, "%s%s@%s", partner, data->_110, data->_144);
        user = userText;
    }
    sprintf(buffer,
            "%s%s%s%s%s%s",
            login->_0A1,
            "                                                ",
            user,
            login->_080,
            login->_000,
            login->_0A1);
    fn_80337A0C(buffer, strlen(buffer), response);
    if (data->_100) {
        fn_80345B48(connection, data->_110, data->_144, &profile);
        if (profile != NULL) {
            data->_19C = profile->_04;
            data->_1A0 = profile->_00;
        }
    }
    fn_8033F4A0(connection, &data->_210, "\\login\\");
    fn_8033F4A0(connection, &data->_210, "\\challenge\\");
    fn_8033F4A0(connection, &data->_210, login->_080);
    if (login->_0C2[0] != '\0') {
        fn_8033F4A0(connection, &data->_210, "\\authtoken\\");
        fn_8033F4A0(connection, &data->_210, login->_0C2);
    } else if (data->_12F[0] != '\0') {
        fn_8033F4A0(connection, &data->_210, "\\uniquenick\\");
        fn_8033F4A0(connection, &data->_210, data->_12F);
    } else {
        fn_8033F4A0(connection, &data->_210, "\\user\\");
        fn_8033F4A0(connection, &data->_210, data->_110);
        fn_8033F4A0(connection, &data->_210, "@");
        fn_8033F4A0(connection, &data->_210, data->_144);
    }
    if (data->_19C != 0) {
        fn_8033F4A0(connection, &data->_210, "\\userid\\");
        fn_8033F4FC(connection, &data->_210, data->_19C);
    }
    if (data->_1A0 != 0) {
        fn_8033F4A0(connection, &data->_210, "\\profileid\\");
        fn_8033F4FC(connection, &data->_210, data->_1A0);
    }
    fn_8033F4A0(connection, &data->_210, "\\partnerid\\");
    fn_8033F4FC(connection, &data->_210, data->_1A4);
    fn_8033F4A0(connection, &data->_210, "\\response\\");
    fn_8033F4A0(connection, &data->_210, response);
    if (data->_10C == TRUE) {
        fn_8033F4A0(connection, &data->_210, "\\firewall\\1");
    }
    fn_8033F4A0(connection, &data->_210, "\\port\\");
    fn_8033F4FC(connection, &data->_210, (s16)SONtoHs(data->_224));
    fn_8033F4A0(connection, &data->_210, "\\productid\\");
    fn_8033F4FC(connection, &data->_210, data->_484);
    fn_8033F4A0(connection, &data->_210, "\\gamename\\");
    fn_8033F4A0(connection, &data->_210, lbl_80610AF8);
    fn_8033F4A0(connection, &data->_210, "\\namespaceid\\");
    fn_8033F4FC(connection, &data->_210, data->_488);
    fn_8033F4A0(connection, &data->_210, "\\sdkrevision\\");
    fn_8033F4FC(connection, &data->_210, 3);
    fn_8033F4A0(connection, &data->_210, "\\id\\1");
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Sends "\\newuser\\".
Unk8033FC68Result fn_80340AE4(Unk8033DB54 **connection, const Unk8034046C *login) {
    char text[65];
    char encoded[89];
    char password[45];
    Unk8033DB54 *data = *connection;

    fn_80348494(data->_177, password);
    fn_8033F4A0(connection, &data->_210, "\\newuser\\");
    fn_8033F4A0(connection, &data->_210, "\\email\\");
    fn_8033F4A0(connection, &data->_210, data->_144);
    fn_8033F4A0(connection, &data->_210, "\\nick\\");
    fn_8033F4A0(connection, &data->_210, data->_110);
    fn_8033F4A0(connection, &data->_210, "\\passwordenc\\");
    fn_8033F4A0(connection, &data->_210, password);
    fn_8033F4A0(connection, &data->_210, "\\productid\\");
    fn_8033F4FC(connection, &data->_210, data->_484);
    fn_8033F4A0(connection, &data->_210, "\\gamename\\");
    fn_8033F4A0(connection, &data->_210, lbl_80610AF8);
    fn_8033F4A0(connection, &data->_210, "\\namespaceid\\");
    fn_8033F4FC(connection, &data->_210, data->_488);
    fn_8033F4A0(connection, &data->_210, "\\uniquenick\\");
    fn_8033F4A0(connection, &data->_210, data->_12F);
    if (login->_2C2[0] != '\0') {
        u32 i;
        u32 length = strlen(login->_2C2);

        fn_80339060(0x79707367);
        for (i = 0; i < length; i++) {
            s8 key = fn_80339078(0, 0xFF);
            text[i] = key ^ login->_2C2[i];
        }
        text[i] = '\0';
        fn_803390EC(text, encoded, length, 1);
        fn_8033F4A0(connection, &data->_210, "\\cdkeyenc\\");
        fn_8033F4A0(connection, &data->_210, encoded);
    }
    fn_8033F4A0(connection, &data->_210, "\\partnerid\\");
    fn_8033F4FC(connection, &data->_210, data->_1A4);
    fn_8033F4A0(connection, &data->_210, "\\id\\1");
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Handles an answer to a login.
Unk8033FC68Result fn_80340D04(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    char buffer[512];
    char userText[LOGIN_USER_SIZE];
    char response[33];
    char uniqueNick[21];
    char partner[12];
    Unk8034046C *login;
    const char *user;
    Unk8033FC68Result result;
    Unk8033DB54 *data = *connection;

    if (fn_80347F94(connection, text, FALSE)) {
        if (data->_434 == UNK_80348408_106 && data->_1A0 != 0) {
            fn_80345A64(connection, data->_1A0);
            data->_19C = 0;
            data->_1A0 = 0;
        } else if (data->_434 == UNK_80348408_201) {
            if (fn_8034808C(text, "\\pid\\", buffer, sizeof(buffer))) {
                data->_1A0 = atoi(buffer);
            }
        }
        fn_80348408(connection, data->_434, data->_000);
        fn_8033FC68(connection, UNK_8033FC68_SERVER_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SERVER_ERROR;
    }
    login = (Unk8034046C *)request->_04;
    switch (request->_14) {
        case 1:
            if (strncmp(text, "\\lc\\1", 5) != 0) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (!fn_8034808C(text, "\\challenge\\", login->_000, sizeof(login->_000))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (login->_304) {
                result = fn_80340AE4(connection, login);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
                request->_14 = 3;
            } else {
                result = fn_803406C0(connection, login);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
                request->_14 = 2;
            }
            break;
        case 3:
            if (strncmp(text, "\\nur\\", 5) != 0) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (!fn_8034808C(text, "\\userid\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexepected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            data->_19C = atoi(buffer);
            if (!fn_8034808C(text, "\\profileid\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexepected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            data->_1A0 = atoi(buffer);
            result = fn_803406C0(connection, login);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            request->_14 = 2;
            break;
        case 2: {
            Unk8033CE74 callback;
            if (strncmp(text, "\\lc\\2", 5) != 0) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (!fn_8034808C(text, "\\sesskey\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexepected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            data->_198 = atoi(buffer);
            if (!fn_8034808C(text, "\\userid\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexepected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            data->_19C = atoi(buffer);
            if (!fn_8034808C(text, "\\profileid\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexepected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            data->_1A0 = atoi(buffer);
            if (!fn_8034808C(text, "\\uniquenick\\", uniqueNick, sizeof(uniqueNick))) {
                uniqueNick[0] = '\0';
            }
            if (!fn_8034808C(text, "\\lt\\", data->_48C, sizeof(data->_48C))) {
                data->_48C[0] = '\0';
            }
            if (data->_1A4 != 0) {
                sprintf(partner, "%d@", data->_1A4);
            } else {
                strcpy(partner, "");
            }
            if (login->_0C2[0] != '\0') {
                user = login->_0C2;
            } else if (data->_12F[0] != '\0') {
                sprintf(userText, "%s%s", partner, data->_12F);
                user = userText;
            } else {
                sprintf(userText, "%s%s@%s", partner, data->_110, data->_144);
                user = userText;
            }
            sprintf(buffer,
                    "%s%s%s%s%s%s",
                    login->_0A1,
                    "                                                ",
                    user,
                    login->_000,
                    login->_080,
                    login->_0A1);
            fn_80337A0C(buffer, strlen(buffer), response);
            if (!fn_8034808C(text, "\\proof\\", buffer, sizeof(buffer))) {
                fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexepected data was received from the server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (memcmp(response, buffer, 32) != 0) {
                fn_80348408(connection, UNK_80348408_108, "Could not authenticate server.");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (data->_100) {
                Unk80345578 *profile = fn_803457FC(connection, data->_1A0);
                profile->_00 = data->_1A0;
                profile->_04 = data->_19C;
            }
            data->_1F4 = UNK_80341390_LOGGED_IN;
            callback = request->_0C;
            if (callback._0 != NULL) {
                Unk80340D04 *answer = (Unk80340D04 *)fn_80339314(sizeof(Unk80340D04));
                if (answer == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(answer, 0, sizeof(Unk80340D04));
                answer->_04 = data->_1A0;
                answer->_00 = UNK_8033FC68_SUCCESS;
                fn_80347F50(answer->_08, uniqueNick, sizeof(answer->_08));
                result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_NOTHING);
                if (result != UNK_8033FC68_SUCCESS) {
                    return result;
                }
            }
            fn_8034405C(connection, request);
            break;
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: tests whether the connection to the server is made
Unk8033FC68Result fn_80341390(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    Unk80348138State state;
    Unk8033FC68Result result = fn_80348138(connection, data->_1F0, &state);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    if (state == UNK_80348138_FAILED) {
        fn_80348408(connection, UNK_80348408_REFUSED, "The server has refused the connection.");
        fn_8033FC68(connection, UNK_8033FC68_SERVER_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SERVER_ERROR;
    }
    if (state == UNK_80348138_WAITING) {
        return UNK_8033FC68_SUCCESS;
    }
    data->_1F4 = UNK_80341390_CONNECTED;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: called by fn_80341520 for each profile: clears it, or removes it and returns FALSE
BOOL fn_80341430(Unk8033DB54 **connection, Unk80345578 *profile, void *) {
    Unk8033DB54 *data = *connection;
    if (profile->_08 != NULL && !data->_104) {
        fn_80339338(profile->_08->_08);
        profile->_08->_08 = NULL;
        fn_80339338(profile->_08->_0C);
        profile->_08->_0C = NULL;
        fn_80339338(profile->_08);
        profile->_08 = NULL;
    }
    fn_80339338(profile->_10);
    profile->_10 = NULL;
    fn_80339338(profile->_18);
    profile->_18 = NULL;
    profile->_14 = 0;
    if (profile->_0C == NULL || (data->_104 == TRUE && profile->_08 == NULL)) {
        fn_80345AB0(connection, profile);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: closes the connection to the server and frees what depends on it; tell sends "\logout\" first
void fn_80341520(Unk8033DB54 **connection, BOOL tell) {
    Unk8033DB54 *data = *connection;
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        return;
    }
    if (data->_1F4 != UNK_80341390_CLOSED) {
        BOOL closed;
        if (tell && data->_1F4 == UNK_80341390_LOGGED_IN) {
            fn_8033F4A0(connection, &data->_210, "\\logout\\\\sesskey\\");
            fn_8033F4FC(connection, &data->_210, data->_198);
            fn_8033F4A0(connection, &data->_210, "\\final\\");
        }
        fn_8033F994(connection, data->_1F0, &data->_210, &closed, TRUE, "CM");
        if (data->_1F0 != -1) {
            fn_80337C30(data->_1F0, 2);
            fn_80337BFC(data->_1F0);
            data->_1F0 = -1;
        }
        if (data->_220 != -1) {
            fn_80337C30(data->_220, 2);
            fn_80337BFC(data->_220);
            data->_220 = -1;
        }
        data->_1F4 = UNK_80341390_DISCONNECTED;
        data->_19C = 0;
        data->_1A0 = 0;
    }
    fn_80339338(data->_1F8.mData);
    data->_1F8.mData = NULL;
    fn_80339338(data->_208);
    data->_208 = NULL;
    fn_80339338(data->_210.mData);
    data->_210.mData = NULL;
    fn_80339338(data->_45C.mData);
    data->_45C.mData = NULL;
    fn_80339338(data->_46C.mData);
    data->_46C.mData = NULL;
    while (data->_440 != NULL) {
        fn_8034405C(connection, data->_440);
    }
    data->_440 = NULL;
    Unk80344F40 *peer = data->_450;
    while (peer != NULL) {
        Unk80344F40 *freed = peer;
        peer = peer->_40;
        fn_80344AEC(connection, freed);
    }
    data->_450 = NULL;
    while (!fn_80345BF0(connection, fn_80341430, NULL)) {}
}
