#include ".unsorted/802ED204.hpp"
#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cstdio>
#include <cstring>
#include <revolution/so/SOOption.h>

#define SOCKET_ERROR -1

extern "C" {

char lbl_80610AF8[64]; // name of the game
char lbl_80610B38[64]; // host in place of "%s.available.gs.nintendowifi.net". No code writes it
Unk80610B78 lbl_80610B78;

// 0 until fn_803394D4 ends. It stores 2 if bit 0 of the answer is set, else 3 if bit 1 is set, else 1. It also stores 1
// when it has no socket, or no answer 2000 ms after it sent its packet again.
s32 lbl_80640368;

u8 lbl_8063E1F8[3] = {0xFE, 0xFD, 0x09}; // start of the answer that fn_803394D4 reads

// Looks up the address of the server.
static inline BOOL getServerAddress(const char *gameName, SOSockAddrIn *address) {
    char server[64];
    SOHostEnt *host;
    BOOL isReplaced = lbl_80610B38[0];

    if (!isReplaced) {
        sprintf(server, "%s.available.gs.nintendowifi.net", gameName);
    }
    address->family = SO_PF_INET;
    address->port = SOHtoNs(27900);
    address->addr.addr = fn_80337F70((isReplaced ? lbl_80610B38 : server));
    if (address->addr.addr == 0xFFFFFFFF) {
        host = fn_803380D8((isReplaced ? lbl_80610B38 : server));
        if (host == NULL) {
            return FALSE;
        }
        address->addr.addr = *reinterpret_cast<u32 *>(host->addrList[0]);
    }
    return TRUE;
}

// TODO Asks the server whether the services of a game are available. fn_803394D4 waits for the answer.
void fn_80339358(const char *gameName) {
    s32 length;

    strcpy(lbl_80610AF8, gameName);
    lbl_80610B78._00 = SOCKET_ERROR;
    fn_80338FD0();
    if (!getServerAddress(gameName, &lbl_80610B78._04)) {
        return;
    }
    lbl_80610B78._00 = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    if (lbl_80610B78._00 == SOCKET_ERROR) {
        return;
    }
    lbl_80610B78._0C[0] = 9;
    length = strlen(gameName);
    memcpy(&lbl_80610B78._0C[5], gameName, length + 1);
    lbl_80610B78._4C = length + 6;
    fn_80337E94(lbl_80610B78._00, lbl_80610B78._0C, lbl_80610B78._4C, 0, &lbl_80610B78._04, sizeof(lbl_80610B78._04));
    lbl_80610B78._50 = fn_80338FD8();
    lbl_80610B78._54 = 0;
}

// Reads the answer to the question of fn_80339358; returns whether it is not one.
static inline BOOL readAvailability(const u8 *data, s32 length, const SOSockAddrIn *address, u32 *flags) {
    if (length < 7) {
        return TRUE;
    }
    if (memcmp(&address->addr, &lbl_80610B78._04.addr, sizeof(address->addr)) != 0) {
        return TRUE;
    }
    if (address->port != lbl_80610B78._04.port) {
        return TRUE;
    }
    if (memcmp(data, lbl_8063E1F8, 3) != 0) {
        return TRUE;
    }
    u32 value = data[3] << 24 & 0xFF000000;
    value |= data[4] << 16 & 0xFF0000;
    value |= data[5] << 8 & 0xFF00;
    value |= data[6] & 0xFF;
    *flags = value;
    return FALSE;
}

// TODO Name: waits for the answer to fn_80339358, and sends the question once more after 2000 ms. See lbl_80640368.
s32 fn_803394D4() {
    u8 data[64];
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);
    u32 flags;

    if (lbl_80610B78._00 == SOCKET_ERROR) {
        lbl_80640368 = 1;
        return 1;
    }
    if (fn_8033884C(lbl_80610B78._00)) {
        s32 length = fn_80337E04(lbl_80610B78._00, data, sizeof(data), 0, &address, &addressLength);

        if (!readAvailability(data, length, &address, &flags)) {
            fn_80337BFC(lbl_80610B78._00);
            if (flags & 0x1) {
                lbl_80640368 = 2;
            } else if (flags & 0x2) {
                lbl_80640368 = 3;
            } else {
                lbl_80640368 = 1;
            }
            return lbl_80640368;
        }
    }
    if (fn_80338FD8() > lbl_80610B78._50 + 2000) {
        if (lbl_80610B78._54 == 1) {
            fn_80337BFC(lbl_80610B78._00);
            lbl_80640368 = 1;
            return 1;
        }
        fn_80337E94(lbl_80610B78._00,
                    lbl_80610B78._0C,
                    lbl_80610B78._4C,
                    0,
                    &lbl_80610B78._04,
                    sizeof(lbl_80610B78._04));
        lbl_80610B78._50 = fn_80338FD8();
        lbl_80610B78._54++;
    }
    return 0;
}

} // extern "C"
