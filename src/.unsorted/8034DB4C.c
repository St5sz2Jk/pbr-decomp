#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <ctype.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern s32 lbl_80640370; // buffer that fn_8034DB4C used last
extern char lbl_80620C60[2][22];

// TODO Name: writes an IP address and a port, in one of two buffers when string is NULL
const char *fn_8034DB4C(u32 address, u16 port, char *string) {
    char *result;

    if (string != NULL) {
        result = string;
    } else {
        lbl_80640370 ^= 1;
        result = lbl_80620C60[lbl_80640370];
    }
    if (address != 0) {
        SOInAddr networkAddress;
        networkAddress.addr = address;
        if (port != 0) {
            sprintf(result, "%s:%d", SOInetNtoA(networkAddress), port);
        } else {
            sprintf(result, "%s", SOInetNtoA(networkAddress));
        }
    } else if (port != 0) {
        sprintf(result, ":%d", port);
    } else {
        result[0] = '\0';
    }
    return result;
}

// TODO Name: reads an IP address or host name and a port, both optional
BOOL fn_8034DC30(const char *string, u32 *address, u16 *port) {
    char host[256 + 1];
    u32 hostAddress = 0;
    u16 hostPort;

    if (string == NULL || string[0] == '\0') {
        hostAddress = 0;
        hostPort = 0;
    } else {
        const char *colon = strchr(string, ':');
        if (colon == NULL) {
            hostPort = 0;
        } else {
            if (colon == string) {
                string = NULL;
                hostAddress = 0;
            } else {
                s32 length = colon - string;
                memcpy(host, string, length);
                host[length] = '\0';
                string = host;
            }
            for (const char *digit = colon + 1; *digit != '\0'; digit++) {
                if (!isdigit(*digit)) {
                    return FALSE;
                }
            }
            s32 number = atoi(colon + 1);
            if (number < 0 || number > 0xFFFF) {
                return FALSE;
            }
            hostPort = number;
        }
        if (string != NULL) {
            hostAddress = fn_80337F70(string);
            if (hostAddress == 0xFFFFFFFF) {
                SOHostEnt *entry = fn_803380D8(string);
                if (entry == NULL) {
                    return FALSE;
                }
                hostAddress = ((const SOInAddr *)entry->addrList[0])->addr;
            }
        }
    }
    if (address != NULL) {
        *address = hostAddress;
    }
    if (port != NULL) {
        *port = hostPort;
    }
    return TRUE;
}

// TODO Name: replaces NULL with an empty message, and the length -1 with the size of the string
void fn_8034DDD4(const void **message, s32 *length) {
    if (*message == NULL) {
        *message = "";
        *length = 0;
    } else if (*length == -1) {
        *length = strlen((const char *)*message) + 1;
    }
}
