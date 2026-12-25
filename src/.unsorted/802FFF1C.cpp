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

#define OPEN_SSL_IOS() IOS_Open("/dev/net/ssl", 0)

enum {
    SSL_IOCTL_NEW = 1,
    SSL_IOCTL_CONNECT,
    SSL_IOCTL_DO_HANDSHAKE,
    SSL_IOCTL_READ,
    SSL_IOCTL_WRITE,
    SSL_IOCTL_SHUTDOWN,
    SSL_IOCTL_SET_CLIENT_CERT,
    SSL_IOCTL_8,
    SSL_IOCTL_SET_ROOT_CA = 10,
    SSL_IOCTL_11,
};

#define MAX_IOS_VECS 4

// Copies of the certificates for the driver.
/* 0x8057B780 */ static OSMutex sMutex ALIGN32;
/* 0x8057B7A0 */ static u8 sClientCert[4096] ALIGN32;
/* 0x8057C7A0 */ static u8 sPrivateKey[4096] ALIGN32;
/* 0x8057D7A0 */ static u8 sRootCA[4096] ALIGN32;
/* 0x80640230 */ static BOOL sIsInitialized;

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/ssl/ssl_api.c; adapted to the older version in this game
static inline SSLResult SSL_read(s32 fd, SSLId i_sslId, char *o_buf, u32 i_bufSize);
static inline SSLResult SSL_write(s32 fd, SSLId i_sslId, const char *i_buf, u32 i_bufSize);
static inline u32 SSL_strnlen(const char *s, u32 n);

SSLId SSLNew(u32 i_verifyOption, const char *i_serverName) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        char server_name[SSL_SERVER_NAME_LENGTH];
        u32 name_len = SSL_strnlen(i_serverName, sizeof(server_name));
        SSLId ssl_id[SSL_MAX] ALIGN32;
        u32 verify_option[SSL_MAX] ALIGN32;
        s32 err;

        if (name_len == 0) {
            return SSL_RESULT_INVALID;
        }

        memset(server_name, 0, sizeof(server_name));
        if (name_len > SSL_SERVER_NAME_LENGTH) {
            name_len = SSL_SERVER_NAME_LENGTH;
        }

        memcpy(server_name, i_serverName, name_len);

        ssl_id[0] = SSL_RESULT_INVALID;
        verify_option[0] = i_verifyOption;

        vec[0].base = (u8 *)ssl_id;
        vec[0].length = sizeof(ssl_id);
        vec[1].base = (u8 *)verify_option;
        vec[1].length = sizeof(verify_option);
        vec[2].base = (u8 *)server_name;
        vec[2].length = sizeof(server_name);
        err = IOS_Ioctlv(fd, SSL_IOCTL_NEW, 1, 2, vec);

        IOS_Close(fd);

        return *(int *)vec[0].base;
    }
}

SSLResult SSLConnect(SSLId i_sslId, SSLSocket i_socket) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        SSLSocket socket[SSL_MAX] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        s32 err;

        *ssl_id = i_sslId;
        *socket = i_socket;
        *result = SSL_RESULT_INVALID;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);
        vec[2].base = (u8 *)socket;
        vec[2].length = sizeof(socket);
        err = IOS_Ioctlv(fd, SSL_IOCTL_CONNECT, 1, 2, vec);

        IOS_Close(fd);

        return *result;
    }
}

SSLResult SSLDoHandshake(SSLId i_sslId) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        s32 err;

        *ssl_id = i_sslId;
        *result = SSL_RESULT_INVALID;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);
        err = IOS_Ioctlv(fd, SSL_IOCTL_DO_HANDSHAKE, 1, 1, vec);

        IOS_Close(fd);

        return *result;
    }
}

SSLResult SSLRead(SSLId i_sslId, char *o_buf, u32 i_bufSize) {
    s32 fd = OPEN_SSL_IOS();
    SSLResult ret = SSL_RESULT_INVALID;

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        char tmp[32] ALIGN32;
        u32 align = (u32)o_buf & 31;
        u32 front_bytes = align != 0 ? (32 - align) : 0;
        u32 rest = i_bufSize;
        int total_read = 0;

        memset(tmp, 0, sizeof(tmp));
        if (front_bytes != 0) {
            if (front_bytes > i_bufSize) {
                front_bytes = i_bufSize;
            }
            ret = SSL_read(fd, i_sslId, tmp, front_bytes);
            if (ret > 0) {
                total_read += ret;
                memcpy(o_buf, tmp, ret);
                if (ret < front_bytes) {
                    IOS_Close(fd);
                    return total_read;
                } else {
                    o_buf += ret;
                    rest -= ret;
                }
            } else {
                IOS_Close(fd);
                return ret;
            }
        }

        if (rest != 0) {
            u32 body_bytes = (rest & ~31);
            if (body_bytes != 0) {
                ret = SSL_read(fd, i_sslId, o_buf, body_bytes);
                if (ret > 0) {
                    total_read += ret;
                    if (ret < body_bytes) {
                        IOS_Close(fd);
                        return total_read;
                    } else {
                        o_buf += ret;
                        rest -= ret;
                    }
                } else {
                    IOS_Close(fd);
                    if (total_read > 0) {
                        return total_read;
                    } else {
                        return ret;
                    }
                }
            }
        }
        if (rest != 0) {
            u32 back_bytes = (rest & 31);
            if (back_bytes != 0) {
                memset(tmp, 0, sizeof(tmp));
                ret = SSL_read(fd, i_sslId, tmp, back_bytes);
                if (ret > 0) {
                    total_read += ret;
                    memcpy(o_buf, tmp, ret);
                } else {
                    IOS_Close(fd);
                    if (total_read > 0) {
                        return total_read;
                    } else {
                        return ret;
                    }
                }
            }
        }

        if (total_read > 0) {
            ret = total_read;
        }
        IOS_Close(fd);
    }
    return ret;
}

SSLResult SSLWrite(SSLId i_sslId, const char *i_buf, u32 i_bufSize) {
    s32 fd;
    SSLResult ret;

    fd = OPEN_SSL_IOS();
    ret = SSL_RESULT_INVALID;
    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        char tmp[32] ALIGN32;
        u32 align;
        u32 front_bytes;
        u32 rest;
        int total_write;

        align = (u32)i_buf & 31;
        front_bytes = align != 0 ? (32 - align) : 0;
        rest = i_bufSize;
        total_write = 0;
        memset(tmp, 0, sizeof(tmp));
        if (front_bytes != 0) {
            if (front_bytes > i_bufSize) {
                front_bytes = i_bufSize;
            }
            memcpy(tmp, i_buf, front_bytes);
            ret = SSL_write(fd, i_sslId, tmp, front_bytes);
            if (ret > 0) {
                total_write += ret;
                if (ret < front_bytes) {
                    IOS_Close(fd);
                    return ret;
                } else {
                    i_buf += ret;
                    rest -= ret;
                }
            } else {
                IOS_Close(fd);
                return ret;
            }
        }
        if (rest != 0) {
            u32 body_bytes = (rest & ~31);
            if (body_bytes != 0) {
                ret = SSL_write(fd, i_sslId, i_buf, body_bytes);
                if (ret > 0) {
                    total_write += ret;
                    if (ret < body_bytes) {
                        IOS_Close(fd);
                        return total_write;
                    } else {
                        i_buf += ret;
                        rest -= ret;
                    }
                } else {
                    IOS_Close(fd);
                    if (total_write > 0) {
                        return total_write;
                    } else {
                        return ret;
                    }
                }
            }
        }
        if (rest != 0) {
            u32 back_bytes = (rest & 31);
            if (back_bytes != 0) {
                memset(tmp, 0, sizeof(tmp));
                memcpy(tmp, i_buf, back_bytes);
                ret = SSL_write(fd, i_sslId, tmp, back_bytes);
                if (ret > 0) {
                    total_write += ret;
                } else {
                    IOS_Close(fd);
                    if (total_write > 0) {
                        return total_write;
                    } else {
                        return ret;
                    }
                }
            }
        }
        if (total_write > 0) {
            ret = total_write;
        }
        IOS_Close(fd);
    }
    return ret;
}

SSLResult SSLShutdown(SSLId i_sslId) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        s32 err;

        *ssl_id = i_sslId;
        *result = SSL_RESULT_INVALID;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);

        err = IOS_Ioctlv(fd, SSL_IOCTL_SHUTDOWN, 1, 1, vec);
        IOS_Close(fd);

        return *result;
    }
}

// Prepares the buffers of the certificates on the first call.
static inline void initCertificates() {
    BOOL enabled = OSDisableInterrupts();

    if (!sIsInitialized) {
        SSL_InitMutex(&sMutex);
        memset(sClientCert, 0, sizeof(sClientCert));
        memset(sPrivateKey, 0, sizeof(sPrivateKey));
        memset(sRootCA, 0, sizeof(sRootCA));
        sIsInitialized = TRUE;
    }
    OSRestoreInterrupts(enabled);
}

SSLResult SSLSetClientCert(SSLId i_sslId,
                           const char *i_clientCertData,
                           u32 i_clientCertSize,
                           const char *i_privateKeyData,
                           u32 i_privateKeySize) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        s32 err;

        initCertificates();
        SSL_LockMutex(&sMutex);

        memcpy(sClientCert, i_clientCertData, i_clientCertSize);
        memcpy(sPrivateKey, i_privateKeyData, i_privateKeySize);

        *result = SSL_RESULT_INVALID;
        *ssl_id = i_sslId;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);
        vec[2].base = sClientCert;
        vec[2].length = i_clientCertSize;
        vec[3].base = sPrivateKey;
        vec[3].length = i_privateKeySize;

        err = IOS_Ioctlv(fd, SSL_IOCTL_SET_CLIENT_CERT, 1, 3, vec);
        SSL_UnlockMutex(&sMutex);
        IOS_Close(fd);

        return *result;
    }
}

// TODO: not in wii-ipl, follows its SSLSetBuiltinClientCert. The HTTP library calls it for a connection that uses the
// built-in client certificate.
SSLResult fn_80300964(SSLId i_sslId) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        s32 err;

        *result = SSL_RESULT_INVALID;
        *ssl_id = i_sslId;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);

        err = IOS_Ioctlv(fd, SSL_IOCTL_8, 1, 1, vec);
        IOS_Close(fd);

        return *result;
    }
}

SSLResult SSLSetRootCA(SSLId i_sslId, const char *i_rootCAData, u32 i_rootCASize) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        s32 err;

        initCertificates();
        SSL_LockMutex(&sMutex);

        memcpy(sRootCA, i_rootCAData, i_rootCASize);

        *result = SSL_RESULT_INVALID;
        *ssl_id = i_sslId;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);
        vec[2].base = sRootCA;
        vec[2].length = i_rootCASize;

        err = IOS_Ioctlv(fd, SSL_IOCTL_SET_ROOT_CA, 1, 2, vec);
        SSL_UnlockMutex(&sMutex);
        IOS_Close(fd);

        return *result;
    }
}

// TODO: not in wii-ipl, follows its SSLSetBuiltinRootCA. The HTTP library calls it for a connection that has no root
// certificate of its own.
SSLResult fn_80300B58(SSLId i_sslId) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        s32 err;

        *result = SSL_RESULT_INVALID;
        *ssl_id = i_sslId;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);

        err = IOS_Ioctlv(fd, SSL_IOCTL_11, 1, 1, vec);
        IOS_Close(fd);

        return *result;
    }
}

static inline SSLResult SSL_read(s32 fd, SSLId i_sslId, char *o_buf, u32 i_bufSize) {
    IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
    SSLId ssl_id[SSL_MAX] ALIGN32;
    SSLResult result[SSL_MAX] ALIGN32;
    s32 err;

    *ssl_id = i_sslId;
    *result = SSL_RESULT_INVALID;

    vec[0].base = (u8 *)result;
    vec[0].length = sizeof(result);
    vec[1].base = (u8 *)o_buf;
    vec[1].length = i_bufSize;
    vec[2].base = (u8 *)ssl_id;
    vec[2].length = sizeof(ssl_id);

    err = IOS_Ioctlv(fd, SSL_IOCTL_READ, 2, 1, vec);

    return *result;
}

static inline SSLResult SSL_write(s32 fd, SSLId i_sslId, const char *i_buf, u32 i_bufSize) {
    IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
    SSLId ssl_id[SSL_MAX] ALIGN32;
    SSLResult result[SSL_MAX] ALIGN32;
    s32 err;

    *ssl_id = i_sslId;
    *result = SSL_RESULT_INVALID;

    vec[0].base = (u8 *)result;
    vec[0].length = sizeof(result);
    vec[1].base = (u8 *)ssl_id;
    vec[1].length = sizeof(ssl_id);
    vec[2].base = (u8 *)i_buf;
    vec[2].length = i_bufSize;

    err = IOS_Ioctlv(fd, SSL_IOCTL_WRITE, 1, 2, vec);

    return *result;
}

static inline u32 SSL_strnlen(const char *s, u32 n) {
    int i;
    const char *t;

    for (i = 0, t = s; i < n && *t != 0; i++, t += 1) {}
    return t - s;
}

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/ssl/ssl_mutex.c
void SSL_InitMutex(OSMutex *mutex_p) {
    OSInitMutex(mutex_p);
}

void SSL_LockMutex(OSMutex *mutex_p) {
    OSLockMutex(mutex_p);
}

void SSL_UnlockMutex(OSMutex *mutex_p) {
    OSUnlockMutex(mutex_p);
}

// TODO: sets the key of an RC4 stream. Only the first 16 bytes of the key are used.
void fn_80300C10(Unk80300C10 *state, const u8 *key, u32 keySize) {
    s32 i;
    u8 keyIndex;
    u8 j;
    u8 value;

    if (keySize > 16) {
        keySize = 16;
    }

    u8 *table = state->mTable;
    state->mI = 0;
    state->mJ = 0;
    for (s32 index = 0; index < 256; index++) {
        table[index] = index;
    }

    j = 0;
    keyIndex = 0;
    for (i = 0; i < 256; i++) {
        value = table[i];
        j = j + value + key[keyIndex++];
        if (keyIndex == (u8)keySize) {
            keyIndex = 0;
        }
        table[i] = table[j];
        table[j] = value;
    }
}

// TODO: encrypts or decrypts a buffer with an RC4 stream.
void fn_80300E68(Unk80300C10 *state, u8 *dest, const u8 *source, u32 size) {
    u8 first;
    u8 second;
    u32 i;
    u32 j;
    u8 *table;

    if (size == 0) {
        return;
    }

    i = state->mI;
    j = state->mJ;
    table = state->mTable;
    while (size--) {
        i = (i + 1) & 0xFF;
        first = table[i];
        j = (j + first) & 0xFF;
        second = table[j];
        table[j] = first;
        table[i] = second;
        *dest++ = *source++ ^ table[(first + second) & 0xFF];
    }
    state->mI = i;
    state->mJ = j;
}
}
