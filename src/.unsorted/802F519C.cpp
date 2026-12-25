#include ".unsorted/8025E348.hpp"
#include ".unsorted/802ED204.hpp"
#include "decomp.h"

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
    SO_IOCTL_31 = 31,
};

// First argument of the allocator, one for each use.
enum {
    SO_MEMORY_HOST_ENT = 11,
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

SOSysWork lbl_8057AAB8;
const char *lbl_8063DEC8 = "<< RVL_SDK - SO \trelease build: Mar  9 2007 15:08:35 (0x4199_60831) >>";
BOOL lbl_8063DECC = TRUE;
u8 lbl_80640218;
s32 lbl_8064021C;
BOOL lbl_80640220;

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

} // extern "C"
