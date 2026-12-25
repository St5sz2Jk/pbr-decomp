#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cstring>
#include <revolution/os.h>

extern "C" {

Unk80330FF4 *lbl_80640330;

// Size of the header of a message.
static inline s32 getHeaderSize(u16 type) {
    switch (type) {
        case 2:
        case 3:
        case 4:  return 12;
        default: return 8;
    }
}

// The value is compared as signed, as the one of getRecvState is.
static inline s32 getSendState(u8 aid) {
    return lbl_80640330->_000[aid]._1C;
}

// Free space for an aid without a margin of 519 bytes, or 0.
static inline s32 getFreeSpace(u8 aid) {
    s32 size = fn_80349DD8(fn_80322F88(aid)) - 519;

    return size > 0 ? size : 0;
}

// Tells whether a message can be sent to an aid now.
static inline BOOL isAbleToSend(u16 type, u8 aid) {
    s32 freeSpace;

    if (fn_8031C56C() || (type == 1 && !fn_80322DC8(aid)) || !fn_80323210(aid)) {
        fn_8031CB34(DWC_WARN, "aid %d is unavailable.\n", aid);
        return FALSE;
    }
    if (getSendState(aid) == 1) {
        fn_8031CB34(DWC_SEND, "+++ Cannot send to %d from %d (busy)\n", aid, fn_80322BF8());
        return FALSE;
    }
    freeSpace = getFreeSpace(aid);
    if (freeSpace < getHeaderSize(type)) {
        fn_8031CB34(DWC_SEND,
                    "+++ Cannot send to %d from %d (outgoing buffer is not enough) %d < %d\n",
                    aid,
                    fn_80322BF8(),
                    freeSpace,
                    getHeaderSize(type));
        return FALSE;
    }
    return TRUE;
}

// TODO Sends a header and the first part of the data to an aid; fn_803311C0 sends the rest.
BOOL fn_80330B0C(u16 type, u8 aid, const void *data, s32 size) {
    Unk80330E7C *transfer = &lbl_80640330->_000[aid];
    Unk80331618 header;

    if (!isAbleToSend(type, aid)) {
        return FALSE;
    }
    transfer->_1C = 1;
    transfer->_00 = static_cast<const u8 *>(data);
    transfer->_0C = 0;
    transfer->_14 = size;
    strncpy(header._6, "DT", sizeof(header._6));
    header._4 = swap16(type);
    header._0 = swap32(size);
    fn_80349C3C(fn_80322F88(aid), &header, sizeof(header), TRUE);
    if (size > lbl_80640330->_710) {
        size = lbl_80640330->_710;
    }
    fn_80349DD8(fn_80322F88(aid));
    fn_80349C3C(fn_80322F88(aid), data, size, TRUE);
    transfer->_0C += size;
    if (transfer->_0C == transfer->_14) {
        s32 total = transfer->_14;

        transfer->_1C = 0;
        transfer->_00 = NULL;
        transfer->_0C = 0;
        transfer->_14 = 0;
        if (lbl_80640330->_700 != NULL && type == 1) {
            lbl_80640330->_700(total, aid);
        }
    }
    return TRUE;
}

// TODO Sends data to an aid ("SendUnreliable" in its message).
s32 fn_80330D88(u8 aid, void *data, s32 size) {
    if (fn_8031C56C()) {
        return FALSE;
    }
    if (!fn_80322DC8(aid)) {
        fn_8031CB34(DWC_WARN, "aid %d is now unavailable.\n", aid);
        return FALSE;
    }
    if (size > lbl_80640330->_710) {
        fn_8031CB34(DWC_SEND, "+++ SendUnreliable size is too large ( %d > %d )\n", size, lbl_80640330->_710);
        return FALSE;
    }
    fn_80349C3C(fn_80322F88(aid), data, size, 0);
    if (lbl_80640330->_700 != NULL) {
        lbl_80640330->_700(size, aid);
    }
    return TRUE;
}

// fn_80331798 reads the state from the aid again before the calls of its message, and compares it as signed.
static inline s32 getRecvState(u8 aid) {
    return lbl_80640330->_000[aid]._1D;
}

// TODO Sets the receive buffer of an aid.
s32 fn_80330E7C(u8 aid, void *buffer, u32 size) {
    Unk80330E7C *connection = &lbl_80640330->_000[aid];

    if (getRecvState(aid) == 2) {
        fn_8031CB34(DWC_RECV, "+++ Cannot set recv buffer\n");
        return FALSE;
    }
    connection->_04 = static_cast<u8 *>(buffer);
    connection->_08 = size;
    connection->_1D = 1;
    connection->_10 = 0;
    connection->_18 = 0;
    return TRUE;
}

// TODO DWC_Ping, from the message it prints.
BOOL fn_80330EEC(u8 aid) {
    Unk80349DB8 *connection;

    if (fn_8031C56C()) {
        return FALSE;
    }
    connection = fn_80322F88(aid);
    if (aid == fn_80322BF8() || connection == NULL || fn_80349D84(connection) != 1) {
        fn_8031CB34(DWC_SEND, "DWC_Ping:not connected yet:%d\n", aid);
        return FALSE;
    }
    fn_80349D38(connection);
    return TRUE;
}

// TODO Sets the callback of the data sent.
s32 fn_80330F94(Unk80330F94Callback callback) {
    if (lbl_80640330 == NULL) {
        return FALSE;
    }
    lbl_80640330->_700 = callback;
    return TRUE;
}

// TODO Sets the callback of the data received.
s32 fn_80330FB4(Unk80330FB4Callback callback) {
    if (lbl_80640330 == NULL) {
        return FALSE;
    }
    lbl_80640330->_704 = callback;
    return TRUE;
}

// TODO Sets the callback of fn_80330EEC.
s32 fn_80330FD4(Unk80330FD4Callback callback) {
    if (lbl_80640330 == NULL) {
        return FALSE;
    }
    lbl_80640330->_70C = callback;
    return TRUE;
}

// TODO Sets up lbl_80640330, the state of the transport.
void fn_80330FF4(Unk80330FF4 *control) {
    lbl_80640330 = control;
    memset(control, 0, sizeof(Unk80330FF4));
    lbl_80640330->_710 = 1465;
}

// TODO Received callback of the transport: gives the data to the callback of fn_80330FB4 ("Recv data size").
void fn_8033102C(Unk80349DB8 *connection, void *message, s32 size, s32 arg3) {
    u8 aid;
    Unk80330E7C *transfer;

    if (lbl_80640330 == NULL) {
        return;
    }
    if (message == NULL || size == 0) {
        fn_8031CB34(DWC_WARN, "Recv NULL message %x, size = %d\n", message, size);
        return;
    }
    if (arg3 != 0) {
        fn_8033145C(connection, message, size);
        return;
    }
    aid = fn_80323024(connection);
    transfer = &lbl_80640330->_000[aid];
    if (transfer->_04 != NULL && transfer->_08 >= size) {
        memcpy(transfer->_04, message, size);
    } else {
        fn_8031CB34(DWC_RECV, "Recv data size is too large (%d > %d)\n", size, transfer->_08);
        return;
    }
    if (lbl_80640330->_704 != NULL) {
        lbl_80640330->_704(aid, transfer->_04, size);
    }
    if (lbl_80640330->_708 != NULL && transfer->_30 != 0) {
        transfer->_28 = OSGetTime();
    }
}

// TODO Gives the latency of a ping to the callback of fn_80330FD4.
void fn_80331168(Unk80349DB8 *connection, s32 latency) {
    if (lbl_80640330->_70C != NULL) {
        lbl_80640330->_70C(latency, fn_80323024(connection));
    }
}

// Sends data to the connection of an aid.
static inline void sendData(u8 aid, const void *data, s32 size) {
    Unk80349DB8 *connection = fn_80322F88(aid);

    fn_80349C3C(connection, data, size, TRUE);
}

// Sends the next part of the data of an aid, and calls the callback of fn_80330F94 once all of it is sent.
static inline void sendNextPart(u8 aid) {
    Unk80330E7C *transfer = &lbl_80640330->_000[aid];
    s32 size;
    s32 freeSpace;
    s32 total;

    if (getSendState(aid) != 1) {
        return;
    }
    size = transfer->_14 - transfer->_0C;
    if (size > lbl_80640330->_710) {
        size = lbl_80640330->_710;
    }
    freeSpace = getFreeSpace(aid);
    if (freeSpace < size) {
        fn_8031CB34(DWC_SEND, "DWCi_TransportProcess:freeSpace < sendSize:aid:%d, %d < %d\n", aid, freeSpace, size);
        return;
    }
    sendData(aid, transfer->_00 + transfer->_0C, size);
    transfer->_0C += size;
    total = transfer->_14;
    if (transfer->_0C == total) {
        transfer->_1C = 0;
        transfer->_00 = NULL;
        transfer->_0C = 0;
        transfer->_14 = 0;
        if (lbl_80640330->_700 != NULL) {
            lbl_80640330->_700(total, aid);
        }
    }
}

// TODO DWCi_TransportProcess, from the messages it prints: reports the aids that time out and sends the waiting data.
void fn_803311C0() {
    Unk80330E7C *transfer;
    s32 i;
    u8 aid;
    s32 count;
    u8 *aidList;

    if (lbl_80640330 == NULL) {
        return;
    }
    count = fn_80322C14(&aidList);
    for (i = 0; i < count; i++) {
        aid = aidList[i];
        if (fn_80322DC8(aid)) {
            transfer = &lbl_80640330->_000[aid];
            if (lbl_80640330->_708 != NULL && transfer->_30 != 0) {
                OSTime now = OSGetTime();
                u32 elapsed = OSTicksToMilliseconds(now - transfer->_28);

                if (elapsed > transfer->_30) {
                    fn_8031CB34(DWC_RECV,
                                "DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
                                aid,
                                elapsed,
                                transfer->_30);
                    lbl_80640330->_708(aid);
                    transfer->_28 = now;
                }
            }
        }
        if (aid != fn_80322BF8()) {
            sendNextPart(aid);
        }
    }
}

// TODO Clears the transfers of an aid; the receive buffer stays.
void fn_803313D4(s32 aid) {
    if (lbl_80640330 == NULL) {
        return;
    }
    lbl_80640330->_000[aid]._0C = 0;
    lbl_80640330->_000[aid]._10 = 0;
    lbl_80640330->_000[aid]._14 = 0;
    lbl_80640330->_000[aid]._18 = 0;
    lbl_80640330->_000[aid]._1C = 0;
    if (lbl_80640330->_000[aid]._1D != 0) {
        lbl_80640330->_000[aid]._1D = 1;
    }
    lbl_80640330->_000[aid]._22 = 0;
}

// TODO Drops the state of the transport; fn_80321E84 calls it.
void fn_80331450(void) {
    lbl_80640330 = NULL;
}

// Reads a value whose bytes are reversed.
static inline u32 readSwapped32(const u32 *value) {
    return swap32(*value);
}

// Reads a value whose bytes are reversed.
static inline u16 readSwapped16(const u16 *value) {
    return *value >> 8 | *value << 8;
}

// Returns the type in a header, or 0 for data without the mark.
static inline u16 getType(const void *data) {
    Unk80331618 header;

    memcpy(&header, data, sizeof(header));
    if (memcmp(header._6, "DT", sizeof(header._6)) == 0) {
        return swap16(header._4);
    }
    return 0;
}

// Copies a header and puts its numbers in the order of the console.
static inline void readHeader(Unk80331618 *header, const void *data) {
    memcpy(header, data, sizeof(*header));
    header->_0 = readSwapped32(&header->_0);
    header->_4 = readSwapped16(&header->_4);
}

// TODO Handles a message of the transport by the state of its aid.
void fn_8033145C(Unk80349DB8 *connection, void *message, s32 size) {
    u8 aid = fn_80323024(connection);
    Unk80330E7C *transfer = &lbl_80640330->_000[aid];
    u16 type;

    switch (getRecvState(aid)) {
        case 0:
            type = getType(message);
            if (type >= 2 && type <= 4) {
                fn_80331618(aid, message, size);
            } else {
                fn_8031CB34(DWC_RECV, "+++ Recv buffer is not set\n");
            }
            break;
        case 1: fn_80331618(aid, message, size); break;
        case 2: fn_80331798(aid, message, size); break;
        case 3:
            transfer->_1D = transfer->_1E;
            switch (transfer->_22) {
                case 2:
                case 3:
                case 4: fn_803270BC(aid, transfer->_22, static_cast<u8 *>(message)); break;
            }
            break;
        case 4:
            fn_8031CB34(DWC_RECV,
                        "+++ Recv size is too large ( buffer size = %d < %d )\n",
                        lbl_80640330->_000[aid]._08,
                        size);
            lbl_80640330->_000[aid]._1D = 1;
            lbl_80640330->_000[aid]._10 = 0;
            lbl_80640330->_000[aid]._18 = 0;
            break;
        default:
            fn_8031CB34(DWC_ERROR, "Recv error (state is %d).\n", getRecvState(aid));
            fn_8031C580(6, -97610);
            break;
    }
}

// TODO Reads the header of a message and sets the state of its aid.
void fn_80331618(u8 aid, const void *data, s32 size) {
    Unk80330E7C *transfer = &lbl_80640330->_000[aid];
    Unk80331618 header;
    u16 type;

    transfer->_1E = transfer->_1D;
    type = getType(data);
    switch (type) {
        case 1:
            if (size != sizeof(header)) {
                fn_8031CB34(DWC_RECV, "+++ Invalid header from aid %d\n", aid);
                return;
            }
            readHeader(&header, data);
            transfer->_18 = header._0;
            transfer->_10 = 0;
            if (transfer->_04 != NULL && transfer->_08 >= transfer->_18) {
                transfer->_1D = 2;
            } else {
                transfer->_1D = 4;
            }
            break;
        case 2:
        case 3:
        case 4:
            fn_8031CB34(DWC_RECV, "Received system header.\n");
            transfer->_1D = 3;
            break;
        default: fn_8031CB34(DWC_RECV, "+++ Invalid header from aid %d\n", aid); break;
    }
    transfer->_22 = type;
}

// TODO Adds received data to the buffer of an aid; calls the callback of fn_80330FB4 once all of it is there.
void fn_80331798(u8 aid, const void *data, s32 size) {
    Unk80330E7C *connection = &lbl_80640330->_000[aid];
    s32 total;

    if (getRecvState(aid) == 2) {
        if (connection->_10 + size > connection->_08) {
            fn_8031CB34(DWC_ERROR, "Recv buffer over flow.\n");
            fn_8031C580(6, -97620);
            return;
        }
        memcpy(connection->_04 + connection->_10, data, size);
    }
    connection->_10 += size;
    fn_8031CB34(DWC_RECV,
                "aid = %d size = %d/%d state = %d incoming buffer = %d\n",
                aid,
                connection->_10,
                connection->_18,
                getRecvState(aid),
                fn_80349DC8(fn_80322F88(aid)));
    total = connection->_18;
    if (connection->_10 == total) {
        connection->_1D = 1;
        connection->_10 = 0;
        connection->_18 = 0;
        if (lbl_80640330->_704 != NULL) {
            lbl_80640330->_704(aid, connection->_04, total);
        }
    }
    if (lbl_80640330->_708 != NULL && connection->_30 != 0) {
        connection->_28 = OSGetTime();
    }
}

} // extern "C"
