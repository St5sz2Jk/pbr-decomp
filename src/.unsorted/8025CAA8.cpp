#include ".unsorted/8025B6E8.hpp"
#include ".unsorted/8025DCC0.hpp"
#include ".unsorted/8025E348.hpp"
#include ".unsorted/8031C124.hpp"
#include "decomp.h"

#include <cstdio>
#include <cstring>
#include <revolution/os.h>

/* 0x80502548 */ Unk80502548 lbl_80502548;

// TODO Name; probably the counterpart of BattleTowerHttp_Init (pokeplatinum)
void fn_8025CAA8(u64 arg0) {
    lbl_80502548._000 = 1;
    lbl_80502548._004 = 0;
    lbl_80502548._008 = arg0;
}

// TODO Name; probably the counterpart of BattleTowerHttp_Update (pokeplatinum), gives up after 10 seconds
void fn_8025CACC() {
    switch (lbl_80502548._000) {
        case 0: break;
        case 1: break;
        case 2:
            switch (HTTP_GetRequestStatus()) {
                case HTTP_STATUS_IDLE:
                    lbl_80502548._000 = 3;
                    lbl_80502548._004 = fn_8025CDD4(HTTP_GetErrorCode());
                    HTTP_Shutdown();
                    break;
                case HTTP_STATUS_COMPLETE:
                    lbl_80502548._000 = 3;
                    if (HTTP_GetResponseLength() > 0) {
                        if (lbl_80502548._018[0] < 0x40) {
                            lbl_80502548._004 = lbl_80502548._018[0];
                        } else {
                            lbl_80502548._004 = -2;
                        }
                    } else {
                        OSReport("[PBRC] server timeout.\n");
                        lbl_80502548._004 = -1;
                    }
                    HTTP_Shutdown();
                    break;
                default:
                    if (OSTicksToMilliseconds(OSGetTime() - lbl_80502548._010) > 10000) {
                        fn_8025C9EC();
                        HTTP_Shutdown();
                        lbl_80502548._004 = -1;
                        OSReport("[PBRC] client timeout.\n");
                        lbl_80502548._000 = 3;
                    }
                    break;
            }
            break;
        case 3: break;
    }
}

// TODO Name
void fn_8025CC38() {
    lbl_80502548._000 = 0;
}

// TODO Name; probably the counterpart of BattleTowerHttp_IsDone (pokeplatinum)
BOOL fn_8025CC48() {
    switch (lbl_80502548._000) {
        case 1: return TRUE;
        case 3: lbl_80502548._000 = 1; return TRUE;
    }
    return FALSE;
}

// TODO Name; probably the counterpart of BattleTowerHttp_GetResult (pokeplatinum)
s32 fn_8025CC94() {
    return lbl_80502548._004;
}

// TODO Name; sends the Pokemon that fn_80163CB4 converts to the DS format to the server
void fn_8025CCA4(const DSPokemon *pokemon, s32 count) {
    fn_8025CEB0(lbl_80502548._01C._000, lbl_80502548._008);
    memcpy(lbl_80502548._01C._008, pokemon, count * sizeof(DSPokemon));

    HTTP_Init();

    if (fn_8025CD68("http://gamestats2.gs.nintendowifi.net/pokebattlewii/web/pbrcheck/check.asp",
                    &lbl_80502548._01C,
                    count * sizeof(DSPokemon) + sizeof(lbl_80502548._01C._000),
                    lbl_80502548._018,
                    sizeof(lbl_80502548._018))) {
        lbl_80502548._000 = 2;
        lbl_80502548._010 = OSGetTime();
    } else {
        lbl_80502548._000 = 3;
        lbl_80502548._004 = -2;
        HTTP_Shutdown();
    }
}

// TODO Name; probably the counterpart of BattleTowerNetworking_PrepareRequest (pokeplatinum)
BOOL fn_8025CD68(const char *url, const void *data, s32 dataSize, u8 *response, s32 maxResponseLength) {
    switch (HTTP_PrepareRequest(url, lbl_80502548._008 & 0x7FFFFFFF, data, dataSize, response, maxResponseLength)) {
        case HTTP_PREPARE_STATUS_SUCCESS:      return TRUE;
        case HTTP_PREPARE_STATUS_NOT_READY:    break;
        case HTTP_PREPARE_STATUS_ALLOC_FAILED: break;
    }

    return FALSE;
}

// TODO Name; probably the counterpart of BattleTowerHttp_GetPublicErrorCode (pokeplatinum)
s32 fn_8025CDD4(s32 errorCode) {
    s32 result;

    OSReport("[PBRC TR] ghttp error: %d\n", errorCode);

    switch (errorCode) {
        case DWC_ERROR_GHTTP_IN_ERROR:
        case DWC_ERROR_GHTTP_INVALID_POST:
        case DWC_ERROR_GHTTP_INVALID_FILE_NAME:
        case DWC_ERROR_GHTTP_INVALID_BUFFER_SIZE:
        case DWC_ERROR_GHTTP_INVALID_URL:
        case DWC_ERROR_GHTTP_UNSPECIFIED_ERROR:
        case DWC_ERROR_GHTTP_BUFFER_OVERFLOW:
        case DWC_ERROR_GHTTP_PARSE_URL_FAILED:
        case DWC_ERROR_GHTTP_FILE_TOO_BIG:
        case DWC_ERROR_GHTTP_FILE_INCOMPLETE:
        case DWC_ERROR_GHTTP_20:
        case DWC_ERROR_GHTTP_21:
        case DWC_ERROR_GHTTP_BAD_RESPONSE:
        case DWC_ERROR_GHTTP_32:                  result = -2; break;
        case DWC_ERROR_GHTTP_INSUFFICIENT_MEMORY:
        case DWC_ERROR_GHTTP_OUT_OF_MEMORY:
        case DWC_ERROR_GHTTP_MEMORY_ERROR:        result = -2; break;
        case DWC_ERROR_GHTTP_HOST_LOOKUP_FAILED:
            OSReport("[PBRC TR] dns lookup failed.\n");
            result = -3;
            break;
        case DWC_ERROR_GHTTP_SOCKET_FAILED:
        case DWC_ERROR_GHTTP_CONNECT_FAILED:
            OSReport("[PBRC TR] socket error.\n");
            result = -3;
            break;
        case DWC_ERROR_GHTTP_UNAUTHORIZED:
        case DWC_ERROR_GHTTP_FORBIDDEN:
        case DWC_ERROR_GHTTP_FILE_NOT_FOUND:
        case DWC_ERROR_GHTTP_SERVER_ERROR:
        case DWC_ERROR_GHTTP_26:
        case DWC_ERROR_GHTTP_27:
        case DWC_ERROR_GHTTP_28:
        case DWC_ERROR_GHTTP_29:
        case DWC_ERROR_GHTTP_31:
            OSReport("[PBRC TR] server internal error.  please contact server administrator.\n");
            result = -1;
            break;
        case DWC_ERROR_GHTTP_REQUEST_REJECTED:
        case DWC_ERROR_GHTTP_30:
            OSReport("[PBRC TR] server is now heavy.\n");
            result = -1;
            break;
        default: result = -2; break;
    }

    if (result != -2) {
        fn_8031C550();
    }

    return result;
}
