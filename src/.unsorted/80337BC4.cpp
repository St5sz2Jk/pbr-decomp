#include ".unsorted/802ED204.hpp"
#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cctype>
#include <cstring>
#include <revolution/os.h>
#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <revolution/so/SOOption.h>

// Address of a host that fn_803380D8 asked for.
// size: 0x14
struct Unk803380D8 {
    /* 0x00 */ SOHostEnt _00;
    /* 0x10 */ char *_10; // name of the host
};

// Element of the answer of SOGetInterfaceOpt.
// size: 0xC
struct Unk80610988 {
    /* 0x0 */ u32 _0; // IP address
    /* 0x4 */ u32 _4;
    /* 0x8 */ u32 _8;
};

#define SOCKET_ERROR -1
#define HOST_COUNT 31
#define HOST_TRY_COUNT 15

extern "C" {

Unk80610928 lbl_80610928;
extern s32 lbl_80640364;

// For each alphabet the characters of 62 and 63, and what fills the end of the text.
extern const char lbl_80642AB8[4] = {'+', '/', '='};
extern const char lbl_80642ABC[4] = {'[', ']', '_'};
extern const char lbl_80642AC0[4] = {'-', '_', '='};

// Keeps the error if the result of a function of sockets is one.
static inline s32 checkResult(s32 result) {
    if (result >= 0) {
        return result;
    }
    lbl_80640364 = result;
    return SOCKET_ERROR;
}

// TODO Name: opens a socket. The callers give a protocol, which is not passed on.
s32 fn_80337BC4(s32 family, s32 type, s32) {
    return checkResult(fn_802F61FC(family, type, 0));
}

// TODO Name: closes a socket
s32 fn_80337BFC(s32 socket) {
    return checkResult(SOClose(socket));
}

// TODO Name: fn_80341520 calls it just before it closes a socket
s32 fn_80337C30(s32 socket, s32 how) {
    return checkResult(SOShutdown(socket, how));
}

// TODO Name: fn_8034E0A8 calls it for one port after the other until one is free
s32 fn_80337C64(s32 socket, const SOSockAddrIn *address, s32 length) {
    SOSockAddrIn copy;

    if (address->port == 0) {
        return 0;
    }
    memcpy(&copy, address, sizeof(copy));
    copy.len = length;
    return checkResult(SOBind(socket, &copy));
}

// TODO Name: connects a socket
s32 fn_80337CDC(s32 socket, const SOSockAddrIn *address, s32 length) {
    SOSockAddrIn copy;

    memcpy(&copy, address, sizeof(copy));
    copy.len = length;
    return checkResult(SOConnect(socket, &copy));
}

// TODO Name: fn_80340120 calls it with 5 after fn_80337C64
s32 fn_80337D40(s32 socket, s32 arg1) {
    return checkResult(fn_802F6374(socket, arg1));
}

// TODO Name: fn_80344C7C uses the result as a new socket
s32 fn_80337D74(s32 socket, SOSockAddrIn *address, s32 *length) {
    s32 result;

    address->len = *length;
    result = fn_802F6428(socket, address);
    *length = address->len;
    return checkResult(result);
}

// TODO Name: receives data from the other side of a connection
s32 fn_80337DD0(s32 socket, void *data, s32 length, s32 flags) {
    return checkResult(SORecv(socket, data, length, flags));
}

// TODO Name: receives data and the address of the sender
s32 fn_80337E04(s32 socket, void *data, s32 length, s32 flags, SOSockAddrIn *address, s32 *addressLength) {
    s32 result;

    address->len = *addressLength;
    result = SORecvFrom(socket, data, length, flags, address);
    *addressLength = address->len;
    return checkResult(result);
}

// TODO Name: sends data to the other side of a connection
s32 fn_80337E60(s32 socket, const void *data, s32 length, s32 flags) {
    return checkResult(SOSend(socket, data, length, flags));
}

// TODO Name: sends data to an address
s32 fn_80337E94(s32 socket, const void *data, s32 length, s32 flags, const SOSockAddrIn *address, s32 addressLength) {
    SOSockAddrIn copy;

    memcpy(&copy, address, sizeof(copy));
    copy.len = addressLength;
    return checkResult(SOSendTo(socket, data, length, flags, &copy));
}

// TODO Name: fn_8034E0A8 calls it to know the port of a new socket
s32 fn_80337F14(s32 socket, SOSockAddrIn *address, s32 *length) {
    s32 result;

    address->len = *length;
    result = SOGetSockName(socket, address);
    *length = address->len;
    return checkResult(result);
}

// TODO Name: reads an address of the form "1.2.3.4"; returns -1 for another text.
u32 fn_80337F70(const char *address) {
    SOInAddr result;

    return !SOInetAtoN(address, &result) ? -1 : result.addr;
}

// TODO Returns the last socket error; the callers pass a socket.
s32 fn_80337FA8(s32 arg0) {
    return lbl_80640364;
}

// TODO Name: tests what a socket is ready for, without waiting
s32 fn_80337FB0(s32 socket, BOOL *readable, BOOL *writable, BOOL *failed) {
    SOPollFD poll;
    s32 result;

    poll.fd = socket;
    poll.events = 0;
    if (readable != NULL) {
        poll.events |= SO_POLLRDNORM;
    }
    if (writable != NULL) {
        poll.events |= SO_POLLWRNORM;
    }
    poll.revents = 0;
    result = SOPoll(&poll, 1, 0);
    if (result < 0) {
        return SOCKET_ERROR;
    }
    if (readable != NULL) {
        if (result > 0 && poll.revents & (SO_POLLRDNORM | SO_POLLHUP)) {
            *readable = TRUE;
        } else {
            *readable = FALSE;
        }
    }
    if (writable != NULL) {
        if (result > 0 && poll.revents & SO_POLLWRNORM) {
            *writable = TRUE;
        } else {
            *writable = FALSE;
        }
    }
    if (failed != NULL) {
        if (result > 0 && poll.revents & SO_POLLERR) {
            *failed = TRUE;
        } else {
            *failed = FALSE;
        }
    }
    return result;
}

static inline void freeBlock(void *block) {
    if (block != NULL) {
        lbl_80610928.mFree(block);
    }
}

static inline void *allocateBlock(u32 size) {
    return lbl_80610928.mAllocate(size);
}

// Hash of the name of a host.
static inline u32 hashHost(const char *name) {
    u32 length = strlen(name);
    u32 hash = 0;
    u32 i;

    for (i = 0; i < length; i++) {
        hash += name[i] << i % 8 * 4;
    }
    hash %= HOST_COUNT;
    return hash;
}

// TODO Returns the address of a host, and keeps it. The name "clear" makes it forget all addresses.
SOHostEnt *fn_803380D8(const char *name) {
    static Unk803380D8 **lbl_80640358; // hash table
    SOHostEnt *host;
    u32 hash;
    u32 i;

    if (strncmp("clear", name, strlen("clear")) == 0) {
        if (lbl_80640358 != NULL) {
            for (i = 0; i < HOST_COUNT; i++) {
                if (lbl_80640358[i] != NULL) {
                    u32 j;

                    for (j = 0; lbl_80640358[i]->_00.addrList[j] != NULL; j++) {
                        freeBlock(lbl_80640358[i]->_00.addrList[j]);
                    }
                    freeBlock(lbl_80640358[i]->_00.addrList[j]);
                    freeBlock(lbl_80640358[i]->_00.addrList);
                    freeBlock(lbl_80640358[i]->_10);
                }
                freeBlock(lbl_80640358[i]);
            }
            freeBlock(lbl_80640358);
            lbl_80640358 = NULL;
        }
        return NULL;
    }
    if (lbl_80640358 == NULL) {
        lbl_80640358 = static_cast<Unk803380D8 **>(allocateBlock(HOST_COUNT * sizeof(Unk803380D8 *)));
        memset(lbl_80640358, 0, HOST_COUNT * sizeof(Unk803380D8 *));
    }
    hash = hashHost(name);
    for (i = 0; i < HOST_TRY_COUNT; i++) {
        Unk803380D8 *entry = lbl_80640358[(hash + i * i) % HOST_COUNT];

        if (entry != NULL && strcmp(entry->_10, name) == 0) {
            return &entry->_00;
        }
    }
    if (lbl_80640358[hash] != NULL) {
        for (i = 1; i < HOST_TRY_COUNT; i++) {
            u32 other = (hash + i * i) % HOST_COUNT;

            if (lbl_80640358[other] == NULL) {
                hash = other;
                break;
            }
        }
        if (i == HOST_TRY_COUNT) {
            return SOGetHostByName(name);
        }
    }
    host = SOGetHostByName(name);
    if (host == NULL) {
        return NULL;
    }
    lbl_80640358[hash] = static_cast<Unk803380D8 *>(allocateBlock(sizeof(Unk803380D8)));
    for (i = 0; host->addrList[i] != NULL; i++) {}
    lbl_80640358[hash]->_00.addrType = SO_PF_INET;
    lbl_80640358[hash]->_00.length = host->length;
    lbl_80640358[hash]->_00.name = NULL;
    lbl_80640358[hash]->_00.aliases = NULL;
    lbl_80640358[hash]->_00.addrList = static_cast<u8 **>(allocateBlock((i + 1) * sizeof(u8 *)));
    for (i = 0; host->addrList[i] != NULL; i++) {
        lbl_80640358[hash]->_00.addrList[i] = static_cast<u8 *>(allocateBlock(host->length));
        memcpy(lbl_80640358[hash]->_00.addrList[i], host->addrList[i], host->length);
    }
    lbl_80640358[hash]->_00.addrList[i] = NULL;
    lbl_80640358[hash]->_10 = static_cast<char *>(allocateBlock(strlen(name) + 1));
    strcpy(lbl_80640358[hash]->_10, name);
    return host;
}

// TODO Name: sets whether the functions wait on a socket
BOOL fn_80338654(s32 socket, BOOL blocking) {
    s32 flags = SOFcntl(socket, SO_F_GETFL, 0);

    if (blocking) {
        flags &= ~SO_O_NONBLOCK;
    } else {
        flags |= SO_O_NONBLOCK;
    }
    if (SOFcntl(socket, SO_F_SETFL, flags) == 0) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: sets the size of the receive buffer
BOOL fn_803386CC(s32 socket, s32 size) {
    return checkResult(SOSetSockOpt(socket, SO_SOL_SOCKET, SO_SO_RCVBUF, &size, sizeof(size))) != SOCKET_ERROR;
}

// TODO Name: sets the size of the send buffer
BOOL fn_80338728(s32 socket, s32 size) {
    return checkResult(SOSetSockOpt(socket, SO_SOL_SOCKET, SO_SO_SNDBUF, &size, sizeof(size))) != SOCKET_ERROR;
}

// TODO Name: size of the receive buffer
s32 fn_80338784(s32 socket) {
    s32 size;
    int length = sizeof(size);

    if (checkResult(SOGetSockOpt(socket, SO_SOL_SOCKET, SO_SO_RCVBUF, &size, &length)) == SOCKET_ERROR) {
        return SOCKET_ERROR;
    }
    return size;
}

// TODO Name: size of the send buffer
s32 fn_803387E8(s32 socket) {
    s32 size;
    int length = sizeof(size);

    if (checkResult(SOGetSockOpt(socket, SO_SOL_SOCKET, SO_SO_SNDBUF, &size, &length)) == SOCKET_ERROR) {
        return SOCKET_ERROR;
    }
    return size;
}

// TODO Name: whether there is something to read on a socket
BOOL fn_8033884C(s32 socket) {
    BOOL readable = FALSE;

    if (fn_80337FB0(socket, &readable, NULL, NULL) == 1) {
        return readable;
    }
    return FALSE;
}

// TODO Name: whether a socket can be written to
BOOL fn_80338894(s32 socket) {
    BOOL writable = FALSE;

    if (fn_80337FB0(socket, NULL, &writable, NULL) == 1) {
        return writable;
    }
    return FALSE;
}

// TODO Returns the addresses of the console.
SOHostEnt *fn_803388DC() {
    static SOHostEnt lbl_80610938;
    static u8 *lbl_80610948[16];
    static Unk80610988 lbl_80610988[23];
    static char *lbl_8064035C;
    int count;
    int countSize = sizeof(count);
    int size;
    s32 i;

    SOGetInterfaceOpt(NULL, 0xFFFE, 0x4002, &count, &countSize);
    memset(lbl_80610988, 0xBE, count * sizeof(Unk80610988));
    size = count * sizeof(Unk80610988);
    SOGetInterfaceOpt(NULL, 0xFFFE, 0x4003, lbl_80610988, &size);
    lbl_80610938.name = "localhost";
    lbl_80610938.aliases = &lbl_8064035C;
    lbl_80610938.addrType = SO_PF_INET;
    lbl_80610938.length = count;
    for (i = 0; i < count; i++) {
        lbl_80610948[i] = reinterpret_cast<u8 *>(&lbl_80610988[i]);
    }
    lbl_80610948[i] = NULL;
    lbl_80610938.addrList = lbl_80610948;
    return &lbl_80610938;
}

// TODO Name: whether an address is one of a private network
BOOL fn_80338A90(SOInAddr *address) {
    u32 number = SONtoHl(address->addr);
    s32 first = number >> 24;
    s32 second = number >> 16 & 0xFF;

    if (first == 10) {
        return TRUE;
    }
    if (first == 172 && second >= 16 && second <= 31) {
        return TRUE;
    }
    if (first == 192 && second == 168) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: time in seconds
s64 fn_80338B08(s64 *time) {
    s64 seconds = OSTicksToSeconds(OSGetTime());

    if (time != NULL) {
        *time = seconds;
    }
    return seconds;
}

#define THREAD_STACK_SIZE 0x1000

// A thread and its stack.
// size: 0x320
struct Unk80338C14Thread {
    /* 0x000 */ OSThread _000;
    /* 0x318 */ u8 *_318;
};

// A search for the address of a host by a thread.
// size: 0x330
struct Unk80338C14 {
    /* 0x00 */ char *_00; // name of the host
    /* 0x04 */ u32 _04;   // address, or -1
    /* 0x08 */ BOOL _08;  // whether the thread is done
    /* 0x10 */ Unk80338C14Thread _10;
};

// Frees the stack of a thread.
static inline void freeStack(Unk80338C14Thread *thread) {
    if (thread->_318 != NULL) {
        freeBlock(thread->_318);
        thread->_318 = NULL;
    }
}

static inline void cancelThread(Unk80338C14Thread thread) {
    OSCancelThread(&thread._000);
    freeStack(&thread);
}

static inline void cleanUpThread(Unk80338C14Thread thread) {
    if (!OSIsThreadTerminated(&thread._000)) {
        OSCancelThread(&thread._000);
    }
    freeStack(&thread);
}

static inline char *copyString(const char *text) {
    char *copy;

    if (text == NULL) {
        return NULL;
    }
    copy = static_cast<char *>(allocateBlock(strlen(text) + 1));
    if (copy != NULL) {
        strcpy(copy, text);
    }
    return copy;
}

// TODO Thread of fn_80338C14.
void fn_80338B58(void *param) {
    static OSMutex lbl_80610AA0;
    static BOOL lbl_80640360; // whether lbl_80610AA0 is ready
    Unk80338C14 *lookup = static_cast<Unk80338C14 *>(param);
    SOHostEnt *host;

    if (!lbl_80640360) {
        OSInitMutex(&lbl_80610AA0);
        lbl_80640360 = TRUE;
    }
    OSLockMutex(&lbl_80610AA0);
    host = fn_803380D8(lookup->_00);
    if (host != NULL) {
        SOInAddr address;

        address.addr = *reinterpret_cast<u32 *>(host->addrList[0]);
        lookup->_04 = fn_80337F70(SOInetNtoA(address));
    } else {
        lookup->_04 = -1;
    }
    lookup->_08 = TRUE;
    OSUnlockMutex(&lbl_80610AA0);
}

char lbl_80610AB8[64]; // no code uses it
s32 lbl_80640364;      // last error of a socket

// TODO Starts the search for the address of a host. Returns 0, or -1 without memory.
s32 fn_80338C14(const char *name, void **result) {
    Unk80338C14 *lookup = static_cast<Unk80338C14 *>(allocateBlock(sizeof(Unk80338C14)));

    if (lookup == NULL) {
        return -1;
    }
    lookup->_00 = copyString(name);
    if (lookup->_00 == NULL) {
        freeBlock(lookup);
        return -1;
    }
    lookup->_08 = FALSE;
    lookup->_10._318 = static_cast<u8 *>(allocateBlock(THREAD_STACK_SIZE));
    OSCreateThread(&lookup->_10._000,
                   reinterpret_cast<void *(*)(void *)>(fn_80338B58),
                   lookup,
                   lookup->_10._318 + THREAD_STACK_SIZE,
                   THREAD_STACK_SIZE,
                   16,
                   OS_THREAD_ATTR_DETACH);
    OSResumeThread(&lookup->_10._000);
    *result = lookup;
    return 0;
}

// TODO Stops the search for the address of a host.
void fn_80338D48(void *param) {
    Unk80338C14 *lookup = static_cast<Unk80338C14 *>(param);

    cancelThread(lookup->_10);
    freeBlock(lookup->_00);
    lookup->_00 = NULL;
    freeBlock(lookup);
}

// TODO Returns the address that a search found, or 0 while it runs.
u32 fn_80338E10(void *param) {
    u32 address;
    Unk80338C14 *lookup = static_cast<Unk80338C14 *>(param);

    if (!lookup->_08) {
        return 0;
    }
    address = lookup->_04;
    cleanUpThread(lookup->_10);
    freeBlock(lookup->_00);
    freeBlock(lookup);
    return address;
}

// TODO Name: copies a text
char *fn_80338F04(const char *text) {
    char *copy;

    if (text == NULL) {
        return NULL;
    }
    copy = (char *)lbl_80610928.mAllocate(strlen(text) + 1);
    if (copy != NULL) {
        strcpy(copy, text);
    }
    return copy;
}

// TODO Name: changes a text to lower case
char *fn_80338F74(char *text) {
    char *start = text;

    while (*text != '\0') {
        *text = tolower(*text);
        text++;
    }
    return start;
}

// TODO The GameSpy functions call it, with fn_80338FD4 as its counterpart.
void fn_80338FD0(void) {}

// TODO The GameSpy functions call it, with fn_80338FD0 as its counterpart.
void fn_80338FD4(void) {}

// TODO Name: time in ms
u32 fn_80338FD8() {
    return OSTicksToMilliseconds(OSGetTime());
}

// TODO The functions around 803399C0 call it.
// In assembly because the callers use a result that the function never sets, which is a warning in C++.
asm u32 fn_80339020() {
    // clang-format off
    nofralloc
    blr
    // clang-format on
}

// TODO Name: waits for a number of ms
void fn_80339024(u32 time) {
    OSSleepMilliseconds(time);
}

u32 lbl_8063E1F0 = 1; // state of the random numbers

// TODO Name: sets the state of the random numbers of fn_80339078, which must not be 0
void fn_80339060(u32 seed) {
    lbl_8063E1F0 = seed != 0 ? seed & 0x7FFFFFFF : 1;
}

// Multiplies the state of the random numbers by 16807, modulo 2^31 - 1.
static inline u32 nextRandom() {
    u32 low = (lbl_8063E1F0 & 0xFFFF) * 16807;
    u32 high = (lbl_8063E1F0 >> 16) * 16807;

    low += (high & 0x7FFF) << 16;
    if (low > 0x7FFFFFFF) {
        low &= 0x7FFFFFFF;
        low++;
    }
    low += high >> 15;
    if (low > 0x7FFFFFFF) {
        low &= 0x7FFFFFFF;
        low++;
    }
    lbl_8063E1F0 = low;
    return low;
}

// TODO Name: random number from low to high, without high
s32 fn_80339078(s32 low, s32 high) {
    s32 range = high - low;

    if (range == 0) {
        return low;
    }
    s32 number = nextRandom() % range;
    return number + low;
}

// Encodes up to 3 bytes as 4 numbers below 64.
static inline void encodeBlock(const char *source, char *destination, s32 length) {
    s32 i;
    u8 block[3];

    for (i = 0; i < (length < 3 ? length : 3); i++) {
        block[i] = source[i];
    }
    for (; i < 3; i++) {
        block[i] = 0;
    }
    destination[0] = block[0] >> 2;
    destination[1] = (block[0] & 0x3) << 4 | block[1] >> 4;
    destination[2] = (block[1] & 0xF) << 2 | block[2] >> 6;
    destination[3] = block[2] & 0x3F;
}

// TODO Name: encodes data in base64. The alphabet gives the last two characters and the padding: 1 for "[]_", 2 for
// "-_=", else "+/=".
void fn_803390EC(const char *source, char *destination, s32 length, s32 alphabet) {
    const char *symbols;
    char *start = destination;
    char *end;
    s32 remaining = length;

    switch (alphabet) {
        case 1:  symbols = lbl_80642ABC; break;
        case 2:  symbols = lbl_80642AC0; break;
        default: symbols = lbl_80642AB8; break;
    }
    while (remaining > 0) {
        encodeBlock(source, destination, remaining);
        source += 3;
        remaining -= 3;
        destination += 4;
    }
    end = destination;
    if (length % 3 == 1) {
        end -= 2;
    } else if (length % 3 == 2) {
        end -= 1;
    }
    *destination = '\0';
    while (destination > start) {
        destination--;
        if (destination >= end) {
            *destination = symbols[2];
        } else if (*destination <= 25) {
            *destination += 'A';
        } else if (*destination <= 51) {
            *destination += 'a' - 26;
        } else if (*destination <= 61) {
            *destination += '0' - 52;
        } else if (*destination == 62) {
            *destination = symbols[0];
        } else if (*destination == 63) {
            *destination = symbols[1];
        }
    }
}

// TODO Name: fn_8031C890 gives it the functions that allocate and free memory
void fn_803392F8(void *(*allocate)(u32 size),
                 void (*free)(void *block),
                 void *(*reallocate)(void *block, u32 size),
                 void *(*allocateAligned)(u32 align, u32 size)) {
    lbl_80610928.mAllocate = allocate;
    lbl_80610928.mFree = free;
    lbl_80610928.mReallocate = reallocate;
    lbl_80610928.mAllocateAligned = allocateAligned;
}

// TODO Name
void *fn_80339314(u32 size) {
    return lbl_80610928.mAllocate(size);
}

// TODO Name
void *fn_80339324(void *block, u32 size) {
    return lbl_80610928.mReallocate(block, size);
}

// TODO Name
void fn_80339338(void *block) {
    if (block != NULL) {
        lbl_80610928.mFree(block);
    }
}

} // extern "C"
