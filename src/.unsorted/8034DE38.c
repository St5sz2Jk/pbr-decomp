#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOCAL_ADDRESS 0x7F000001 // 127.0.0.1
#define MASTER_SERVER_PORT 27900
#define OWN_ADDRESS_COUNT 5
#define ALL_KEYS 0xFF        // in place of a number of keys
#define ANSWER_HEADER_SIZE 5 // bytes at the start of each packet of an answer
#define LAST_PART 7
#define HEADER_SIZE 7    // bytes at the start of each message that comes
#define NEEDS_CHECK 0x80 // bit of _110: a number is asked back before a question is answered

Unk8034E5C0 lbl_8044B608 = {-1};
Unk8034E5C0 *lbl_8063E5A8 = &lbl_8044B608; // server for the functions that get none
u32 lbl_80620C90[OWN_ADDRESS_COUNT] = {0}; // own IP addresses
char lbl_80620CA8[64] = {0};               // host in place of "%s.master.gs.nintendowifi.net". No code writes it
s32 lbl_80640378 = 0;                      // number of addresses in lbl_80620C90
extern const char *lbl_8044BB78[254];      // names of the keys
char lbl_80620CE8[256] = {0};
char lbl_80620DE8[256] = {0}; // for a function that the linker stripped
char lbl_80620EE8[256] = {0}; // the same

// TODO Name: starts to report a server on a socket that is already open
Unk8034DE38Result fn_8034DE38(Unk8034E5C0 **result,
                              s32 socket,
                              s32 port,
                              const char *gameName,
                              const char *key,
                              BOOL reported,
                              BOOL arg6,
                              Unk8034DE38KeyCallback keyCallback,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback1,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback2,
                              Unk8034DE38KeyListCallback keyListCallback,
                              Unk8034DE38CountCallback countCallback,
                              Unk8034DE38ErrorCallback errorCallback,
                              void *param) {
    char host[64];
    Unk8034E5C0 *server;
    SOHostEnt *entry;
    BOOL found;
    s32 i;

    if (result == NULL) {
        server = &lbl_8044B608;
    } else {
        server = (Unk8034E5C0 *)fn_80339314(sizeof(*server));
        *result = server;
    }
    srand(fn_80338FD8());
    strcpy(server->_004, gameName);
    strcpy(server->_044, key);
    server->_0C0 = port;
    server->_0AC = 0;
    server->_0B0 = 0;
    server->_000 = socket;
    server->_0B8 = 1;
    server->_10C = param;
    server->_088 = keyCallback;
    server->_08C = indexedKeyCallback1;
    server->_090 = indexedKeyCallback2;
    server->_094 = keyListCallback;
    server->_098 = countCallback;
    server->_09C = errorCallback;
    server->_0A0 = NULL;
    server->_0A4 = NULL;
    server->_0D4 = NULL;
    server->_0BC = reported;
    server->_0C4 = FALSE;
    server->_0C8 = arg6;
    server->_104 = 0;
    server->_108 = 0;
    server->_0A8 = NULL;
    server->_0B4 = FALSE;
    server->_110 = 0;
    for (i = 0; i < (s32)ARRAY_LENGTH(server->_084); i++) {
        server->_084[i] = rand() % 255;
    }
    for (i = 0; i < (s32)ARRAY_LENGTH(server->_0D8); i++) {
        server->_0D8[i] = -1;
    }
    server->_100 = 0;
    memset(server->_114, 0, sizeof(server->_114));
    entry = fn_803388DC();
    if (entry != NULL) {
        for (lbl_80640378 = 0; lbl_80640378 < OWN_ADDRESS_COUNT; lbl_80640378++) {
            if (entry->addrList[lbl_80640378] == NULL) {
                break;
            }
            memcpy(&lbl_80620C90[lbl_80640378], entry->addrList[lbl_80640378], sizeof(lbl_80620C90[0]));
        }
    }
    if (reported) {
        BOOL hasHost = lbl_80620CA8[0];
        if (!hasHost) {
            sprintf(host, "%s.master.gs.nintendowifi.net", gameName);
        }
        found = fn_8034E84C(hasHost ? lbl_80620CA8 : host, MASTER_SERVER_PORT, &server->_0CC, NULL);
        if (found == TRUE) {
            SOInetNtoA(server->_0CC.addr); // the text is not used
        }
    } else {
        found = TRUE;
    }
    return found ? UNK_8034DE38_SUCCESS : UNK_8034DE38_NO_HOST;
}

// TODO Name: opens a socket on the first free port of a range of 100
Unk8034DE38Result fn_8034E0A8(s32 *socket, const char *ownAddress, s32 *port) {
    s32 newSocket;
    s32 endPort;
    s32 result = 0;
    s32 newPort = *port;
    SOSockAddrIn address;

    fn_80338FD0();
    newSocket = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    if (newSocket == -1) {
        return UNK_8034DE38_NO_SOCKET;
    }
    endPort = newPort + 100;
    for (; newPort < endPort; newPort++) {
        fn_8034E84C(ownAddress, newPort, &address, NULL);
        if (address.addr.addr == SOHtoNl(LOCAL_ADDRESS)) {
            address.addr.addr = 0;
        }
        result = fn_80337C64(newSocket, &address, sizeof(address));
        if (result == 0) {
            break;
        }
    }
    if (result != 0) {
        return UNK_8034DE38_SOCKET_ERROR;
    }
    if (newPort == 0) {
        s32 length = sizeof(address);
        if (fn_80337F14(newSocket, &address, &length) != 0) {
            return UNK_8034DE38_SOCKET_ERROR;
        }
        newPort = SONtoHs(address.port);
    }
    *socket = newSocket;
    *port = newPort;
    return UNK_8034DE38_SUCCESS;
}

// TODO Name: starts to report a server on a new socket
Unk8034DE38Result fn_8034E1CC(Unk8034E5C0 **result,
                              const char *ownAddress,
                              s32 port,
                              const char *gameName,
                              const char *key,
                              BOOL reported,
                              BOOL arg6,
                              Unk8034DE38KeyCallback keyCallback,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback1,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback2,
                              Unk8034DE38KeyListCallback keyListCallback,
                              Unk8034DE38CountCallback countCallback,
                              Unk8034DE38ErrorCallback errorCallback,
                              void *param) {
    s32 socket;
    Unk8034DE38Result error = fn_8034E0A8(&socket, ownAddress, &port);
    if (error != UNK_8034DE38_SUCCESS) {
        fn_80338FD4();
        return error;
    }
    error = fn_8034DE38(result,
                        socket,
                        port,
                        gameName,
                        key,
                        reported,
                        arg6,
                        keyCallback,
                        indexedKeyCallback1,
                        indexedKeyCallback2,
                        keyListCallback,
                        countCallback,
                        errorCallback,
                        param);
    if (result == NULL) {
        result = &lbl_8063E5A8;
    }
    (*result)->_0C4 = TRUE;
    return error;
}

// TODO Name: sets the function at 0xA0
void fn_8034E2A4(Unk8034E5C0 *server, Unk8034E2A4Callback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A0 = callback;
}

// TODO Name: sets the function at 0xA4
void fn_8034E2B8(Unk8034E5C0 *server, Unk8034E2B8Callback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A4 = callback;
}

// TODO Name: sets the function at 0xA8
void fn_8034E2CC(Unk8034E5C0 *server, Unk8034E2CCCallback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A8 = callback;
}

// TODO Name: reports to the master server, reads the socket and frees the old elements at 0x114
void fn_8034E2E0(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (server->_0BC) {
        fn_8034E4AC(server);
    }
    fn_8034E3F8(server);

    s32 i = 0;
    u32 now = fn_80338FD8();
    for (; i < 40; i++) {
        if (server->_114[i]._0.addr.addr != 0 && now - server->_114[i]._C > 4000) {
            server->_114[i]._0.addr.addr = 0;
        }
    }
}

// TODO Name: gives each message of the socket to fn_8034F81C
void fn_8034E3F8(Unk8034E5C0 *server) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);

    assert(server != NULL);
    assert(server->_000 != -1);
    assert(server->_088 != NULL);
    assert(server->_08C != NULL);
    assert(server->_090 != NULL);
    assert(server->_098 != NULL);

    if (!server->_0C4) {
        return;
    }
    while (fn_8033884C(server->_000)) {
        s32 length = fn_80337E04(server->_000, lbl_80620CE8, sizeof(lbl_80620CE8) - 1, 0, &address, &addressLength);
        if (length != -1) {
            lbl_80620CE8[length] = '\0';
            fn_8034F81C(server, lbl_80620CE8, length, &address);
        }
    }
}

// TODO Name: reports to the master server when it is time to
void fn_8034E4AC(Unk8034E5C0 *server) {
    u32 now = fn_80338FD8();

    if (server->_000 == -1) {
        return;
    }
    if (server->_0B8 > 0 && now - server->_0AC > 10000) {
        if (server->_0B8 >= 4) {
            server->_0B8 = 0;
            server->_09C(5, "No challenge value was received from the master server.", server->_10C);
            return;
        }
        fn_8035008C(server, UNK_8035008C_START);
        server->_0B8++;
    } else if (server->_0B4 && now - server->_0AC > 10000) {
        fn_8035008C(server, UNK_8035008C_CHANGE);
    } else if (now - server->_0AC > 60000 || server->_0AC == 0 || now < server->_0AC) {
        fn_8035008C(server, UNK_8035008C_AGAIN);
    }
    if (fn_80338FD8() - server->_0B0 > 20000) {
        fn_80350018(server);
    }
}

// TODO Name: reports a change, 10 seconds after the last report at the earliest
void fn_8034E5C0(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (!server->_0BC) {
        return;
    }
    if (fn_80338FD8() - server->_0AC < 10000) {
        server->_0B4 = TRUE;
        return;
    }
    fn_8035008C(server, UNK_8035008C_CHANGE);
    server->_0B4 = FALSE;
}

// TODO Name: makes a last report, and closes the socket if it is its own
void fn_8034E634(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (server->_0BC) {
        fn_8035008C(server, UNK_8035008C_END);
    }
    if (server->_000 != -1 && server->_0C4) {
        fn_80337BFC(server->_000);
    }
    server->_000 = -1;
    server->_0AC = 0;
    if (server->_0C4) {
        fn_80338FD4();
    }
    if (server != &lbl_8044B608) {
        fn_80339338(server);
    }
}

// TODO Name: adds the number of a key to a list
BOOL fn_8034E6D4(Unk8034E6D4 *keys, s32 key) {
    if (keys->mLength >= 254) {
        return FALSE;
    }
    if (key < 1 || key > 254) {
        return FALSE;
    }
    keys->mData[keys->mLength++] = key;
    return TRUE;
}

// Adds a text to a message, cut if it is too long.
static inline BOOL addText(Unk8034E714 *message, const char *text) {
    s32 length = strlen(text) + 1;
    if (length > (s32)(sizeof(message->mData) - message->mLength)) {
        length = sizeof(message->mData) - message->mLength;
    }
    if (length <= 0) {
        return FALSE;
    }
    memcpy(message->mData + message->mLength, text, length);
    message->mLength += length;
    message->mData[message->mLength - 1] = '\0';
    return TRUE;
}

// TODO Name: adds a number to a message, as text
BOOL fn_8034E714(Unk8034E714 *message, s32 value) {
    char text[20];
    sprintf(text, "%d", value);
    return addText(message, text);
}

// TODO Name: adds a text to a message
BOOL fn_8034E7B4(Unk8034E714 *message, const char *text) {
    return addText(message, text);
}

// TODO Name: makes an address from an IP address or the name of a host
BOOL fn_8034E84C(const char *host, s32 port, SOSockAddrIn *address, SOHostEnt **hostEntry) {
    SOHostEnt *entry = NULL;

    address->family = SO_PF_INET;
    address->port = SOHtoNs(port);
    if (host == NULL) {
        address->addr.addr = 0;
    } else {
        address->addr.addr = fn_80337F70(host);
    }
    if (address->addr.addr == 0xFFFFFFFF && strcmp(host, "255.255.255.255") != 0) {
        entry = fn_803380D8(host);
        if (entry == NULL) {
            return FALSE;
        }
        address->addr.addr = ((const SOInAddr *)entry->addrList[0])->addr;
    }
    if (hostEntry != NULL) {
        *hostEntry = entry;
    }
    return TRUE;
}

// Returns the character of 6 bits in the alphabet A-Z, a-z, 0-9, + and /.
static inline u8 encode(u8 value) {
    if (value < 26) {
        return value + 'A';
    }
    if (value < 52) {
        return value - 26 + 'a';
    }
    if (value < 62) {
        return value - 52 + '0';
    }
    if (value == 62) {
        return '+';
    }
    if (value == 63) {
        return '/';
    }
    return 0;
}

// TODO Name: writes data in base 64. Zeros complete the last three bytes, and no '=' marks them
void fn_8034E930(const u8 *data, s32 length, char *text) {
    s32 i = 0;
    s32 j;
    u8 in[3];
    u8 out[4];
    while (i < length) {
        for (j = 0; j < 3; j++, i++) {
            if (i < length) {
                in[j] = *data++;
            } else {
                in[j] = 0;
            }
        }
        out[0] = in[0] >> 2;
        out[1] = ((in[0] & 0x03) << 4) + (in[1] >> 4);
        out[2] = ((in[1] & 0x0F) << 2) + (in[2] >> 6);
        out[3] = in[2] & 0x3F;
        for (j = 0; j < 4; j++) {
            *text++ = encode(out[j]);
        }
    }
    *text = '\0';
}

// TODO Name: encodes data in place with a key. fn_8034F81C calls it with _044 of the server, before fn_8034E930.
void fn_8034EAC8(const u8 *key, s32 keyLength, u8 *data, s32 length) {
    u8 idx;
    u8 swapIdx;
    u8 value;
    u8 sumIdx;
    s16 i;
    u8 state[256];

    for (i = 0; i < 256; i++) {
        state[i] = i;
    }
    idx = 0;
    swapIdx = 0;
    for (i = 0; i < 256; i++) {
        swapIdx = (swapIdx + state[i] + key[idx]) % 256;
        idx = (idx + 1) % keyLength;
        value = state[i];
        state[i] = state[swapIdx];
        state[swapIdx] = value;
    }
    idx = 0;
    swapIdx = 0;
    for (i = 0; i < length; i++) {
        idx = (idx + data[i] + 1) % 256;
        swapIdx = (state[idx] + swapIdx) % 256;
        value = state[idx];
        state[idx] = state[swapIdx];
        state[swapIdx] = value;
        sumIdx = (state[idx] + state[swapIdx]) % 256;
        data[i] ^= state[sumIdx];
    }
}

// TODO Name: adds the values of keys to a message
void fn_8034EEB4(Unk8034E5C0 *server, Unk8034E714 *message, Unk8034EEB4Type type, s32 count, const u8 *keys) {
    Unk8034E6D4 list;
    s32 elementCount;
    s32 length;
    s32 i;
    s32 j;

    list.mLength = 0;
    if (count == 0) {
        return;
    }
    if (type == UNK_8034EEB4_INDEXED_1 || type == UNK_8034EEB4_INDEXED_2) {
        if (sizeof(message->mData) - message->mLength < sizeof(u16)) {
            return;
        }
        elementCount = server->_098(type, server->_10C);
        u16 value = SOHtoNs(elementCount);
        memcpy(message->mData + message->mLength, &value, sizeof(value));
        message->mLength += sizeof(value);
    } else {
        elementCount = 1;
    }
    if (count == ALL_KEYS) {
        server->_094(type, &list, server->_10C);
        for (i = 0; i < list.mLength; i++) {
            const char *name = lbl_8044BB78[list.mData[i]];
            if (name == NULL) {
                name = "unknown";
            }
            addText(message, name);
            if (type == UNK_8034EEB4_SERVER) {
                length = message->mLength;
                server->_088(list.mData[i], message, server->_10C);
                if (length == message->mLength) {
                    addText(message, "");
                }
            }
        }
        if ((s32)sizeof(message->mData) - message->mLength < 1) {
            return;
        }
        message->mData[message->mLength++] = '\0';
        keys = list.mData;
        count = list.mLength;
        if (type == UNK_8034EEB4_SERVER) {
            return;
        }
    }
    for (j = 0; j < elementCount; j++) {
        for (i = 0; i < count; i++) {
            length = message->mLength;
            if (type == UNK_8034EEB4_SERVER) {
                server->_088(keys[i], message, server->_10C);
            } else if (type == UNK_8034EEB4_INDEXED_1) {
                server->_08C(keys[i], j, message, server->_10C);
            } else if (type == UNK_8034EEB4_INDEXED_2) {
                server->_090(keys[i], j, message, server->_10C);
            }
            if (length == message->mLength) {
                addText(message, "");
            }
        }
    }
}

// TODO Name: writes a part of a split answer. Returns whether to send it, and state->_000 is 3 after the last one
BOOL fn_8034F1C8(Unk8034E5C0 *server, Unk8034E714 *message, Unk8034F1C8 *state) {
    if (state->_000 < UNK_8034EEB4_SERVER || state->_000 >= UNK_8034EEB4_COUNT) {
        return FALSE;
    }
    if ((s32)(sizeof(message->mData) - message->mLength) < 32) {
        return FALSE;
    }
    addText(message, "splitnum");
    s32 position = message->mLength++;
    message->mData[position] = state->_004++;
    while (state->_000 < UNK_8034EEB4_COUNT) {
        if (state->_014.mLength == 0) {
            server->_094(state->_000, &state->_014, server->_10C);
        }
        if (state->_00C == 0 && state->_000 != UNK_8034EEB4_SERVER) {
            state->_00C = server->_098(state->_000, server->_10C);
        }
        if ((s32)(sizeof(message->mData) - message->mLength) < 100) {
            return TRUE;
        }
        message->mData[message->mLength++] = state->_000;
        while (state->_008 < state->_014.mLength) {
            u8 key = state->_014.mData[state->_008];
            const char *name = lbl_8044BB78[key];
            if (!addText(message, name)) {
                return TRUE;
            }
            if (state->_000 == UNK_8034EEB4_SERVER) {
                server->_088(key, message, server->_10C);
                if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                    return TRUE;
                }
            } else {
                if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                    return TRUE;
                }
                message->mData[message->mLength++] = state->_010;
                while (state->_010 < state->_00C) {
                    if (state->_000 == UNK_8034EEB4_INDEXED_1) {
                        server->_08C(key, state->_010, message, server->_10C);
                    } else if (state->_000 == UNK_8034EEB4_INDEXED_2) {
                        server->_090(key, state->_010, message, server->_10C);
                    }
                    if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                        return TRUE;
                    }
                    state->_010++;
                }
                if ((s32)(sizeof(message->mData) - message->mLength) > 0) {
                    message->mData[message->mLength++] = '\0';
                }
            }
            state->_010 = 0;
            state->_008++;
        }
        if ((s32)(sizeof(message->mData) - message->mLength) > 0) {
            message->mData[message->mLength++] = '\0';
        }
        state->_008 = 0;
        state->_000 = (Unk8034EEB4Type)(state->_000 + 1);
        state->_00C = 0;
        state->_010 = 0;
        state->_014.mLength = 0;
    }
    message->mData[position] |= 0x80;
    return TRUE;
}

// TODO Name: sends the values of the keys that a packet asks for
void fn_8034F518(Unk8034E5C0 *server, Unk8034E714 *message, const u8 *data, s32 length, const SOSockAddrIn *address) {
    u8 count0;
    u8 count1;
    u8 count2;
    u8 flags = 0;
    const u8 *keys0 = NULL;
    const u8 *keys1 = NULL;
    const u8 *keys2 = NULL;

    if (length < 3) {
        return;
    }
    count0 = *data++;
    length--;
    if (count0 != 0 && count0 != ALL_KEYS) {
        keys0 = data;
        data += count0;
        length -= count0;
    }
    if (length < 2) {
        return;
    }
    count1 = *data++;
    length--;
    if (count1 != 0 && count1 != ALL_KEYS) {
        keys1 = data;
        data += count1;
        length -= count1;
    }
    if (length < 1) {
        return;
    }
    count2 = *data++;
    length--;
    if (count2 != 0 && count2 != ALL_KEYS) {
        keys2 = data;
        data += count2;
        length -= count2;
    }
    if (length < 0) {
        return;
    }
    if (length > 0) {
        flags = *data;
    }
    if ((flags & UNK_8034F518_SPLIT) == UNK_8034F518_SPLIT) {
        Unk8034F1C8 state;
        state._004 = 0;
        state._000 = UNK_8034EEB4_SERVER;
        state._008 = 0;
        state._00C = 0;
        state._010 = 0;
        state._014.mLength = 0;
        while (fn_8034F1C8(server, message, &state) == TRUE) {
            fn_80337E94(server->_000, message->mData, message->mLength, 0, address, sizeof(*address));
            message->mLength = ANSWER_HEADER_SIZE;
            if (state._004 > LAST_PART) {
                break;
            }
        }
    } else {
        fn_8034EEB4(server, message, UNK_8034EEB4_SERVER, count0, keys0);
        fn_8034EEB4(server, message, UNK_8034EEB4_INDEXED_1, count1, keys1);
        fn_8034EEB4(server, message, UNK_8034EEB4_INDEXED_2, count2, keys2);
        fn_80337E94(server->_000, message->mData, message->mLength, 0, address, sizeof(*address));
    }
}

// TODO Name: gives the data of a message to the function at 0xA0 or 0xA4
void fn_8034F6D8(Unk8034E5C0 *server, char *data, s32 length) {
    u8 start[6] = {0xFD, 0xFC, 0x1E, 0x66, 0x6A, 0xB2}; // the bytes of lbl_8063E768
    BOOL found = TRUE;
    s32 cookie;

    if (length >= (s32)(sizeof(start) + sizeof(cookie))) {
        for (s32 i = 0; i < (s32)ARRAY_LENGTH(start); i++) {
            if (start[i] != (u8)data[i]) {
                found = FALSE;
                break;
            }
        }
    } else {
        found = FALSE;
    }
    if (found) {
        memcpy(&cookie, data + sizeof(start), sizeof(cookie));
        if (server->_0A0 != NULL) {
            server->_0A0(SONtoHl(cookie), server->_10C);
        }
    } else if (server->_0A4 != NULL) {
        server->_0A4(data, length, server->_10C);
    }
}

// Starts the check of an address: sends a random number that has to come back with the next question.
static inline BOOL startCheck(Unk8034E5C0 *server, Unk8034E714 *message, const SOSockAddrIn *address) {
    s32 i = 0;
    u32 now = fn_80338FD8();

    if (!(server->_110 & NEEDS_CHECK)) {
        fn_8034E714(message, 0);
        return TRUE;
    }
    for (; i < (s32)ARRAY_LENGTH(server->_114); i++) {
        if (server->_114[i]._0.addr.addr == 0) {
            server->_114[i]._0 = *address;
            server->_114[i]._8 = SOHtoNl(rand() << 16 | rand());
            server->_114[i]._C = now;
            fn_8034E714(message, server->_114[i]._8);
            return TRUE;
        }
    }
    return FALSE;
}

// Checks the number of startCheck.
static inline BOOL endCheck(Unk8034E5C0 *server, u32 number, const SOSockAddrIn *address) {
    s32 i;

    for (i = 0; i < (s32)ARRAY_LENGTH(server->_114); i++) {
        if (address->addr.addr == server->_114[i]._0.addr.addr && address->port == server->_114[i]._0.port) {
            if (number == server->_114[i]._8) {
                server->_114[i]._0.addr.addr = 0;
                server->_114[i]._0.port = 0;
                return TRUE;
            }
            SOInAddr ip;
            ip.addr = address->addr.addr;
            SOInetNtoA(ip);
            return FALSE;
        }
    }
    return FALSE;
}

// Returns whether a number was received before, and keeps it.
static inline BOOL isKnown(Unk8034E5C0 *server, s32 number) {
    s32 i;

    for (i = 0; i < (s32)ARRAY_LENGTH(server->_0D8); i++) {
        if (number == server->_0D8[i]) {
            return TRUE;
        }
    }
    server->_100 = (server->_100 + 1) % (s32)ARRAY_LENGTH(server->_0D8);
    server->_0D8[server->_100] = number;
    return FALSE;
}

// Reads the own public address, and reports it when it changed.
static inline void readOwnAddress(Unk8034E5C0 *server, const char *text) {
    u32 ip;
    u32 number;
    u16 port;

    sscanf(text, "%08X%04X", &ip, &number);
    port = number;
    ip = SOHtoNl(ip);
    if (ip != 0 && port != 0) {
        if (server->_104 != ip || server->_108 != port) {
            server->_104 = ip;
            server->_108 = port;
            server->_0A8(ip, port, server->_10C);
        }
    }
}

// Tells whether the last character of a message is 0.
static inline BOOL isEnded(const char *text, s32 length) {
    return text[length - 1] == '\0';
}

// TODO Name: handles a message
void fn_8034F81C(Unk8034E5C0 *server, char *data, s32 length, const SOSockAddrIn *address) {
    Unk8034E714 message;
    char type;
    char *id;
    char *position;
    s32 i;

    message.mLength = 0;
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (data[0] == ';') {
        if (server->_0D4 != NULL) {
            server->_0D4(data, length, address);
        }
        return;
    }
    if (length < HEADER_SIZE) {
        return;
    }
    if ((u8)data[0] != 0xFE || (u8)data[1] != 0xFD) {
        return;
    }
    if (server->_0B8 > 0) {
        server->_0B8 = 0;
    }
    type = data[2];
    id = &data[3];
    position = &data[HEADER_SIZE];
    length -= HEADER_SIZE;
    message.mData[0] = type;
    memcpy(&message.mData[1], id, 4);
    message.mLength = 5;
    switch (type) {
        case 9:
            if (!startCheck(server, &message, address)) {
                return;
            }
            break;
        case 0:
            if ((server->_110 & NEEDS_CHECK) == NEEDS_CHECK) {
                if (length < 4) {
                    return;
                }
                u32 number = SONtoHl(*(u32 *)position);
                position += 4;
                length -= 4;
                if (!endCheck(server, number, address)) {
                    return;
                }
            }
            fn_8034F518(server, &message, (const u8 *)position, length, address);
            return;
        case 1: {
            char text[65];
            u32 flags;
            for (i = 0; i < 4; i++) {
                if (id[i] != (char)server->_084[i]) {
                    return;
                }
            }
            if (length >= 15) {
                sscanf(position + length - 15, "%02x", &flags);
                server->_110 = flags;
                if (server->_0A8 != NULL) {
                    readOwnAddress(server, position + length - 13);
                }
            }
            if (length >= 1 && length <= (s32)sizeof(text) && isEnded(position, length)) {
                strcpy(text, position);
                fn_8034EAC8((const u8 *)server->_044, strlen(server->_044), (u8 *)text, length - 1);
                fn_8034E930((const u8 *)text, length - 1, message.mData + message.mLength);
                message.mLength += strlen(message.mData + message.mLength) + 1;
            }
            break;
        }
        case 2:
            if (length > 32) {
                length = 32;
            }
            message.mData[0] = 5;
            memcpy(message.mData + message.mLength, position, length);
            message.mLength += length;
            break;
        case 4:
            if (server->_0B8 == -1) {
                return;
            }
            for (i = 0; i < 4; i++) {
                if (id[i] != (char)server->_084[i]) {
                    return;
                }
            }
            if (length < 2) {
                return;
            }
            server->_0B8 = -1;
            server->_09C(position[0], &position[1], server->_10C);
            return;
        case 6:
            for (i = 0; i < 4; i++) {
                if (id[i] != (char)server->_084[i]) {
                    return;
                }
            }
            if (length < 4) {
                return;
            }
            message.mData[0] = 7;
            memcpy(message.mData + message.mLength, position, 4);
            message.mLength += 4;
            memcpy(&i, position, 4);
            if (!isKnown(server, i)) {
                fn_8034F6D8(server, position + 4, length - 4);
            }
            break;
        case 8:  return;
        default: return;
    }
    fn_80337E94(server->_000, message.mData, message.mLength, 0, address, sizeof(*address));
}

// TODO Name: sends a message of type 8 to the master server
void fn_80350018(Unk8034E5C0 *server) {
    Unk8034E714 message;

    message.mLength = 0;
    message.mData[0] = 8;
    memcpy(&message.mData[1], server->_084, sizeof(server->_084));
    message.mLength = 1 + sizeof(server->_084);
    fn_80337E94(server->_000, message.mData, message.mLength, 0, &server->_0CC, sizeof(server->_0CC));
    server->_0B0 = fn_80338FD8();
}

// TODO Name: reports the server to the master server
void fn_8035008C(Unk8034E5C0 *server, Unk8035008CType type) {
    Unk8034E714 message;
    Unk8034E714 full;
    s32 i;

    message.mLength = 0;
    message.mData[0] = 3;
    memcpy(&message.mData[1], server->_084, sizeof(server->_084));
    message.mLength = 1 + sizeof(server->_084);
    for (i = 0; i < lbl_80640378; i++) {
        char text[20];
        SOInAddr address;
        sprintf(text, "localip%d", i);
        addText(&message, text);
        address.addr = lbl_80620C90[i];
        addText(&message, SOInetNtoA(address));
    }
    addText(&message, "localport");
    fn_8034E714(&message, server->_0C0);
    addText(&message, "natneg");
    addText(&message, server->_0C8 ? "1" : "0");
    if (type != UNK_8035008C_AGAIN) {
        addText(&message, "statechanged");
        fn_8034E714(&message, type);
    }
    addText(&message, "gamename");
    addText(&message, server->_004);
    if (server->_0A8 != NULL) {
        addText(&message, "publicip");
        fn_8034E714(&message, server->_104);
        addText(&message, "publicport");
        fn_8034E714(&message, server->_108);
    }
    if (type != UNK_8035008C_END) {
        memcpy(full.mData, message.mData, message.mLength);
        full.mLength = message.mLength;
        fn_8034EEB4(server, &full, UNK_8034EEB4_SERVER, ALL_KEYS, NULL);
        fn_8034EEB4(server, &full, UNK_8034EEB4_INDEXED_1, ALL_KEYS, NULL);
        fn_8034EEB4(server, &full, UNK_8034EEB4_INDEXED_2, ALL_KEYS, NULL);
        if ((s32)(sizeof(full.mData) - full.mLength) < 1) {
            // The players and teams do not fit.
            full.mLength = message.mLength;
            fn_8034EEB4(server, &full, UNK_8034EEB4_SERVER, ALL_KEYS, NULL);
            fn_8034EEB4(server, &full, UNK_8034EEB4_INDEXED_1, 0, NULL);
            fn_8034EEB4(server, &full, UNK_8034EEB4_INDEXED_2, 0, NULL);
        }
        memcpy(message.mData, full.mData, full.mLength);
        message.mLength = full.mLength;
    } else if ((s32)(sizeof(message.mData) - message.mLength) >= 1) {
        message.mData[message.mLength++] = '\0';
    }
    fn_80337E94(server->_000, message.mData, message.mLength, 0, &server->_0CC, sizeof(server->_0CC));
    server->_0AC = fn_80338FD8();
    server->_0B0 = server->_0AC;
    if (type != UNK_8035008C_AGAIN) {
        server->_0B4 = FALSE;
    }
}
