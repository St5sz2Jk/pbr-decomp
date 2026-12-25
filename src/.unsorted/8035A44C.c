#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOCAL_ADDRESS 0x7F000001 // 127.0.0.1
#define NATNEG_MESSAGE_SIZE 21

extern char lbl_806211E8[2][22];
extern s32 lbl_806403F0;        // buffer that fn_8035A44C used last
extern u8 lbl_80621218[0x200];  // what fn_8035A5CC receives
extern const u8 lbl_8063E768[]; // six bytes that start the messages of the NAT negotiation
extern BOOL lbl_8064040C;       // whether the answer 1 came
extern BOOL lbl_80640408;       // whether the answer 2 came
extern BOOL lbl_80640404;       // whether the answer 3 came
extern BOOL lbl_80640400;       // whether the address 0 came
extern BOOL lbl_806403F8;       // whether the address 1 came
extern BOOL lbl_806403F4;       // whether the address 2 came
extern BOOL lbl_806403FC;       // whether the address 3 came

// TODO Name: writes an IP address and a port, like fn_8034DB4C
const char *fn_8035A44C(u32 address, u16 port, char *string) {
    char *result;

    if (string != NULL) {
        result = string;
    } else {
        lbl_806403F0 ^= 1;
        result = lbl_806211E8[lbl_806403F0];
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

// TODO Name: returns an own IP address: the first private one, else the last one
u32 fn_8035A530() {
    SOHostEnt *entry;
    SOInAddr *address;
    u32 result = 0;

    entry = fn_803388DC();
    if (entry == NULL) {
        return 0;
    }
    assert(entry->length == sizeof(SOInAddr));
    assert(entry->addrList != NULL);
    for (s32 i = 0;; i++) {
        address = (SOInAddr *)entry->addrList[i];
        if (address == NULL) {
            break;
        }
        if (address->addr != SOHtoNl(LOCAL_ADDRESS)) {
            result = address->addr;
            if (fn_80338A90(address)) {
                return result;
            }
        }
    }
    return result;
}

// Returns the port of a socket, or 0.
static inline u16 getPort(s32 socket) {
    SOSockAddrIn address;
    s32 length = sizeof(address);
    if (fn_80337F14(socket, &address, &length) == -1) {
        return 0;
    }
    return address.port;
}

// Writes the two addresses as text, which is not used.
static inline void formatAddresses(const Unk8035A8F4Addresses *addresses) {
    if (addresses != NULL) {
        fn_8035A44C(addresses->_0._0, addresses->_0._4, NULL);
        fn_8035A44C(addresses->_8._0, addresses->_8._4, NULL);
    }
}

// TODO Name: reads the answers and the addresses that come to a socket; returns whether some are still to come
BOOL fn_8035A5CC(s32 socket, Unk8035A8F4 *result) {
    s32 addressLength = sizeof(SOSockAddrIn);
    SOSockAddrIn address;
    Unk8035A5CC message;
    s32 length;

    if (lbl_8064040C && lbl_80640408 && lbl_80640404 && lbl_80640400 && lbl_806403FC && lbl_806403F8 && lbl_806403F4) {
        return FALSE;
    }
    if (socket != -1) {
        do {
            if (!fn_8033884C(socket)) {
                break;
            }
            length = fn_80337E04(socket, lbl_80621218, sizeof(lbl_80621218), 0, &address, &addressLength);
            if (length == -1) {
                fn_80337FA8(socket);
                break;
            }
            if (memcmp(lbl_80621218, lbl_8063E768, sizeof(message._00)) != 0) {
                return TRUE;
            }
            u8 type = lbl_80621218[offsetof(Unk8035A5CC, _07)];
            if (length < NATNEG_MESSAGE_SIZE) {
                return TRUE;
            }
            if (type == UNK_8035A5CC_ANSWER) {
                memcpy(&message, lbl_80621218, NATNEG_MESSAGE_SIZE);
                switch (message._0C) {
                    case 1:
                        lbl_8064040C = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                    case 2:
                        result->_80 = FALSE;
                        lbl_80640408 = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                    case 3:
                        result->_84 = FALSE;
                        lbl_80640404 = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                }
            } else if (type == UNK_8035A5CC_ADDRESS) {
                memcpy(&message, lbl_80621218, NATNEG_MESSAGE_SIZE);
                message._08 = SONtoHl(message._08);
                switch (message._08) {
                    case 0: lbl_80640400 = TRUE; break;
                    case 3: lbl_806403FC = TRUE; break;
                    case 1: lbl_806403F8 = TRUE; break;
                    case 2: lbl_806403F4 = TRUE; break;
                }
                result->_94[message._08]._0._0 = fn_8035A530();
                result->_94[message._08]._0._4 = SONtoHs(getPort(socket));
                result->_94[message._08]._8._0 = message._0F;
                result->_94[message._08]._8._4 = SONtoHs(message._13);
                fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                formatAddresses(&result->_94[message._08]);
            }
        } while (socket != -1);
    }
    return TRUE;
}

// TODO Name: calls fn_8035A5CC
BOOL fn_8035A8F0(s32 socket, Unk8035A8F4 *result) {
    return fn_8035A5CC(socket, result);
}

// TODO Name: compares the received addresses and ports with the own ones
BOOL fn_8035A8F4(Unk8035A8F4 *result) {
    const Unk8035A8F4Addresses *addresses = result->_94;

    result->_8C = UNK_8035A8F4_UNKNOWN;
    result->_88 = UNK_8035A8F4_ANSWERS_UNUSED;
    result->_D4 = TRUE;
    if (addresses[0]._8._0 == 0 || addresses[1]._8._0 == 0 || addresses[2]._8._0 == 0) {
        return FALSE;
    }
    if (!result->_84 && !result->_80 && addresses[0]._8._0 == addresses[0]._0._0) {
        result->_8C = UNK_8035A8F4_OWN_ADDRESS;
    } else if (addresses[0]._8._0 == addresses[0]._0._0) {
        result->_8C = UNK_8035A8F4_OWN_ADDRESS_NO_ANSWER;
    } else if (!result->_80 && !result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWERS_2_AND_3;
    } else if (result->_80 && !result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWER_3;
    } else if (!result->_80 && result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWER_2;
    } else if (result->_80 && result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_NO_ANSWER;
    } else if (result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT_NO_ANSWER_3;
    } else if (result->_80 && !result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT_NO_ANSWER_2;
    } else if (!result->_80 && !result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT;
    } else {
        result->_8C = UNK_8035A8F4_UNKNOWN;
    }
    if (addresses[0]._8._4 == addresses[0]._0._4 && addresses[1]._8._4 == addresses[1]._0._4 &&
        addresses[2]._8._4 == addresses[2]._0._4) {
        result->_90 = UNK_8035A8F4_PORTS_OWN;
    } else if (addresses[0]._8._4 == addresses[1]._8._4 && addresses[1]._8._4 == addresses[2]._8._4) {
        result->_90 = UNK_8035A8F4_PORTS_SAME;
    } else if (addresses[0]._8._4 == addresses[0]._0._4 && addresses[2]._8._4 - addresses[1]._8._4 == 1) {
        result->_90 = UNK_8035A8F4_PORTS_OWN_THEN_NEXT;
    } else if (addresses[2]._8._4 - addresses[1]._8._4 == 1) {
        result->_90 = UNK_8035A8F4_PORTS_NEXT;
    } else {
        result->_90 = UNK_8035A8F4_PORTS_UNKNOWN;
    }
    if (addresses[3]._8._4 != 0 && addresses[0]._8._4 != addresses[3]._8._4) {
        result->_D4 = FALSE;
    }
    return TRUE;
}
