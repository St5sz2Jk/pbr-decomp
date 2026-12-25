#include ".unsorted/8031C124.hpp"

#include <revolution/nwc24.h>
#include <revolution/os.h>
#include <revolution/vf.h>

extern "C" {

s32 lbl_80640338; // whether lbl_80640340 is set
u64 lbl_80640340; // user ID of the console

void fn_8031A564(); // TODO Name: ends the use of VF

// TODO Returns the user ID of the console from WiiConnect24 and keeps it.
u64 fn_803318F4() {
    BOOL isAvailable;
    NWC24Err result;
    void *work;

    if (lbl_80640338 == 0) {
        isAvailable = VFIsAvailable();
        work = fn_8031C93C(3, 0x4000, 32);
        lbl_80640338 = 1;
        if (isAvailable != TRUE) {
            VFInit();
        }
        while (TRUE) {
            result = NWC24OpenLib(work);
            if (result != NWC24_ERR_BUSY) {
                break;
            }
            OSSleepTicks(OSMillisecondsToTicks(1));
        }
        if (result == NWC24_OK || result == NWC24_ERR_LIB_OPENED) {
            if (NWC24GetMyUserId(&lbl_80640340) == NWC24_OK) {
                fn_8031CB34(DWC_UTIL, " get console friend code = %016lld\n", lbl_80640340);
            } else {
                fn_8031CB34(DWC_UTIL, " failed to get console friend code.\n");
                lbl_80640340 = 0;
            }
        } else {
            fn_8031CB34(DWC_UTIL, " failed to open NWC24.[%d]\n", result);
            lbl_80640340 = 0;
        }
        if (result == NWC24_OK) {
            NWC24CloseLib();
        }
        if (isAvailable != TRUE) {
            fn_8031A564();
        }
        fn_8031C988(3, work, 0x4000);
    }
    return lbl_80640340;
}

} // extern "C"
