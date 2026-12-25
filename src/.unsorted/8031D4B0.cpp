#include ".unsorted/802ED204.hpp"
#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <cstring>
#include <revolution/os.h>

extern "C" {

Unk8031D4B0 *lbl_806402F8;
Unk8031E1E8 *lbl_806402FC;
Unk8031D528 *lbl_80640300;
const char *const lbl_80642AB0 = "dwctest"; // name of the game of the LAN match
const char *const lbl_80642AB4 = "d4q9GZ";  // its key

// TODO Allocates the state of the LAN match, lbl_806402F8; the memset only clears the size of a pointer.
void fn_8031D4B0(u32 *arg0) {
    lbl_806402F8 = static_cast<Unk8031D4B0 *>(fn_8031C8EC(5, sizeof(Unk8031D4B0)));
    memset(lbl_806402F8, 0, sizeof(lbl_806402F8));
    lbl_806402F8->_000 = 0;
    lbl_806402F8->_174 = -1;
    lbl_806402F8->_208 = OSGetTime();
}

// TODO Sets the callback of the data received by fn_8031E444.
void fn_8031D510(Unk8031D510Callback callback) {
    lbl_806402F8->_200 = callback;
}

// TODO Sets the callback of the data sent by fn_8031E0B0.
void fn_8031D51C(Unk8031D51CCallback callback) {
    lbl_806402F8->_204 = callback;
}

static inline Unk8031E340 *getConnection(s32 idx) {
    if (lbl_806402FC->_94[idx] == -1) {
        return NULL;
    }
    return &lbl_806402FC->_14[lbl_806402FC->_94[idx]];
}

static inline s32 getConnectionIndex(Unk80349DB8 *connection) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (connection == lbl_806402FC->_14[i]._0) {
            return lbl_806402FC->_14[i]._4;
        }
    }
    return -1;
}

// Gives the first free entry to a connection. NULL when all are used.
static inline Unk8031E340 *addConnection(s32 idx) {
    s32 i;

    for (i = 0; lbl_806402FC->_14[i]._0 != NULL && i < 16; i++) {}
    if (i < 16) {
        lbl_806402FC->_94[idx] = i;
        lbl_806402FC->_14[i]._4 = idx;
        return &lbl_806402FC->_14[i];
    }
    return NULL;
}

static inline void connectTo(u32 address, s32 idx) {
    fn_80349A94(lbl_806402FC->_00,
                &addConnection(idx)->_0,
                fn_8034DB4C(address, 12345, NULL),
                NULL,
                0,
                10000,
                &lbl_806402FC->_04,
                FALSE);
}

// Collects the addresses of the consoles and sorts them, so that they have the same order on all of them.
static inline void sortAddresses(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        lbl_80640300->_0C[i] = fn_8035D824(fn_8035E8B0(lbl_80640300->_00, i));
    }
    fn_8031E910(lbl_80640300->_0C, 0, count - 1);
}

static inline s32 getCount() {
    return lbl_806402F8->_178;
}

// TODO Runs the LAN match: finds the consoles, connects them and tells them the addresses in the same order.
void fn_8031D528() {
    s32 i;
    s32 count;
    s32 found;
    u32 address;

    if (lbl_806402F8 == NULL) {
        return;
    }
    if (lbl_806402F8->_000 > 0) {
        fn_80349A3C(lbl_806402FC->_00);
        if (lbl_806402F8->_000 < 8 && lbl_80640300->_00 != NULL) {
            if (lbl_80640300->_08) {
                fn_8035E7F8(lbl_80640300->_00);
                if (lbl_80640300->_04 == TRUE) {
                    lbl_80640300->_04 = FALSE;
                    fn_8035E62C(lbl_80640300->_00, TRUE, 11111, 11111);
                }
            }
            fn_8034E2E0(NULL);
        }
    }
    switch (lbl_806402F8->_000) {
        case 0:
            lbl_806402F8->_170 = SOGetHostID();
            if (lbl_806402F8->_170 != 0) {
                fn_8031CB34(DWC_INFO, "spCntl->mAddr = %s\n", fn_8034DB4C(lbl_806402F8->_170, 0, NULL));
                lbl_806402F8->_000 = 1;
                fn_8031E1E8(lbl_806402F8->_170);
                lbl_80640300 = &lbl_806402F8->_008;
                lbl_80640300->_04 = TRUE;
                fn_8034E1CC(NULL,
                            NULL,
                            11111,
                            lbl_80642AB0,
                            lbl_80642AB4,
                            FALSE,
                            FALSE,
                            fn_8031E1CC,
                            fn_8031E1D0,
                            fn_8031E1D4,
                            fn_8031E1D8,
                            fn_8031E1DC,
                            fn_8031E1E4,
                            NULL);
                lbl_80640300->_00 = fn_8035E3B8(lbl_80642AB0,
                                                lbl_80642AB0,
                                                lbl_80642AB4,
                                                0,
                                                10,
                                                (Unk8035CC1CKind)1,
                                                TRUE,
                                                fn_8031E160,
                                                NULL);
                lbl_80640300->_08 = TRUE;
            } else {
                OSTime time = OSGetTime();

                if (time - lbl_806402F8->_208 > OSMillisecondsToTicks((u64)10000)) {
                    lbl_806402F8->_1FC(6);
                    fn_8031E014();
                }
            }
            break;
        case 1:
            found = fn_8035E8B8(lbl_80640300->_00);
            count = getCount();
            if (found >= count) {
                lbl_80640300->_08 = FALSE;
                sortAddresses(count);
                address = lbl_80640300->_0C[0];
                if (address != lbl_806402F8->_170) {
                    lbl_806402F8->_000 = 5;
                    connectTo(address, 0);
                }
            }
            break;
        case 3:
            if (lbl_806402F8->_174 != -1) {
                for (i = lbl_806402F8->_178 - 1; i > 0; i--) {
                    if (i != lbl_806402F8->_174 && getConnection(i) == NULL) {
                        if (i > lbl_806402F8->_174) {
                            lbl_806402F8->_000 = 6;
                            connectTo(lbl_806402F8->_17C[i]._0, i);
                        }
                        break;
                    }
                }
                if (i == 0) {
                    lbl_806402F8->_000 = 7;
                    lbl_806402F8->_12C._00 = 1;
                    fn_8031E0B0(0, &lbl_806402F8->_12C, sizeof(lbl_806402F8->_12C), TRUE);
                }
            }
            break;
        case 4:
            for (i = 1; i < lbl_806402F8->_178; i++) {
                if (!lbl_806402F8->_17C[i]._4) {
                    break;
                }
            }
            if (i == lbl_806402F8->_178) {
                lbl_806402F8->_12C._00 = 2;
                for (i = 1; i < lbl_806402F8->_178; i++) {
                    fn_8031E0B0(i, &lbl_806402F8->_12C, sizeof(lbl_806402F8->_12C), TRUE);
                }
                lbl_806402F8->_000 = 8;
                lbl_806402F8->_1FC(0);
            }
            break;
    }
}

// TODO Sets the number of connections of the LAN match, and the callback of its start or failure.
s32 fn_8031DFFC(u8 arg0, Unk8031DFFCCallback callback) {
    lbl_806402F8->_178 = arg0;
    lbl_806402F8->_1FC = callback;
    return TRUE;
}

// TODO Closes the LAN match and frees lbl_806402F8.
void fn_8031E014() {
    fn_8034E634(NULL);
    fn_8035E49C(lbl_80640300->_00);
    lbl_80640300 = NULL;
    fn_80349D50(lbl_806402FC->_00);
    fn_803499F8(lbl_806402FC->_00);
    lbl_806402FC = NULL;
    if (lbl_806402F8 != NULL) {
        fn_8031C988(5, lbl_806402F8, 0);
        lbl_806402F8 = NULL;
    }
}

// TODO Returns the index of its own address, _170, in the LAN match, or -1 before it starts.
s32 fn_8031E08C() {
    if (lbl_806402F8->_000 >= 8 && lbl_806402F8->_174 >= 0) {
        return lbl_806402F8->_174;
    }
    return -1;
}

// TODO Sends data to a connection of the LAN match.
s32 fn_8031E0B0(s32 idx, const void *data, s32 size, BOOL numbered) {
    fn_80349C3C(getConnection(idx)->_0, data, size, numbered);
    if (lbl_806402F8->_000 == 8) {
        lbl_806402F8->_204(size, idx);
    }
    return TRUE;
}

// TODO cn_sockerror, from its assertion; socket error callback of fn_8031E1E8.
void fn_8031E144(Unk80349DE8 *socket) {
    OSPanic("dwc_lanmatch.c", 424, "cn_sockerror\n");
}

// TODO CBServerBrowsing, from the message it prints; callback that fn_8031D528 gives to fn_8035E3B8.
void fn_8031E160(Unk8035E8B0 *browser, Unk8035E3B8Event event, Unk8035D660 *server, void *param) {
    fn_8031CB34(DWC_INFO, "CBServerBrowsing:(%d)\n", event);
    switch (event) {
        case UNK_8035E3B8_END:     lbl_806402F8->_008._04 = TRUE; return;
        case UNK_8035E3B8_NO_KEYS: return;
        case UNK_8035E3B8_REMOVED: return;
    }
}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1CC(s32, Unk8034E714 *, void *) {}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1D0(s32, s32, Unk8034E714 *, void *) {}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1D4(s32, s32, Unk8034E714 *, void *) {}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1D8(Unk8034EEB4Type, Unk8034E6D4 *, void *) {}

// TODO QR2 callback that fn_8031D528 sets.
s32 fn_8031E1DC(Unk8034EEB4Type, void *) {
    return 0;
}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1E4(s32, const char *, void *) {}

// TODO Opens the socket of the LAN match on port 12345.
void fn_8031E1E8(u32 address) {
    s32 i;
    const char *ownAddress;

    lbl_806402FC = &lbl_806402F8->_054;
    lbl_806402FC->_D4 = 1;
    memset(lbl_806402FC->_94, -1, sizeof(lbl_806402FC->_94));
    for (i = 0; i < 16; i++) {
        lbl_806402FC->_14[i]._4 = -1;
    }
    memset(&lbl_806402FC->_04, 0, sizeof(lbl_806402FC->_04));
    lbl_806402FC->_04._0 = fn_8031E340;
    lbl_806402FC->_04._4 = fn_8031E444;
    lbl_806402FC->_04._8 = fn_8031E5A4;
    ownAddress = fn_8034DB4C(address, 12345, NULL);
    fn_803499F0(&lbl_806402FC->_00, ownAddress, 0, 0, fn_8031E144);
    fn_80349A88(lbl_806402FC->_00, fn_8031E5BC);
}

// TODO Connected callback of fn_8031E1E8; drops the connection when it failed.
void fn_8031E340(Unk80349DB8 *connection, s32 result, void *message, s32 size) {
    if (result == 0) {
        lbl_806402F8->_000 = 3;
    } else {
        s32 idx;
        s32 slot;

        lbl_806402F8->_000 = 1;
        idx = getConnectionIndex(connection);
        slot = lbl_806402FC->_94[idx];
        if (slot != -1) {
            lbl_806402FC->_94[idx] = -1;
            lbl_806402FC->_14[slot]._4 = -1;
            fn_80349D3C(lbl_806402FC->_14[slot]._0);
        }
    }
    fn_8031CB34(DWC_INFO, "connect to %s (%d)\n", fn_8034DB4C(fn_80349DB8(connection), 0, NULL), result);
}

// TODO Received callback of fn_8031E1E8; reads the address list, the replies to it, then the data of the game.
void fn_8031E444(Unk80349DB8 *connection, void *data, s32 size, s32 arg3) {
    s32 i = 0;
    s32 idx;
    u32 address;
    Unk8031E5BC *message = static_cast<Unk8031E5BC *>(data);

    switch (lbl_806402F8->_000) {
        case 8: lbl_806402F8->_200(getConnectionIndex(connection), data, size); break;
        case 3:
            while ((address = message->_04[i]) != 0) {
                lbl_806402F8->_17C[i]._0 = address;
                if (address == lbl_806402F8->_170) {
                    lbl_806402F8->_174 = i;
                } else {
                    lbl_806402FC->_D4++;
                }
                i++;
            }
            break;
        case 4:
            idx = getConnectionIndex(connection);
            lbl_806402F8->_17C[idx]._4 = TRUE;
            fn_8031CB34(DWC_INFO, "%d complete\n", idx);
            break;
        case 7:
            lbl_806402F8->_000 = 8;
            lbl_806402F8->_1FC(0);
            break;
    }
}

// TODO cn_closed, from the message it prints; closed callback of fn_8031E1E8.
void fn_8031E5A4(Unk80349DB8 *connection, s32 reason) {
    fn_8031CB34(DWC_INFO, "cn_closed (%d)\n", reason);
}

// TODO Decides about a console that asks for a connection.
void fn_8031E5BC(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 latency, void *message, s32 size) {
    BOOL isAccepted = FALSE;
    s32 i;
    s32 idx;
    u32 connectionAddress;

    switch (lbl_806402F8->_000) {
        case 1: lbl_806402F8->_000 = 2;
        case 2:
            if (lbl_806402FC->_D4 < lbl_806402F8->_178) {
                addConnection(lbl_806402FC->_D4++)->_0 = connection;
                fn_80349A8C(connection, &lbl_806402FC->_04);
                isAccepted = TRUE;
                if (lbl_806402FC->_D4 == lbl_806402F8->_178) {
                    lbl_806402F8->_000 = 4;
                    lbl_806402F8->_174 = 0;
                    lbl_806402F8->_12C._00 = 0;
                    memset(lbl_806402F8->_12C._04, 0, sizeof(lbl_806402F8->_12C._04));
                    lbl_806402F8->_12C._04[0] = lbl_806402F8->_170;
                    for (i = 1; i < lbl_806402FC->_D4; i++) {
                        lbl_806402F8->_12C._04[i] = fn_80349DB8(getConnection(i)->_0);
                    }
                    for (i = 1; i < lbl_806402FC->_D4; i++) {
                        fn_8031E0B0(i, &lbl_806402F8->_12C, sizeof(lbl_806402F8->_12C), TRUE);
                    }
                }
            }
            break;
        case 3:
        case 6:
        case 7:
            idx = 0;
            connectionAddress = fn_80349DB8(connection);
            for (; lbl_806402F8->_17C[idx]._0 != 0; idx++) {
                if (connectionAddress == lbl_806402F8->_17C[idx]._0) {
                    break;
                }
            }
            addConnection(idx)->_0 = connection;
            fn_80349A8C(connection, &lbl_806402FC->_04);
            isAccepted = TRUE;
            break;
        default: fn_80349A90(connection, NULL, 0); break;
    }
    fn_8031CB34(DWC_INFO,
                "%s %s (%d)\n",
                isAccepted ? "accept" : "reject",
                fn_8034DB4C(address, port, NULL),
                lbl_806402F8->_000);
}

static inline void swapAddresses(u32 *addresses, s32 i, s32 j) {
    u32 address = addresses[i];
    addresses[i] = addresses[j];
    addresses[j] = address;
}

// TODO Sorts the addresses between two indices.
void fn_8031E910(u32 *addresses, s32 first, s32 last) {
    s32 i;
    s32 middle;

    if (first >= last) {
        return;
    }
    swapAddresses(addresses, first, (first + last) / 2);
    middle = first;
    for (i = first + 1; i <= last; i++) {
        if (addresses[i] < addresses[first]) {
            swapAddresses(addresses, i, ++middle);
        }
    }
    swapAddresses(addresses, first, middle);
    fn_8031E910(addresses, first, middle - 1);
    fn_8031E910(addresses, middle + 1, last);
}

} // extern "C"
