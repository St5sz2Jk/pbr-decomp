#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RECEIVED_SIZE 0x1000  // most data that is kept
#define LOCAL_TIME_LIMIT 2000 // time in ms during which servers of the local network are searched

// 0 until fn_803394D4 ends. It stores 2 if bit 0 of the answer is set, else 3 if bit 1 is set, else 1. It also stores 1
// when it has no socket, or no answer 2000 ms after it sent its packet again.
extern s32 lbl_80640368;
extern Unk8035D660 *lbl_80640448;
char *lbl_8063E7CC = "Query Error: "; // start of the text of an error

char *lbl_80640450 = NULL;        // host to connect to in place of "%s.ms%d.gs.nintendowifi.net"
Unk8035F028 *lbl_80640454 = NULL; // list that fn_8035ED94 sorts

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

// TODO Name: sorts the servers by a key; the key before it orders those that are equal
void fn_8035ED94(Unk8035F028 *list, BOOL ascending, Unk8035ED94 key) {
    Unk80336430CompareCallback compare;

    switch (key._100) {
        case UNK_8035ED94_INTEGER:                 compare = fn_8035EAD8; break;
        case UNK_8035ED94_FLOAT:                   compare = fn_8035EB74; break;
        case UNK_8035ED94_STRING:                  compare = fn_8035EC4C; break;
        case UNK_8035ED94_STRING_CASE_INSENSITIVE: compare = fn_8035ECF0; break;
        default:                                   compare = fn_8035ECF0; break;
    }
    if (strlen(list->_59C._000) == 0) {
        list->_59C = key;
    } else if (strcmp(key._000, list->_498._000) != 0) {
        list->_59C = list->_498;
    }
    list->_498 = key;
    list->_6A0 = ascending;
    lbl_80640454 = list;
    fn_80336418(list->_004, compare);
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

// Tells that the connection is lost, and why if the server sent a text.
static inline void handleDisconnection(Unk8035F028 *list) {
    if (list->_080 > 0 && list->_080 > strlen(lbl_8063E7CC) &&
        strncmp(list->_07C, lbl_8063E7CC, strlen(lbl_8063E7CC)) == 0) {
        list->_6B0 = list->_07C + strlen(lbl_8063E7CC);
        list->_488(list, UNK_8035F028_ERROR, lbl_80640448, list->_494);
    }
    list->_488(list, UNK_8035F028_DISCONNECTED, lbl_80640448, list->_494);
    fn_80360044(list);
}

// TODO Name: sends data to the server that gives the list. Connects again if that fails.
Unk8035F028Result fn_8035F4F0(Unk8035F028 *list, const char *data, s32 length) {
    Unk8035F028Result result;
    s32 sent;
    s32 tries;

    assert(list != NULL);
    assert(data != NULL);
    for (tries = 1; tries >= 0;) {
        tries--;
        sent = fn_80337E60(list->_6B4, data, length, 0);
        if (sent > 0 || tries < 0) {
            break;
        }
        fn_80360044(list);
        result = fn_8035F880(list, NULL, NULL, 2, 0);
        if (result != UNK_8035F028_SUCCESS) {
            handleDisconnection(list);
            return result;
        }
    }
    if (sent <= 0) {
        return UNK_8035F028_CONNECTION_FAILED;
    }
    return UNK_8035F028_SUCCESS;
}

// Fills 0x74 of the list. A bit of each character depends on those before it.
static inline void setRandomCharacters(Unk8035F028 *list) {
    s32 i;
    s32 odd;

    list->_074[0] = rand() % 93 + 33;
    odd = 0;
    for (i = 1; i < 8; i++) {
        odd ^= (list->_074[0] & 1) ^ ((i ^ list->_074[i - 1]) & 1) ^ (list->_074[0] < 79) ^
               (list->_074[i - 1] < list->_074[0]);
        list->_074[i] = rand() % 93 + 33;
        if ((odd && (list->_074[i] & 1) == 0) || (!odd && (list->_074[i] & 1) == 1)) {
            list->_074[i]++;
        }
    }
}

static inline void appendData(char **end, s32 *length, const void *data, s32 size) {
    memcpy(*end, data, size);
    *length += size;
    *end += size;
}

static inline void appendString(char **end, s32 *length, const char *string) {
    if (string == NULL) {
        string = "";
    }
    appendData(end, length, string, strlen(string) + 1);
}

static inline void appendInteger(char **end, s32 *length, u32 value) {
    u32 number = SOHtoNl(value);
    appendData(end, length, &number, sizeof(number));
}

static inline u32 swap(u32 value) {
    u32 result = (value << 24);
    result |= ((value << 8) & 0xFF0000);
    result |= ((value >> 8) & 0xFF00);
    result |= (value >> 24);
    return result;
}

// Little-endian
static inline void appendSwappedInteger(char **end, s32 *length, u32 value) {
    u32 swapped;
    swapped = swap(SOHtoNl(value));
    appendData(end, length, &swapped, sizeof(swapped));
}

static inline void appendAddress(char **end, s32 *length, u32 address) {
    appendData(end, length, &address, sizeof(address));
}

// TODO Name: connects to the server that gives the list and asks for it
Unk8035F028Result fn_8035F880(Unk8035F028 *list, const char *keys, const char *filter, s32 options, s32 limit) {
    char message[767];
    u32 number;
    s32 length;
    char *end;
    u16 messageLength;
    Unk8035F028Result result;

    if (keys == NULL) {
        keys = "";
    }
    if (filter == NULL) {
        filter = "";
    }
    if (strlen(keys) > 256) {
        return UNK_8035F028_TOO_LONG;
    }
    if (strlen(filter) > 256) {
        return UNK_8035F028_TOO_LONG;
    }
    result = fn_8035F364(list);
    if (result != UNK_8035F028_SUCCESS) {
        return result;
    }
    list->_7C8 = options;
    setRandomCharacters(list);
    message[2] = 0;
    message[3] = 1;
    message[4] = 3;
    number = swap(SOHtoNl(list->_6BC));
    memcpy(&message[5], &number, sizeof(number));
    length = 9;
    end = &message[9];
    appendString(&end, &length, list->_00C);
    appendString(&end, &length, list->_030);
    appendData(&end, &length, list->_074, sizeof(list->_074));
    appendString(&end, &length, filter);
    appendString(&end, &length, keys);
    appendInteger(&end, &length, options);
    if (list->_7C8 & 8) {
        appendAddress(&end, &length, list->_6A8);
    }
    if (list->_7C8 & 0x80) {
        appendSwappedInteger(&end, &length, limit);
    }
    messageLength = SOHtoNs(length);
    memcpy(message, &messageLength, sizeof(messageLength));
    if (fn_80337E60(list->_6B4, message, length, 0) <= 0) {
        fn_80360044(list);
        return UNK_8035F028_CONNECTION_FAILED;
    }
    list->_000 = UNK_8035F028_LIST;
    list->_7CC = 0;
    if (list->_07C == NULL) {
        list->_07C = (char *)fn_80339314(RECEIVED_SIZE);
        if (list->_07C == NULL) {
            return UNK_8035F028_OUT_OF_MEMORY;
        }
        list->_080 = 0;
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: searches the servers of the local network, on a range of ports
Unk8035F028Result fn_8035FD80(Unk8035F028 *list, u16 firstPort, u16 lastPort, Unk8035CC1CKind kind) {
    int p;
    SOSockAddrIn to;
    u8 query[8] = {0xFE, 0xFD, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00};
    SOSockAddrIn own;

    if (list->_000 != UNK_8035F028_CLOSED) {
        fn_80360044(list);
    }
    list->_6B4 = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    if (list->_6B4 == -1) {
        return UNK_8035F028_NO_SOCKET;
    }
    to.family = SO_PF_INET;
    to.addr.addr = 0xFFFFFFFF;
    if (list->_7D4 != NULL) {
        own.family = SO_PF_INET;
        own.addr.addr = fn_80337F70(list->_7D4);
        own.port = 0;
        if (fn_80337C64(list->_6B4, &own, sizeof(own)) != 0) {
            return UNK_8035F028_NO_SOCKET;
        }
    }
    if (lastPort - firstPort > 500) {
        lastPort = firstPort + 500;
    }
    p = firstPort;
    while ((u16)p <= lastPort) {
        to.port = SOHtoNs(p);
        if (kind == 1) {
            fn_80337E94(list->_6B4, query, sizeof(query), 0, &to, sizeof(to));
        } else {
            fn_80337E94(list->_6B4, "\\echo\\test", sizeof("\\echo\\test") - 1, 0, &to, sizeof(to));
        }
        p = (u16)(p + 1);
    }
    list->_000 = UNK_8035F028_LOCAL;
    list->_6B8 = fn_80338FD8();
    return UNK_8035F028_SUCCESS;
}

static inline void freeKeys(Unk8035F028 *list) {
    s32 i;

    if (list->_008 != NULL) {
        for (i = 0; i < fn_80335EE8(list->_008); i++) {
            fn_8035F1B4(list, ((const Unk8035F028Key *)fn_80335EF0(list->_008, i))->_0);
        }
        fn_80335E54(list->_008);
        list->_008 = NULL;
    }
}

static inline void freeValues(Unk8035F028 *list) {
    s32 i;

    for (i = 0; i < list->_480; i++) {
        fn_8035F1B4(list, list->_084[i]);
    }
    list->_480 = 0;
}

// TODO Name: closes the connection
void fn_80360044(Unk8035F028 *list) {
    if (list->_07C != NULL) {
        fn_80339338(list->_07C);
    }
    list->_07C = NULL;
    list->_080 = 0;
    if (list->_6B4 != -1) {
        fn_80337BFC(list->_6B4);
    }
    list->_6B4 = -1;
    list->_000 = UNK_8035F028_CLOSED;
    freeKeys(list);
    list->_484 = -1;
    freeValues(list);
}

// TODO Name: closes the connection and frees the servers
void fn_803601B0(Unk8035F028 *list) {
    fn_80360044(list);
    fn_8035F050(list);
    fn_8035D4B4(list);
    if (list->_004 != NULL) {
        fn_80335E54(list->_004);
    }
    list->_004 = NULL;
}

// TODO Name: whether the data holds all of UNK_803605F0_ALL_KEYS
BOOL fn_803603E0(const char *data, s32 length) {
    s32 size;

    while (length > 0 && *data != '\0') {
        size = fn_8035F214(data, length);
        if (size < 0) {
            return FALSE;
        }
        data += size;
        length -= size;
        size = fn_8035F214(data, length);
        if (size < 0) {
            return FALSE;
        }
        data += size;
        length -= size;
    }
    if (length == 0) {
        return FALSE;
    }
    return *data == '\0';
}

// TODO Name: whether the data holds all of UNK_803605F0_SOME_KEYS
BOOL fn_803604B8(Unk8035F028 *list, const char *data, s32 length) {
    s32 count = fn_80335EE8(list->_008);
    s32 i;
    s32 size;
    s32 index;

    for (i = 0; i < count; i++) {
        switch (((const Unk8035F028Key *)fn_80335EF0(list->_008, i))->_4) {
            case 1:
                data++;
                length--;
                break;
            case 2:
                data += 2;
                length -= 2;
                break;
            case 0:
                if (length < 1) {
                    return FALSE;
                }
                index = (u8)*data;
                data++;
                length--;
                if (index == 0xFF) {
                    size = fn_8035F214(data, length);
                    if (size == -1) {
                        return FALSE;
                    }
                    data += size;
                    length -= size;
                }
                break;
            default: return FALSE;
        }
        if (length < 0) {
            return FALSE;
        }
    }
    return TRUE;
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

// Mixes the data of the server with 0x54 and 0x74 of the list, and sets up the decryption.
static inline void setUpCipher(Unk8035F028 *list, const char *data, s32 length) {
    s32 i;
    s32 size = strlen(list->_054);
    const char *name = list->_054;

    for (i = 0; i < length; i++) {
        list->_074[(i * name[i % size]) % 8] ^= (char)(list->_074[i % 8] ^ data[i]);
    }
    fn_8035C59C(&list->_6C0, (const u8 *)list->_074, sizeof(list->_074));
}

// TODO Name: reads the parts of the list. Stops where data is missing, and goes on there at the next call.
Unk8035F028Result fn_80360A7C(Unk8035F028 *list) {
    int size;
    s32 start;
    s32 count;
    const char *data = list->_07C;
    s32 length = list->_080;
    Unk8035F028Key key;

    switch (list->_7CC) {
        case 0:
            if (length < 1) {
                break;
            }
            size = ((u8)data[0] ^ 0xEC) + 2;
            if (length < size) {
                break;
            }
            count = (u8)data[size - 1] ^ 0xEA;
            start = size;
            size += count;
            if (length < size) {
                break;
            }
            setUpCipher(list, data + start, count);
            list->_7CC = 1;
            memcpy(&list->_7D0, data + 1, sizeof(list->_7D0));
            list->_7D0 = SONtoHs(list->_7D0);
            data += size;
            length -= size;
            fn_8035C848(&list->_6C0, (u8 *)data, length);
        case 1:
            if (length < 6) {
                break;
            }
            memcpy(&list->_6A4, data, sizeof(list->_6A4));
            list->_488(list, UNK_8035F028_OWN_ADDRESS, lbl_80640448, list->_494);
            memcpy(&list->_6AC, data + 4, sizeof(list->_6AC));
            if (list->_6AC == 0xFFFF) {
                if (fn_8035F214(data + 6, length - 6) == -1) {
                    break;
                }
                list->_6B0 = data + 6;
                list->_488(list, UNK_8035F028_ERROR, lbl_80640448, list->_494);
                if (list->_07C == NULL) {
                    break;
                }
            }
            data += 6;
            length -= 6;
            if ((list->_7C8 & 2) || list->_6AC == 0xFFFF) {
                list->_7CC = 5;
                list->_000 = UNK_8035F028_OPEN;
                break;
            }
            list->_7CC = 2;
            list->_484 = -1;
        case 2:
            if (list->_484 == -1) {
                if (length < 1) {
                    break;
                }
                list->_484 = (u8)data[0];
                list->_008 = fn_80335DB8(sizeof(Unk8035F028Key), list->_484, NULL);
                if (list->_008 == NULL) {
                    return UNK_8035F028_OUT_OF_MEMORY;
                }
                data++;
                length--;
            }
            while (list->_484 > fn_80335EE8(list->_008)) {
                if (length < 2) {
                    break;
                }
                size = fn_8035F214(data + 1, length - 1);
                if (size == -1) {
                    break;
                }
                key._4 = (u8)data[0];
                key._0 = fn_8035F12C(list, data + 1);
                fn_80335F20(list->_008, &key);
                data += size + 1;
                length -= size + 1;
            }
            if (list->_484 > fn_80335EE8(list->_008)) {
                break;
            }
            list->_7CC = 3;
            list->_484 = -1;
        case 3:
            if (list->_484 == -1) {
                if (length < 1) {
                    break;
                }
                list->_484 = (u8)data[0];
                data++;
                length--;
                list->_480 = 0;
            }
            while (list->_484 > list->_480) {
                size = fn_8035F214(data, length);
                if (size == -1) {
                    break;
                }
                list->_084[list->_480++] = fn_8035F12C(list, data);
                data += size;
                length -= size;
            }
            if (list->_484 > list->_480) {
                break;
            }
            list->_7CC = 4;
        case 4:
            if (length < 5) {
                break;
            }
            do {
                size = fn_803608C0(list, data, length);
                if (size == -2) {
                    return UNK_8035F028_OUT_OF_MEMORY;
                }
                if (size == -1) {
                    list->_7CC = 5;
                    list->_000 = UNK_8035F028_OPEN;
                    length -= 5;
                    data += 5;
                    list->_488(list, UNK_8035F028_END, lbl_80640448, list->_494);
                    break;
                }
                data += size;
                length -= size;
                if (list->_07C == NULL) {
                    size = 0;
                }
            } while (size != 0);
            break;
    }
    if (list->_07C == NULL) {
        return UNK_8035F028_SUCCESS;
    }
    if (length != 0) {
        memmove(list->_07C, data, length);
    }
    list->_080 = length;
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads the names of the keys
Unk8035F028Result fn_803613A0(Unk8035F028 *list, const char *data, s32 length) {
    s32 i;
    s32 count;
    s32 size;
    Unk8035F028Key key;

    count = (u8)data[0];
    data++;
    length--;
    if (list->_008 != NULL) {
        freeKeys(list);
    }
    list->_008 = fn_80335DB8(sizeof(Unk8035F028Key), count, NULL);
    if (list->_008 == NULL) {
        return UNK_8035F028_OUT_OF_MEMORY;
    }
    for (i = 0; i < count; i++) {
        if (length < 2) {
            return UNK_8035F028_BAD_DATA;
        }
        size = fn_8035F214(data + 1, length - 1);
        if (size == -1) {
            return UNK_8035F028_BAD_DATA;
        }
        key._4 = (u8)data[0];
        key._0 = fn_8035F12C(list, data + 1);
        fn_80335F20(list->_008, &key);
        data += size + 1;
        length -= size + 1;
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads where players are
Unk8035F028Result fn_80361578(Unk8035F028 *list, const char *data, s32 length) {
    u32 address;
    s32 count;
    u16 port;
    u8 isLast;
    const char *name;
    s64 time;
    s32 size;
    s32 i;

    if (length < 2) {
        return UNK_8035F028_BAD_DATA;
    }
    isLast = data[0];
    count = (u8)data[1];
    data += 2;
    length -= 2;
    for (i = 0; i < count; i++) {
        name = data;
        size = fn_8035F214(data, length);
        if (size == -1) {
            return UNK_8035F028_BAD_DATA;
        }
        length -= size;
        data += size;
        if (length < 11) {
            return UNK_8035F028_BAD_DATA;
        }
        memcpy(&address, data, sizeof(address));
        memcpy(&port, data + 4, sizeof(port));
        // BUG: This sets the upper half of the time, but the next line reads the lower half.
        memcpy(&time, data + 6, 4);
        time = SONtoHl(time);
        data += 10;
        length -= 10;
        size = fn_8035F214(data, length);
        if (size == -1) {
            return UNK_8035F028_BAD_DATA;
        }
        list->_490(list, name, address, port, time, data, list->_494);
        data += size;
        length -= size;
    }
    if (isLast) {
        list->_490(list, NULL, 0, 0, 0, NULL, list->_494);
    }
    return UNK_8035F028_SUCCESS;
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

// TODO Name: reads a time and up to 16 strings for a server
Unk8035F028Result fn_8036173C(Unk8035F028 *list, const char *data, s32 length) {
    s32 index;
    s32 i;
    s32 size;
    s32 count;
    u32 address;
    u16 port;
    s64 time;
    const char *strings[16];
    Unk8035D660 *server;

    if (length < 11) {
        return UNK_8035F028_BAD_DATA;
    }
    memcpy(&address, data, sizeof(address));
    memcpy(&port, data + 4, sizeof(port));
    index = findServer(list, address, port);
    if (index == -1) {
        return UNK_8035F028_SUCCESS;
    }
    server = *(Unk8035D660 **)fn_80335EF0(list->_004, index);
    // BUG: See fn_80361578.
    memcpy(&time, data + 6, 4);
    time = SONtoHl(time);
    count = (u8)data[10];
    length -= 11;
    data += 11;
    for (i = 0; i < count && i < (s32)ARRAY_LENGTH(strings); i++) {
        if (length < 1) {
            break;
        }
        size = fn_8035F214(data, length);
        if (size == -1) {
            return UNK_8035F028_BAD_DATA;
        }
        strings[i] = data;
        data += size;
        length -= size;
    }
    if (list->_48C == NULL) {
        return UNK_8035F028_SUCCESS;
    }
    list->_48C(list, server, time, i, strings, list->_494);
    return UNK_8035F028_SUCCESS;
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

// Reads the address of a server to remove.
static inline Unk8035F028Result readRemovedServer(Unk8035F028 *list, const char *data, s32 length) {
    u32 address;
    u16 port;
    s32 index;

    if (length < 6) {
        return UNK_8035F028_BAD_DATA;
    }
    memcpy(&address, data, sizeof(address));
    memcpy(&port, data + 4, sizeof(port));
    index = findServer(list, address, port);
    if (index == -1) {
        return UNK_8035F028_SUCCESS;
    }
    fn_8035EF88(list, index);
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads the messages that come after the list
Unk8035F028Result fn_80361ABC(Unk8035F028 *list) {
    Unk8035F028Result result = UNK_8035F028_SUCCESS;
    u16 size;

    while (list->_080 >= 3) {
        memcpy(&size, list->_07C, sizeof(size));
        size = SONtoHs(size);
        if (size > RECEIVED_SIZE) {
            result = UNK_8035F028_BAD_DATA;
            break;
        }
        if (list->_080 < size) {
            return UNK_8035F028_SUCCESS;
        }
        switch (list->_07C[2]) {
            case 1: result = fn_803613A0(list, list->_07C + 3, size - 3); break;
            case 2: result = fn_8036190C(list, list->_07C + 3, size - 3); break;
            case 3: // to be sent back
                if (fn_80337E60(list->_6B4, list->_07C, size, 0) <= 0) {
                    return UNK_8035F028_CONNECTION_FAILED;
                }
                break;
            case 4: result = readRemovedServer(list, list->_07C + 3, size - 3); break;
            case 5: result = fn_8036173C(list, list->_07C + 3, size - 3); break;
            case 6: result = fn_80361578(list, list->_07C + 3, size - 3); break;
        }
        list->_080 -= size;
        if (list->_080 != 0 && list->_07C != NULL) {
            memmove(list->_07C, list->_07C + size, list->_080);
        }
        if (result != UNK_8035F028_SUCCESS) {
            break;
        }
    }
    if (result != UNK_8035F028_SUCCESS) {
        handleDisconnection(list);
    }
    return result;
}

// TODO Name: receives and reads data from the server that gives the list
Unk8035F028Result fn_80361F0C(Unk8035F028 *list) {
    Unk8035F028Result result;
    s32 start;
    s32 received;

    if (!fn_8033884C(list->_6B4)) {
        return UNK_8035F028_SUCCESS;
    }
    start = list->_080;
    received = fn_80337DD0(list->_6B4, list->_07C + start, RECEIVED_SIZE - start, 0);
    if (received == -1 || received == 0) {
        handleDisconnection(list);
        return UNK_8035F028_CONNECTION_FAILED;
    }
    result = UNK_8035F028_SUCCESS;
    list->_080 += received;
    if (list->_000 == UNK_8035F028_OPEN || list->_7CC > 0) {
        fn_8035C848(&list->_6C0, (u8 *)list->_07C + start, list->_080 - start);
    }
    if (list->_000 == UNK_8035F028_LIST) {
        result = fn_80360A7C(list);
    }
    if (result != UNK_8035F028_SUCCESS) {
        return result;
    }
    if (list->_000 == UNK_8035F028_OPEN && list->_080 > 0) {
        return fn_80361ABC(list);
    }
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
