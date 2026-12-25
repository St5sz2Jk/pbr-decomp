#include ".unsorted/802EC97C.hpp"
#include ".unsorted/802ED204.hpp"
#include ".unsorted/8031C124.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <private/nand.h>
#include <revolution/nhttp.h>
#include <revolution/os.h>
#include <revolution/sc.h>

#define USER_ID_SIZE 32         // of the file
#define TIME_LIMIT 30000        // ms
#define TRY_LIMIT 3             // for a request
#define NAND_TRY_LIMIT 5        // for a file that is in use
#define ENCODED_SIZE_LIMIT 1024 // for one value of a request
#define RESULT_OK 200           // HTTP

// The game has zeros behind this name.
#define GAME_CODE_HEADER "HTTP_X_GAMECD\0\0\0"

#define MEDIA_WIRELESS 1 // NCDIfConfig

// Results in lbl_806104E0
#define AUTH_SUCCESS 1
#define AUTH_CANCELED 2
#define AUTH_ERROR_HTTP -20100
#define AUTH_ERROR_ANSWER -20101
#define AUTH_ERROR_SERVER -20000 // less the number that the server sent
#define AUTH_ERROR_STATUS -23000 // less the HTTP status
#define AUTH_ERROR_NAND -29000
#define AUTH_ERROR_NAND_CORRUPT -29001

// lbl_80640350
enum Unk80334340State {
    AUTH_NONE,
    AUTH_OPEN,
    AUTH_OPEN_WAIT,
    AUTH_READ,
    AUTH_READ_WAIT,
    AUTH_CLOSE_BAD,
    AUTH_CLOSE_BAD_WAIT,
    AUTH_DELETE,
    AUTH_DELETE_WAIT,
    AUTH_CREATE_USER,
    AUTH_CREATE_USER_WAIT,
    AUTH_CREATE,
    AUTH_CREATE_WAIT,
    AUTH_OPEN_WRITE,
    AUTH_OPEN_WRITE_WAIT,
    AUTH_WRITE,
    AUTH_WRITE_WAIT,
    AUTH_CLOSE,
    AUTH_CLOSE_WAIT,
    AUTH_LOGIN,
    AUTH_LOGIN_WAIT,
    AUTH_CANCEL,
    AUTH_CANCEL_WAIT,
    AUTH_CLEANUP,
    AUTH_CLEANUP_WAIT,
    AUTH_ENDED,
    AUTH_OVER,
    AUTH_NO_STATE, // for fn_80335C8C: no state for this error
};

// Requests of fn_80334AE4
enum Unk80334AE4Action {
    AUTH_ACTION_CREATE_USER,
    AUTH_ACTION_LOGIN,
    AUTH_ACTION_LOCATE_SERVICE,
};

extern "C" {

void fn_80334AE4(s32 action, const u16 *name, const char *gameBrandCode, u64 userId);
void fn_80335414(int error, NHTTPResponse *response, void *userParam);
void fn_80335C8C(s32 nextState, s32 retryState, s32 missingState, s32 deniedState);

char *lbl_8063E0E8 = "/shared2/DWC_AUTHDATA"; // file with the user ID

const char *lbl_80449DA4[] = {
    "https://naswii.test.nintendowifi.net/ac",
    "https://naswii.nintendowifi.net/ac",
    "https://naswii.dev.nintendowifi.net/ac",
};

Unk8033401C lbl_806104E0;
Unk806106B0 lbl_806106B0;
char lbl_80610824[256 + 1]; // host of the authentication server
s32 lbl_80640348;           // index in lbl_80449DA4
Unk8033408C *lbl_8064034C;
s32 lbl_80640350; // Unk80334340State

// TODO Clears the state of the authentication; fn_8031C598 calls it.
void fn_8033401C(s32 arg0) {
    memset(&lbl_806104E0, 0, sizeof(lbl_806104E0));
    memset(&lbl_806106B0, 0, sizeof(lbl_806106B0));
    lbl_8064034C = NULL;
    lbl_80640350 = AUTH_NONE;
    lbl_80640348 = arg0;
    lbl_806104E0._1B8 = 0;
}

// TODO Starts the authentication.
BOOL fn_8033408C(const u16 *name, const char *gameBrandCode, u64 userId, Unk8033408CAlloc alloc, Unk8031C598Free free) {
    s32 error;

    if (lbl_80640350 != AUTH_NONE && lbl_80640350 != AUTH_OVER) {
        fn_8031CB34(DWC_AUTH, " auth is processing\n");
        return FALSE;
    }

    lbl_8064034C = static_cast<Unk8033408C *>(alloc(0, sizeof(Unk8033408C)));
    if (lbl_8064034C == NULL) {
        fn_8031CB34(DWC_AUTH, " memory shortage\n");
        return FALSE;
    }
    memset(lbl_8064034C, 0, sizeof(Unk8033408C));
    lbl_8064034C->_571C = alloc;
    lbl_8064034C->_5720 = free;

    error = NCDGetCurrentIfConfig(&lbl_8064034C->_4020);
    if (error != 0) {
        fn_8031CB34(DWC_AUTH, " NCDGetCurrentIfConfig failed.[%d]\n", error);
        return FALSE;
    }
    if (fn_802FEE28(reinterpret_cast<NHTTPAlloc>(fn_80334A98), fn_80334AB0, 17) < 0) {
        fn_8031CB34(DWC_AUTH, " failed to start NHTTP\n");
        return FALSE;
    }

    wcsncpy(reinterpret_cast<wchar_t *>(lbl_8064034C->_417E),
            reinterpret_cast<const wchar_t *>(name),
            ARRAY_LENGTH(lbl_8064034C->_417E));
    strncpy(lbl_8064034C->_41B2, gameBrandCode, sizeof(lbl_8064034C->_41B2));
    lbl_8064034C->_55D4 = AUTH_ACTION_LOGIN;
    memset(&lbl_806104E0, 0, sizeof(lbl_806104E0));
    lbl_806104E0._1B8 = 0;
    if (userId == 0) {
        lbl_80640350 = AUTH_OPEN;
    } else {
        lbl_806104E0._1B0 = userId;
        lbl_80640350 = AUTH_LOGIN;
    }
    return TRUE;
}

// TODO Stops the authentication: waits for its result, then for fn_80335C34.
void fn_80334238() {
    NHTTPCancelRequestAsync(lbl_8064034C->_55D0);
    while (true) {
        if (lbl_806104E0._000 != 0) {
            break;
        }
        OSSleepTicks(OSMillisecondsToTicks(1));
    }
    if (lbl_806104E0._1C8 != NULL) {
        fn_8031CB34(DWC_AUTH, "NHTTPDestroyResponse()\n");
        NHTTPDestroyResponse(lbl_806104E0._1C8);
        lbl_806104E0._1C8 = NULL;
    }
    lbl_80640350 = AUTH_CLEANUP_WAIT;
    NHTTPCleanupAsync(fn_80335C34);
    while (true) {
        if (lbl_80640350 == AUTH_ENDED) {
            break;
        }
        OSSleepTicks(OSMillisecondsToTicks(1));
    }
    lbl_80640350 = AUTH_OVER;
    lbl_806104E0._000 = -20100;
}

// TODO Runs the authentication: reads the user ID from its file, or gets a new one and writes it, then logs in.
void fn_80334340() {
    switch (lbl_80640350) {
        case AUTH_OPEN:
            NANDPrivateOpenAsync(lbl_8063E0E8,
                                 &lbl_8064034C->_5690,
                                 NAND_ACCESS_READ,
                                 fn_80334ACC,
                                 &lbl_8064034C->_55D8);
            lbl_80640350 = AUTH_OPEN_WAIT;
            break;
        case AUTH_OPEN_WAIT:
            if (lbl_8064034C->_55C8 != 0) {
                fn_80335C8C(AUTH_READ, AUTH_OPEN, AUTH_CREATE_USER, AUTH_DELETE);
            }
            break;
        case AUTH_READ:
            NANDReadAsync(&lbl_8064034C->_5690, &lbl_8064034C->_0000, USER_ID_SIZE, fn_80334ACC, &lbl_8064034C->_55D8);
            lbl_80640350 = AUTH_READ_WAIT;
            break;
        case AUTH_READ_WAIT:
            if (lbl_8064034C->_55C8 != 0) {
                if (lbl_8064034C->_55CC == sizeof(lbl_8064034C->_0000)) {
                    lbl_806104E0._1B0 = lbl_8064034C->_0000._00;
                    fn_8031CB34(DWC_AUTH, " read userid = %llu\n", lbl_806104E0._1B0);
                    lbl_8064034C->_55CC = NAND_RESULT_OK;
                } else if (lbl_8064034C->_55CC >= 0) {
                    fn_8031CB34(DWC_AUTH, " illigal size userid read = %d\n", lbl_8064034C->_55CC);
                    lbl_8064034C->_55CC = NAND_RESULT_ACCESS;
                }
                fn_80335C8C(AUTH_CLOSE, AUTH_READ, AUTH_NO_STATE, AUTH_CLOSE_BAD);
            }
            break;
        case AUTH_CLOSE_BAD:
            NANDCloseAsync(&lbl_8064034C->_5690, fn_80334ACC, &lbl_8064034C->_55D8);
            lbl_80640350 = AUTH_CLOSE_BAD_WAIT;
            break;
        case AUTH_CLOSE_BAD_WAIT:
            if (lbl_8064034C->_55C8 != 0) {
                fn_80335C8C(AUTH_DELETE, AUTH_CLOSE_BAD, AUTH_NO_STATE, AUTH_NO_STATE);
            }
            break;
        case AUTH_DELETE:
            NANDPrivateDeleteAsync(lbl_8063E0E8, fn_80334ACC, &lbl_8064034C->_55D8);
            lbl_80640350 = AUTH_DELETE_WAIT;
            break;
        case AUTH_DELETE_WAIT:
            if (lbl_8064034C->_55C8 != 0) {
                if (lbl_8064034C->_55CC == NAND_RESULT_OK) {
                    fn_8031CB34(DWC_AUTH, " delete illegal userid.\n");
                }
                fn_80335C8C(AUTH_CREATE_USER, AUTH_DELETE, AUTH_CREATE_USER, AUTH_NO_STATE);
            }
            break;
        case AUTH_CREATE_USER:
            fn_80334AE4(AUTH_ACTION_CREATE_USER, NULL, NULL, 0);
            lbl_8064034C->_5728 = OSGetTime();
            lbl_80640350 = AUTH_CREATE_USER_WAIT;
            break;
        case AUTH_CREATE_USER_WAIT:
            if (lbl_806104E0._000 == AUTH_SUCCESS) {
                lbl_80640350 = AUTH_CREATE;
            } else if (lbl_806104E0._000 >= -20999 && lbl_806104E0._000 <= -20102) {
                lbl_80640350 = AUTH_CLEANUP;
            } else if (lbl_806104E0._000 < 0) {
                lbl_8064034C->_55C4++;
                if (lbl_8064034C->_55C4 < TRY_LIMIT) {
                    lbl_80640350 = AUTH_CREATE_USER;
                } else {
                    lbl_80640350 = AUTH_CLEANUP;
                }
            } else if (OSTicksToMilliseconds(OSGetTime() - lbl_8064034C->_5728) > TIME_LIMIT) {
                fn_8031CB34(DWC_AUTH, " acctcreate timeout.\n");
                lbl_80640350 = AUTH_CANCEL;
            }
            break;
        case AUTH_CREATE:
            NANDPrivateCreateAsync(lbl_8063E0E8, NAND_PERM_RWALL, 0, fn_80334ACC, &lbl_8064034C->_55D8);
            lbl_80640350 = AUTH_CREATE_WAIT;
            break;
        case AUTH_CREATE_WAIT:
            if (lbl_8064034C->_55C8 != 0) {
                fn_80335C8C(AUTH_OPEN_WRITE, AUTH_CREATE, AUTH_NO_STATE, AUTH_NO_STATE);
            }
            break;
        case AUTH_OPEN_WRITE:
            NANDPrivateOpenAsync(lbl_8063E0E8,
                                 &lbl_8064034C->_5690,
                                 NAND_ACCESS_WRITE,
                                 fn_80334ACC,
                                 &lbl_8064034C->_55D8);
            lbl_80640350 = AUTH_OPEN_WRITE_WAIT;
            break;
        case AUTH_OPEN_WRITE_WAIT:
            if (lbl_8064034C->_55C8 != 0) {
                fn_80335C8C(AUTH_WRITE, AUTH_OPEN_WRITE, AUTH_NO_STATE, AUTH_NO_STATE);
            }
            break;
        case AUTH_WRITE:
            lbl_8064034C->_0000._00 = lbl_806104E0._1B0;
            NANDWriteAsync(&lbl_8064034C->_5690, &lbl_8064034C->_0000, USER_ID_SIZE, fn_80334ACC, &lbl_8064034C->_55D8);
            lbl_80640350 = AUTH_WRITE_WAIT;
            break;
        case AUTH_WRITE_WAIT:
            if (lbl_8064034C->_55C8 != 0) {
                if (lbl_8064034C->_55CC == sizeof(lbl_8064034C->_0000)) {
                    lbl_8064034C->_55CC = NAND_RESULT_OK;
                } else {
                    fn_8031CB34(DWC_AUTH, " illigal size userid write = %d\n", lbl_8064034C->_55CC);
                    lbl_8064034C->_55CC = NAND_RESULT_ACCESS;
                }
                fn_80335C8C(AUTH_CLOSE, AUTH_WRITE, AUTH_NO_STATE, AUTH_NO_STATE);
            }
            break;
        case AUTH_CLOSE:
            NANDCloseAsync(&lbl_8064034C->_5690, fn_80334ACC, &lbl_8064034C->_55D8);
            lbl_80640350 = AUTH_CLOSE_WAIT;
            break;
        case AUTH_CLOSE_WAIT:
            if (lbl_8064034C->_55C8 != 0) {
                fn_80335C8C(AUTH_LOGIN, AUTH_CLOSE, AUTH_NO_STATE, AUTH_NO_STATE);
            }
            break;
        case AUTH_LOGIN:
            fn_80334AE4(lbl_8064034C->_55D4, lbl_8064034C->_417E, lbl_8064034C->_41B2, lbl_806104E0._1B0);
            lbl_8064034C->_5728 = OSGetTime();
            lbl_80640350 = AUTH_LOGIN_WAIT;
            break;
        case AUTH_LOGIN_WAIT:
            if (lbl_806104E0._000 == AUTH_SUCCESS) {
                lbl_80640350 = AUTH_CLEANUP;
            } else if (lbl_806104E0._000 >= -20999 && lbl_806104E0._000 <= -20102) {
                lbl_80640350 = AUTH_CLEANUP;
            } else if (lbl_806104E0._000 < 0) {
                lbl_8064034C->_55C4++;
                if (lbl_8064034C->_55C4 < TRY_LIMIT) {
                    lbl_80640350 = AUTH_LOGIN;
                } else {
                    lbl_80640350 = AUTH_CLEANUP;
                }
            } else if (OSTicksToMilliseconds(OSGetTime() - lbl_8064034C->_5728) > TIME_LIMIT) {
                fn_8031CB34(DWC_AUTH, " login timeout.\n");
                lbl_80640350 = AUTH_CANCEL;
            }
            break;
        case AUTH_CANCEL:
            lbl_80640350 = AUTH_CANCEL_WAIT;
            NHTTPCancelRequestAsync(lbl_8064034C->_55D0);
            break;
        case AUTH_CANCEL_WAIT:
            if (lbl_806104E0._000 != 0) {
                lbl_806104E0._000 = AUTH_ERROR_HTTP;
                lbl_80640350 = AUTH_CLEANUP;
            }
            break;
        case AUTH_CLEANUP:
            lbl_80640350 = AUTH_CLEANUP_WAIT;
            if (lbl_806104E0._1C8 != NULL) {
                fn_8031CB34(DWC_AUTH, "NHTTPDestroyResponse()\n");
                NHTTPDestroyResponse(lbl_806104E0._1C8);
                lbl_806104E0._1C8 = NULL;
            }
            NHTTPCleanupAsync(fn_80335C34);
            break;
        case AUTH_CLEANUP_WAIT: break;
        case AUTH_ENDED:        break;
        case AUTH_OVER:         break;
    }
}

// TODO Tells whether the authentication is over: state 0, or 25, which becomes 26.
s32 fn_803349C8() {
    if (lbl_80640350 == AUTH_ENDED) {
        lbl_80640350 = AUTH_OVER;
        return TRUE;
    }
    if (lbl_80640350 == AUTH_NONE || lbl_80640350 == AUTH_OVER) {
        return TRUE;
    }
    return FALSE;
}

// TODO Tells whether the result of the authentication is 1; fn_80321720 tests it.
BOOL fn_80334A04() {
    return lbl_806104E0._000 == 1;
}

// TODO Returns the result of the authentication.
s32 fn_80334A1C() {
    return lbl_806104E0._000;
}

// TODO Copies the two texts that the authentication got; fn_80321720 reads them.
void fn_80334A28(char *arg0, char *arg1) {
    strcpy(arg0, lbl_806104E0._004);
    strcpy(arg1, lbl_806104E0._131);
}

// TODO Returns the id that fn_80321720 gives to fn_80332B24.
u64 fn_80334A74() {
    return lbl_806104E0._1B0;
}

// TODO fn_80335DB4 returns this value to 80263CBC.
s32 fn_80334A88() {
    return lbl_806104E0._1B8;
}

// TODO Allocates a block for NHTTP; fn_8033408C gives it to fn_802FEE28 ("failed to start NHTTP").
void *fn_80334A98(u32 size) {
    return lbl_8064034C->_571C(12, size);
}

// TODO Frees a block of fn_80334A98.
void fn_80334AB0(void *block) {
    lbl_8064034C->_5720(12, block, 0);
}

// TODO Callback that fn_80334340 gives to NANDPrivateOpenAsync; keeps the result.
void fn_80334ACC(s32 result, NANDCommandBlock *block) {
    lbl_8064034C->_55C8 = 1;
    lbl_8064034C->_55CC = result;
}

// Encodes data as a value of a request, as a text at *buffer, which moves behind it. Returns the text.
static inline char *encodeData(char **buffer, const void *data, u32 size) {
    char *encoded = *buffer;
    s32 length = fn_8031C124(static_cast<const u8 *>(data), size, encoded, ENCODED_SIZE_LIMIT);

    encoded[length] = '\0';
    *buffer = length + 1 + encoded;
    return encoded;
}

static inline char *encodeText(char **buffer, const char *text) {
    return encodeData(buffer, text, strlen(text));
}

// TODO Sends a request to the authentication server; fn_80335414 gets the answer.
void fn_80334AE4(s32 action, const u16 *name, const char *gameBrandCode, u64 userId) {
    char text[256];
    char homeDir[NAND_MAX_PATH];
    OSCalendarTime calendarTime;
    u8 macAddress[6];
    NANDStatus status;
    u32 serialNumber;
    NHTTPRequest *request;
    char *buffer = lbl_8064034C->_51C3;
    const char *productCode;
    char *end;
    s32 error;

    request = NHTTPCreateRequest(lbl_80449DA4[lbl_80640348],
                                 1,
                                 lbl_8064034C->_41C3,
                                 sizeof(lbl_8064034C->_41C3),
                                 fn_80335414,
                                 NULL);
    if (fn_802FF800(request) != 0) {
        OSPanic("dwc_auth_interface.c", 824, "\tDWC Auth: failed to set RootCA\n");
    }
    if (fn_802FF798(request) != 0) {
        OSPanic("dwc_auth_interface.c", 828, "\tDWC Auth: failed to set ClientCert\n");
    }
    fn_802FF654(request);
    NHTTPSetVerifyOption(request, 2);
    fn_802FF1A0(request, "User-Agent", "RVL SDK/1.0");
    strcpy(lbl_80610824, strstr(lbl_80449DA4[lbl_80640348], "//") + 2);
    end = strstr(lbl_80610824, "/");
    *end = '\0';
    fn_802FF1A0(request, "Host", lbl_80610824);
    fn_802FF1A0(request, GAME_CODE_HEADER, OSGetAppGamename());
    fn_8031CB34(DWC_AUTH, " gamecode = %s\n", OSGetAppGamename());

    switch (action) {
        case AUTH_ACTION_CREATE_USER:
            fn_802FF238(request, "action", encodeText(&buffer, "acctcreate"));
            fn_8031CB34(DWC_AUTH, " action = acctcreate\n");
            break;
        case AUTH_ACTION_LOGIN:
            fn_802FF238(request, "action", encodeText(&buffer, "login"));
            fn_802FF238(request, "gsbrcd", encodeText(&buffer, gameBrandCode));
            fn_8031CB34(DWC_AUTH, " action = login\n");
            fn_8031CB34(DWC_AUTH, " gsbrcd = %s\n", gameBrandCode);
            sprintf(text, "%013llu", userId);
            fn_802FF238(request, "userid", encodeText(&buffer, text));
            fn_8031CB34(DWC_AUTH, " userid = 0x%016llx\n", userId);
            fn_802FF238(request,
                        "ingamesn",
                        encodeData(&buffer, name, wcslen(reinterpret_cast<const wchar_t *>(name)) * sizeof(wchar_t)));
            break;
        case AUTH_ACTION_LOCATE_SERVICE:
            fn_802FF238(request, "action", encodeText(&buffer, "svcloc"));
            fn_8031CB34(DWC_AUTH, " action = svcloc\n");
            fn_802FF238(request, "svc", encodeText(&buffer, lbl_8064034C->_41BE));
            fn_8031CB34(DWC_AUTH, " svc = %s\n", lbl_8064034C->_41BE);
            sprintf(text, "%013llu", userId);
            fn_802FF238(request, "userid", encodeText(&buffer, text));
            fn_8031CB34(DWC_AUTH, " userid = 0x%016llx\n", userId);
            break;
    }

    fn_802FF238(request, "sdkver", encodeText(&buffer, "001000"));
    fn_802FF238(request, "gamecd", encodeText(&buffer, OSGetAppGamename()));

    error = NANDGetHomeDir(homeDir);
    if (error == NAND_RESULT_OK) {
        error = NANDGetStatus(homeDir, &status);
        if (error == NAND_RESULT_OK) {
            if (status.groupId == 2) {
                strncpy(text, "02", 3);
            } else {
                sprintf(text, "%c%c", status.groupId >> 8 & 0xFF, status.groupId & 0xFF);
            }
        } else {
            fn_8031CB34(DWC_AUTH, " NANDGetStatus failed.[%d]\n", error);
            strncpy(text, "00", 3);
        }
    } else {
        fn_8031CB34(DWC_AUTH, " NANDGetHomeDir failed.[%d]\n", error);
        strncpy(text, "00", 3);
    }
    fn_802FF238(request, "makercd", encodeText(&buffer, text));
    fn_8031CB34(DWC_AUTH, " makercd = %s\n", text);
    fn_802FF238(request, "unitcd", encodeText(&buffer, "1"));

    NETGetWirelessMacAddress(macAddress);
    sprintf(text,
            "%02x%02x%02x%02x%02x%02x",
            macAddress[0],
            macAddress[1],
            macAddress[2],
            macAddress[3],
            macAddress[4],
            macAddress[5]);
    fn_802FF238(request, "macadr", encodeText(&buffer, text));
    fn_8031CB34(DWC_AUTH, " macaddr = %s\n", text);

    sprintf(text, "%02d", SCGetLanguage());
    fn_8031CB34(DWC_AUTH, " lang = %s\n", text);
    fn_802FF238(request, "lang", encodeText(&buffer, text));

    OSTicksToCalendarTime(OSGetTime(), &calendarTime);
    sprintf(text,
            "%02d%02d%02d%02d%02d%02d",
            calendarTime.year % 100,
            calendarTime.mon + 1,
            calendarTime.mday,
            calendarTime.hour,
            calendarTime.min,
            calendarTime.sec);
    fn_802FF238(request, "devtime", encodeText(&buffer, text));
    fn_8031CB34(DWC_AUTH, " CalendarTime = %s\n", text);

    if (lbl_8064034C->_4020.selectedMedia == MEDIA_WIRELESS) {
        sprintf(text, "%02d", lbl_8064034C->_4020.netif.wireless.configMethod);
        fn_8031CB34(DWC_AUTH, " confmethod = %s\n", text);
        fn_802FF238(request, "confmethod", encodeText(&buffer, text));
    }

    productCode = SCGetProductCode();
    if (productCode != NULL && fn_802EC9B8(&serialNumber)) {
        sprintf(text, "%s%09d", productCode, serialNumber);
        fn_8031CB34(DWC_AUTH, " csnum = %s\n", text);
        fn_802FF238(request, "csnum", encodeText(&buffer, text));
    }

    sprintf(text, "%016lld", fn_803318F4());
    fn_8031CB34(DWC_AUTH, " cfc = %s\n", text);
    fn_802FF238(request, "cfc", encodeText(&buffer, text));

    sprintf(text, "%02d", SCGetProductArea());
    fn_8031CB34(DWC_AUTH, " region = %s\n", text);
    fn_802FF238(request, "region", encodeText(&buffer, text));

    lbl_8064034C->_55D0 = NHTTPSendRequestAsync(request);
    lbl_806104E0._000 = 0;
}

// Returns the time in a text of 14 digits, or 0.
static inline OSTime parseTime(const char *text) {
    OSCalendarTime calendarTime;

    if (sscanf(text,
               "%04d%02d%02d%02d%02d%02d",
               &calendarTime.year,
               &calendarTime.mon,
               &calendarTime.mday,
               &calendarTime.hour,
               &calendarTime.min,
               &calendarTime.sec) != 6) {
        fn_8031CB34(DWC_AUTH, " cannot parse datetime: %s\n", text);
        return 0;
    }
    calendarTime.mon--;
    calendarTime.wday = 0;
    calendarTime.yday = 0;
    calendarTime.msec = 0;
    calendarTime.usec = 0;
    return OSCalendarTimeToTicks(&calendarTime);
}

// TODO Reads the answer of the authentication server.
void fn_80335414(int error, NHTTPResponse *response, void *userParam) {
    char value[256];
    char *body;
    char returnCode[4];
    s32 code;
    s32 length;
    char *part;
    const char *separators;
    BOOL hasReturnCode;

    if (lbl_806104E0._1C8 != NULL) {
        fn_8031CB34(DWC_AUTH, "NHTTPDestroyResponse()\n");
        NHTTPDestroyResponse(lbl_806104E0._1C8);
    }
    lbl_806104E0._1C8 = response;
    fn_8031CB34(DWC_AUTH, " request_callback = %d\n", error);
    if (error == 8) {
        fn_8031CB34(DWC_AUTH, " nhttp canceled(%d)\n", error);
        lbl_806104E0._000 = AUTH_CANCELED;
        return;
    }
    if (error != 0) {
        if (error == 14) {
            fn_8031CB34(DWC_AUTH, " ssl error(%d)\n", NHTTPGetError());
        }
        fn_8031CB34(DWC_AUTH, " nhttp error(%d)\n", error);
        lbl_806104E0._000 = AUTH_ERROR_HTTP;
        return;
    }
    code = NHTTPGetResultCode(response);
    if (code != RESULT_OK) {
        fn_8031CB34(DWC_AUTH, " status code is not 200, but %d\n", code);
        lbl_806104E0._000 = AUTH_ERROR_STATUS - code;
        return;
    }

    separators = "&\r\n";
    hasReturnCode = FALSE;
    if (NHTTPGetBodyAll(response, &body) > 0) {
        for (part = strtok(body, separators); part != NULL; part = strtok(NULL, separators)) {
            if (strncmp(part, "retry=", strlen("retry=")) == 0) {
                length = fn_8031C2B4(part + strlen("retry="), strlen(part) - strlen("retry="), value, sizeof(value));
                value[length] = '\0';
                fn_8031CB34(DWC_AUTH, " (%d) retry=%s\n", length, value);
            } else if (strncmp(part, "returncd=", strlen("returncd=")) == 0) {
                length =
                    fn_8031C2B4(part + strlen("returncd="), strlen(part) - strlen("returncd="), value, sizeof(value));
                value[length] = '\0';
                strcpy(returnCode, value);
                fn_8031CB34(DWC_AUTH, " (%d) returncd=%s\n", length, value);
                hasReturnCode = TRUE;
            } else if (strncmp(part, "datetime=", strlen("datetime=")) == 0) {
                length =
                    fn_8031C2B4(part + strlen("datetime="), strlen(part) - strlen("datetime="), value, sizeof(value));
                value[length] = '\0';
                lbl_806104E0._1C0 = parseTime(value) - OSGetTime();
                fn_8031CB34(DWC_AUTH, " (%d) datetime=%s\n", length, value);
            } else if (strncmp(part, "locator=", strlen("locator=")) == 0) {
                length =
                    fn_8031C2B4(part + strlen("locator="), strlen(part) - strlen("locator="), value, sizeof(value));
                value[length] = '\0';
                strcpy(lbl_806104E0._17B, value);
                fn_8031CB34(DWC_AUTH, " (%d) locator=%s\n", length, value);
            } else if (strncmp(part, "token=", strlen("token=")) == 0) {
                length = fn_8031C2B4(part + strlen("token="), strlen(part) - strlen("token="), value, sizeof(value));
                value[length] = '\0';
                strcpy(lbl_806104E0._004, value);
                fn_8031CB34(DWC_AUTH, " (%d) token=%s\n", length, value);
            } else if (strncmp(part, "challenge=", strlen("challenge=")) == 0) {
                length =
                    fn_8031C2B4(part + strlen("challenge="), strlen(part) - strlen("challenge="), value, sizeof(value));
                value[length] = '\0';
                strcpy(lbl_806104E0._131, value);
                fn_8031CB34(DWC_AUTH, " (%d) challenge=%s\n", length, value);
            } else if (strncmp(part, "userid=", strlen("userid=")) == 0) {
                length = fn_8031C2B4(part + strlen("userid="), strlen(part) - strlen("userid="), value, sizeof(value));
                value[length] = '\0';
                sscanf(value, "%llu", &lbl_806104E0._1B0);
                fn_8031CB34(DWC_AUTH, " (%d) userid=%llu\n", length, lbl_806104E0._1B0);
            } else if (strncmp(part, "svchost=", strlen("svchost=")) == 0) {
                length =
                    fn_8031C2B4(part + strlen("svchost="), strlen(part) - strlen("svchost="), value, sizeof(value));
                value[length] = '\0';
                strcpy(lbl_806106B0._004, value);
                fn_8031CB34(DWC_AUTH, " (%d) svlhost=%s\n", length, value);
            } else if (strncmp(part, "servicetoken=", strlen("servicetoken=")) == 0) {
                length = fn_8031C2B4(part + strlen("servicetoken="),
                                     strlen(part) - strlen("servicetoken="),
                                     value,
                                     sizeof(value));
                value[length] = '\0';
                strcpy(lbl_806106B0._045, value);
                fn_8031CB34(DWC_AUTH, " (%d) servicetoken=%s\n", length, value);
            } else if (strncmp(part, "statusdata=", strlen("statusdata=")) == 0) {
                length = fn_8031C2B4(part + strlen("statusdata="),
                                     strlen(part) - strlen("statusdata="),
                                     value,
                                     sizeof(value));
                value[length] = '\0';
                lbl_806106B0._000 = value[0] == 'Y';
                fn_8031CB34(DWC_AUTH, " (%d) statusdata=%s\n", length, value);
            } else {
                fn_8031CB34(DWC_AUTH, " unknown token : %s\n", part);
            }
        }
    }

    if (hasReturnCode) {
        s32 returnValue = strtol(returnCode, NULL, 10);
        if (returnValue == 0) {
            fn_8031CB34(DWC_AUTH, " cannot parse returncd(%s)\n", returnCode);
            lbl_806104E0._000 = AUTH_ERROR_ANSWER;
            return;
        }
        if (returnValue >= 100) {
            fn_8031CB34(DWC_AUTH, " server retruns error (%d)\n", returnValue);
            lbl_806104E0._000 = AUTH_ERROR_SERVER - returnValue;
            return;
        }
        if (returnValue == 40) {
            lbl_806104E0._1B8 = 2;
        } else {
            lbl_806104E0._1B8 = 1;
        }
    } else {
        fn_8031CB34(DWC_AUTH, " no return code.\n");
        lbl_806104E0._000 = AUTH_ERROR_ANSWER;
        return;
    }
    lbl_806104E0._000 = AUTH_SUCCESS;
}

// TODO DWCi_Auth_EndProcess, from the message it prints.
void fn_80335C34() {
    fn_8031CB34(DWC_AUTH, "DWCi_Auth_EndProcess()\n");
    lbl_8064034C->_5720(0, lbl_8064034C, 0);
    lbl_8064034C = NULL;
    lbl_80640350 = AUTH_ENDED;
}

// TODO Takes the result of a NAND function and goes to the next state, or ends the authentication for an error.
void fn_80335C8C(s32 nextState, s32 retryState, s32 missingState, s32 deniedState) {
    lbl_8064034C->_55C8 = 0;
    if (retryState != AUTH_NO_STATE && lbl_8064034C->_55CC == NAND_RESULT_BUSY &&
        lbl_8064034C->_55C4 < NAND_TRY_LIMIT) {
        lbl_8064034C->_55C4++;
        lbl_80640350 = retryState;
        return;
    }
    lbl_8064034C->_55C4 = 0;
    if (lbl_8064034C->_55CC == NAND_RESULT_OK) {
        lbl_80640350 = nextState;
        return;
    }
    if (missingState != AUTH_NO_STATE && lbl_8064034C->_55CC == NAND_RESULT_NOEXISTS) {
        lbl_80640350 = missingState;
        return;
    }
    if (deniedState != AUTH_NO_STATE && lbl_8064034C->_55CC == NAND_RESULT_ACCESS) {
        lbl_80640350 = deniedState;
        return;
    }
    fn_8031CB34(DWC_AUTH, " NAND access failed.[%d]\n", lbl_8064034C->_55CC);
    lbl_806104E0._000 = lbl_8064034C->_55CC == NAND_RESULT_CORRUPT ? AUTH_ERROR_NAND_CORRUPT : AUTH_ERROR_NAND;
    fn_80335C34();
}

} // extern "C"
