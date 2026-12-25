#include ".unsorted/8025B6E8.hpp"
#include ".unsorted/8025DCC0.hpp"
#include ".unsorted/8025E348.hpp"
#include ".unsorted/8031C124.hpp"
#include "decomp.h"

#include <cstdio>
#include <cstring>
#include <revolution/os.h>

#define ENC_SEED_ENC_MAGIC 0xA4B3C2D1

/* 0x8063F968 */ static s32 sEncryptStreamState;

static void SeedKeyStream(u32 seed) {
    sEncryptStreamState = seed | (seed << 16);
}

static u8 KeyStreamNext() {
    sEncryptStreamState = (69 * sEncryptStreamState + 4369) % 0x80000000;
    return (sEncryptStreamState >> 16) & 0xFF;
}

HTTPB64EncodeResult HTTPB64_EncryptAndEncodeB64(u32 dwcProfileID, const u8 *in, s32 length, u8 *out, s32 outSize) {
    u8 *buffer;
    u32 encryptionSeed = 0;
    s32 i;

    if (outSize < (s32)HTTPB64_CalcEncodedSize(length + 8) + 1) {
        return HTTP_B64_ENCODE_ERROR_INSUFFICIENT_BUFFER_SIZE;
    }

    buffer = (u8 *)fn_8031C8EC(0, length + 8);
    if (buffer == NULL) {
        return HTTP_B64_ENCODE_ERROR_ALLOC_FAIL;
    }

    encryptionSeed += (u8)((dwcProfileID >> 24) & 0xFF);
    encryptionSeed += (u8)((dwcProfileID >> 16) & 0xFF);
    encryptionSeed += (u8)((dwcProfileID >> 8) & 0xFF);
    encryptionSeed += (u8)((dwcProfileID >> 0) & 0xFF);

    for (i = 0; i < length; i++) {
        encryptionSeed += in[i];
    }

    SeedKeyStream(encryptionSeed);

    buffer[4] = ((dwcProfileID >> 0) & 0xFF) ^ KeyStreamNext();
    buffer[5] = ((dwcProfileID >> 8) & 0xFF) ^ KeyStreamNext();
    buffer[6] = ((dwcProfileID >> 16) & 0xFF) ^ KeyStreamNext();
    buffer[7] = ((dwcProfileID >> 24) & 0xFF) ^ KeyStreamNext();

    for (i = 0; i < length; i++) {
        buffer[8 + i] = in[i] ^ KeyStreamNext();
    }

    encryptionSeed ^= ENC_SEED_ENC_MAGIC;

    buffer[0] = (encryptionSeed >> 24) & 0xFF;
    buffer[1] = (encryptionSeed >> 16) & 0xFF;
    buffer[2] = (encryptionSeed >> 8) & 0xFF;
    buffer[3] = (encryptionSeed >> 0) & 0xFF;

    fn_803390EC((const char *)buffer, (char *)out, length + 8, 2);

    out[HTTPB64_CalcEncodedSize(length + 8)] = '\0';

    fn_8031C988(0, buffer, 0);

    return HTTP_B64_ENCODE_SUCCESS;
}

u32 HTTPB64_CalcEncodedSize(u32 decodedSize) {
    u32 padding = (decodedSize % 3 != 0) ? 1 : 0;
    return (decodedSize / 3 + padding) * 4;
}

#define HASH_SIZE 20

struct HttpData {
    /* 0x00 */ s32 readyState;
    /* 0x04 */ s32 requestHandle;
    /* 0x08 */ s32 errorCode;
    /* 0x0C */ s32 responseLength;
    /* 0x10 */ s32 dwcProfileID;
    /* 0x14 */ void *data;
    /* 0x18 */ s32 dataSize;
    /* 0x1C */ void *response;
    /* 0x20 */ s32 maxResponseLength;
    /* 0x24 */ char *url;
    /* 0x28 */ char *hashStr;
    /* 0x2C */ char *b64DataStr;
    /* 0x30 */ s32 encodedDataSize;
};

/* 0x80425110 */ static HttpData sHttpData = {HTTP_STATUS_IDLE, 0, 0, 0};

// TODO Name
static inline char *getUrl(const HttpData *httpData) {
    return httpData->url;
}

static void HTTP_SetErrorCode(s32 requestHandle) {
    switch (requestHandle) {
        case DWC_GHTTP_IN_ERROR:            sHttpData.errorCode = DWC_ERROR_GHTTP_IN_ERROR; break;
        case DWC_GHTTP_INVALID_POST:        sHttpData.errorCode = DWC_ERROR_GHTTP_INVALID_POST; break;
        case DWC_GHTTP_INSUFFICIENT_MEMORY: sHttpData.errorCode = DWC_ERROR_GHTTP_INSUFFICIENT_MEMORY; break;
        case DWC_GHTTP_INVALID_FILE_NAME:   sHttpData.errorCode = DWC_ERROR_GHTTP_INVALID_FILE_NAME; break;
        case DWC_GHTTP_INVALID_BUFFER_SIZE: sHttpData.errorCode = DWC_ERROR_GHTTP_INVALID_BUFFER_SIZE; break;
        case DWC_GHTTP_INVALID_URL:         sHttpData.errorCode = DWC_ERROR_GHTTP_INVALID_URL; break;
        case DWC_GHTTP_UNSPECIFIED_ERROR:   sHttpData.errorCode = DWC_ERROR_GHTTP_UNSPECIFIED_ERROR; break;
        default:                            sHttpData.errorCode = DWC_ERROR_GHTTP_IN_ERROR;
    }
}

static void HTTP_RequestCompletedCallback(const char *responseText, s32 length, s32 result, void *unused) {
    sHttpData.requestHandle = -1;

    if (sHttpData.readyState == HTTP_STATUS_IDLE) {
        return;
    }

    if (result == UNK_80353C6C_SUCCESS) {
        switch (sHttpData.readyState) {
            case HTTP_STATUS_TOKEN_PENDING:
                if (length == 32) {
                    // The digest is stored in the second half of the hash string, which is overwritten when the
                    // digest is turned into hexadecimal
                    u8 *responseHash = (u8 *)(sHttpData.hashStr + HASH_SIZE);
                    char saltedResponseText[20 + 32 + 1];
                    const char hexDigits[] = "0123456789abcdef";

                    strcpy(saltedResponseText, "YsAdeqvoLeC53r16DvWo");
                    strncat(saltedResponseText, responseText, (u32)length);

                    fn_80331A4C(responseHash, (const u8 *)saltedResponseText, strlen(saltedResponseText));

                    strcat(sHttpData.url, "&hash=");

                    for (int i = 0; i < HASH_SIZE; i++) {
                        sHttpData.hashStr[i * 2] = hexDigits[responseHash[i] >> 4];
                        sHttpData.hashStr[i * 2 + 1] = hexDigits[responseHash[i] & 0xF];
                    }

                    sHttpData.hashStr[HASH_SIZE * 2] = '\0';
                    strcat(sHttpData.url, "&data=");
                    HTTPB64EncodeResult b64EncodeResult = HTTPB64_EncryptAndEncodeB64((u32)sHttpData.dwcProfileID,
                                                                                      (u8 *)sHttpData.data,
                                                                                      sHttpData.dataSize,
                                                                                      (u8 *)sHttpData.b64DataStr,
                                                                                      sHttpData.encodedDataSize);

                    switch (b64EncodeResult) {
                        case HTTP_B64_ENCODE_SUCCESS:          break;
                        case HTTP_B64_ENCODE_ERROR_ALLOC_FAIL:
                        case HTTP_B64_ENCODE_ERROR_INSUFFICIENT_BUFFER_SIZE:
                            sHttpData.readyState = HTTP_STATUS_IDLE;
                            return;
                    }

                    sHttpData.readyState = HTTP_STATUS_REQUEST_READY;
                } else {
                    sHttpData.readyState = HTTP_STATUS_IDLE;
                }
                break;
            case HTTP_STATUS_REQUEST_PENDING:
                if (length == 22) {
                    if (strncmp(responseText, "error: check sum      ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_26;
                        break;
                    } else if (strncmp(responseText, "error: pid            ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_27;
                        break;
                    } else if (strncmp(responseText, "error: data length    ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_28;
                        break;
                    } else if (strncmp(responseText, "error: token not found", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_29;
                        break;
                    } else if (strncmp(responseText, "error: token expired  ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_30;
                        break;
                    } else if (strncmp(responseText, "error: incorrect hash ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_31;
                        break;
                    }
                }

                if (length <= sHttpData.maxResponseLength) {
                    memcpy(sHttpData.response, responseText, (u32)length);
                    sHttpData.readyState = HTTP_STATUS_COMPLETE;
                } else {
                    memcpy(sHttpData.response, responseText, (u32)sHttpData.maxResponseLength);
                    sHttpData.readyState = HTTP_STATUS_IDLE;
                    sHttpData.errorCode = DWC_ERROR_GHTTP_32;
                }

                sHttpData.responseLength = length;
                break;
        }
    } else {
        sHttpData.readyState = HTTP_STATUS_IDLE;

        switch (result) {
            case UNK_80353C6C_OUT_OF_MEMORY: sHttpData.errorCode = DWC_ERROR_GHTTP_OUT_OF_MEMORY; break;
            case UNK_80353C6C_BUFFER_FULL:   sHttpData.errorCode = DWC_ERROR_GHTTP_BUFFER_OVERFLOW; break;
            case UNK_80353C6C_BAD_ADDRESS:   sHttpData.errorCode = DWC_ERROR_GHTTP_PARSE_URL_FAILED; break;
            case UNK_80353C6C_NO_HOST:       sHttpData.errorCode = DWC_ERROR_GHTTP_HOST_LOOKUP_FAILED; break;
            case UNK_80353C6C_SOCKET_ERROR:  sHttpData.errorCode = DWC_ERROR_GHTTP_SOCKET_FAILED; break;
            case UNK_80353C6C_NOT_CONNECTED: sHttpData.errorCode = DWC_ERROR_GHTTP_CONNECT_FAILED; break;
            case UNK_80353C6C_BAD_ANSWER:    sHttpData.errorCode = DWC_ERROR_GHTTP_BAD_RESPONSE; break;
            case UNK_80353C6C_4XX:           sHttpData.errorCode = DWC_ERROR_GHTTP_REQUEST_REJECTED; break;
            case UNK_80353C6C_401:           sHttpData.errorCode = DWC_ERROR_GHTTP_UNAUTHORIZED; break;
            case UNK_80353C6C_403:           sHttpData.errorCode = DWC_ERROR_GHTTP_FORBIDDEN; break;
            case UNK_80353C6C_404:           sHttpData.errorCode = DWC_ERROR_GHTTP_FILE_NOT_FOUND; break;
            case UNK_80353C6C_5XX:           sHttpData.errorCode = DWC_ERROR_GHTTP_SERVER_ERROR; break;
            case UNK_80353C6C_INCOMPLETE:    sHttpData.errorCode = DWC_ERROR_GHTTP_FILE_INCOMPLETE; break;
            case UNK_80353C6C_TOO_LONG:      sHttpData.errorCode = DWC_ERROR_GHTTP_FILE_TOO_BIG; break;
            // DWC_GHTTP_MEMORY_ERROR in pokeplatinum
            case 20:                         sHttpData.errorCode = DWC_ERROR_GHTTP_MEMORY_ERROR; break;
        }
    }
}

void HTTP_Init() {
    sHttpData.readyState = HTTP_STATUS_INITIALIZED;
    sHttpData.requestHandle = -1;

    if (!fn_8031CE5C(NULL)) {
        sHttpData.readyState = HTTP_STATUS_IDLE;
    }
}

s32 HTTP_PrepareRequest(
    const char *url, s32 dwcProfileID, const void *data, s32 dataSize, u8 *response, s32 maxResponseLength) {
    if (sHttpData.readyState != HTTP_STATUS_INITIALIZED) {
        return HTTP_PREPARE_STATUS_NOT_READY;
    }

    sHttpData.dwcProfileID = dwcProfileID;
    sHttpData.data = (void *)data;
    sHttpData.dataSize = dataSize;
    sHttpData.response = response;
    sHttpData.maxResponseLength = maxResponseLength;
    sHttpData.url =
        (char *)fn_8031C8EC(0, strlen(url) + (2 * HASH_SIZE) + 28 + HTTPB64_CalcEncodedSize(8 + (u32)dataSize) + 1);

    if (sHttpData.url == NULL) {
        return HTTP_PREPARE_STATUS_ALLOC_FAILED;
    }

    sprintf(sHttpData.url, "%s?pid=%d", url, dwcProfileID);

    sHttpData.hashStr = sHttpData.url + strlen(getUrl(&sHttpData)) + strlen("&hash=");
    sHttpData.b64DataStr = sHttpData.hashStr + (2 * HASH_SIZE) + strlen("&data=");
    sHttpData.encodedDataSize = (s32)(HTTPB64_CalcEncodedSize(8 + (u32)dataSize) + 1);
    sHttpData.readyState = HTTP_STATUS_TOKEN_READY;

    return HTTP_PREPARE_STATUS_SUCCESS;
}

s32 HTTP_GetRequestStatus() {
    BOOL success;

    switch (sHttpData.readyState) {
        case HTTP_STATUS_NONE:        break;
        case HTTP_STATUS_IDLE:        break;
        case HTTP_STATUS_INITIALIZED: break;
        case HTTP_STATUS_TOKEN_READY:
            sHttpData.requestHandle = fn_8031D0E8(sHttpData.url, HTTP_RequestCompletedCallback, &sHttpData);
            HTTP_SetErrorCode(sHttpData.requestHandle);

            if (sHttpData.requestHandle >= 0) {
                sHttpData.readyState = HTTP_STATUS_TOKEN_PENDING;
            } else {
                sHttpData.readyState = HTTP_STATUS_IDLE;
            }
            break;
        case HTTP_STATUS_TOKEN_PENDING:
            success = fn_8031CF54();

            if (!success) {
                sHttpData.readyState = HTTP_STATUS_IDLE;
                break;
            }
            break;
        case HTTP_STATUS_REQUEST_READY:
            sHttpData.requestHandle = fn_8031D0E8(sHttpData.url, HTTP_RequestCompletedCallback, &sHttpData);
            HTTP_SetErrorCode(sHttpData.requestHandle);

            if (sHttpData.requestHandle >= 0) {
                sHttpData.readyState = HTTP_STATUS_REQUEST_PENDING;
            } else {
                sHttpData.readyState = HTTP_STATUS_IDLE;
            }
            break;
        case HTTP_STATUS_REQUEST_PENDING:
            success = fn_8031CF54();

            if (!success) {
                sHttpData.readyState = HTTP_STATUS_IDLE;
                break;
            }
            break;
        case HTTP_STATUS_COMPLETE: break;
    }

    return sHttpData.readyState;
}

// TODO Name; not in pokeplatinum, drops the pending request when fn_8025CACC times out
void fn_8025C9EC() {
    if (sHttpData.requestHandle >= 0) {
        fn_8031D280(sHttpData.requestHandle);
    }
    sHttpData.readyState = HTTP_STATUS_NONE;
}

void HTTP_Shutdown() {
    if (sHttpData.url != NULL) {
        fn_8031C988(0, sHttpData.url, 0);
        sHttpData.url = NULL;
    }

    fn_8031CEA0();

    sHttpData.readyState = HTTP_STATUS_IDLE;
}

s32 HTTP_GetErrorCode() {
    return sHttpData.errorCode;
}

s32 HTTP_GetResponseLength() {
    return sHttpData.responseLength;
}
