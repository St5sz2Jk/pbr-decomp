#include ".unsorted/8031C124.hpp"

extern "C" {

s32 lbl_806402D0;
s32 lbl_806402D4;

// TODO Reads the last error and its code, set by fn_8031C580.
s32 fn_8031C48C(s32 *code) {
    if (code != NULL) {
        *code = lbl_806402D4;
    }
    return lbl_806402D0;
}

// TODO Gives the last error, and the type of what the game has to do about it.
s32 fn_8031C4A4(s32 *code, s32 *type) {
    if (code != NULL) {
        *code = lbl_806402D4;
    }
    if (type != NULL) {
        switch (lbl_806402D0) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 8:  *type = 6; break;
            case 6:  *type = 3; break;
            case 7:  *type = 4; break;
            case 10:
            case 11:
            case 12:
            case 13: *type = 1; break;
            case 1:
            case 9:  *type = 7; break;
            case 14: *type = 5; break;
            case 15:
            case 17: *type = 6; break;
            case 16: *type = 2; break;
            default: *type = 0; break;
        }
    }
    return lbl_806402D0;
}

// TODO Clears the last error; error 9 stays.
void fn_8031C550() {
    if (lbl_806402D0 != 9) {
        lbl_806402D0 = 0;
        lbl_806402D4 = 0;
    }
}

// TODO Most entry points of the library do nothing while it returns TRUE.
BOOL fn_8031C56C() {
    return lbl_806402D0 != 0;
}

// TODO Sets the last error; error 9 stays.
void fn_8031C580(s32 error, s32 code) {
    if (lbl_806402D0 != 9) {
        lbl_806402D0 = error;
        lbl_806402D4 = code;
    }
}

} // extern "C"
