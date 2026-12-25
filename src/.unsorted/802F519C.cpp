#include ".unsorted/8025E348.hpp"
#include ".unsorted/802ED204.hpp"
#include "decomp.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <private/ios.h>
#include <private/ipc.h>
#include <private/nwc24/NWC24Schedule.h>
#include <private/os.h>
#include <revolution/ncd.h>
#include <revolution/os.h>
#include <revolution/os/OSCond.h>
#include <revolution/soex.h>
#include <revolution/wpad.h>

extern "C" {

#define SO_DEVICE "/dev/net/ip/top"

enum {
    SO_IOCTL_1                  = 1,
    SO_IOCTL_BIND               = 2,
    SO_IOCTL_CLOSE              = 3,
    SO_IOCTL_CONNECT            = 4,
    SO_IOCTL_FCNTL              = 5,
    SO_IOCTL_GET_SOCK_NAME      = 7,
    SO_IOCTL_GET_SOCK_OPT       = 8,
    SO_IOCTL_SET_SOCK_OPT       = 9,
    SO_IOCTL_10                 = 10,
    SO_IOCTL_POLL               = 11,
    SO_IOCTLV_RECV_FROM         = 12,
    SO_IOCTLV_SEND_TO           = 13,
    SO_IOCTL_SHUTDOWN           = 14,
    SO_IOCTL_SOCKET             = 15,
    SO_IOCTL_GET_HOST_ID        = 16,
    SO_IOCTL_GET_HOST_BY_NAME   = 17,
    SO_IOCTL_INET_ATON          = 21,
    SO_IOCTLV_GET_ADDR_INFO     = 24,
    SO_IOCTLV_GET_INTERFACE_OPT = 28,
    SO_IOCTL_31                 = 31,
};

// First argument of the allocator, one for each use.
enum {
    SO_MEMORY_ADDR_INFO = 10,
    SO_MEMORY_HOST_ENT  = 11,
    SO_MEMORY_REQUEST   = 12,
    SO_MEMORY_RECEIVE   = 13,
    SO_MEMORY_SEND      = 14,
};

enum {
    SO_STATE_NONE        = 0,
    SO_STATE_INITIALIZED = 1,
    SO_STATE_STARTED     = 2,
};

// Values of SOSysWork::mRmState.
enum {
    SO_RM_CLOSED   = -2,
    SO_RM_CHANGING = -1,
    SO_RM_OPEN     = 0,
};

extern SOSysWork lbl_8057AAB8;
extern char lbl_8057AAD0[16];
extern const char *lbl_8063DEC8;
extern BOOL lbl_8063DECC;
extern u8 lbl_80640218;
extern s32 lbl_8064021C;
extern BOOL lbl_80640220;

static inline void setLastError(int error) {
    OSThread *thread = OSGetCurrentThread();

    if (thread != NULL) {
        thread->error = error;
    } else {
        lbl_8064021C = error;
    }
}

static inline void release(u32 name, void *buffer, s32 size) {
    if (buffer != NULL && lbl_8057AAB8.mFree != NULL) {
        lbl_8057AAB8.mAllocCount--;
        lbl_8057AAB8.mFree(name, buffer, size);
    }
}

static inline void *allocate(u32 name, s32 size) {
    void *buffer = lbl_8057AAB8.mAlloc(name, size);
    if (buffer != NULL) {
        lbl_8057AAB8.mAllocCount++;
        if (lbl_8063DECC && !SO_IS_MEM2(buffer)) {
            release(name, buffer, size);
            buffer = NULL;
        }
    }
    return buffer;
}

static inline int convertNwc24Error(NWC24Err nwc24Error, s32 socketError) {
    int result = SO_ERR_INVALID_ARGUMENT;

    switch (nwc24Error) {
        case NWC24_OK:                 result = SO_SUCCESS; break;
        case NWC24_ERR_MUTEX:
        case NWC24_ERR_NOT_FOUND:      result = SO_ERR_48; break;
        case NWC24_ERR_CONFIG_NETWORK:
        case NWC24_ERR_FAILED:         result = socketError; break;
        case NWC24_ERR_FATAL:          result = SO_ERR_FATAL; break;
        case NWC24_ERR_INPROGRESS:     result = SO_ERR_26; break;
    }
    return result;
}

// Waits for the link, opens the socket driver and starts the sockets of NWC24. A deadline of 0 means no limit.
static inline int openRm(OSTime deadline) {
    NCDErr linkStatus;
    while (TRUE) {
        linkStatus = NCDGetLinkStatus();
        if (linkStatus != NCD_RESULT_INPROGRESS && linkStatus != 1) {
            break;
        }
        OSSleepMilliseconds(100);
        if (deadline != 0 && deadline < __OSGetSystemTime()) {
            if (linkStatus == 1) {
                return SO_ERR_121;
            }
            return SO_ERR_FATAL;
        }
    }
    if (linkStatus < 0) {
        return SO_ERR_FATAL;
    }
    if (linkStatus == 2) {
        return SO_ERR_45;
    }

    while (TRUE) {
        lbl_8057AAB8.mFd = IOS_Open(SO_DEVICE, 0);
        if (lbl_8057AAB8.mFd != IPC_RESULT_NOEXISTS) {
            break;
        }
        OSSleepMilliseconds(100);
        if (deadline != 0 && deadline < __OSGetSystemTime()) {
            return SO_ERR_FATAL;
        }
    }
    if (lbl_8057AAB8.mFd < 0) {
        return SO_ERR_FATAL;
    }

    int result = SO_SUCCESS;
    s32 socketError = 0;
    NWC24Err nwc24Error;
    while (TRUE) {
        nwc24Error = NWC24iStartupSocket(&socketError);
        if (nwc24Error != NWC24_ERR_INPROGRESS) {
            break;
        }
        OSSleepMilliseconds(100);
        if (deadline != 0 && deadline < __OSGetSystemTime()) {
            result = SO_ERR_FATAL;
            break;
        }
    }
    if (result == SO_SUCCESS) {
        result = convertNwc24Error(nwc24Error, socketError);
    }
    if (result != SO_SUCCESS) {
        if (IOS_Close(lbl_8057AAB8.mFd) < 0) {
            result = SO_ERR_FATAL;
        } else {
            lbl_8057AAB8.mFd = -1;
        }
    }
    return result;
}

int SOInit(SOLibraryConfig *config) {
    int result = SO_SUCCESS;
    BOOL enabled = OSDisableInterrupts();

    if (!lbl_80640220) {
        OSRegisterVersion(lbl_8063DEC8);
        lbl_80640220 = TRUE;
    }

    switch (lbl_80640218) {
        case SO_STATE_INITIALIZED:
        case SO_STATE_STARTED:     result = SO_ERR_ALREADY; break;
        case SO_STATE_NONE:
        default:
            if (config == NULL || config->alloc == NULL || config->free == NULL) {
                result = SO_ERR_INVALID_ARGUMENT;
            } else {
                memset(&lbl_8057AAB8, 0, sizeof(lbl_8057AAB8));
                lbl_8057AAB8.mAlloc = config->alloc;
                lbl_8057AAB8.mFree = config->free;
                lbl_8057AAB8.mAllocCount = 0;
                lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                lbl_8057AAB8.mFd = -1;
                lbl_8057AAB8.mHostEnt = lbl_8057AAB8.mAlloc != NULL ?
                                            (SOHostEntBuffer *)allocate(SO_MEMORY_HOST_ENT, sizeof(SOHostEntBuffer)) :
                                            NULL;
                if (lbl_8057AAB8.mHostEnt == NULL) {
                    result = SO_ERR_NO_MEMORY;
                }
                if (lbl_8057AAB8.mHostEnt != NULL) {
                    lbl_80640218 = SO_STATE_INITIALIZED;
                }
            }
            break;
    }

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

int SOFinish() {
    int result = SO_SUCCESS;
    BOOL enabled = OSDisableInterrupts();

    switch (lbl_80640218) {
        case SO_STATE_NONE: result = SO_ERR_ALREADY; break;
        case SO_STATE_INITIALIZED:
            if (lbl_8057AAB8.mRmState > SO_RM_CLOSED) {
                result = SO_ERR_BUSY;
            } else if (lbl_8057AAB8.mAllocCount > 1) {
                result = SO_ERR_6;
            } else {
                lbl_80640218 = SO_STATE_NONE;
                release(SO_MEMORY_HOST_ENT, lbl_8057AAB8.mHostEnt, sizeof(SOHostEntBuffer));
            }
            break;
        case SO_STATE_STARTED: result = SO_ERR_26; break;
    }

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

int SOStartup() {
    return SOStartupEx(600000);
}

int SOStartupEx(int timeOut) {
    int result;
    OSTime deadline = 0;

    if (timeOut != 0) {
        deadline = __OSGetSystemTime() + OSMillisecondsToTicks(timeOut);
    }

    int retry = 4;

    do {
        BOOL enabled = OSDisableInterrupts();

        switch (lbl_80640218) {
            case SO_STATE_NONE:
            default:               result = SO_ERR_NOT_INITIALIZED; break;
            case SO_STATE_STARTED: result = SO_ERR_ALREADY; break;
            case SO_STATE_INITIALIZED:
                if (lbl_8057AAB8.mRmState > SO_RM_CLOSED) {
                    result = SO_ERR_BUSY;
                } else if (OSGetCurrentThread() == NULL) {
                    result = SO_ERR_FATAL;
                } else {
                    lbl_8057AAB8.mRmState = SO_RM_CHANGING;
                    OSRestoreInterrupts(enabled);
                    result = openRm(deadline);
                    enabled = OSDisableInterrupts();
                    if (result == SO_SUCCESS) {
                        lbl_80640218 = SO_STATE_STARTED;
                        lbl_8057AAB8.mRmState = SO_RM_OPEN;
                    } else {
                        lbl_80640218 = SO_STATE_INITIALIZED;
                        if (result != SO_ERR_FATAL) {
                            lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                        }
                    }
                }
                break;
        }
        setLastError(result);
        OSRestoreInterrupts(enabled);

        if (result == SO_SUCCESS) {
            OSTime remaining = deadline != 0 ? deadline - __OSGetSystemTime() : 0;
            if (deadline != 0 && remaining <= 0) {
                result = SO_ERR_TIMEOUT;
            } else {
                result = SOiWaitForDHCPEx(OSTicksToMilliseconds(remaining));
            }
            if (result != SO_SUCCESS) {
                SOCleanup();
            }
        }
        setLastError(result);
    } while (result == SO_ERR_112 && --retry >= 0);

    return result;
}

int SOCleanup() {
    int result;
    BOOL enabled = OSDisableInterrupts();
    s32 socketError = 0;

    switch (lbl_80640218) {
        case SO_STATE_NONE:
        default:                   result = SO_ERR_NOT_INITIALIZED; break;
        case SO_STATE_INITIALIZED: result = SO_ERR_ALREADY; break;
        case SO_STATE_STARTED:
            if (lbl_8057AAB8.mRmState < SO_RM_OPEN) {
                result = SO_ERR_BUSY;
            } else if (OSGetCurrentThread() == NULL) {
                result = SO_ERR_FATAL;
            } else {
                lbl_8057AAB8.mRmState = SO_RM_CHANGING;
                OSRestoreInterrupts(enabled);

                NWC24Err nwc24Error = NWC24iCleanupSocket(&socketError);
                result = convertNwc24Error(nwc24Error, socketError);
                if (result == SO_SUCCESS) {
                    if (IOS_Close(lbl_8057AAB8.mFd) < 0) {
                        result = SO_ERR_FATAL;
                    } else {
                        lbl_8057AAB8.mFd = -1;
                    }
                }

                enabled = OSDisableInterrupts();
                if (result == SO_SUCCESS) {
                    lbl_80640218 = SO_STATE_INITIALIZED;
                    lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                } else if (result != SO_ERR_FATAL) {
                    lbl_80640218 = SO_STATE_STARTED;
                    lbl_8057AAB8.mRmState = SO_RM_OPEN;
                }
            }
            break;
    }

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

SOSysWork *SOiGetSysWork() {
    return &lbl_8057AAB8;
}

BOOL SOiIsBufferAddrCheck() {
    return lbl_8063DECC;
}

BOOL SOiIsInitialized() {
    BOOL result = FALSE;
    BOOL enabled = OSDisableInterrupts();

    switch (lbl_80640218) {
        case SO_STATE_INITIALIZED:
        case SO_STATE_STARTED:     result = TRUE; break;
    }
    OSRestoreInterrupts(enabled);

    return result;
}

void *SOiAlloc(u32 name, s32 size) {
    if (size > 0 && lbl_8057AAB8.mAlloc != NULL) {
        return allocate(name, size);
    }
    return NULL;
}

void SOiFree(u32 name, void *buffer, s32 size) {
    release(name, buffer, size);
}

int SOiPrepare(const char *caller, s32 *fd) {
    int result = SO_SUCCESS;
    BOOL enabled = OSDisableInterrupts();

    switch (lbl_80640218) {
        case SO_STATE_NONE:        result = SO_ERR_NOT_INITIALIZED; break;
        case SO_STATE_INITIALIZED:
        default:                   result = SO_ERR_INVALID_ARGUMENT; break;
        case SO_STATE_STARTED:
            if (lbl_8057AAB8.mRmState < SO_RM_OPEN) {
                result = SO_ERR_BUSY;
            } else if (OSGetCurrentThread() == NULL) {
                result = SO_ERR_FATAL;
            } else {
                *fd = lbl_8057AAB8.mFd;
            }
            break;
    }

    if (result != SO_SUCCESS) {
        setLastError(result);
    }
    OSRestoreInterrupts(enabled);

    return result;
}

int SOiConclude(const char *caller, int result) {
    BOOL enabled = OSDisableInterrupts();

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

int SOiPrepareTempRm(const char *caller, s32 *fd, BOOL *isTemporary) {
    int result = SO_SUCCESS;
    BOOL enabled = OSDisableInterrupts();

    switch (lbl_80640218) {
        case SO_STATE_NONE:        result = SO_ERR_NOT_INITIALIZED; break;
        case SO_STATE_INITIALIZED:
        default:
            if (lbl_8057AAB8.mRmState > SO_RM_CLOSED) {
                result = SO_ERR_BUSY;
            } else if (OSGetCurrentThread() == NULL) {
                result = SO_ERR_FATAL;
            } else {
                lbl_8057AAB8.mRmState = SO_RM_CHANGING;
                OSRestoreInterrupts(enabled);

                lbl_8057AAB8.mFd = IOS_Open(SO_DEVICE, 0);
                if (lbl_8057AAB8.mFd < 0) {
                    enabled = OSDisableInterrupts();
                    if (lbl_8057AAB8.mFd == IPC_RESULT_NOEXISTS) {
                        result = SO_ERR_26;
                        lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                    } else {
                        result = SO_ERR_FATAL;
                    }
                } else {
                    *fd = lbl_8057AAB8.mFd;
                    NWC24Err nwc24Error = NWC24iLockSocket();
                    if (nwc24Error == NWC24_OK) {
                        switch (NCDGetLinkStatus()) {
                            case 3:
                            case 4:
                            case 5:
                                result = IOS_Ioctl(lbl_8057AAB8.mFd, SO_IOCTL_31, NULL, 0, NULL, 0);
                                if (result == SO_SUCCESS) {
                                    *isTemporary = TRUE;
                                } else {
                                    result = SOiConcludeTempRm(caller, result, TRUE);
                                }
                                break;
                            case NCD_RESULT_INPROGRESS: result = SOiConcludeTempRm(caller, SO_ERR_26, TRUE); break;
                            case NCD_ERR_IOS:
                            case NCD_ERR_FAILED:        result = SOiConcludeTempRm(caller, SO_ERR_FATAL, TRUE); break;
                            default:                    result = SOiConcludeTempRm(caller, SO_ERR_48, TRUE); break;
                        }
                        enabled = OSDisableInterrupts();
                    } else {
                        switch (nwc24Error) {
                            case NWC24_ERR_INPROGRESS: result = SO_ERR_26; break;
                            case NWC24_ERR_FAILED:     result = SO_ERR_NOT_INITIALIZED; break;
                            case NWC24_ERR_DONE:       result = SO_ERR_48; break;
                            case NWC24_ERR_FATAL:
                            case NWC24_ERR_MUTEX:
                            default:                   result = SO_ERR_FATAL; break;
                        }
                        if (IOS_Close(lbl_8057AAB8.mFd) < 0) {
                            result = SO_ERR_FATAL;
                        }
                        enabled = OSDisableInterrupts();
                        if (result != SO_ERR_FATAL) {
                            lbl_8057AAB8.mFd = -1;
                            lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                        }
                    }
                }
            }
            break;
        case SO_STATE_STARTED:
            if (lbl_8057AAB8.mRmState < SO_RM_OPEN) {
                result = SO_ERR_BUSY;
            } else if (OSGetCurrentThread() == NULL) {
                result = SO_ERR_FATAL;
            } else {
                *isTemporary = FALSE;
                *fd = lbl_8057AAB8.mFd;
            }
            break;
    }

    if (result != SO_SUCCESS) {
        setLastError(result);
    }
    OSRestoreInterrupts(enabled);

    return result;
}

int SOiConcludeTempRm(const char *caller, int result, BOOL isTemporary) {
    BOOL enabled;

    if (isTemporary == TRUE) {
        switch (NWC24iUnlockSocket()) {
            case NWC24_OK:             break;
            case NWC24_ERR_INPROGRESS: result = SO_ERR_26; break;
            case NWC24_ERR_FATAL:
            default:                   result = SO_ERR_FATAL; break;
        }
        if (IOS_Close(lbl_8057AAB8.mFd) < 0) {
            result = SO_ERR_FATAL;
        }
        enabled = OSDisableInterrupts();
        if (result != SO_ERR_FATAL) {
            lbl_8057AAB8.mFd = -1;
            lbl_8057AAB8.mRmState = SO_RM_CLOSED;
        }
    } else {
        enabled = OSDisableInterrupts();
    }

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

int SOiWaitForDHCPEx(int timeOut) {
    int result = SO_SUCCESS;
    OSTime deadline = 0;

    if (timeOut != 0) {
        deadline = __OSGetSystemTime() + OSMillisecondsToTicks(timeOut);
    }

    while (TRUE) {
        OSSleepMilliseconds(10);

        int error;
        int length = sizeof(error);
        int optionResult = SOGetInterfaceOpt(NULL, SO_SOL_CONFIG, SO_CONFIG_ERROR, &error, &length);
        if (optionResult != SO_SUCCESS) {
            result = optionResult;
            break;
        }
        if (optionResult == SO_SUCCESS && error != 0) {
            result = error;
            break;
        }
        if (SOGetHostID() != 0) {
            break;
        }
        if (deadline != 0 && deadline < __OSGetSystemTime()) {
            result = SO_ERR_TIMEOUT;
            break;
        }
    }

    return result;
}

#define SO_IS_INVALID_ADDRESS(address)                                                                                 \
    (((const SOSockAddr *)(address))->len > sizeof(SOSockAddr) ||                                                      \
     ((const SOSockAddr *)(address))->len < sizeof(SOSockAddr))

// TODO: creates a socket. Family 23 is refused.
int fn_802F61FC(int pf, int type, int protocol) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (pf == 23) {
            result = SO_ERR_5;
        } else {
            SOSocketRequest *request =
                (SOSocketRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOSocketRequest)));
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mFamily = pf;
                request->mType = type;
                request->mProtocol = protocol;
                result = IOS_Ioctl(fd, SO_IOCTL_SOCKET, request, sizeof(SOSocketRequest), NULL, 0);
                SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOSocketRequest)));
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOClose(int s) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        s32 *request = (s32 *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(s32)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            *request = s;
            result = IOS_Ioctl(fd, SO_IOCTL_CLOSE, request, sizeof(s32), NULL, 0);
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(s32)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

// TODO: sends request 10 with the socket and one value.
int fn_802F6374(int s, int arg1) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        SOTwoValueRequest *request =
            (SOTwoValueRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOTwoValueRequest)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            request->mSocket = s;
            request->mValue = arg1;
            result = IOS_Ioctl(fd, SO_IOCTL_10, request, sizeof(SOTwoValueRequest), NULL, 0);
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOTwoValueRequest)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

// TODO: sends request 1 with the socket. If an address is given, the answer replaces it.
int fn_802F6428(int s, void *sockAddr) {
    s32 fd;
    u32 size;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (sockAddr != NULL && SO_IS_INVALID_ADDRESS(sockAddr)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            size = OSRoundUp32B(sockAddr == NULL ? sizeof(s32) : ((const SOSockAddr *)sockAddr)->len + 32);
            s32 *request = (s32 *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                SOSockAddr *output = (SOSockAddr *)((u8 *)request + 32);
                *request = s;
                if (sockAddr == NULL) {
                    result = IOS_Ioctl(fd, SO_IOCTL_1, request, sizeof(s32), NULL, 0);
                } else {
                    memcpy(output, sockAddr, ((const SOSockAddr *)sockAddr)->len);
                    result =
                        IOS_Ioctl(fd, SO_IOCTL_1, request, sizeof(s32), output, ((const SOSockAddr *)sockAddr)->len);
                    if (result >= 0) {
                        memcpy(sockAddr, output, output->len);
                    }
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOBind(int s, const void *sockAddr) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (sockAddr == NULL || SO_IS_INVALID_ADDRESS(sockAddr)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            SOAddressRequest *request =
                (SOAddressRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOAddressRequest)));
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mSocket = s;
                request->mHasAddress = TRUE;
                memcpy(request->mAddress, sockAddr, ((const SOSockAddr *)sockAddr)->len);
                result = IOS_Ioctl(fd, SO_IOCTL_BIND, request, sizeof(SOAddressRequest), NULL, 0);
                SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOAddressRequest)));
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOConnect(int s, const void *sockAddr) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (sockAddr == NULL || SO_IS_INVALID_ADDRESS(sockAddr)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            SOAddressRequest *request =
                (SOAddressRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOAddressRequest)));
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mSocket = s;
                request->mHasAddress = TRUE;
                memcpy(request->mAddress, sockAddr, ((const SOSockAddr *)sockAddr)->len);
                result = IOS_Ioctl(fd, SO_IOCTL_CONNECT, request, sizeof(SOAddressRequest), NULL, 0);
                SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOAddressRequest)));
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

// TODO Does not match yet: before the first memcpy, the target sets r3 after r4 and r5, the compiler before them. It
// matches with a second pointer to the block of the answer, which nothing else supports.
int SOGetSockName(int s, void *sockAddr) {
    s32 fd;
    u32 size;
    int result;
    SOGetSockNameWork *request;
    SOSockAddr *address;

    result = SOiPrepare(NULL, &fd);
    if (result == SO_SUCCESS) {
        if (sockAddr == NULL || SO_IS_INVALID_ADDRESS(sockAddr)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            size = OSRoundUp32B(((const SOSockAddr *)sockAddr)->len + offsetof(SOGetSockNameWork, mAddress));
            request = (SOGetSockNameWork *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mSocket = s;
                address = &request->mAddress;
                memcpy(address, sockAddr, ((const SOSockAddr *)sockAddr)->len);
                result = IOS_Ioctl(fd,
                                   SO_IOCTL_GET_SOCK_NAME,
                                   request,
                                   sizeof(request->mSocket),
                                   address,
                                   ((const SOSockAddr *)sockAddr)->len);
                if (result >= 0) {
                    memcpy(sockAddr, address, address->len);
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SORecvFrom(int s, void *buf, int len, int flags, void *sockFrom) {
    return fn_802F6D84(NULL, s, buf, len, flags, sockFrom);
}

int SORecv(int s, void *buf, int len, int flags) {
    return fn_802F6D84(NULL, s, buf, len, flags, NULL);
}

int SOSendTo(int s, const void *buf, int len, int flags, const void *sockTo) {
    return fn_802F7024(NULL, s, buf, len, flags, sockTo);
}

int SOSend(int s, const void *buf, int len, int flags) {
    return fn_802F7024(NULL, s, buf, len, flags, NULL);
}

int SOFcntl(int s, int cmd, ...) {
    va_list arguments;
    va_start(arguments, cmd);
    int argument = va_arg(arguments, int);
    va_end(arguments);

    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        SOFcntlRequest *request = (SOFcntlRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOFcntlRequest)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            request->mSocket = s;
            request->mCommand = cmd;
            request->mArgument = argument;
            result = IOS_Ioctl(fd, SO_IOCTL_FCNTL, request, sizeof(SOFcntlRequest), NULL, 0);
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOFcntlRequest)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOShutdown(int s, int how) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        SOTwoValueRequest *request =
            (SOTwoValueRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOTwoValueRequest)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            request->mSocket = s;
            request->mValue = how;
            result = IOS_Ioctl(fd, SO_IOCTL_SHUTDOWN, request, sizeof(SOTwoValueRequest), NULL, 0);
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOTwoValueRequest)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOPoll(SOPollFD fds[], u32 nfds, OSTime timeout) {
    s32 fd;
    u32 size;
    u32 fdsSize;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (fds == NULL) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            fdsSize = nfds * sizeof(SOPollFD);
            size = OSRoundUp32B(fdsSize + 32);
            s64 *request = (s64 *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                u8 *output = (u8 *)request + 32;
                if (timeout <= SO_INFTIM) {
                    memcpy(request, &timeout, sizeof(timeout));
                } else {
                    *request = OSTicksToMilliseconds(timeout);
                }
                memcpy(output, fds, fdsSize);
                result = IOS_Ioctl(fd, SO_IOCTL_POLL, request, sizeof(s64), output, fdsSize);
                if (result >= 0) {
                    memcpy(fds, output, fdsSize);
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOInetAtoN(const char *cp, SOInAddr *inp) {
    s32 fd;
    BOOL isTemporary;
    u32 size;
    int result = SOiPrepareTempRm(NULL, &fd, &isTemporary);

    if (result == SO_SUCCESS) {
        if (cp == NULL) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            size = OSRoundUp32B(strlen(cp) + 32 + 1);
            SOInAddr *output = (SOInAddr *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (output == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                char *input = (char *)output + 32;
                if (cp != NULL) {
                    strcpy(input, cp);
                }
                result = IOS_Ioctl(fd, SO_IOCTL_INET_ATON, input, strlen(cp), output, sizeof(SOInAddr));
                if (result >= 0 && inp != NULL) {
                    memcpy(inp, output, sizeof(SOInAddr));
                }
                SOiFree(SO_MEMORY_REQUEST, output, size);
            }
        }
        result = SOiConcludeTempRm(NULL, result, isTemporary);
    }

    return result;
}

char *SOInetNtoA(SOInAddr in) {
    const u8 *bytes = (const u8 *)&in;

    sprintf(lbl_8057AAD0, "%d.%d.%d.%d", bytes[0], bytes[1], bytes[2], bytes[3]);
    return lbl_8057AAD0;
}

u32 SONtoHl(u32 netlong) {
    return netlong;
}

u16 SONtoHs(u16 netshort) {
    return netshort;
}

u32 SOHtoNl(u32 hostlong) {
    return hostlong;
}

u16 SOHtoNs(u16 hostshort) {
    return hostshort;
}

// Whether the driver can use the caller's buffer without a copy.
static inline BOOL isUsableByDriver(const void *buffer, int length) {
    return (u32)buffer % 32 == 0 && length % 32 == 0 && (!SOiIsBufferAddrCheck() || SO_IS_MEM2(buffer));
}

// TODO: receives data for a caller, and the address of the sender if one is asked for.
int fn_802F6D84(const char *caller, int s, void *buf, int len, int flags, void *sockFrom) {
    s32 fd;
    BOOL isDirect;
    u8 *data;
    u32 size;
    int result;
    SORecvFromWork *request;
    SOSockAddr *address;
    SORecvFromBlocks *blocks;

    result = SOiPrepare(caller, &fd);
    if (result == SO_SUCCESS) {
        if (sockFrom != NULL && SO_IS_INVALID_ADDRESS(sockFrom)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else if (len < 0 || (len > 0 && buf == NULL)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            isDirect = len == 0 || isUsableByDriver(buf, len);
            size = OSRoundUp32B((sockFrom == NULL ? 0 : ((const SOSockAddr *)sockFrom)->len) +
                                offsetof(SORecvFromWork, mBlocks.mAddress));
            request = (SORecvFromWork *)SOiAlloc(SO_MEMORY_REQUEST, size);
            data = (u8 *)(!isDirect ? SOiAlloc(SO_MEMORY_RECEIVE, OSRoundUp32B(len)) : buf);
            if (request == NULL || data == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                blocks = &request->mBlocks;
                address = &blocks->mAddress;
                blocks->mInput.mSocket = s;
                blocks->mInput.mFlags = flags;
                request->mVectors[0].base = (u8 *)&blocks->mInput;
                request->mVectors[0].length = sizeof(SORecvFromInput);
                request->mVectors[1].base = data;
                request->mVectors[1].length = len;
                if (sockFrom == NULL) {
                    request->mVectors[2].base = NULL;
                    request->mVectors[2].length = 0;
                    result = IOS_Ioctlv(fd, SO_IOCTLV_RECV_FROM, 1, 2, request->mVectors);
                } else {
                    memcpy(address, sockFrom, ((const SOSockAddr *)sockFrom)->len);
                    request->mVectors[2].base = (u8 *)address;
                    request->mVectors[2].length = ((const SOSockAddr *)sockFrom)->len;
                    result = IOS_Ioctlv(fd, SO_IOCTLV_RECV_FROM, 1, 2, request->mVectors);
                    if (result >= 0) {
                        u32 length = ((const SOSockAddr *)sockFrom)->len;
                        memcpy(sockFrom, address, length > address->len ? address->len : length);
                    }
                }
                if (result >= 0 && !isDirect) {
                    memcpy(buf, data, len);
                }
            }
            if (!isDirect) {
                SOiFree(SO_MEMORY_RECEIVE, data, OSRoundUp32B(len));
            }
            SOiFree(SO_MEMORY_REQUEST, request, size);
        }
        result = SOiConclude(caller, result);
    }
    return result;
}

// TODO: sends data for a caller, to an address if one is given.
int fn_802F7024(const char *caller, int s, const void *buf, int len, int flags, const void *sockTo) {
    s32 fd;
    BOOL isDirect;
    u8 *data;
    SOSendToInput *input;
    SOSendToWork *request;
    int result;

    result = SOiPrepare(caller, &fd);
    if (result == SO_SUCCESS) {
        if (sockTo != NULL && SO_IS_INVALID_ADDRESS(sockTo)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else if (len < 0 || (len > 0 && buf == NULL)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            isDirect = len == 0 || isUsableByDriver(buf, len);
            request = (SOSendToWork *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOSendToWork)));
            data = (u8 *)(!isDirect ? SOiAlloc(SO_MEMORY_SEND, OSRoundUp32B(len)) : (void *)buf);
            if (request == NULL || data == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                input = &request->mInput;
                input->mSocket = s;
                input->mFlags = flags;
                if (sockTo == NULL) {
                    input->mHasAddress = FALSE;
                } else {
                    input->mHasAddress = TRUE;
                    memcpy(input->mAddress, sockTo, ((const SOSockAddr *)sockTo)->len);
                }
                if (!isDirect) {
                    memcpy(data, buf, len);
                }
                request->mVectors[0].base = data;
                request->mVectors[0].length = len;
                request->mVectors[1].base = (u8 *)input;
                request->mVectors[1].length = sizeof(SOSendToInput);
                result = IOS_Ioctlv(fd, SO_IOCTLV_SEND_TO, 2, 0, request->mVectors);
            }
            if (!isDirect) {
                SOiFree(SO_MEMORY_SEND, data, OSRoundUp32B(len));
            }
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOSendToWork)));
        }
        result = SOiConclude(caller, result);
    }
    return result;
}

s32 SOGetHostID() {
    s32 fd;
    int result;
    s32 hostId = 0;

    result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        hostId = IOS_Ioctl(fd, SO_IOCTL_GET_HOST_ID, NULL, 0, NULL, 0);
        SOiConclude(NULL, result);
    }

    return hostId;
}

SOHostEnt *SOGetHostByName(const char *name) {
    s32 fd;
    int result;
    int length;
    u32 size;
    s32 offset;
    SOHostEnt *hostEnt = NULL;
    char *request;
    SOHostEntBuffer *buffer;

    result = SOiPrepare(NULL, &fd);
    if (result == SO_SUCCESS) {
        if (name == NULL) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            length = strlen(name);
            size = OSRoundUp32B(length + 1);
            request = (char *)SOiAlloc(SO_MEMORY_REQUEST, size);
            buffer = SOiGetSysWork()->mHostEnt;
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                strcpy(request, name);
                result = IOS_Ioctl(fd, SO_IOCTL_GET_HOST_BY_NAME, request, length + 1, buffer, sizeof(SOHostEntBuffer));
                if (result >= 0) {
                    // The driver gives addresses of its own. The name is at the start of the data.
                    offset = buffer->mData - (u8 *)buffer->mHostEnt.name;
                    for (u8 **address = buffer->mAddresses; *address != NULL; address++) {
                        *address += offset;
                    }
                    buffer->mHostEnt.aliases = (char **)((u8 *)buffer->mHostEnt.aliases + offset);
                    buffer->mHostEnt.name += offset;
                    buffer->mHostEnt.addrList = (u8 **)((u8 *)buffer->mHostEnt.addrList + offset);
                    hostEnt = &buffer->mHostEnt;
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        SOiConclude(NULL, result);
    }

    return hostEnt;
}

// The size of the service name is taken from the node name, except in its vector.
int SOGetAddrInfo(const char *nodeName, const char *servName, const SOAddrInfo *hints, SOAddrInfo **res) {
    s32 fd;
    int result;
    u32 size;
    SOAddrInfo *info;
    SOAddrInfoBuffer *buffer;
    IOSIoVector *vectors;
    char *node;
    char *service;
    SOAddrInfo *request;
    u32 servSize;
    u32 nodeSize;
    u8 *address;

    result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        servSize = servName == NULL ? 0 : strlen(nodeName) + 1;
        nodeSize = nodeName == NULL ? 0 : strlen(nodeName) + 1;
        size = OSRoundUp32B(OSRoundUp32B(nodeSize) + OSRoundUp32B(servSize) + 64);
        vectors = (IOSIoVector *)SOiAlloc(SO_MEMORY_REQUEST, size);
        if (vectors == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            buffer = (SOAddrInfoBuffer *)SOiAlloc(SO_MEMORY_ADDR_INFO, OSRoundUp32B(sizeof(SOAddrInfoBuffer)));
            if (buffer == NULL) {
                SOiFree(SO_MEMORY_REQUEST, vectors, size);
                result = SO_ERR_NO_MEMORY;
            } else {
                node = (char *)vectors + 32;
                service = node + OSRoundUp32B(nodeName == NULL ? 0 : strlen(nodeName) + 1);
                request = (SOAddrInfo *)(service + OSRoundUp32B(servName == NULL ? 0 : strlen(nodeName) + 1));

                if (nodeName != NULL) {
                    strcpy(node, nodeName);
                }
                vectors[0].base = (u8 *)(nodeName != NULL ? node : NULL);
                vectors[0].length = nodeName == NULL ? 0 : strlen(nodeName);
                if (servName != NULL) {
                    strcpy(service, servName);
                }
                vectors[1].base = (u8 *)(servName != NULL ? service : NULL);
                vectors[1].length = servName == NULL ? 0 : strlen(servName);
                if (hints != NULL) {
                    memcpy(request, hints, sizeof(SOAddrInfo));
                } else {
                    memset(request, 0, sizeof(SOAddrInfo));
                }
                if (request->family == 0) {
                    request->family = SO_PF_INET;
                }
                if (request->family == 23) {
                    *res = NULL;
                    result = SO_ERR_68;
                    SOiFree(SO_MEMORY_ADDR_INFO, buffer, OSRoundUp32B(sizeof(SOAddrInfoBuffer)));
                } else {
                    vectors[2].base = (u8 *)request;
                    vectors[2].length = sizeof(SOAddrInfo);
                    vectors[3].base = (u8 *)buffer;
                    vectors[3].length = sizeof(SOAddrInfoBuffer);
                    result = IOS_Ioctlv(fd, SO_IOCTLV_GET_ADDR_INFO, 3, 1, vectors);
                    if (result >= 0) {
                        *res = buffer->mInfos;
                        address = buffer->mAddresses[0];
                        for (info = buffer->mInfos; info != NULL; info = info->next) {
                            info->addr = address;
                            if (info->next != NULL) {
                                info->next = info + 1;
                            }
                            address += sizeof(buffer->mAddresses[0]);
                        }
                    } else {
                        *res = NULL;
                        SOiFree(SO_MEMORY_ADDR_INFO, buffer, OSRoundUp32B(sizeof(SOAddrInfoBuffer)));
                    }
                }
                SOiFree(SO_MEMORY_REQUEST, vectors, size);
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

void SOFreeAddrInfo(SOAddrInfo *head) {
    BOOL enabled = OSDisableInterrupts();

    if (SOiIsInitialized() == TRUE && head != NULL) {
        SOiFree(SO_MEMORY_ADDR_INFO, head, OSRoundUp32B(sizeof(SOAddrInfoBuffer)));
    }
    OSRestoreInterrupts(enabled);
}

int SOGetSockOpt(int s, int level, int optname, void *optval, int *optlen) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        SOGetSockOptRequest *request =
            (SOGetSockOptRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOGetSockOptRequest)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            request->mSocket = s;
            request->mLevel = level;
            request->mName = optname;
            result = IOS_Ioctl(fd, SO_IOCTL_GET_SOCK_OPT, NULL, 0, request, sizeof(SOGetSockOptRequest));
            if (result >= 0 && optlen != NULL) {
                if (*optlen >= request->mLength) {
                    if (optval != NULL) {
                        memcpy(optval, request->mValue, request->mLength);
                    }
                    *optlen = request->mLength;
                } else {
                    *optlen = request->mLength;
                    result = SO_ERR_INVALID_ARGUMENT;
                }
            }
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOGetSockOptRequest)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOSetSockOpt(int s, int level, int optname, const void *optval, int optlen) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (optlen < 0 || optlen > 20) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            SOSetSockOptRequest *request =
                (SOSetSockOptRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOSetSockOptRequest)));
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mSocket = s;
                request->mLevel = level;
                request->mName = optname;
                request->mLength = optlen;
                if (optval != NULL) {
                    memcpy(request->mValue, optval, optlen);
                } else {
                    memset(request->mValue, 0, optlen);
                }
                result = IOS_Ioctl(fd, SO_IOCTL_SET_SOCK_OPT, request, sizeof(SOSetSockOptRequest), NULL, 0);
                SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOSetSockOptRequest)));
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

static inline int getLength(const int *optlen) {
    return optlen == NULL || *optlen < 0 ? 0 : *optlen;
}

int SOGetInterfaceOpt(void *unk, int level, int optname, void *optval, int *optlen) {
    s32 fd;
    BOOL isTemporary;
    u32 size;
    int result;
    SOInterfaceOptRequest *request;
    s32 *length;
    u8 *value;
    s32 *input;

    result = SOiPrepareTempRm(NULL, &fd, &isTemporary);
    if (result == SO_SUCCESS) {
        if (optname == SO_CONFIG_FILTER_INPUT || optname == SO_CONFIG_FILTER_OUTPUT) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            size = OSRoundUp32B(getLength(optlen) + 96);
            request = (SOInterfaceOptRequest *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mLevel = level;
                request->mName = optname;
                // The length and the value lie at the next multiples of 32 bytes.
                input = &request->mLevel;
                length = input + 8;
                value = (u8 *)(length + 8);
                *length = getLength(optlen);
                request->mVectors[0].base = (u8 *)input;
                request->mVectors[0].length = 8;
                request->mVectors[1].base = value;
                request->mVectors[1].length = getLength(optlen);
                request->mVectors[2].base = (u8 *)length;
                request->mVectors[2].length = sizeof(*length);
                result = IOS_Ioctlv(fd, SO_IOCTLV_GET_INTERFACE_OPT, 1, 2, request->mVectors);
                if (result >= 0 && optlen != NULL) {
                    if (*optlen >= *length) {
                        if (optval != NULL) {
                            memcpy(optval, value, *length);
                        }
                        *optlen = *length;
                    } else {
                        *optlen = *length;
                        result = SO_ERR_INVALID_ARGUMENT;
                    }
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        result = SOiConcludeTempRm(NULL, result, isTemporary);
    }

    return result;
}
}
