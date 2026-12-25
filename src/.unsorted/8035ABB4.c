#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define LOCAL_ADDRESS 0x7F000001 // 127.0.0.1
#define ADDRESS_TIME_LIMIT 10000 // ms
#define SERVER_PORT 27901
#define NATNEG_ADDRESS_SIZE 20 // types 5 and 7
#define NATNEG_MESSAGE_SIZE 21
#define NATNEG_REPORT_SIZE 73 // type 13

extern char lbl_80610AF8[64]; // name of the game
extern s32 lbl_80640368;

u8 lbl_8063E768[6] = {0xFD, 0xFC, 0x1E, 0x66, 0x6A, 0xB2}; // start of the messages of the NAT negotiation
s32 lbl_8063E770 = -1;                               // socket for fn_8035B128, or -1. No code stores another value
s32 lbl_8063E774 = -1;                               // the same
Unk8035A8F4Kind lbl_8063E778 = UNK_8035A8F4_UNKNOWN; // from lbl_80621418

Unk8035A8F4 lbl_80621418;
char lbl_806214F0[0x200]; // what fn_8035B5F4 receives

Unk80335EE8 *lbl_80640410 = NULL;        // Unk8035B548
u32 lbl_80640414 = 0;                    // IP address of the first server
u32 lbl_80640418 = 0;                    // of the second
u32 lbl_8064041C = 0;                    // of the third
BOOL lbl_80640420 = FALSE;               // whether fn_8035B128 is to be called. No code sets it
Unk8035A8F4Ports lbl_80640424 = 0;       // from lbl_80621418
u32 lbl_80640428 = 0;                    // time at which fn_8035B128 starts to count. No code writes it
Unk8035B128Callback lbl_8064042C = NULL; // No code writes it
const char *lbl_80640430 = NULL;         // host in place of the third server. No code writes it
const char *lbl_80640434 = NULL;         // of the second
const char *lbl_80640438 = NULL;         // of the first

// TODO Name: frees lbl_80640410
void fn_8035ABB4() {
    if (lbl_80640410 != NULL) {
        fn_80335E54(lbl_80640410);
        lbl_80640410 = NULL;
    }
}

// TODO Name: the same as fn_8035A530
u32 fn_8035ABE8() {
    SOHostEnt *entry;
    SOInAddr *address;
    u32 result = 0;

    assert(lbl_8063E768 != NULL);
    assert(lbl_80610AF8 != NULL);
    entry = fn_803388DC();
    if (entry == NULL) {
        return 0;
    }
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

static inline void sendMessage(s32 socket, u32 address, u16 port, const void *message, s32 length) {
    SOSockAddrIn to;
    to.family = SO_PF_INET;
    to.port = SOHtoNs(port);
    to.addr.addr = address;
    fn_80337E94(socket, message, length, 0, &to, sizeof(to));
}

static inline void setHeader(Unk8035A5CC *message, u8 type, const Unk8035B548 *negotiation) {
    memcpy(message->_00, lbl_8063E768, sizeof(message->_00));
    message->_06 = 3;
    message->_07 = type;
    message->_08 = SOHtoNl(negotiation->_08);
}

// Sends the result to the first server.
static inline void sendReport(Unk8035B548 *negotiation) {
    Unk8035A5CC message;
    SOInAddr server;

    setHeader(&message, UNK_8035A5CC_REPORT, negotiation);
    message.mReport._0D = negotiation->_0C;
    message.mReport._0E = negotiation->_44 == 0;
    message.mReport._0F = lbl_8063E778;
    message.mReport._13 = lbl_80640424;
    if (strlen(lbl_80610AF8) != 0) {
        memcpy(message.mReport._17, lbl_80610AF8, sizeof(message.mReport._17));
    }
    server.addr = lbl_80640414;
    SOInetNtoA(server);
    sendMessage(negotiation->_00, lbl_80640414, SERVER_PORT, &message, NATNEG_REPORT_SIZE);
}

// TODO Name: stores the result of a negotiation and reports it
void fn_8035AC84(Unk8035B548 *negotiation, s32 result, s32 socket, SOSockAddrIn *address) {
    negotiation->_44 = result;
    negotiation->_48 = socket;
    if (address != NULL) {
        memcpy(&negotiation->_4C, address, sizeof(negotiation->_4C));
    }
    if (result == 1 || result == 2) {
        negotiation->_10 = UNK_8035B548_3;
        negotiation->_3C(negotiation->_44, negotiation->_48, &negotiation->_4C, negotiation->_40);
        fn_8035B548(negotiation->_08);
    } else {
        sendReport(negotiation);
        negotiation->_10 = UNK_8035B548_5;
        negotiation->_2C = fn_80338FD8() + 1000;
        negotiation->_24 = 0;
        negotiation->_28 = 5;
    }
}

static inline u16 getPort(s32 socket) {
    SOSockAddrIn address;
    s32 length = sizeof(address);
    if (fn_80337F14(socket, &address, &length) == -1) {
        return 0;
    }
    return address.port;
}

// TODO Name: asks the servers to find the other side
void fn_8035AE78(Unk8035B548 *negotiation) {
    char data[NATNEG_MESSAGE_SIZE + sizeof(lbl_80610AF8)];
    Unk8035A5CC *message = (Unk8035A5CC *)data;
    s32 length;
    u32 address;
    u16 port;
    SOInAddr server;

    setHeader(message, UNK_8035A5CC_START, negotiation);
    message->_0D = negotiation->_0C;
    message->_0E = negotiation->_04 != -1;
    address = SONtoHl(fn_8035ABE8());
    ((u8 *)&message->_0F)[0] = address >> 24;
    ((u8 *)&message->_0F)[1] = address >> 16;
    ((u8 *)&message->_0F)[2] = address >> 8;
    ((u8 *)&message->_0F)[3] = address;
    ((u8 *)&message->_13)[0] = 0;
    ((u8 *)&message->_13)[1] = 0;
    strcpy(&data[NATNEG_MESSAGE_SIZE], lbl_80610AF8);
    length = NATNEG_MESSAGE_SIZE + strlen(lbl_80610AF8) + 1;
    if (message->_0E && !negotiation->_14[0]) {
        message->_0C = 0;
        server.addr = lbl_80640414;
        SOInetNtoA(server);
        sendMessage(negotiation->_04, lbl_80640414, SERVER_PORT, message, length);
    }
    if (!negotiation->_14[1]) {
        message->_0C = 1;
        server.addr = lbl_80640414;
        SOInetNtoA(server);
        sendMessage(negotiation->_00, lbl_80640414, SERVER_PORT, message, length);
    }
    port = SONtoHs(getPort(message->_0E ? negotiation->_04 : negotiation->_00));
    ((u8 *)&message->_13)[0] = port >> 8;
    ((u8 *)&message->_13)[1] = port;
    if (!negotiation->_14[2]) {
        message->_0C = 2;
        server.addr = lbl_80640418;
        SOInetNtoA(server);
        sendMessage(negotiation->_00, lbl_80640418, SERVER_PORT, message, length);
    }
    if (!negotiation->_14[3]) {
        message->_0C = 3;
        server.addr = lbl_8064041C;
        SOInetNtoA(server);
        sendMessage(negotiation->_00, lbl_8064041C, SERVER_PORT, message, length);
    }
    negotiation->_2C = fn_80338FD8() + 500;
    negotiation->_28 = 10;
}

// TODO Name: reads messages for 10 seconds, then gives the result to lbl_8064042C
BOOL fn_8035B128(s32 socket) {
    BOOL waiting = TRUE;

    if (socket != -1) {
        if (fn_80338FD8() - lbl_80640428 < ADDRESS_TIME_LIMIT) {
            waiting = fn_8035A8F0(socket, &lbl_80621418);
        } else {
            waiting = FALSE;
        }
        if (!waiting) {
            BOOL success = fn_8035A8F4(&lbl_80621418);
            lbl_8064042C(success, lbl_80621418);
            lbl_8063E778 = lbl_80621418._8C;
            lbl_80640424 = lbl_80621418._90;
            if (lbl_8063E770 != -1) {
                fn_80337BFC(lbl_8063E770);
            }
            lbl_8063E770 = -1;
            if (lbl_8063E774 != -1) {
                fn_80337BFC(lbl_8063E774);
            }
            lbl_8063E774 = -1;
        }
    }
    return waiting;
}

static inline u32 getAddress(const char *name) {
    SOHostEnt *host;
    u32 address = fn_80337F70(name);
    if (address == 0xFFFFFFFF) {
        host = fn_803380D8(name);
        if (host == NULL) {
            return 0;
        }
        address = *(u32 *)host->addrList[0];
    }
    return address;
}

// Returns the IP address of a server, or of the one to use in its place.
static inline u32 getServerAddress(const char *replacement, const char *name) {
    char text[64];
    const char *server = replacement;
    if (server == NULL) {
        snprintf(text, sizeof(text), "%s.%s", lbl_80610AF8, name);
        server = text;
    }
    return getAddress(server);
}

static inline BOOL findServers() {
    if (lbl_80640414 == 0) {
        lbl_80640414 = getServerAddress(lbl_80640438, "natneg1.gs.nintendowifi.net");
    }
    if (lbl_80640418 == 0) {
        lbl_80640418 = getServerAddress(lbl_80640434, "natneg2.gs.nintendowifi.net");
    }
    if (lbl_8064041C == 0) {
        lbl_8064041C = getServerAddress(lbl_80640430, "natneg3.gs.nintendowifi.net");
    }
    if (lbl_80640414 == 0 || lbl_80640418 == 0 || lbl_8064041C == 0) {
        return FALSE;
    }
    return TRUE;
}

static inline Unk8035B548 *addNegotiation() {
    Unk8035B548 negotiation;

    memset(&negotiation, 0, sizeof(negotiation));
    if (lbl_80640410 == NULL) {
        lbl_80640410 = fn_80335DB8(sizeof(negotiation), 4, NULL);
    }
    fn_80335F20(lbl_80640410, &negotiation);
    return (Unk8035B548 *)fn_80335EF0(lbl_80640410, fn_80335EE8(lbl_80640410) - 1);
}

static inline void removeNegotiation(Unk8035B548 *negotiation) {
    s32 i;

    for (i = 0; i < fn_80335EE8(lbl_80640410); i++) {
        if (negotiation == (Unk8035B548 *)fn_80335EF0(lbl_80640410, i)) {
            fn_803361C4(lbl_80640410, i);
            return;
        }
    }
}

// TODO Name: starts to look for a way to the other side with the same number
s32 fn_8035B22C(s32 socket,
                s32 cookie,
                u8 isChild,
                Unk8035B22CStateCallback stateCallback,
                Unk8035B22CCallback callback,
                void *param) {
    Unk8035B548 *negotiation;
    Unk8035B548 added;

    if (lbl_80640368 != 1) {
        return 2;
    }
    if (!findServers()) {
        return 3;
    }
    memset(&added, 0, sizeof(added));
    if (lbl_80640410 == NULL) {
        lbl_80640410 = fn_80335DB8(sizeof(added), 4, NULL);
    }
    fn_80335F20(lbl_80640410, &added);
    negotiation = (Unk8035B548 *)fn_80335EF0(lbl_80640410, fn_80335EE8(lbl_80640410) - 1);
    if (negotiation == NULL) {
        return 1;
    }
    negotiation->_04 = socket;
    negotiation->_0C = isChild;
    negotiation->_08 = cookie;
    negotiation->_38 = stateCallback;
    negotiation->_3C = callback;
    negotiation->_40 = param;
    negotiation->_00 = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    negotiation->_24 = 0;
    negotiation->_36 = FALSE;
    negotiation->_37 = FALSE;
    negotiation->_30 = 0;
    negotiation->_34 = 0;
    negotiation->_28 = 0;
    negotiation->_44 = 5;
    if (negotiation->_00 == -1) {
        removeNegotiation(negotiation);
        return 2;
    }
    fn_8035AE78(negotiation);
    return 0;
}

static inline Unk8035B548 *findNegotiation(s32 id) {
    if (lbl_80640410 == NULL) {
        return NULL;
    }
    for (s32 i = 0; i < fn_80335EE8(lbl_80640410); i++) {
        Unk8035B548 *negotiation = (Unk8035B548 *)fn_80335EF0(lbl_80640410, i);
        if (negotiation->_08 == id) {
            return negotiation;
        }
    }
    return NULL;
}

// TODO Name: ends the negotiation with a number
void fn_8035B548(s32 id) {
    Unk8035B548 *negotiation = findNegotiation(id);

    if (negotiation == NULL) {
        return;
    }
    if (negotiation->_00 != -1) {
        fn_80337BFC(negotiation->_00);
    }
    negotiation->_00 = -1;
    negotiation->_10 = UNK_8035B548_END;
}

// Sends a message of type 7 to the other side.
static inline void sendPing(Unk8035B548 *negotiation) {
    Unk8035A5CC message;
    SOInAddr address;

    setHeader(&message, UNK_8035A5CC_PING, negotiation);
    message.mAddress._0C = negotiation->_30;
    message.mAddress._10 = SOHtoNs(negotiation->_34);
    message.mAddress._12 = negotiation->_36;
    message.mAddress._13 = negotiation->_10 != UNK_8035B548_2;
    address.addr = negotiation->_30;
    SOInetNtoA(address);
    sendMessage(negotiation->_04 != -1 ? negotiation->_04 : negotiation->_00,
                negotiation->_30,
                negotiation->_34,
                &message,
                NATNEG_ADDRESS_SIZE);
    negotiation->_2C = fn_80338FD8() + 700;
    negotiation->_28 = 7;
    if (negotiation->_36) {
        negotiation->_37 = TRUE;
    }
}

// TODO Name: reads the messages of a negotiation, and sends again what has no answer
void fn_8035B5F4(Unk8035B548 *negotiation) {
    s32 addressLength = sizeof(SOSockAddrIn);
    SOSockAddrIn address;
    s32 length;

    if (lbl_80640420) {
        lbl_80640420 = fn_8035B128(lbl_8063E770);
        lbl_80640420 = fn_8035B128(lbl_8063E774);
    }
    if (negotiation == NULL) {
        return;
    }
    if (negotiation->_10 == UNK_8035B548_END) {
        removeNegotiation(negotiation);
        return;
    }
    if (negotiation->_00 != -1) {
        do {
            if (!fn_8033884C(negotiation->_00)) {
                break;
            }
            length = fn_80337E04(negotiation->_00, lbl_806214F0, sizeof(lbl_806214F0), 0, &address, &addressLength);
            if (length == -1) {
                fn_80337FA8(negotiation->_00);
                break;
            }
            fn_8035C33C(lbl_806214F0, length, &address);
            if (negotiation->_10 == UNK_8035B548_END) {
                break;
            }
        } while (negotiation->_00 != -1);
    }
    if (negotiation->_10 == UNK_8035B548_0 || negotiation->_10 == UNK_8035B548_2) {
        if (fn_80338FD8() > negotiation->_2C) {
            if (negotiation->_24 > negotiation->_28) {
                if (negotiation->_10 == UNK_8035B548_0) {
                    fn_8035AC84(negotiation, 2, -1, NULL);
                } else {
                    fn_8035AC84(negotiation, 3, -1, NULL);
                }
            } else {
                negotiation->_24++;
                if (negotiation->_10 == UNK_8035B548_0) {
                    fn_8035AE78(negotiation);
                } else {
                    sendPing(negotiation);
                }
            }
        }
    }
    if (negotiation->_10 == UNK_8035B548_3 && fn_80338FD8() > negotiation->_2C) {
        if (negotiation->_04 == -1) {
            SOSockAddrIn other;
            other.family = SO_PF_INET;
            other.port = SOHtoNs(negotiation->_34);
            other.addr.addr = negotiation->_30;
            fn_8035AC84(negotiation, 0, negotiation->_00, &other);
        }
    }
    if (negotiation->_10 == UNK_8035B548_1 && fn_80338FD8() > negotiation->_2C) {
        fn_8035AC84(negotiation, 1, -1, NULL);
    }
    if (negotiation->_10 == UNK_8035B548_5 && fn_80338FD8() > negotiation->_2C) {
        if (negotiation->_24 > negotiation->_28) {
            negotiation->_3C(negotiation->_44, negotiation->_48, &negotiation->_4C, negotiation->_40);
            if (negotiation->_04 == -1) {
                negotiation->_00 = -1;
            }
            fn_8035B548(negotiation->_08);
        } else {
            sendReport(negotiation);
            negotiation->_24++;
            negotiation->_2C = fn_80338FD8() + 1000;
        }
    }
}

// TODO Name: calls fn_8035B5F4 for each negotiation
void fn_8035BADC() {
    if (lbl_80640410 == NULL || fn_80335EE8(lbl_80640410) == 0) {
        fn_8035B5F4(NULL);
        return;
    }
    for (s32 i = fn_80335EE8(lbl_80640410) - 1; i >= 0; i--) {
        fn_8035B5F4((Unk8035B548 *)fn_80335EF0(lbl_80640410, i));
    }
}

static inline void answerConnect(Unk8035B548 *negotiation, SOSockAddrIn *address) {
    Unk8035A5CC answer;
    setHeader(&answer, UNK_8035A5CC_CONNECT_ANSWER, negotiation);
    answer._0D = negotiation->_0C;
    sendMessage(negotiation->_00, address->addr.addr, SONtoHs(address->port), &answer, NATNEG_MESSAGE_SIZE);
}

// TODO Name: handles a message with the address of the other side
void fn_8035BB50(Unk8035B548 *negotiation, Unk8035A5CC *message, SOSockAddrIn *address) {
    SOInAddr other;

    other.addr = message->mAddress._0C;
    SOInetNtoA(other);
    SONtoHs(message->mAddress._10);
    if (message->mAddress._13 == 0) {
        answerConnect(negotiation, address);
    }
    if (negotiation->_10 < UNK_8035B548_2) {
        if (message->mAddress._13 != 0) {
            s32 result = 4;
            if (message->mAddress._13 == 1) {
                result = 1;
            } else if (message->mAddress._13 == 2) {
                result = 2;
            }
            fn_8035AC84(negotiation, result, -1, NULL);
        } else {
            negotiation->_30 = message->mAddress._0C;
            negotiation->_34 = SONtoHs(message->mAddress._10);
            negotiation->_24 = 0;
            negotiation->_10 = UNK_8035B548_2;
            negotiation->_38(negotiation->_10, negotiation->_40);
            sendPing(negotiation);
        }
    }
}

// TODO Name: handles a message that comes from the other side
void fn_8035BD9C(Unk8035B548 *negotiation, Unk8035A5CC *message, SOSockAddrIn *address) {
    SOInAddr other;

    if (negotiation->_10 < UNK_8035B548_2) {
        return;
    }
    other.addr = address->addr.addr;
    SOInetNtoA(other);
    SONtoHs(address->port);
    negotiation->_30 = address->addr.addr;
    negotiation->_34 = SONtoHs(address->port);
    negotiation->_36 = TRUE;
    if (!message->mAddress._12) {
        sendPing(negotiation);
    } else if (negotiation->_10 == UNK_8035B548_2) {
        if (!negotiation->_37) {
            sendPing(negotiation);
        }
        negotiation->_10 = UNK_8035B548_3;
        negotiation->_2C = fn_80338FD8() + 5000;
        if (negotiation->_04 != -1) {
            fn_8035AC84(negotiation, 0, negotiation->_04, address);
        }
    } else if (!message->mAddress._13) {
        sendPing(negotiation);
    }
}

// TODO Name: handles the other messages of the servers
void fn_8035C138(Unk8035B548 *negotiation, Unk8035A5CC *message, SOSockAddrIn *address) {
    switch (message->_07) {
        case UNK_8035A5CC_START_ANSWER:
            if (message->_0C > 3) {
                return;
            }
            negotiation->_14[message->_0C] = TRUE;
            if (negotiation->_10 == UNK_8035B548_0 && negotiation->_14[1] && negotiation->_14[2] &&
                negotiation->_14[3] && (negotiation->_04 == -1 || negotiation->_14[0])) {
                negotiation->_10 = UNK_8035B548_1;
                negotiation->_2C = fn_80338FD8() + 60000;
                negotiation->_38(negotiation->_10, negotiation->_40);
            }
            break;
        case UNK_8035A5CC_ANSWER:
            message->_07 = UNK_8035A5CC_TEST_ANSWER;
            sendMessage(negotiation->_00, address->addr.addr, SONtoHs(address->port), message, NATNEG_MESSAGE_SIZE);
            break;
        case UNK_8035A5CC_REPORT_ANSWER:
            negotiation->_10 = UNK_8035B548_6;
            negotiation->_3C(negotiation->_44, negotiation->_48, &negotiation->_4C, negotiation->_40);
            if (negotiation->_04 == -1) {
                negotiation->_00 = -1;
            }
            fn_8035B548(negotiation->_08);
            break;
    }
}

static inline BOOL isNegotiationMessage(const char *message) {
    return memcmp(message, lbl_8063E768, 6) == 0;
}

// TODO Name: handles a message for a negotiation
void fn_8035C33C(char *message, s32 length, SOSockAddrIn *address) {
    Unk8035A5CC copy;
    Unk8035B548 *negotiation;
    u8 type;
    SOInAddr from;

    if (!isNegotiationMessage(message)) {
        return;
    }
    type = ((Unk8035A5CC *)message)->_07;
    from.addr = address->addr.addr;
    SOInetNtoA(from);
    SONtoHs(address->port);
    if (type == UNK_8035A5CC_CONNECT || type == UNK_8035A5CC_PING) {
        if (length < NATNEG_ADDRESS_SIZE) {
            return;
        }
        memcpy(&copy, message, NATNEG_ADDRESS_SIZE);
        negotiation = findNegotiation(SONtoHl(copy._08));
        if (negotiation == NULL) {
            return;
        }
        if (type == UNK_8035A5CC_CONNECT) {
            fn_8035BB50(negotiation, &copy, address);
        } else {
            fn_8035BD9C(negotiation, &copy, address);
        }
    } else {
        if (length < NATNEG_MESSAGE_SIZE) {
            return;
        }
        memcpy(&copy, message, NATNEG_MESSAGE_SIZE);
        negotiation = findNegotiation(SONtoHl(copy._08));
        if (negotiation != NULL) {
            fn_8035C138(negotiation, &copy, address);
        }
    }
}
