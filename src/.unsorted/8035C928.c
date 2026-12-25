#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdlib.h>
#include <string.h>

#define ANSWER_TIME_LIMIT 2500 // time in ms that a server has to send its keys

extern const char *lbl_8044BB78[254]; // names of the keys
// 0 until fn_803394D4 ends. It stores 2 if bit 0 of the answer is set, else 3 if bit 1 is set, else 1. It also stores 1
// when it has no socket, or no answer 2000 ms after it sent its packet again.
extern s32 lbl_80640368;

// TODO Name: takes a server out of a linked list; returns whether it was there
BOOL fn_8035C928(Unk8035C928 *servers, Unk8035D660 *server) {
    Unk8035D660 *current;
    Unk8035D660 *previous;

    assert(servers != NULL);
    assert(server != NULL);

    for (current = servers->mFirst, previous = NULL; current != NULL; current = current->_24) {
        if (current == server) {
            if (previous != NULL) {
                previous->_24 = current->_24;
            }
            if (servers->mFirst == current) {
                servers->mFirst = current->_24;
            }
            if (servers->mLast == current) {
                servers->mLast = previous;
            }
            servers->mCount--;
            return TRUE;
        }
        previous = current;
    }
    return FALSE;
}

// Writes the request for UNK_8035CC1C_BINARY; returns its length.
static inline s32 writeBinaryRequest(Unk8035CC1C *query, Unk8035D660 *server, u8 *data) {
    s32 length = 0;

    if (server->_14 & UNK_8035D660_NUMBER_FIRST) {
        data[length++] = 0xFE;
        data[length++] = 0xFD;
        data[length++] = 9;
        memcpy(data + length, &server->_1C, sizeof(server->_1C));
        length += sizeof(server->_1C);
        return length;
    }
    u32 number = SOHtoNl(server->_20);
    data[length++] = 0xFE;
    data[length++] = 0xFD;
    data[length++] = 0;
    memcpy(data + length, &server->_1C, sizeof(server->_1C));
    length += sizeof(server->_1C);
    if (number != 0) {
        memcpy(data + length, &number, sizeof(number));
        length += sizeof(number);
    }
    if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
        data[length++] = query->_40;
        for (s32 i = 0; i < query->_40; i++) {
            data[length++] = query->_2C[i];
        }
        data[length++] = 0;
        data[length++] = 0;
        return length;
    }
    data[length++] = 0xFF;
    data[length++] = 0xFF;
    data[length++] = 0xFF;
    data[length++] = 1;
    return length;
}

// Adds a server at the end of a linked list.
static inline void appendServer(Unk8035C928 *servers, Unk8035D660 *server) {
    if (servers->mLast != NULL) {
        servers->mLast->_24 = server;
    }
    servers->mLast = server;
    server->_24 = NULL;
    if (servers->mFirst == NULL) {
        servers->mFirst = server;
    }
    servers->mCount++;
}

// TODO Name: asks a server for its keys and adds it to the servers that were asked
void fn_8035C99C(Unk8035CC1C *query, Unk8035D660 *server) {
    SOSockAddrIn address;
    u8 data[256];
    s32 length;
    BOOL sent = FALSE;

    address.family = SO_PF_INET;
    server->_1C = fn_80338FD8();
    if (!(server->_14 & UNK_8035D660_ASK_NOTHING)) {
        if (query->_00 == UNK_8035CC1C_BINARY) {
            length = writeBinaryRequest(query, server, data);
        } else if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
            memcpy(data, "\\basic\\\\info\\", 13);
            length = 13;
        } else {
            memcpy(data, "\\status\\", 8);
            length = 8;
        }
        if (server->_00 == query->_28 && (server->_15 & UNK_803605F0_PRIVATE_ADDRESS)) {
            address.addr.addr = server->_08;
            address.port = server->_0C;
        } else {
            address.addr.addr = server->_00;
            address.port = server->_04;
        }
        fn_80337E94(query->_20, data, length, 0, &address, sizeof(address));
        sent = TRUE;
    }
    if (sent) {
        appendServer(&query->_08, server);
    } else {
        server->_1C = 0;
    }
}

// Empties a linked list without freeing its servers.
static inline void emptyServers(Unk8035C928 *servers) {
    servers->mLast = NULL;
    servers->mFirst = NULL;
    servers->mCount = 0;
}

// TODO Name: does nothing unless lbl_80640368 is 1 or noCheck is set
void fn_8035CC1C(
    Unk8035CC1C *query, s32 limit, Unk8035CC1CKind kind, BOOL noCheck, Unk8035CC1CCallback callback, void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return;
    }
    fn_80338FD0();
    query->_00 = kind;
    query->_04 = limit;
    query->_40 = 0;
    query->_44 = callback;
    query->_48 = param;
    query->_28 = 0;
    query->_20 = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO
void fn_8035CCBC(Unk8035CC1C *query, u32 ownAddress) {
    query->_28 = ownAddress;
}

// TODO Name: forgets all servers
void fn_8035CCC4(Unk8035CC1C *query) {
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO Name: closes the socket and forgets all servers
void fn_8035CCE4(Unk8035CC1C *query) {
    fn_80337BFC(query->_20);
    query->_20 = -1;
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO Name: asks a server for its keys now, or later if too many servers were asked
void fn_8035CD38(Unk8035CC1C *query, Unk8035D660 *server, BOOL first, Unk8035CD38Type type, BOOL numberFirst) {
    server->_14 &= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    server->_28 = 0;
    server->_20 = 0;
    if (type == UNK_8035CD38_NOTHING) {
        return;
    }
    if (type == UNK_8035CD38_SOME_KEYS) {
        server->_14 |= UNK_8035D660_ASK_SOME_KEYS;
    } else if (type == UNK_8035CD38_ALL_KEYS) {
        server->_14 |= UNK_8035D660_ASK_ALL_KEYS;
    } else if (type == UNK_8035CD38_NOTHING) {
        server->_14 |= UNK_8035D660_ASK_NOTHING;
    } else {
        return;
    }
    if (numberFirst && (type == UNK_8035CD38_SOME_KEYS || type == UNK_8035CD38_ALL_KEYS)) {
        server->_14 |= UNK_8035D660_NUMBER_FIRST;
    }
    if (query->_08.mCount < query->_04) {
        fn_8035C99C(query, server);
        return;
    }
    if (first) {
        server->_24 = query->_14.mFirst;
        query->_14.mFirst = server;
        if (query->_14.mLast == NULL) {
            query->_14.mLast = server;
        }
        query->_14.mCount++;
    } else {
        appendServer(&query->_14, server);
    }
}

// Calls the function of a query for a server that answered.
static inline void endQuery(Unk8035CC1C *query, Unk8035D660 *server) {
    server->_14 &= (u8)~UNK_8035D660_ASK;
    server->_1C = fn_80338FD8() - server->_1C;
    fn_8035C928(&query->_08, server);
    query->_44(query, UNK_8035CC1C_ANSWER, server, query->_48);
}

// TODO Name: reads the answer of a server for UNK_8035CC1C_BINARY
void fn_8035CE34(Unk8035CC1C *query, Unk8035D660 *server, const char *data, s32 length) {
    if (data[0] != 0 && data[0] != 9) {
        return;
    }
    data += 5;
    length -= 5;
    if (server->_14 & UNK_8035D660_NUMBER_FIRST) {
        server->_14 &= ~UNK_8035D660_NUMBER_FIRST;
        if (length > 0) {
            server->_20 = atoi(data);
            fn_8035C928(&query->_08, server);
            fn_8035C99C(query, server);
            query->_44(query, UNK_8035CC1C_NUMBER, server, query->_48);
            return;
        }
    } else if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
        for (s32 i = 0; i < query->_40; i++) {
            s32 valueLength = fn_8035F214(data, length);
            if (valueLength < 0) {
                break;
            }
            fn_8035D538(server, lbl_8044BB78[query->_2C[i]], data);
            data += valueLength;
            length -= valueLength;
        }
        server->_14 |= UNK_8035D660_SOME_KEYS | UNK_8035D660_ANSWERED;
    } else if (data[0] != '\0' && strncmp("splitnum", data, 8) == 0) {
        fn_8035DC34(server, data, length);
        if (server->_28 != 0xFF) {
            return;
        }
        server->_14 |= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    } else {
        fn_8035DA50(server, data, length);
        server->_14 |= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    }
    endQuery(query, server);
}

// TODO Name: reads the answers that came. With discard, reads socket 0 in place of the socket of the query and does not
// use what it reads. The only caller does not set it.
void fn_8035D00C(Unk8035CC1C *query, BOOL discard) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);
    char data[2048];
    Unk8035D660 *server;
    s32 length;
    s32 socket = 0;

    if (!discard) {
        socket = query->_20;
    }
    while (fn_8033884C(socket)) {
        length = fn_80337E04(socket, data, sizeof(data) - 1, 0, &address, &addressLength);
        if (length == -1) {
            break;
        }
        data[length] = '\0';
        for (server = query->_08.mFirst; server != NULL; server = server->_24) {
            if ((discard && (server->_15 & UNK_803605F0_ADDRESS_10) && server->_10 == address.addr.addr) ||
                (server->_00 == address.addr.addr && (server->_04 == address.port || discard)) ||
                (server->_00 == query->_28 && (server->_15 & UNK_803605F0_PRIVATE_ADDRESS) &&
                 server->_08 == address.addr.addr && server->_0C == address.port)) {
                if (!discard) {
                    if (query->_00 == UNK_8035CC1C_BINARY) {
                        fn_8035CE34(query, server, data, length);
                    } else {
                        BOOL final = strstr(data, "\\final\\") != NULL;
                        fn_8035D894(server, data);
                        if (final) {
                            if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
                                server->_14 |= UNK_8035D660_SOME_KEYS | UNK_8035D660_ANSWERED;
                            } else {
                                server->_14 |= UNK_8035D660_ALL_KEYS | UNK_8035D660_ANSWERED;
                            }
                            endQuery(query, server);
                        }
                    }
                }
                break;
            }
        }
    }
}

// Takes the first server out of a linked list.
static inline Unk8035D660 *removeFirstServer(Unk8035C928 *servers) {
    Unk8035D660 *server = servers->mFirst;
    if (server != NULL) {
        servers->mFirst = server->_24;
        if (servers->mFirst == NULL) {
            servers->mLast = NULL;
        }
        servers->mCount--;
    }
    return server;
}

// TODO Name: reads the answers, gives up the servers that did not answer and asks the next ones
void fn_8035D1E8(Unk8035CC1C *query) {
    if (query->_08.mCount == 0) {
        return;
    }
    fn_8035D00C(query, FALSE);
    u32 now = fn_80338FD8();
    while (query->_08.mFirst != NULL) {
        if (now <= query->_08.mFirst->_1C + ANSWER_TIME_LIMIT) {
            break;
        }
        query->_08.mFirst->_15 |= UNK_8035D660_NO_ANSWER;
        query->_08.mFirst->_1C = ANSWER_TIME_LIMIT;
        query->_08.mFirst->_15 &= (u8)~UNK_8035D660_ANY_ASK;
        query->_44(query, UNK_8035CC1C_NO_ANSWER, query->_08.mFirst, query->_48);
        removeFirstServer(&query->_08);
    }
    if (query->_14.mCount > 0) {
        while (query->_08.mCount < query->_04 && query->_14.mCount > 0) {
            fn_8035C99C(query, removeFirstServer(&query->_14));
        }
    }
    if (query->_08.mCount == 0) {
        query->_44(query, UNK_8035CC1C_END, NULL, query->_48);
    }
}

// TODO Name: adds a key to ask for
void fn_8035D364(Unk8035CC1C *query, u8 key) {
    if (query->_40 >= 20) {
        return;
    }
    query->_2C[query->_40++] = key;
}

// TODO Name: stops asking a server
void fn_8035D384(Unk8035CC1C *query, Unk8035D660 *server) {
    if (!fn_8035C928(&query->_08, server)) {
        fn_8035C928(&query->_14, server);
    }
}
