#include ".unsorted/8025B6E8.hpp"
#include ".unsorted/8025DCC0.hpp"
#include ".unsorted/8025E348.hpp"
#include ".unsorted/8031C124.hpp"
#include "decomp.h"

#include <cstring>
#include <revolution/os.h>

#include "common.hpp"

// TODO Name; writes value in little-endian order
void fn_8025CEB0(u8 *dst, u64 value) {
    dst[0] = (value >> 0) & 0xFF;
    dst[1] = (value >> 8) & 0xFF;
    dst[2] = (value >> 16) & 0xFF;
    dst[3] = (value >> 24) & 0xFF;
    dst[4] = (value >> 32) & 0xFF;
    dst[5] = (value >> 40) & 0xFF;
    dst[6] = (value >> 48) & 0xFF;
    dst[7] = (value >> 56) & 0xFF;
}

Unk8025CEF8::Unk8025CEF8() {
    _6050 = NULL;
    _6054 = 0;
    _6058 = FALSE;
}

// TODO Name; fn_8025DFD8 passes a buffer of 0x8000 bytes
void Unk8025CEF8::fn_8025CF0C(void *buffer, u32 size) {
    _6054 = size;
    _6050 = (u8 *)buffer;
    fn_8025CF9C();
    _6058 = TRUE;
    fn_8025CFF0();
}

// TODO Name; empties the queues when a buffer is set
void Unk8025CEF8::fn_8025CF50() {
    if (_6050 != NULL && _6054 != 0) {
        fn_8025CF9C();
        fn_8025CFF0();
    }
}

// TODO Name; empties the queue of outgoing packets
void Unk8025CEF8::fn_8025CF9C() {
    u8 *buffer = _6050;
    _6000.fn_8025D3B8(buffer, 0x7000);
    _6010.fn_8025D7CC(buffer + 0x7000, 0x1000);
}

// TODO Name; empties the queue of incoming packets
void Unk8025CEF8::fn_8025CFF0() {
    _6030.fn_8025D7CC(_0000, sizeof(_0000));
}

// TODO Name; queues an incoming packet, whose first halfword is cleared when its checksum is wrong
s32 Unk8025CEF8::fn_8025D000(const void *data, u16 size, u8 arg2, BOOL encrypted) {
    size = (size + 1) / 2 * 2;
    void *packet = _6030.fn_8025D808(size, arg2);
    if (packet == NULL) {
        return -1;
    }
    if (encrypted) {
        Unk8025DD34 cipher;
        cipher.fn_8025DD34(0xDE52);
        if (cipher.fn_8025DE44(static_cast<const u16 *>(data), static_cast<u16 *>(packet), size) == 0) {
            *(u16 *)packet = 0;
        }
    } else {
        memcpy(packet, data, size);
    }
    return 0;
}

// TODO Name; queues an outgoing packet
s32 Unk8025CEF8::fn_8025D0D0(void *data, u16 size, BOOL encrypt, u16 tag) {
    void *packet;

    if (!_6058) {
        return -1;
    }
    if (encrypt) {
        size = (size + 1) / 2 * 2;
        packet = _6000.fn_8025D404(size + 4, tag);
    } else {
        packet = _6000.fn_8025D404(size, tag);
    }
    if (packet == NULL) {
        return -1;
    }

    void **entry = (void **)_6010.fn_8025D808(sizeof(void *), 0);
    if (entry == NULL) {
        _6000.Free(packet);
        return -1;
    }

    if (encrypt) {
        Unk8025DD34 cipher;
        cipher.fn_8025DD34(0xDE52);
        cipher.fn_8025DD3C(OSGetTick());
        if (cipher.fn_8025DD44(static_cast<const u16 *>(data), size, static_cast<u16 *>(packet), size + 4) == 0) {
            *(u16 *)data = 0;
        }
    } else {
        memcpy(packet, data, size);
    }
    *entry = packet;
    return 0;
}

// TODO Name; oldest outgoing packet, left in the queue
void *Unk8025CEF8::fn_8025D218(u16 *size, u16 *tag) {
    if (!_6058) {
        return NULL;
    }
    u16 entrySize;
    void **entry = (void **)_6010.Peek(&entrySize, NULL);
    if (entry == NULL) {
        return NULL;
    }
    if (size != NULL) {
        *size = _6000.AllocSize(*entry);
    }
    if (tag != NULL) {
        *tag = _6000.Tag(*entry);
    }
    return *entry;
}

// TODO Name; number of outgoing packets
s32 Unk8025CEF8::fn_8025D2CC() {
    if (_6058) {
        return _6010.fn_8025D800();
    }
    return 0;
}

// TODO Name; drops the oldest outgoing packet from the queue
s32 Unk8025CEF8::fn_8025D2E8() {
    if (_6058) {
        return _6010.Dispose();
    }
    return 0;
}

// TODO Name; frees an outgoing packet once it is sent
void Unk8025CEF8::fn_8025D304(void *ptr) {
    if (_6058) {
        _6000.Free(ptr);
    }
}

// TODO Name; next incoming packet
void *Unk8025CEF8::fn_8025D31C(u16 *size, u8 *arg1) {
    u16 packetSize;
    u8 packetArg1;
    void *packet = _6030.Next(&packetSize, &packetArg1);
    if (packet == NULL) {
        return NULL;
    }
    if (size != NULL) {
        *size = packetSize;
    }
    if (arg1 != NULL) {
        *arg1 = packetArg1;
    }
    return packet;
}

// TODO Name; drops the oldest incoming packet
s32 Unk8025CEF8::fn_8025D390() {
    return _6030.Dispose();
}
