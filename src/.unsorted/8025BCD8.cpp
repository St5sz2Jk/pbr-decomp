#include ".unsorted/8025B6E8.hpp"
#include ".unsorted/8025DCC0.hpp"
#include ".unsorted/8025E348.hpp"
#include ".unsorted/8031C124.hpp"

#include <cstring>
#include <revolution/os.h>

/* 0x80502530 */ OSMutex lbl_80502530;
/* 0x8063F960 */ s32 lbl_8063F960;

// TODO Name; allocation callback of the SO library
void *fn_8025BCD8(u32 name, s32 size) {
    void *block = NULL;
    if (size > 0) {
        OSLockMutex(&lbl_80502530);
        block = fn_8025E47C(size);
        OSUnlockMutex(&lbl_80502530);
    }
    return block;
}

// TODO Name; free callback of the SO library
void fn_8025BD40(u32 name, void *block, s32 size) {
    if (block != NULL && size > 0) {
        OSLockMutex(&lbl_80502530);
        fn_8025E4D0(block);
        OSUnlockMutex(&lbl_80502530);
    }
}

// TODO Name; error of the last fn_8025BDA4
s32 fn_8025BD9C() {
    return lbl_8063F960;
}

// TODO Name; starts the SO library
BOOL fn_8025BDA4() {
    OSInitMutex(&lbl_80502530);

    OSReport("SOInit() ");
    SOLibraryConfig config;
    memset(&config, 0, sizeof(config));
    config.alloc = fn_8025BCD8;
    config.free = fn_8025BD40;
    s32 result = SOInit(&config);
    if (result != 0) {
        OSReport("failed (%d)\n", result);
        lbl_8063F960 = result;
        return FALSE;
    }
    OSReport("success\n");

    OSReport("SOStartup() ");
    result = SOStartup();
    if (result != 0) {
        OSReport("SOFinish() ");
        SOFinish();
        OSReport("failed (%d)\n", result);
        lbl_8063F960 = result;
        return FALSE;
    }
    OSReport("success\n");
    lbl_8063F960 = 0;
    return TRUE;
}

// TODO Name; stops the SO library
void fn_8025BEB4() {
    OSReport("SOCleanup() ");
    SOCleanup();
    OSReport("SOFinish() ");
    SOFinish();
    OSReport("Done\n");
}
