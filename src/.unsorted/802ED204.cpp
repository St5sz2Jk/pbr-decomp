#include ".unsorted/802ED204.hpp"

#include ".unsorted/8025E348.hpp"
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

#define NCD_DEVICE "/dev/net/ncd/manage"

enum {
    NCD_IOCTLV_LOCK_WIRELESS_DRIVER     = 1,
    NCD_IOCTLV_UNLOCK_WIRELESS_DRIVER   = 2,
    NCD_IOCTLV_READ_CONFIG              = 3,
    NCD_IOCTLV_WRITE_CONFIG             = 4,
    NCD_IOCTLV_5                        = 5,
    NCD_IOCTLV_6                        = 6,
    NCD_IOCTLV_GET_LINK_STATUS          = 7,
    NCD_IOCTLV_GET_WIRELESS_MAC_ADDRESS = 8,
};

enum {
    NCD_PROFILE_WIRED   = 0x1,
    NCD_PROFILE_DHCP    = (1 << NCD_DHCP_FLAG) | (1 << NCD_DNS_FLAG),
    NCD_PROFILE_PROXY   = 0x10,
    NCD_PROFILE_ENABLED = 0x80,
};

// Values of NCDWirelessProfile::configMethod.
enum {
    NCD_CONFIG_METHOD_1 = 1, // in a list of its own
};

enum {
    NCD_MEDIA_WIRELESS = 1,
    NCD_MEDIA_WIRED    = 2,
};

// size: 0x20
struct NCDResult {
    /* 0x00 */ s32 mError;
    /* 0x04 */ s32 mValue;
    /* 0x08 */ u8 _unk8[0x18];
};

// size: 0x1B60
union NCDWork {
    NCDConfig mConfig;
    u8 mMacAddress[NCD_MAC_ADDRESS_LENGTH];
    s32 mLockId;
    u8 mBuffer[0x1B60];
};

static NCDErr ExecConfigCommand(const char *caller, NCDConfig *config, s32 command);
static void LockRight();

/* 0x80579060 */ static OSMutex sMutex;
/* 0x80579080 */ static NCDResult sResult ALIGN32;
/* 0x805790A0 */ static IOSIoVector sVector[4] ALIGN32;
/* 0x8063DEA8 */ const char *__NCDVersion = "<< RVL_SDK - NCD \trelease build: Mar  9 2007 15:08:17 (0x4199_60831) >>";
/* 0x806401F0 */ static u32 sFlags;
/* 0x806401F4 */ static NCDWork *sWork;

s32 NCDSetNwc24Permission(BOOL permission) {
    s32 result;

    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    s32 lockResult = NWC24iLockSocket();
    if (lockResult == NWC24_OK) {
        result = ExecConfigCommand("NCDSetNwc24Permission", NULL, NCD_IOCTLV_READ_CONFIG);
        if (result == 0) {
            sWork->mConfig.nwc24Permission = permission;
            result = ExecConfigCommand("NCDSetNwc24Permission", NULL, NCD_IOCTLV_WRITE_CONFIG);
        }
        NWC24iUnlockSocket();
    } else if (lockResult == NWC24_ERR_MUTEX) {
        result = NCD_RESULT_4;
    } else if (lockResult == NWC24_ERR_INPROGRESS) {
        result = NCD_RESULT_INPROGRESS;
    } else {
        result = NCD_ERR_IOS;
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDGetCurrentIfConfig(NCDIfConfig *config) {
    s32 result = 0;

    if (config == (void *)NULL) {
        return NCD_ERR_INVALID_ARGUMENT;
    }

    LockRight();
    result = ExecConfigCommand("NCDGetCurrentIfConfig", NULL, NCD_IOCTLV_READ_CONFIG);
    if (result == 0) {
        NCDConfig *current = &sWork->mConfig;
        s32 index = sResult.mValue;
        if (index < 0 || index >= 3) {
            result = NCD_ERR_NO_PROFILE;
        } else {
            NCDProfile *profile = &current->profiles[index];
            if (profile->flags & NCD_PROFILE_WIRED) {
                config->selectedMedia = NCD_MEDIA_WIRED;
                memcpy(&config->netif.wired, &profile->netif.wired, sizeof(config->netif.wired));
            } else {
                config->selectedMedia = NCD_MEDIA_WIRELESS;
                memcpy(&config->netif.wireless, &profile->netif.wireless, sizeof(config->netif.wireless));
            }
            config->linkTimeout = current->linkTimeout;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDGetCurrentIpConfig(NCDIpConfig *config) {
    s32 result = 0;

    if (config == (void *)NULL) {
        return NCD_ERR_INVALID_ARGUMENT;
    }

    LockRight();
    result = ExecConfigCommand("NCDGetCurrentIpConfig", NULL, NCD_IOCTLV_READ_CONFIG);
    if (result == 0) {
        NCDConfig *current = &sWork->mConfig;
        s32 index = sResult.mValue;
        if (index < 0 || index >= 3) {
            result = NCD_ERR_NO_PROFILE;
        } else {
            memcpy(&config->adjust, &current->profiles[index].adjust, sizeof(config->adjust));
            if (current->profiles[index].flags & NCD_PROFILE_DHCP) {
                config->useDhcp = TRUE;
                memcpy(&config->ip, &current->profiles[index].ip, sizeof(config->ip));
            } else {
                config->useDhcp = FALSE;
                memcpy(&config->ip, &current->profiles[index].ip, sizeof(config->ip));
            }
            if (current->profiles[index].flags & NCD_PROFILE_PROXY) {
                config->useProxy = TRUE;
                memcpy(&config->proxy, &current->profiles[index].proxy, sizeof(config->proxy));
            } else {
                config->useProxy = FALSE;
                memset(&config->proxy, 0, sizeof(config->proxy));
            }
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDGetLinkStatus() {
    s32 result;

    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sResult;
        sVector[0].length = sizeof(sResult);
        if (IOS_Ioctlv(fd, NCD_IOCTLV_GET_LINK_STATUS, 0, 1, sVector) < 0) {
            result = NCD_ERR_IOS;
        } else {
            result = sResult.mError;
            if (result == 0) {
                if (sResult.mValue >= 0) {
                    result = sResult.mValue;
                } else {
                    result = NCD_ERR_FAILED;
                }
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDiGetWirelessMacAddress(u8 *macAddress) {
    s32 result = 0;

    if (macAddress == (void *)NULL) {
        return NCD_ERR_INVALID_ARGUMENT;
    }
    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sResult;
        sVector[0].length = sizeof(sResult);
        sVector[1].base = sWork->mMacAddress;
        sVector[1].length = sizeof(sWork->mMacAddress);
        if (IOS_Ioctlv(fd, NCD_IOCTLV_GET_WIRELESS_MAC_ADDRESS, 0, 2, sVector) < 0) {
            result = NCD_ERR_IOS;
        } else {
            result = sResult.mError;
            if (result == 0) {
                memcpy(macAddress, sWork->mMacAddress, sizeof(sWork->mMacAddress));
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDLockWirelessDriver() {
    s32 result;

    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sResult;
        sVector[0].length = sizeof(sResult);
        if (IOS_Ioctlv(fd, NCD_IOCTLV_LOCK_WIRELESS_DRIVER, 0, 1, sVector) < 0) {
            result = NCD_ERR_IOS;
        } else {
            result = sResult.mError;
            if (result == 0) {
                if (sResult.mValue > 0) {
                    result = sResult.mValue;
                } else {
                    result = NCD_ERR_FAILED;
                }
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDUnlockWirelessDriver(s32 lockId) {
    s32 result;

    if (lockId <= 0) {
        return NCD_ERR_INVALID_ARGUMENT;
    }
    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sWork->mLockId;
        sVector[0].length = sizeof(sWork->mLockId);
        sVector[1].base = (u8 *)&sResult;
        sVector[1].length = sizeof(sResult);
        sWork->mLockId = lockId;
        if (IOS_Ioctlv(fd, NCD_IOCTLV_UNLOCK_WIRELESS_DRIVER, 1, 1, sVector) < 0) {
            result = NCD_ERR_IOS;
        } else {
            result = sResult.mError;
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

s32 NCDiGetEnabledConfigList(u32 *wired, u32 *wireless, u32 *other) {
    s32 result;
    u32 wiredList = 0;
    u32 wirelessList = 0;
    u32 otherList = 0;

    LockRight();
    result = ExecConfigCommand("NCDiGetEnabledConfigList", NULL, NCD_IOCTLV_READ_CONFIG);
    if (result == 0) {
        for (s32 i = 0; i < 3; i++) {
            const NCDProfile *profile = &sWork->mConfig.profiles[i];
            if (profile->flags & NCD_PROFILE_ENABLED) {
                if (profile->flags & NCD_PROFILE_WIRED) {
                    wiredList |= 1 << i;
                } else if (profile->netif.wireless.configMethod != NCD_CONFIG_METHOD_1) {
                    wirelessList |= 1 << i;
                } else {
                    otherList |= 1 << i;
                }
            }
        }
    }
    OSUnlockMutex(&sMutex);

    if (wired != NULL) {
        *wired = wiredList;
    }
    if (wireless != NULL) {
        *wireless = wirelessList;
    }
    if (other != NULL) {
        *other = otherList;
    }

    return result;
}

static NCDErr ExecConfigCommand(const char *caller, NCDConfig *config, s32 command) {
    s32 result = 0;

    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sWork->mConfig;
        sVector[0].length = sizeof(sWork->mConfig);
        sVector[1].base = (u8 *)&sResult;
        sVector[1].length = sizeof(sResult);
        switch (command) {
            case NCD_IOCTLV_READ_CONFIG:
            case NCD_IOCTLV_5:
                if (IOS_Ioctlv(fd, command, 0, 2, sVector) < 0) {
                    result = NCD_ERR_IOS;
                } else {
                    result = sResult.mError;
                    if (result == 0 && config != (void *)NULL) {
                        memcpy(config, &sWork->mConfig, sizeof(sWork->mConfig));
                    }
                }
                break;
            case NCD_IOCTLV_WRITE_CONFIG:
            case NCD_IOCTLV_6:
                if (config != (void *)NULL) {
                    memcpy(&sWork->mConfig, config, sizeof(sWork->mConfig));
                }
                if (IOS_Ioctlv(fd, command, 1, 1, sVector) < 0) {
                    result = NCD_ERR_IOS;
                } else {
                    result = sResult.mError;
                }
                break;
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

static void LockRight() {
    BOOL enabled = OSDisableInterrupts();

    if (!(sFlags & 1)) {
        OSRegisterVersion(__NCDVersion);
        OSInitMutex(&sMutex);
        u8 *low = (u8 *)OSRoundUp32B(IPCGetBufferLo());
        if ((u32)((u8 *)IPCGetBufferHi() - low) < sizeof(NCDWork)) {
            OSPanic("ncdsystem.c", 1448, "Could not reserve heap for NCD library from IPC arena");
        }
        IPCSetBufferLo(low + sizeof(NCDWork));
        sWork = (NCDWork *)low;
        memset(sWork, 0, sizeof(NCDWork));
        memset(&sResult, 0, sizeof(sResult));
        memset(sVector, 0, sizeof(sVector));
        sFlags |= 1;
    }
    OSRestoreInterrupts(enabled);

    OSLockMutex(&sMutex);
}
}
