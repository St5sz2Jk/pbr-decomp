// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/include/revolution/so/SOOption.h
#ifndef REVOLUTION_SO_OPTION_H
#define REVOLUTION_SO_OPTION_H

#include <revolution/types.h>

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

typedef struct IPAddrEntry {
    u8 addr[4];       // 0x00
    u8 netMask[4];    // 0x04
    u8 bcastAddr[4];  // 0x08
} IPAddrEntry;

int SOGetSockOpt(int s, int level, int optname, void* optval, int* optlen);
int SOSetSockOpt(int s, int level, int optname, const void* optval, int optlen);
int SOGetInterfaceOpt(void* unk, int level, int optname, void* optval, int* optlen);
// TODO Names: opens, listens and accepts
int fn_802F61FC(int pf, int type, int protocol);
int fn_802F6374(int s, int arg1);
int fn_802F6428(int s, void* sockAddr);
int SOGetSockName(int s, void* sockAddr);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // REVOLUTION_SO_OPTION_H
