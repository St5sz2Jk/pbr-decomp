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

s32 NHTTPi_SocOpen(NHTTPRequest *request) {
    s32 socket = fn_802F61FC(SO_PF_INET, SO_SOCK_STREAM, 0);
    int receiveBufferSize = 0;
    if (request != NULL) {
        receiveBufferSize = request->mReceiveBufferSize;
    }
    if (socket >= 0 && receiveBufferSize != 0) {
        SOSetSockOpt(socket, SO_SOL_SOCKET, SO_SO_RCVBUF, &receiveBufferSize, sizeof(receiveBufferSize));
    }
    return socket;
}

s32 NHTTPi_SocClose(Unk802FFEEC *lock, NHTTPRequest *request, s32 socket) {
    NHTTPi_lockReqList(lock);
    if (request->mSslId > 0) {
        SSLShutdown(request->mSslId);
        request->mSslId = -1;
    }
    NHTTPi_unlockReqList(lock);
    return SOClose(socket);
}

s32 NHTTPi_SocConnect(Unk802FFED0 *arg0, Unk802FFEEC *lock, NHTTPRequest *request, s32 socket, u32 address, s32 port) {
    SOSockAddrIn sockAddr;
    sockAddr.len = sizeof(sockAddr);
    sockAddr.family = SO_PF_INET;
    sockAddr.port = SOHtoNs(port);
    sockAddr.addr.addr = address;
    if (SOConnect(socket, &sockAddr) < 0) {
        return request->mIsCanceled ? UNK802F9978_CANCELED : UNK802F9978_FAILED;
    }
    if (request->mIsHttps && !request->mHasProxy) {
        return fn_802F9A38(arg0, lock, request, socket);
    }
    return 0;
}

// TODO: starts SSL on a connected socket.
s32 fn_802F9A38(Unk802FFED0 *arg0, Unk802FFEEC *lock, NHTTPRequest *request, s32 socket) {
    BOOL isDone = FALSE;
    request->mSslId = SSLNew(request->mVerifyOption, request->mHostName);
    if (request->_C8 == 1) {
        fn_80300964(request->mSslId);
    } else if (request->mClientCert != NULL && request->mPrivateKey != NULL) {
        SSLSetClientCert(request->mSslId,
                         request->mClientCert,
                         request->mClientCertSize,
                         request->mPrivateKey,
                         request->mPrivateKeySize);
    }
    if (request->mRootCA != NULL) {
        SSLSetRootCA(request->mSslId, request->mRootCA, request->mRootCASize);
    } else {
        fn_80300B58(request->mSslId);
    }
    if (SSLConnect(request->mSslId, socket) < -1) {
        return UNK802F9978_FAILED;
    }
    while (!isDone) {
        Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
        s32 result = SSLDoHandshake(request->mSslId);
        NHTTPi_SetSSLError(arg0, result);
        if (connection != NULL) {
            connection->mSslError = result;
        }
        switch (result) {
            case 0:  isDone = TRUE; break;
            case -2:
            case -3:
            case -7: break;
            default: return UNK802F9978_FAILED;
        }
    }
    return 0;
}

// TODO: receives data. The parts of dest that are not aligned to 32 bytes go through an aligned buffer.
s32 fn_802F9B80(s32 socket, char *dest, s32 size, s32 flags) {
    char buffer[DEFAULT_ALIGN] ALIGN32;
    u32 chunkSize = (u32)dest % DEFAULT_ALIGN ? DEFAULT_ALIGN - (u32)dest % DEFAULT_ALIGN : 0;
    s32 total = 0;
    s32 received;
    NHTTPi_memclr(buffer, sizeof(buffer));
    if (chunkSize != 0) {
        if (chunkSize > size) {
            chunkSize = size;
        }
        received = SORecv(socket, buffer, chunkSize, flags);
        if (received > 0) {
            total = received;
            NHTTPi_memcpy(dest, buffer, received);
            if (received < chunkSize) {
                return total;
            }
            dest += received;
            size -= received;
        } else {
            return received;
        }
    }
    if (size > 0) {
        u32 middleSize = size & ~(DEFAULT_ALIGN - 1);
        if (middleSize != 0) {
            received = SORecv(socket, dest, middleSize, flags);
            if (received > 0) {
                total += received;
                if (received < middleSize) {
                    return total;
                }
                dest += received;
                size -= received;
            } else {
                if (total > 0) {
                    return total;
                }
                return received;
            }
        }
    }
    if (size > 0) {
        u32 endSize = size & (DEFAULT_ALIGN - 1);
        if (endSize != 0) {
            NHTTPi_memclr(buffer, sizeof(buffer));
            received = SORecv(socket, buffer, endSize, flags);
            if (received > 0) {
                total += received;
                NHTTPi_memcpy(dest, buffer, received);
            } else {
                if (total > 0) {
                    return total;
                }
                return received;
            }
        }
    }
    return total;
}

// TODO: receives data, through SSL when mSslId is set. The three errors UNK802F9D24 return 0.
s32 fn_802F9D24(const NHTTPRequest *request, s32 socket, char *dest, s32 size, s32 flags) {
    s32 received;
    if (request->mSslId > 0) {
        received = SSLRead(request->mSslId, dest, size);
    } else {
        received = fn_802F9B80(socket, dest, size, flags);
    }
    if (received < 0) {
        if (request->mIsCanceled) {
            return UNK802F9978_CANCELED;
        }
        if (request->mSslId > 0) {
            if (received == UNK802F9D24_SSL_7 || received == UNK802F9D24_SSL_6) {
                return 0;
            }
        } else if (received == UNK802F9D24_SOCKET_56) {
            return 0;
        }
        return UNK802F9978_FAILED;
    }
    return received;
}

// Sends data. The parts that are not aligned to 32 bytes go through an aligned buffer.
s32 NHTTPi_SocSend_sub(s32 socket, const char *data, s32 size, s32 flags) {
    char buffer[DEFAULT_ALIGN] ALIGN32;
    u32 chunkSize = (u32)data % DEFAULT_ALIGN ? DEFAULT_ALIGN - (u32)data % DEFAULT_ALIGN : 0;
    s32 total = 0;
    s32 sent;
    NHTTPi_memclr(buffer, sizeof(buffer));
    if (chunkSize != 0) {
        if (chunkSize > size) {
            chunkSize = size;
        }
        NHTTPi_memcpy(buffer, data, chunkSize);
        sent = SOSend(socket, buffer, chunkSize, flags);
        if (sent > 0) {
            total = sent;
            if (sent < chunkSize) {
                return sent;
            }
            data += sent;
            size -= sent;
        } else {
            return sent;
        }
    }
    if (size > 0) {
        u32 middleSize = size & ~(DEFAULT_ALIGN - 1);
        if (middleSize != 0) {
            sent = SOSend(socket, data, middleSize, flags);
            if (sent > 0) {
                total += sent;
                if (sent < middleSize) {
                    return total;
                }
                data += sent;
                size -= sent;
            } else {
                if (total > 0) {
                    return total;
                }
                return sent;
            }
        }
    }
    if (size > 0) {
        u32 endSize = size & (DEFAULT_ALIGN - 1);
        if (endSize != 0) {
            NHTTPi_memclr(buffer, sizeof(buffer));
            NHTTPi_memcpy(buffer, data, endSize);
            sent = SOSend(socket, buffer, endSize, flags);
            if (sent > 0) {
                total += sent;
            } else {
                if (total > 0) {
                    return total;
                }
                return sent;
            }
        }
    }
    return total;
}

// Sends data, through SSL when mSslId is set. The three errors UNK802F9D24 return 0.
s32 NHTTPi_SocSend(const NHTTPRequest *request, s32 socket, const char *data, s32 size, s32 flags) {
    s32 sent;
    if (request->mSslId > 0) {
        sent = SSLWrite(request->mSslId, data, size);
    } else {
        sent = NHTTPi_SocSend_sub(socket, data, size, flags);
    }
    if (sent < 0) {
        if (request->mIsCanceled) {
            return UNK802F9978_CANCELED;
        }
        if (request->mSslId > 0) {
            if (sent == UNK802F9D24_SSL_7 || sent == UNK802F9D24_SSL_6) {
                return 0;
            }
        } else if (sent == UNK802F9D24_SOCKET_56) {
            return 0;
        }
        return UNK802F9978_FAILED;
    }
    return sent;
}

void NHTTPi_SocCancel(Unk802FFEEC *lock, NHTTPRequest *, s32 socket) {
    NHTTPi_lockReqList(lock);
    if (socket >= 0) {
        SOShutdown(socket, 2);
    }
    NHTTPi_unlockReqList(lock);
}

u32 NHTTPi_resolveHostname(NHTTPRequest *request, const char *name) {
    u32 address = 0;
    SOAddrInfo *info;
    if (SOGetAddrInfo(name, NULL, NULL, &info) == 0) {
        NHTTPi_memcpy(&address, &static_cast<SOSockAddrIn *>(info->addr)->addr, sizeof(address));
        SOFreeAddrInfo(info);
    } else {
        address = 0;
    }
    return address;
}
}
