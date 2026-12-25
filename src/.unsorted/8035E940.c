#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOCAL_TIME_LIMIT 2000 // time in ms during which servers of the local network are searched

// 0 until fn_803394D4 ends. It stores 2 if bit 0 of the answer is set, else 3 if bit 1 is set, else 1. It also stores 1
// when it has no socket, or no answer 2000 ms after it sent its packet again.
extern s32 lbl_80640368;
extern Unk8035D660 *lbl_80640448;
extern char *lbl_80640450;        // host to connect to in place of "%s.ms%d.gs.nintendowifi.net"
extern Unk8035F028 *lbl_80640454; // list that fn_8035ED94 sorts

// TODO
u32 fn_8035E940(Unk8035E8B0 *browser) {
    return browser->_04C._6A4;
}

// Sign of a number, as 1, 0 or -1.
static inline s32 getSign(f32 value) {
    if (value > 0.0f) {
        return 1;
    }
    return value < 0.0f ? -1 : 0;
}

// TODO Name: compares two servers by the second key
s32 fn_8035E948(Unk8035D660 *server0, Unk8035D660 *server1) {
    const Unk8035ED94 *key = &lbl_80640454->_59C;
    s32 result;
    f64 difference;

    switch (key->_100) {
        case UNK_8035ED94_INTEGER:
            result = fn_8035D660(server0, key->_000, 0) - fn_8035D660(server1, key->_000, 0);
            break;
        case UNK_8035ED94_FLOAT:
            difference = fn_8035D784(server0, key->_000, 0.0) - fn_8035D784(server1, key->_000, 0.0);
            if (!lbl_80640454->_6A0) {
                difference = -difference;
            }
            return getSign(difference);
        case UNK_8035ED94_STRING:
            result = strcmp(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));
            break;
        case UNK_8035ED94_STRING_CASE_INSENSITIVE:
            result = strcmpi(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));
            break;
        default: return 0;
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_INTEGER
int fn_8035EAD8(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = fn_8035D660(server0, key->_000, 0) - fn_8035D660(server1, key->_000, 0);

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_FLOAT
int fn_8035EB74(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    f64 difference = fn_8035D784(server0, key->_000, 0.0) - fn_8035D784(server1, key->_000, 0.0);

    if (!((f32)difference > 0.0f) && !((f32)difference < 0.0f)) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        difference = -difference;
    }
    return getSign(difference);
}

// TODO Name: UNK_8035ED94_STRING
int fn_8035EC4C(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = strcmp(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_STRING_CASE_INSENSITIVE
int fn_8035ECF0(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = strcmpi(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: index of a server, -1 if it is not in the list
s32 fn_8035EF00(Unk8035F028 *list, const Unk8035D660 *server) {
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        if (server == *(Unk8035D660 **)fn_80335EF0(list->_004, i)) {
            return i;
        }
    }
    return -1;
}

// Adds a server to those that freeRemovedServers frees.
static inline void addRemovedServer(Unk8035F028 *list, Unk8035D660 *server) {
    if (list->_7D8 == NULL) {
        fn_8035D884(server, NULL);
    } else {
        fn_8035D884(server, list->_7D8);
    }
    list->_7D8 = server;
}

// TODO Name: removes a server
void fn_8035EF88(Unk8035F028 *list, s32 index) {
    Unk8035D660 *server = *(Unk8035D660 **)fn_80335EF0(list->_004, index);
    list->_488(list, UNK_8035F028_REMOVED, server, list->_494);
    fn_80336270(list->_004, index);
    addRemovedServer(list, server);
}

// TODO Name: number of servers
s32 fn_8035F020(Unk8035F028 *list) {
    return fn_80335EE8(list->_004);
}

// TODO
Unk8035D660 *fn_8035F028(Unk8035F028 *list, s32 index) {
    return *(Unk8035D660 **)fn_80335EF0(list->_004, index);
}

// Frees the servers that addRemovedServer kept.
static inline void freeRemovedServers(Unk8035F028 *list) {
    Unk8035D660 *server;
    Unk8035D660 *next;

    if (list->_7D8 == NULL) {
        return;
    }
    for (server = list->_7D8; server != NULL; server = next) {
        next = fn_8035D88C(server);
        fn_8035D4F8(&server);
    }
    list->_7D8 = NULL;
}

// TODO Name: removes and frees all servers
void fn_8035F050(Unk8035F028 *list) {
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        addRemovedServer(list, *(Unk8035D660 **)fn_80335EF0(list->_004, i));
    }
    fn_80336708(list->_004);
    freeRemovedServers(list);
}

// TODO Name: copy of a string that is shared by all that ask for it
const char *fn_8035F12C(Unk8035F028 *list, const char *string) {
    Unk8035F12C shared;
    Unk8035F12C *found;

    shared._0 = string;
    found = (Unk8035F12C *)fn_80336B1C(fn_8035D45C(list), &shared);
    if (found != NULL) {
        found->_4++;
        return found->_0;
    }
    shared._0 = fn_80338F04(string);
    shared._4 = 1;
    fn_803369D0(fn_8035D45C(list), &shared);
    return shared._0;
}

// TODO Name: gives back a string from fn_8035F12C
void fn_8035F1B4(Unk8035F028 *list, const char *string) {
    Unk8035F12C shared;
    Unk8035F12C *found;

    shared._0 = string;
    found = (Unk8035F12C *)fn_80336B1C(fn_8035D45C(list), &shared);
    if (found != NULL) {
        found->_4--;
        if (found->_4 == 0) {
            fn_80336A78(fn_8035D45C(list), &shared);
        }
    }
}

// TODO Name: length of a string with its last zero, -1 if the zero is not in the data
s32 fn_8035F214(const char *data, s32 length) {
    for (s32 i = 0; i < length; i++) {
        if (data[i] == '\0') {
            return i + 1;
        }
    }
    return -1;
}

// TODO Name: does nothing unless lbl_80640368 is 1 or noCheck is set
void fn_8035F24C(Unk8035F028 *list,
                 const char *arg1,
                 const char *arg2,
                 const char *arg3,
                 s32 arg4,
                 BOOL noCheck,
                 Unk8035F028Callback callback,
                 void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return;
    }
    list->_000 = UNK_8035F028_CLOSED;
    list->_004 = fn_80335DB8(sizeof(Unk8035D660 *), 100, NULL);
    list->_7D8 = NULL;
    fn_8035D45C(list);
    strcpy(list->_00C, arg1);
    strcpy(list->_030, arg2);
    strcpy(list->_054, arg3);
    list->_488 = callback;
    list->_48C = NULL;
    list->_494 = param;
    list->_6A4 = 0;
    list->_6B4 = -1;
    list->_07C = NULL;
    list->_080 = 0;
    list->_008 = NULL;
    list->_484 = -1;
    list->_480 = 0;
    list->_6A8 = 0;
    list->_6BC = arg4;
    strcpy(list->_498._000, "");
    strcpy(list->_59C._000, "");
    list->_6B0 = "";
    list->_7D4 = NULL;
    list->_7D0 = UNK_8035F028_NUMBER_FIRST;
    srand(fn_80338FD8());
    fn_80338FD0();
}

// TODO Name: connects to the server that gives the list; the name of the game gives the number in its host
Unk8035F028Result fn_8035F364(Unk8035F028 *list) {
    SOSockAddrIn address;
    char host[128];
    s32 number = hashText(list->_00C) % 20;
    if (lbl_80640450 != NULL) {
        strcpy(host, lbl_80640450);
    } else {
        sprintf(host, "%s.ms%d.gs.nintendowifi.net", list->_00C, number);
    }
    address.family = SO_PF_INET;
    address.port = SOHtoNs(28910);
    address.addr.addr = fn_80337F70(host);
    if (address.addr.addr == 0xFFFFFFFF) {
        SOHostEnt *hostEntry = fn_803380D8(host);
        if (hostEntry == NULL) {
            return UNK_8035F028_NO_HOST;
        }
        memcpy(&address.addr, hostEntry->addrList[0], sizeof(address.addr));
    }
    if (list->_6B4 == -1) {
        list->_6B4 = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, SO_IPPROTO_TCP);
        if (list->_6B4 == -1) {
            return UNK_8035F028_NO_SOCKET;
        }
    }
    if (fn_80337CDC(list->_6B4, &address, sizeof(address)) != 0) {
        fn_80337BFC(list->_6B4);
        list->_6B4 = -1;
        return UNK_8035F028_CONNECTION_FAILED;
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads what fn_8036190C or fn_803608C0 found: a server and its keys; returns the length of what was read
s32 fn_803605F0(Unk8035F028 *list, Unk8035D660 *server, const char *data, s32 length, BOOL indexed) {
    u32 address;
    u16 value;
    u16 port;
    s32 start = length;
    u8 flags = data[0];

    fn_8035E044(server, flags);
    data += 5;
    length -= 5;
    if (flags & UNK_803605F0_PORT) {
        data += 2;
        length -= 2;
    }
    if (flags & UNK_803605F0_PRIVATE_ADDRESS) {
        memcpy(&address, data, sizeof(address));
        data += 4;
        length -= 4;
    } else {
        address = 0;
    }
    if (flags & UNK_803605F0_PRIVATE_PORT) {
        memcpy(&port, data, sizeof(port));
        data += 2;
        length -= 2;
    } else {
        port = list->_6AC;
    }
    fn_8035E04C(server, address, port);
    if (flags & UNK_803605F0_ADDRESS_10) {
        memcpy(&address, data, sizeof(address));
        data += 4;
        length -= 4;
        fn_8035E058(server, address);
    }
    if (flags & UNK_803605F0_SOME_KEYS) {
        s32 count = fn_80335EE8(list->_008);
        for (s32 i = 0; i < count; i++) {
            const Unk8035F028Key *key = (const Unk8035F028Key *)fn_80335EF0(list->_008, i);
            switch (key->_4) {
                case 1:
                    fn_8035D594(server, key->_0, (u8)data[0]);
                    data++;
                    length--;
                    break;
                case 2:
                    memcpy(&value, data, sizeof(value));
                    fn_8035D594(server, key->_0, SONtoHs(value));
                    data += 2;
                    length -= 2;
                    break;
                case 0: {
                    s32 index;
                    if (indexed) {
                        index = (u8)data[0];
                        data++;
                        length--;
                    } else {
                        index = 0xFF;
                    }
                    if (index == 0xFF) {
                        fn_8035D538(server, key->_0, data);
                        s32 size = strlen(data) + 1;
                        data += size;
                        length -= size;
                    } else {
                        fn_8035D538(server, key->_0, list->_084[index]);
                    }
                    break;
                }
            }
        }
        fn_8035E060(server, fn_8035E068(server) | UNK_8035D660_SOME_KEYS);
    }
    if (flags & UNK_803605F0_ALL_KEYS) {
        while (data[0] != '\0' && length > 0) {
            const char *name = data;
            s32 size = strlen(data) + 1;
            data += size;
            length -= size;
            fn_8035D538(server, name, data);
            size = strlen(data) + 1;
            data += size;
            length -= size;
        }
        length--;
        fn_8035E060(server, fn_8035E068(server) | UNK_8035D660_ALL_KEYS);
    }
    u8 state = fn_8035E068(server);
    if (!(flags & (UNK_803605F0_SOME_KEYS | UNK_803605F0_ALL_KEYS)) && (state & UNK_8035D660_KEYS)) {
        fn_8035E060(server, state & ~UNK_8035D660_KEYS);
    }
    return start - length;
}

// Reads the public address and port of a server. Leaves them as they are if data is missing.
static inline void readAddress(Unk8035F028 *list, const char *data, s32 length, u32 *address, u16 *port) {
    if (length < 5) {
        return;
    }
    u8 flags = data[0];
    memcpy(address, data + 1, sizeof(*address));
    if (flags & UNK_803605F0_PORT) {
        if (length - 5 < 2) {
            return;
        }
        memcpy(port, data + 5, sizeof(*port));
    } else {
        *port = list->_6AC;
    }
}

// Adds a server to the list.
static inline void addServer(Unk8035F028 *list, Unk8035D660 *server) {
    fn_80335F20(list->_004, &server);
    list->_488(list, UNK_8035F028_ADDED, server, list->_494);
}

// TODO Name: reads a server of the list; returns the length of what was read, 0 if data is missing, -1 at the end of
// the list and -2 without memory
s32 fn_803608C0(Unk8035F028 *list, const char *data, s32 length) {
    u32 address;
    u16 port;

    if (length < 1) {
        return 0;
    }
    u8 flags = data[0];
    s32 size = 5;
    if (flags & UNK_803605F0_PRIVATE_ADDRESS) {
        size += 4;
    }
    if (flags & UNK_803605F0_ADDRESS_10) {
        size += 4;
    }
    if (flags & UNK_803605F0_PORT) {
        size += 2;
    }
    if (flags & UNK_803605F0_PRIVATE_PORT) {
        size += 2;
    }
    if (length < size) {
        return 0;
    }
    if ((flags & UNK_803605F0_SOME_KEYS) && !fn_803604B8(list, data + size, length - size)) {
        return 0;
    }
    if ((flags & UNK_803605F0_ALL_KEYS) && !fn_803603E0(data + size, length - size)) {
        return 0;
    }
    if (memcmp(data + 1, "\xFF\xFF\xFF\xFF", 4) == 0) {
        return -1;
    }
    readAddress(list, data, length, &address, &port);
    Unk8035D660 *server = fn_8035DF7C(list, address, port);
    if (fn_8035E070(server)) {
        return -2;
    }
    s32 read = fn_803605F0(list, server, data, length, TRUE);
    addServer(list, server);
    return read;
}

// Index of the server that has an address and a port, both in network order; -1 if there is none.
static inline s32 findServer(Unk8035F028 *list, u32 address, u16 port) {
    Unk8035D660 *server;
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        server = *(Unk8035D660 **)fn_80335EF0(list->_004, i);
        if (address == fn_8035D824(server) && port == fn_8035D834(server)) {
            return i;
        }
    }
    return -1;
}

// TODO Name: reads a server that was added or that changed
Unk8035F028Result fn_8036190C(Unk8035F028 *list, const char *data, s32 length) {
    u32 address;
    u16 port;
    Unk8035D660 *server;

    if (length < 5) {
        return UNK_8035F028_BAD_DATA;
    }
    readAddress(list, data, length, &address, &port);
    s32 index = findServer(list, address, port);
    if (index == -1) {
        server = fn_8035DF7C(list, address, port);
        if (fn_8035E070(server)) {
            return UNK_8035F028_OUT_OF_MEMORY;
        }
    } else {
        server = *(Unk8035D660 **)fn_80335EF0(list->_004, index);
    }
    if (fn_803605F0(list, server, data, length, FALSE) < 0) {
        return UNK_8035F028_BAD_DATA;
    }
    if (index == -1) {
        addServer(list, server);
    }
    list->_488(list, UNK_8035F028_UPDATED, server, list->_494);
    return UNK_8035F028_SUCCESS;
}

// TODO Name: sends data to a server through the server that gives the list. The address and the port are in network
// order.
Unk8035F028Result fn_803621E4(Unk8035F028 *list, u32 address, u16 port, const void *data, s32 size) {
    char message[9];
    u16 length;

    assert(list != NULL);
    assert(data != NULL);

    if (list->_000 == UNK_8035F028_CLOSED) {
        fn_8035F880(list, NULL, NULL, 2, 0);
    }
    if (list->_000 == UNK_8035F028_CLOSED) {
        return UNK_8035F028_CONNECTION_FAILED;
    }
    length = SOHtoNs(size + sizeof(message));
    memcpy(message, &length, sizeof(length));
    message[2] = 2;
    memcpy(message + 3, &address, sizeof(address));
    memcpy(message + 7, &port, sizeof(port));
    Unk8035F028Result result = fn_8035F4F0(list, message, sizeof(message));
    if (result != UNK_8035F028_SUCCESS) {
        return result;
    }
    if (fn_80337E60(list->_6B4, data, size, 0) < 0) {
        return UNK_8035F028_CONNECTION_FAILED;
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: sends a number to a server through the server that gives the list
Unk8035F028Result fn_803622E8(Unk8035F028 *list, u32 address, u16 port, u32 cookie) {
    u8 message[10];

    message[0] = 0xFD;
    message[1] = 0xFC;
    message[2] = 0x1E;
    message[3] = 0x66;
    message[4] = 0x6A;
    message[5] = 0xB2;
    cookie = SOHtoNl(cookie);
    memcpy(message + 6, &cookie, sizeof(cookie));
    return fn_803621E4(list, address, port, message, sizeof(message));
}

// TODO Name: UNK_8035F028_LOCAL, adds each server that answers
Unk8035F028Result fn_80362390(Unk8035F028 *list) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);
    char data[1500];

    while (fn_8033884C(list->_6B4)) {
        if (fn_80337E04(list->_6B4, data, sizeof(data) - 1, 0, &address, &addressLength) == -1) {
            continue;
        }
        if (findServer(list, address.addr.addr, address.port) == -1) {
            Unk8035D660 *server = fn_8035DF7C(list, address.addr.addr, address.port);
            if (fn_8035E070(server)) {
                return UNK_8035F028_OUT_OF_MEMORY;
            }
            fn_8035E044(server, UNK_803605F0_1 | UNK_803605F0_PORT);
            addServer(list, server);
        }
    }
    if (fn_80338FD8() - list->_6B8 > LOCAL_TIME_LIMIT) {
        fn_80337BFC(list->_6B4);
        list->_6B4 = -1;
        list->_000 = UNK_8035F028_CLOSED;
        list->_488(list, UNK_8035F028_END, lbl_80640448, list->_494);
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads what came for the list
Unk8035F028Result fn_80362518(Unk8035F028 *list) {
    freeRemovedServers(list);
    switch (list->_000) {
        case UNK_8035F028_OPEN:
        case UNK_8035F028_LIST:  return fn_80361F0C(list);
        case UNK_8035F028_LOCAL: return fn_80362390(list);
        default:                 return UNK_8035F028_SUCCESS;
    }
}
