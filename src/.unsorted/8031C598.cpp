#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cstdio>
#include <cstring>
#include <revolution/os.h>

#define LIBRARY_NAME "RVLDWC"

extern "C" {

extern char lbl_8044C338[0xD8]; // name of a server of gt2 or of the matching
u32 lbl_806402D8;
extern char lbl_80620DE8[256];

// TODO Starts the library: keeps what the game gives and looks up the names of the servers. -1 when that fails.
s32 fn_8031C598(s32 arg0, const char *arg1, u32 gameCode, Unk8031C598Alloc alloc, Unk8031C598Free free) {
    char name[256];

    if (strcmp(LIBRARY_NAME, "RVLDWC") == 0) {
        OSRegisterVersion("<< RVL_SDK - DWC \trelease build: Mar 29 2007 17:04:21 (0x4199_60831) >>");
    } else if (strcmp(LIBRARY_NAME, "RVLDWC_DL") == 0) {
        OSRegisterVersion("<< RVL_SDK - DWCDL \trelease build: Mar 29 2007 17:04:21 (0x4199_60831) >>");
    } else {
        OSRegisterVersion("<< RVL_SDK - DWC \trelease build: Mar 29 2007 17:04:21 (0x4199_60831) >>");
    }
    fn_8031C8E0(alloc, free);
    fn_8033401C(arg0);
    lbl_806402D8 = gameCode;
    fn_803318F4();
    fn_803392F8(fn_8031C9A4, fn_8031CAB4, fn_8031C9F8, fn_8031CAD8);
    strcpy(lbl_80620DE8, arg1);
    if (arg0 == 0) {
        strcpy(lbl_8044C338, "sdkdev.gamespy.com");
    }
    if (fn_803380D8("gpcm.gs.nintendowifi.net") == NULL) {
        goto failed;
    }
    if (fn_803380D8("gpsp.gs.nintendowifi.net") == NULL) {
        goto failed;
    }
    if (fn_803380D8("gamestats.gs.nintendowifi.net") == NULL) {
        goto failed;
    }
    if (fn_803380D8("gamestats2.gs.nintendowifi.net") == NULL) {
        goto failed;
    }
    if (arg1 != NULL) {
        sprintf(name, "%s.available.gs.nintendowifi.net", arg1);
        if (fn_803380D8(name) == NULL) {
            goto failed;
        }
        sprintf(name, "%s.natneg1.gs.nintendowifi.net", arg1);
        if (fn_803380D8(name) == NULL) {
            goto failed;
        }
        sprintf(name, "%s.natneg2.gs.nintendowifi.net", arg1);
        if (fn_803380D8(name) == NULL) {
            goto failed;
        }
        sprintf(name, "%s.natneg3.gs.nintendowifi.net", arg1);
        if (fn_803380D8(name) == NULL) {
            goto failed;
        }
        sprintf(name, "%s.master.gs.nintendowifi.net", arg1);
        if (fn_803380D8(name) == NULL) {
            goto failed;
        }
        sprintf(name, "%s.gamestats.gs.nintendowifi.net", arg1);
        if (fn_803380D8(name) == NULL) {
            goto failed;
        }
        sprintf(name, "%s.gamestats2.gs.nintendowifi.net", arg1);
        if (fn_803380D8(name) == NULL) {
            goto failed;
        }
        sprintf(name, "%s.ms%d.gs.nintendowifi.net", arg1, hashText(arg1) % 20);
        if (fn_803380D8(name) == NULL) {
            goto failed;
        }
    }
    return 0;

failed:
    fn_8031CB34(DWC_WARN, "Failed to cache DNS query.\n");
    return -1;
}

// TODO Passes the functions that allocate and free memory to fn_803392F8.
void fn_8031C890() {
    fn_803392F8(fn_8031C9A4, fn_8031CAB4, fn_8031C9F8, fn_8031CAD8);
    fn_803380D8("clear");
}

// TODO Returns the game code given to fn_8031C598.
u32 fn_8031C8D8(void) {
    return lbl_806402D8;
}

} // extern "C"
