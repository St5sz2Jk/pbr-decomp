#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/so/SOOption.h>
#include <string.h>

#define SOCKET_ERROR -1
#define SEARCH_BUFFER_SIZE 4096
#define SEARCH_TIME_LIMIT 60000 // milliseconds

extern char lbl_80610AF8[64]; // name of the game

char lbl_8044B228[64] = "gpsp.gs.nintendowifi.net"; // host of the server for searches

// TODO Starts to connect to the server for searches.
Unk8033FC68Result fn_80345D14(Unk8033DB54 **connection, Unk80343EDC *request) {
    SOSockAddrIn address;
    SOHostEnt *host;
    Unk80345EE4 *search = (Unk80345EE4 *)request->_04;

    search->_008.mSize = SEARCH_BUFFER_SIZE;
    search->_008.mData = (char *)fn_80339314(SEARCH_BUFFER_SIZE + 1);
    if (search->_008.mData == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    search->_004 = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, 6);
    if (search->_004 == SOCKET_ERROR) {
        fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error creating a socket.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    if (!fn_80338654(search->_004, FALSE)) {
        fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error making a socket non-blocking.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    host = fn_803380D8(lbl_8044B228);
    if (host == NULL) {
        fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "Could not resolve search mananger host name.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    memset(&address, 0, sizeof(address));
    address.family = SO_PF_INET;
    address.addr.addr = *(u32 *)host->addrList[0];
    address.port = SOHtoNs(29901);
    if (fn_80337CDC(search->_004, &address, sizeof(address)) == SOCKET_ERROR) {
        s32 error = fn_80337FA8(search->_004);
        if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error connecting a socket.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
    }
    request->_14 = 1;
    search->_148 = fn_80338FD8();
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: allocates the data of a search
Unk8033FC68Result fn_80345EE4(Unk8033DB54 **connection, Unk80345EE4 **search, Unk80345EE4Type type) {
    Unk80345EE4 *created = (Unk80345EE4 *)fn_80339314(sizeof(Unk80345EE4));
    if (created == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    memset(created, 0, sizeof(Unk80345EE4));
    created->_000 = type;
    created->_004 = -1;
    created->_008.mData = NULL;
    created->_008.mLength = 0;
    created->_008._C = 0;
    created->_008.mSize = 0;
    created->_018.mLength = 0;
    created->_018._C = 0;
    created->_018.mSize = 0x1000;
    created->_018.mData = (char *)fn_80339314(created->_018.mSize + 1);
    if (created->_018.mData == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    created->_140 = FALSE;
    created->_144 = FALSE;
    *search = created;
    return UNK_8033FC68_SUCCESS;
}

// Makes the request of a search and starts its connection.
static inline Unk8033FC68Result
startSearch(Unk8033DB54 **connection, Unk80345EE4 *search, BOOL wait, Unk8033CE74Callback callback, void *param) {
    Unk8033DB54 *data = *connection;
    Unk80343EDC *request;
    Unk8033FC68Result result;

    data->_22C++;
    result = fn_80343EDC(connection, UNK_80343EDC_SEARCH, search, &request, wait, callback, param);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_80345D14(connection, request);
    if (result != UNK_8033FC68_SUCCESS) {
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

// TODO Name: starts a search of type UNK_80345EE4_SEARCH
Unk8033FC68Result fn_80345FD0(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              const char *arg3,
                              const char *arg4,
                              const char *arg5,
                              s32 arg6,
                              s32 arg7,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    Unk80345EE4 *search;
    Unk8033FC68Result result;

    if ((arg1 == NULL || arg1[0] == '\0') && (arg3 == NULL || arg3[0] == '\0') && (arg4 == NULL || arg4[0] == '\0') &&
        (arg5 == NULL || arg5[0] == '\0') && arg6 == 0 && (arg2 == NULL || arg2[0] == '\0')) {
        fn_80348458(connection, "No search criteria.");
        return UNK_8033FC68_2;
    }
    result = fn_80345EE4(connection, &search, UNK_80345EE4_SEARCH);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    if (arg1 == NULL) {
        search->_028[0] = '\0';
    } else {
        fn_80347F50(search->_028, arg1, sizeof(search->_028));
    }
    if (arg2 == NULL) {
        search->_047[0] = '\0';
    } else {
        fn_80347F50(search->_047, arg2, sizeof(search->_047));
    }
    if (arg3 == NULL) {
        search->_05C[0] = '\0';
    } else {
        fn_80347F50(search->_05C, arg3, sizeof(search->_05C));
    }
    fn_80338F74(search->_05C);
    if (arg4 == NULL) {
        search->_08F[0] = '\0';
    } else {
        fn_80347F50(search->_08F, arg4, sizeof(search->_08F));
    }
    if (arg5 == NULL) {
        search->_0AE[0] = '\0';
    } else {
        fn_80347F50(search->_0AE, arg5, sizeof(search->_0AE));
    }
    search->_134 = arg6;
    if (arg7 < 0) {
        arg7 = 0;
    }
    search->_138 = arg7;
    result = startSearch(connection, search, wait, callback, param);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Starts a search of type UNK_80345EE4_VALID or UNK_80345EE4_NICKS. The linker stripped it.
Unk8033FC68Result searchEmail(Unk8033DB54 **connection,
                              const char *email,
                              const char *password,
                              Unk80345EE4Type type,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    Unk80345EE4 *search;
    Unk8033FC68Result result;

    if (email == NULL || email[0] == '\0') {
        fn_80348458(connection, "Invalid e-mail.");
        return UNK_8033FC68_2;
    }
    if (password == NULL || password[0] == '\0') {
        fn_80348458(connection, "Invalid password.");
        return UNK_8033FC68_2;
    }
    result = fn_80345EE4(connection, &search, type);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    fn_80347F50(search->_05C, email, sizeof(search->_05C));
    fn_80347F50(search->_0CD, password, sizeof(search->_0CD));
    return startSearch(connection, search, wait, callback, param);
}

// TODO Sends the request of a search, and reads the answer once it is complete.
Unk8033FC68Result fn_80346260(Unk8033DB54 **connection, Unk80343EDC *request) {
    char key[512];
    char value[512];
    char password[45];
    Unk80348138State state;
    s32 index;
    s32 received;
    BOOL closed;
    Unk8033CE74 callback;
    Unk8033FC68Result result;
    Unk80345EE4 *search;
    BOOL isDone;
    Unk8033DB54 *data = *connection;
    BOOL isWaiting = request->_08 != FALSE;
    s32 position;
    BOOL isLast;
    Unk80346AC0Match *match;

    search = (Unk80345EE4 *)request->_04;
    if (!request->_08 && fn_80338FD8() - search->_148 > SEARCH_TIME_LIMIT) {
        search->_144 = TRUE;
        fn_80348408(connection, UNK_80348408_D02, "The search timed out");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_FALSE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    do {
        result = fn_8033F994(connection, search->_004, &search->_018, &closed, TRUE, "SM");
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        if (request->_14 == 1) {
            result = fn_80348138(connection, search->_004, &state);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            if (state == UNK_80348138_FAILED) {
                fn_80348408(connection, UNK_80348408_D01, "Could not connect to the search manager.");
                fn_8033FC68(connection, UNK_8033FC68_SERVER_ERROR, UNK_80345CC4_FALSE);
                return UNK_8033FC68_SERVER_ERROR;
            }
            if (state == UNK_80348138_CONNECTED) {
                if (search->_000 == UNK_80345EE4_SEARCH) {
                    fn_8033F4A0(connection, &search->_018, "\\search\\");
                    fn_8033F4A0(connection, &search->_018, "\\sesskey\\");
                    fn_8033F4FC(connection, &search->_018, data->_198);
                    fn_8033F4A0(connection, &search->_018, "\\profileid\\");
                    fn_8033F4FC(connection, &search->_018, data->_1A0);
                    fn_8033F4A0(connection, &search->_018, "\\namespaceid\\");
                    fn_8033F4FC(connection, &search->_018, data->_488);
                    fn_8033F4A0(connection, &search->_018, "\\partnerid\\");
                    fn_8033F4FC(connection, &search->_018, data->_1A4);
                    if (search->_028[0] != '\0') {
                        fn_8033F4A0(connection, &search->_018, "\\nick\\");
                        fn_8033F4A0(connection, &search->_018, search->_028);
                    }
                    if (search->_047[0] != '\0') {
                        fn_8033F4A0(connection, &search->_018, "\\uniquenick\\");
                        fn_8033F4A0(connection, &search->_018, search->_047);
                    }
                    if (search->_05C[0] != '\0') {
                        fn_8033F4A0(connection, &search->_018, "\\email\\");
                        fn_8033F4A0(connection, &search->_018, search->_05C);
                    }
                    if (search->_08F[0] != '\0') {
                        fn_8033F4A0(connection, &search->_018, "\\firstname\\");
                        fn_8033F4A0(connection, &search->_018, search->_08F);
                    }
                    if (search->_0AE[0] != '\0') {
                        fn_8033F4A0(connection, &search->_018, "\\lastname\\");
                        fn_8033F4A0(connection, &search->_018, search->_0AE);
                    }
                    if (search->_134 != 0) {
                        fn_8033F4A0(connection, &search->_018, "\\icquin\\");
                        fn_8033F4FC(connection, &search->_018, search->_134);
                    }
                    if (search->_138 > 0) {
                        fn_8033F4A0(connection, &search->_018, "\\skip\\");
                        fn_8033F4FC(connection, &search->_018, search->_138);
                    }
                } else if (search->_000 == UNK_80345EE4_VALID) {
                    fn_8033F4A0(connection, &search->_018, "\\valid\\");
                    fn_8033F4A0(connection, &search->_018, "\\email\\");
                    fn_8033F4A0(connection, &search->_018, search->_05C);
                    fn_8033F4A0(connection, &search->_018, "\\partnerid\\");
                    fn_8033F4FC(connection, &search->_018, data->_1A4);
                } else if (search->_000 == UNK_80345EE4_NICKS) {
                    fn_8033F4A0(connection, &search->_018, "\\nicks\\");
                    fn_8033F4A0(connection, &search->_018, "\\email\\");
                    fn_8033F4A0(connection, &search->_018, search->_05C);
                    fn_80348494(search->_0CD, password);
                    fn_8033F4A0(connection, &search->_018, "\\passenc\\");
                    fn_8033F4A0(connection, &search->_018, password);
                    fn_8033F4A0(connection, &search->_018, "\\namespaceid\\");
                    fn_8033F4FC(connection, &search->_018, data->_488);
                    fn_8033F4A0(connection, &search->_018, "\\partnerid\\");
                    fn_8033F4FC(connection, &search->_018, data->_1A4);
                } else if (search->_000 == UNK_80345EE4_PMATCH) {
                    fn_8033F4A0(connection, &search->_018, "\\pmatch\\");
                    fn_8033F4A0(connection, &search->_018, "\\sesskey\\");
                    fn_8033F4FC(connection, &search->_018, data->_198);
                    fn_8033F4A0(connection, &search->_018, "\\profileid\\");
                    fn_8033F4FC(connection, &search->_018, data->_1A0);
                    fn_8033F4A0(connection, &search->_018, "\\productid\\");
                    fn_8033F4FC(connection, &search->_018, search->_13C);
                } else if (search->_000 == UNK_80345EE4_CHECK) {
                    fn_8033F4A0(connection, &search->_018, "\\check\\");
                    fn_8033F4A0(connection, &search->_018, "\\nick\\");
                    fn_8033F4A0(connection, &search->_018, search->_028);
                    fn_8033F4A0(connection, &search->_018, "\\email\\");
                    fn_8033F4A0(connection, &search->_018, search->_05C);
                    fn_8033F4A0(connection, &search->_018, "\\partnerid\\");
                    fn_8033F4FC(connection, &search->_018, data->_1A4);
                    fn_80348494(search->_0CD, password);
                    fn_8033F4A0(connection, &search->_018, "\\passenc\\");
                    fn_8033F4A0(connection, &search->_018, password);
                } else if (search->_000 == UNK_80345EE4_NEWUSER) {
                    fn_8033F4A0(connection, &search->_018, "\\newuser\\");
                    fn_8033F4A0(connection, &search->_018, "\\nick\\");
                    fn_8033F4A0(connection, &search->_018, search->_028);
                    fn_8033F4A0(connection, &search->_018, "\\email\\");
                    fn_8033F4A0(connection, &search->_018, search->_05C);
                    fn_80348494(search->_0CD, password);
                    fn_8033F4A0(connection, &search->_018, "\\passenc\\");
                    fn_8033F4A0(connection, &search->_018, password);
                    fn_8033F4A0(connection, &search->_018, "\\productID\\");
                    fn_8033F4FC(connection, &search->_018, data->_484);
                    fn_8033F4A0(connection, &search->_018, "\\namespaceid\\");
                    fn_8033F4FC(connection, &search->_018, data->_488);
                    fn_8033F4A0(connection, &search->_018, "\\uniquenick\\");
                    fn_8033F4A0(connection, &search->_018, search->_047);
                    if (search->_0EC[0] != '\0') {
                        fn_8033F4A0(connection, &search->_018, "\\cdkey\\");
                        fn_8033F4A0(connection, &search->_018, search->_0EC);
                    }
                    fn_8033F4A0(connection, &search->_018, "\\partnerid\\");
                    fn_8033F4FC(connection, &search->_018, data->_1A4);
                } else if (search->_000 == UNK_80345EE4_OTHERS) {
                    fn_8033F4A0(connection, &search->_018, "\\others\\");
                    fn_8033F4A0(connection, &search->_018, "\\sesskey\\");
                    fn_8033F4FC(connection, &search->_018, data->_198);
                    fn_8033F4A0(connection, &search->_018, "\\profileid\\");
                    fn_8033F4FC(connection, &search->_018, data->_1A0);
                    fn_8033F4A0(connection, &search->_018, "\\namespaceid\\");
                    fn_8033F4FC(connection, &search->_018, data->_488);
                } else if (search->_000 == UNK_80345EE4_UNIQUESEARCH) {
                    fn_8033F4A0(connection, &search->_018, "\\uniquesearch\\");
                    fn_8033F4A0(connection, &search->_018, "\\preferrednick\\");
                    fn_8033F4A0(connection, &search->_018, search->_047);
                    fn_8033F4A0(connection, &search->_018, "\\namespaceid\\");
                    fn_8033F4FC(connection, &search->_018, data->_488);
                }
                fn_8033F4A0(connection, &search->_018, "\\gamename\\");
                fn_8033F4A0(connection, &search->_018, lbl_80610AF8);
                fn_8033F4A0(connection, &search->_018, "\\final\\");
                request->_14 = 4;
            }
        } else if (request->_14 == 4) {
            result = fn_8033F854(connection, search->_004, &search->_008, &received, &closed, "SM");
            if (result != UNK_8033FC68_SUCCESS) {
                if (result == UNK_8033FC68_SOCKET_ERROR) {
                    fn_80348408(connection, UNK_80348408_D01, "There was an error reading from the server.");
                    fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_FALSE);
                    return UNK_8033FC68_SOCKET_ERROR;
                }
                return result;
            }
            if (request->_08 && fn_80338FD8() - search->_148 > SEARCH_TIME_LIMIT) {
                search->_144 = TRUE;
                fn_80348408(connection, UNK_80348408_D02, "The search timed out");
                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_FALSE);
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (strstr(search->_008.mData, "\\final\\") != NULL) {
                index = 0;
                request->_14 = 5;
                if (fn_80347F94(connection, search->_008.mData, TRUE)) {
                    search->_144 = TRUE;
                    return UNK_8033FC68_SERVER_ERROR;
                }
                if (search->_000 == UNK_80345EE4_SEARCH) {
                    Unk80346AC0 answer;
                    Unk80346AC0More more;
                    answer._0 = UNK_8033FC68_SUCCESS;
                    answer._4 = 0;
                    answer._C = NULL;
                    answer._8 = UNK_80346AC0_DONE;
                    isDone = FALSE;
                    do {
                        result = fn_80348224(connection, search->_008.mData, &index, key, value);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                        if (strcmp(key, "bsrdone") == 0) {
                            result = fn_80348224(connection, search->_008.mData, &index, key, value);
                            if (result != UNK_8033FC68_SUCCESS) {
                                return result;
                            }
                            if (strcmp(key, "more") == 0) {
                                if (strcmp(value, "0") != 0) {
                                    answer._8 = UNK_80346AC0_MORE;
                                }
                            }
                            isDone = TRUE;
                        } else if (strcmp(key, "bsr") == 0) {
                            answer._4++;
                            answer._C =
                                (Unk80346AC0Match *)fn_80339324(answer._C, answer._4 * sizeof(Unk80346AC0Match));
                            if (answer._C == NULL) {
                                fn_80348458(connection, "Out of memory.");
                                return UNK_8033FC68_OUT_OF_MEMORY;
                            }
                            match = &answer._C[answer._4 - 1];
                            memset(match, 0, sizeof(Unk80346AC0Match));
                            match->_00 = atoi(value);
                            isLast = FALSE;
                            do {
                                position = index;
                                result = fn_80348224(connection, search->_008.mData, &index, key, value);
                                if (result != UNK_8033FC68_SUCCESS) {
                                    return result;
                                }
                                if (strcmp(key, "nick") == 0) {
                                    fn_80347F50(match->_04, value, sizeof(match->_04));
                                } else if (strcmp(key, "uniquenick") == 0) {
                                    fn_80347F50(match->_23, value, sizeof(match->_23));
                                } else if (strcmp(key, "firstname") == 0) {
                                    fn_80347F50(match->_38, value, sizeof(match->_38));
                                } else if (strcmp(key, "lastname") == 0) {
                                    fn_80347F50(match->_57, value, sizeof(match->_57));
                                } else if (strcmp(key, "email") == 0) {
                                    fn_80347F50(match->_76, value, sizeof(match->_76));
                                } else if (strcmp(key, "bsr") == 0 || strcmp(key, "bsrdone") == 0) {
                                    isLast = TRUE;
                                    index = position;
                                }
                            } while (!isLast);
                        } else {
                            fn_80348408(connection,
                                        UNK_80348408_UNEXPECTED_DATA,
                                        "Error reading from the search server.");
                            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                            return UNK_8033FC68_SOCKET_ERROR;
                        }
                    } while (!isDone);
                    callback = request->_0C;
                    more = answer._8;
                    if (callback._0 != NULL) {
                        callback._0(connection, &answer, callback._4);
                    }
                    if (more == UNK_80346AC0_MORE && answer._8 == UNK_80346AC0_MORE) {
                        result = fn_80345FD0(connection,
                                             search->_028,
                                             search->_047,
                                             search->_05C,
                                             search->_08F,
                                             search->_0AE,
                                             search->_134,
                                             answer._4 + search->_138,
                                             request->_08,
                                             request->_0C._0,
                                             request->_0C._4);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                    fn_80339338(answer._C);
                    answer._C = NULL;
                } else if (search->_000 == UNK_80345EE4_VALID) {
                    callback = request->_0C;
                    if (callback._0 != NULL) {
                        Unk80346E98 *answer;
                        result = fn_80348224(connection, search->_008.mData, &index, key, value);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                        if (strcmp(key, "vr") != 0) {
                            fn_80348408(connection,
                                        UNK_80348408_UNEXPECTED_DATA,
                                        "Error reading from the search server.");
                            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                            return UNK_8033FC68_SOCKET_ERROR;
                        }
                        answer = (Unk80346E98 *)fn_80339314(sizeof(Unk80346E98));
                        if (answer == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        answer->_00 = UNK_8033FC68_SUCCESS;
                        fn_80347F50(answer->_04, search->_05C, sizeof(answer->_04));
                        if (value[0] == '0') {
                            answer->_38 = FALSE;
                        } else {
                            answer->_38 = TRUE;
                        }
                        result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_NOTHING);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                } else if (search->_000 == UNK_80345EE4_NICKS) {
                    callback = request->_0C;
                    if (callback._0 != NULL) {
                        Unk80346F10 *answer;
                        char **texts;
                        char *text;
                        answer = (Unk80346F10 *)fn_80339314(sizeof(Unk80346F10));
                        if (answer == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        answer->_00 = UNK_8033FC68_SUCCESS;
                        strcpy(answer->_04, search->_05C);
                        answer->_38 = 0;
                        answer->_3C = NULL;
                        answer->_40 = NULL;
                        result = fn_80348224(connection, search->_008.mData, &index, key, value);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                        if (strcmp(key, "nr") != 0) {
                            fn_80348408(connection,
                                        UNK_80348408_UNEXPECTED_DATA,
                                        "Error reading from the search server.");
                            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                            return UNK_8033FC68_SOCKET_ERROR;
                        }
                        isDone = FALSE;
                        do {
                            result = fn_80348224(connection, search->_008.mData, &index, key, value);
                            if (result != UNK_8033FC68_SUCCESS) {
                                return result;
                            }
                            if (strcmp(key, "nick") == 0) {
                                texts = (char **)fn_80339324(answer->_3C, (answer->_38 + 1) * sizeof(char *));
                                if (texts == NULL) {
                                    fn_80348458(connection, "Out of memory.");
                                    return UNK_8033FC68_OUT_OF_MEMORY;
                                }
                                answer->_3C = texts;
                                text = (char *)fn_80339314(31);
                                if (text == NULL) {
                                    fn_80348458(connection, "Out of memory.");
                                    return UNK_8033FC68_OUT_OF_MEMORY;
                                }
                                answer->_3C[answer->_38] = text;
                                fn_80347F50(answer->_3C[answer->_38], value, 31);
                                answer->_38++;
                            } else if (strcmp(key, "uniquenick") == 0) {
                                if (answer->_38 > 0) {
                                    texts = (char **)fn_80339324(answer->_40, answer->_38 * sizeof(char *));
                                    if (texts == NULL) {
                                        fn_80348458(connection, "Out of memory.");
                                        return UNK_8033FC68_OUT_OF_MEMORY;
                                    }
                                    answer->_40 = texts;
                                    text = (char *)fn_80339314(21);
                                    if (text == NULL) {
                                        fn_80348458(connection, "Out of memory.");
                                        return UNK_8033FC68_OUT_OF_MEMORY;
                                    }
                                    answer->_40[answer->_38 - 1] = text;
                                    fn_80347F50(answer->_40[answer->_38 - 1], value, 21);
                                }
                            } else if (strcmp(key, "ndone") == 0) {
                                isDone = TRUE;
                            } else {
                                fn_80348408(connection,
                                            UNK_80348408_UNEXPECTED_DATA,
                                            "Error reading from the search server.");
                                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                                return UNK_8033FC68_SOCKET_ERROR;
                            }
                        } while (!isDone);
                        result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_3);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                } else if (search->_000 == UNK_80345EE4_PMATCH) {
                    callback = request->_0C;
                    if (callback._0 != NULL) {
                        Unk803471CC *answer;
                        answer = (Unk803471CC *)fn_80339314(sizeof(Unk803471CC));
                        if (answer == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        answer->_4 = search->_13C;
                        answer->_0 = UNK_8033FC68_SUCCESS;
                        answer->_8 = 0;
                        answer->_C = NULL;
                        isDone = FALSE;
                        do {
                            result = fn_80348224(connection, search->_008.mData, &index, key, value);
                            if (result != UNK_8033FC68_SUCCESS) {
                                return result;
                            }
                            if (strcmp(key, "psrdone") == 0) {
                                isDone = TRUE;
                            } else if (strcmp(key, "psr") == 0) {
                                Unk803471CCPlayer *player;
                                answer->_8++;
                                answer->_C = (Unk803471CCPlayer *)fn_80339324(answer->_C,
                                                                              answer->_8 * sizeof(Unk803471CCPlayer));
                                if (answer->_C == NULL) {
                                    fn_80348458(connection, "Out of memory.");
                                    return UNK_8033FC68_OUT_OF_MEMORY;
                                }
                                player = &answer->_C[answer->_8 - 1];
                                memset(player, 0, sizeof(Unk803471CCPlayer));
                                player->_24 = 1;
                                player->_00 = atoi(value);
                                isLast = FALSE;
                                do {
                                    position = index;
                                    result = fn_80348224(connection, search->_008.mData, &index, key, value);
                                    if (result != UNK_8033FC68_SUCCESS) {
                                        return result;
                                    }
                                    if (strcmp(key, "status") == 0) {
                                        fn_80347F50(player->_28, value, sizeof(player->_28));
                                    } else if (strcmp(key, "nick") == 0) {
                                        fn_80347F50(player->_04, value, sizeof(player->_04));
                                    }
                                    if (strcmp(key, "statuscode") == 0) {
                                        player->_24 = atoi(value);
                                    } else if (strcmp(key, "psr") == 0 || strcmp(key, "psrdone") == 0) {
                                        isLast = TRUE;
                                        index = position;
                                    }
                                } while (!isLast);
                            } else {
                                fn_80348408(connection,
                                            UNK_80348408_UNEXPECTED_DATA,
                                            "Error reading from the search server.");
                                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                                return UNK_8033FC68_SOCKET_ERROR;
                            }
                        } while (!isDone);
                        result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_4);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                } else if (search->_000 == UNK_80345EE4_CHECK) {
                    callback = request->_0C;
                    if (callback._0 != NULL) {
                        Unk80345674 *answer;
                        s32 code;
                        s32 profileId;
                        result = fn_80348224(connection, search->_008.mData, &index, key, value);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                        if (strcmp(key, "cur") != 0) {
                            fn_80348408(connection,
                                        UNK_80348408_UNEXPECTED_DATA,
                                        "Error reading from the search server.");
                            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                            return UNK_8033FC68_SOCKET_ERROR;
                        }
                        code = atoi(value);
                        if (code != 0) {
                            data->_434 = code;
                            profileId = 0;
                        } else {
                            if (!fn_8034808C(search->_008.mData, "\\pid\\", value, sizeof(value))) {
                                fn_80348408(connection,
                                            UNK_80348408_UNEXPECTED_DATA,
                                            "Error reading from the search server.");
                                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                                return UNK_8033FC68_SOCKET_ERROR;
                            }
                            profileId = atoi(value);
                        }
                        answer = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
                        if (answer == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        answer->_0 = (Unk8033FC68Result)code;
                        answer->_4 = profileId;
                        result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_NOTHING);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                } else if (search->_000 == UNK_80345EE4_NEWUSER) {
                    callback = request->_0C;
                    if (callback._0 != NULL) {
                        Unk80345674 *answer;
                        s32 code;
                        s32 profileId;
                        result = fn_80348224(connection, search->_008.mData, &index, key, value);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                        if (strcmp(key, "nur") != 0) {
                            fn_80348408(connection,
                                        UNK_80348408_UNEXPECTED_DATA,
                                        "Error reading from the search server.");
                            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                            return UNK_8033FC68_SOCKET_ERROR;
                        }
                        code = atoi(value);
                        if (code != 0) {
                            data->_434 = code;
                        }
                        if (!fn_8034808C(search->_008.mData, "\\pid\\", value, sizeof(value))) {
                            if (code == 0) {
                                fn_80348408(connection,
                                            UNK_80348408_UNEXPECTED_DATA,
                                            "Error reading from the search server.");
                                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                                return UNK_8033FC68_SOCKET_ERROR;
                            }
                            profileId = 0;
                        } else {
                            profileId = atoi(value);
                        }
                        answer = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
                        if (answer == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        answer->_0 = (Unk8033FC68Result)code;
                        answer->_4 = profileId;
                        result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_NOTHING);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                } else if (search->_000 == UNK_80345EE4_OTHERS) {
                    callback = request->_0C;
                    if (callback._0 != NULL) {
                        Unk803476CC *answer;
                        answer = (Unk803476CC *)fn_80339314(sizeof(Unk803476CC));
                        if (answer == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        answer->_0 = UNK_8033FC68_SUCCESS;
                        answer->_4 = 0;
                        answer->_8 = NULL;
                        result = fn_80348224(connection, search->_008.mData, &index, key, value);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                        if (strcmp(key, "others") != 0) {
                            fn_80348408(connection,
                                        UNK_80348408_UNEXPECTED_DATA,
                                        "Error reading from the search server.");
                            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                            return UNK_8033FC68_SOCKET_ERROR;
                        }
                        isDone = FALSE;
                        do {
                            result = fn_80348224(connection, search->_008.mData, &index, key, value);
                            if (result != UNK_8033FC68_SUCCESS) {
                                return result;
                            }
                            if (strcmp(key, "odone") == 0) {
                                isDone = TRUE;
                            } else if (strcmp(key, "o") == 0) {
                                Unk80346AC0Match *matches;
                                matches = (Unk80346AC0Match *)fn_80339324(answer->_8,
                                                                          (answer->_4 + 1) * sizeof(Unk80346AC0Match));
                                if (matches == NULL) {
                                    fn_80348458(connection, "Out of memory.");
                                    return UNK_8033FC68_OUT_OF_MEMORY;
                                }
                                answer->_8 = matches;
                                match = &answer->_8[answer->_4];
                                memset(match, 0, sizeof(Unk80346AC0Match));
                                answer->_4++;
                                match->_00 = atoi(value);
                                isLast = FALSE;
                                do {
                                    position = index;
                                    result = fn_80348224(connection, search->_008.mData, &index, key, value);
                                    if (result != UNK_8033FC68_SUCCESS) {
                                        return result;
                                    }
                                    if (strcmp(key, "nick") == 0) {
                                        fn_80347F50(match->_04, value, sizeof(match->_04));
                                    } else if (strcmp(key, "uniquenick") == 0) {
                                        fn_80347F50(match->_23, value, sizeof(match->_23));
                                    } else if (strcmp(key, "first") == 0) {
                                        fn_80347F50(match->_38, value, sizeof(match->_38));
                                    } else if (strcmp(key, "last") == 0) {
                                        fn_80347F50(match->_57, value, sizeof(match->_57));
                                    } else if (strcmp(key, "email") == 0) {
                                        fn_80347F50(match->_76, value, sizeof(match->_76));
                                    } else if (strcmp(key, "o") == 0 || strcmp(key, "odone") == 0) {
                                        isLast = TRUE;
                                        index = position;
                                    }
                                } while (!isLast);
                            } else {
                                fn_80348408(connection,
                                            UNK_80348408_UNEXPECTED_DATA,
                                            "Error reading from the search server.");
                                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                                return UNK_8033FC68_SOCKET_ERROR;
                            }
                        } while (!isDone);
                        result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_8);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                } else if (search->_000 == UNK_80345EE4_UNIQUESEARCH) {
                    callback = request->_0C;
                    if (callback._0 != NULL) {
                        s32 count = 0;
                        Unk803479D8 *answer;
                        answer = (Unk803479D8 *)fn_80339314(sizeof(Unk803479D8));
                        if (answer == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        answer->_0 = UNK_8033FC68_SUCCESS;
                        answer->_4 = 0;
                        answer->_8 = NULL;
                        result = fn_80348224(connection, search->_008.mData, &index, key, value);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                        if (strcmp(key, "us") != 0) {
                            fn_80348408(connection,
                                        UNK_80348408_UNEXPECTED_DATA,
                                        "Error reading from the search server.");
                            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                            return UNK_8033FC68_SOCKET_ERROR;
                        }
                        answer->_4 = atoi(value);
                        answer->_8 = (char **)fn_80339314(answer->_4 * sizeof(char *));
                        if (answer->_8 == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        isDone = FALSE;
                        do {
                            result = fn_80348224(connection, search->_008.mData, &index, key, value);
                            if (result != UNK_8033FC68_SUCCESS) {
                                return result;
                            }
                            if (strcmp(key, "nick") == 0) {
                                answer->_8[count] = (char *)fn_80339314(21);
                                if (answer->_8[count] == NULL) {
                                    fn_80348458(connection, "Out of memory.");
                                    return UNK_8033FC68_OUT_OF_MEMORY;
                                }
                                fn_80347F50(answer->_8[count], value, 21);
                                count++;
                            } else if (strcmp(key, "usdone") == 0) {
                                answer->_4 = count;
                                isDone = TRUE;
                            } else {
                                fn_80348408(connection,
                                            UNK_80348408_UNEXPECTED_DATA,
                                            "Error reading from the search server.");
                                fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
                                return UNK_8033FC68_SOCKET_ERROR;
                            }
                        } while (!isDone);
                        result = fn_8033FD28(connection, callback, answer, request, UNK_8033FD28_9);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                }
                search->_144 = TRUE;
                isWaiting = FALSE;
            }
        }
        if (isWaiting) {
            fn_80339024(10);
        }
    } while (isWaiting);
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: handles the searches, and frees those that ended
Unk8033FC68Result fn_80347BEC(Unk8033DB54 **connection) {
    s32 i;
    Unk80343EDC **searches;
    s32 count = 0;
    Unk80343EDC *request;
    Unk8033DB54 *data = *connection;

    if (data->_22C > 0) {
        searches = (Unk80343EDC **)fn_80339314(data->_22C * sizeof(Unk80343EDC *));
        if (searches == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        for (request = data->_440; request != NULL; request = request->_20) {
            if (request->_00 == UNK_80343EDC_SEARCH && request->_14 != 5 && !((Unk80345EE4 *)request->_04)->_140) {
                searches[count++] = request;
                ((Unk80345EE4 *)request->_04)->_140 = TRUE;
            }
        }
        for (i = 0; i < count; i++) {
            Unk8033FC68Result result = fn_80346260(connection, searches[i]);
            if (result != UNK_8033FC68_SUCCESS) {
                searches[i]->_1C = result;
            }
        }
        for (i = 0; i < count; i++) {
            Unk80345EE4 *search = (Unk80345EE4 *)searches[i]->_04;
            search->_140 = FALSE;
            if (search->_144) {
                fn_8034405C(connection, searches[i]);
            }
        }
        fn_80339338(searches);
    }
    return UNK_8033FC68_SUCCESS;
}
