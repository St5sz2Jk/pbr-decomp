#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>

#define LOCAL_ADDRESS 0x7F000001 // 127.0.0.1
#define ADDRESS_TIME_LIMIT 10000 // ms

extern Unk80335EE8 *lbl_80640410; // Unk8035B548
extern Unk8035A8F4 lbl_80621418;
extern s32 lbl_8063E770;                 // socket for fn_8035B128, or -1. No code stores another value
extern s32 lbl_8063E774;                 // the same
extern Unk8035A8F4Kind lbl_8063E778;     // from lbl_80621418, UNK_8035A8F4_UNKNOWN at the start
extern Unk8035A8F4Ports lbl_80640424;    // from lbl_80621418
extern u32 lbl_80640428;                 // time at which fn_8035B128 starts to count. No code writes it
extern Unk8035B128Callback lbl_8064042C; // No code writes it

// TODO Name: frees lbl_80640410
void fn_8035ABB4() {
    if (lbl_80640410 != NULL) {
        fn_80335E54(lbl_80640410);
        lbl_80640410 = NULL;
    }
}

// TODO Name: the same as fn_8035A530
u32 fn_8035ABE8() {
    SOHostEnt *entry;
    SOInAddr *address;
    u32 result = 0;

    entry = fn_803388DC();
    if (entry == NULL) {
        return 0;
    }
    for (s32 i = 0;; i++) {
        address = (SOInAddr *)entry->addrList[i];
        if (address == NULL) {
            break;
        }
        if (address->addr != SOHtoNl(LOCAL_ADDRESS)) {
            result = address->addr;
            if (fn_80338A90(address)) {
                return result;
            }
        }
    }
    return result;
}

// TODO Name: reads messages for 10 seconds, then gives the result to lbl_8064042C
BOOL fn_8035B128(s32 socket) {
    BOOL waiting = TRUE;

    if (socket != -1) {
        if (fn_80338FD8() - lbl_80640428 < ADDRESS_TIME_LIMIT) {
            waiting = fn_8035A8F0(socket, &lbl_80621418);
        } else {
            waiting = FALSE;
        }
        if (!waiting) {
            BOOL success = fn_8035A8F4(&lbl_80621418);
            lbl_8064042C(success, lbl_80621418);
            lbl_8063E778 = lbl_80621418._8C;
            lbl_80640424 = lbl_80621418._90;
            if (lbl_8063E770 != -1) {
                fn_80337BFC(lbl_8063E770);
            }
            lbl_8063E770 = -1;
            if (lbl_8063E774 != -1) {
                fn_80337BFC(lbl_8063E774);
            }
            lbl_8063E774 = -1;
        }
    }
    return waiting;
}

static inline Unk8035B548 *findNegotiation(s32 id) {
    if (lbl_80640410 == NULL) {
        return NULL;
    }
    for (s32 i = 0; i < fn_80335EE8(lbl_80640410); i++) {
        Unk8035B548 *negotiation = (Unk8035B548 *)fn_80335EF0(lbl_80640410, i);
        if (negotiation->_08 == id) {
            return negotiation;
        }
    }
    return NULL;
}

// TODO Name: ends the negotiation with a number
void fn_8035B548(s32 id) {
    Unk8035B548 *negotiation = findNegotiation(id);

    if (negotiation == NULL) {
        return;
    }
    if (negotiation->_00 != -1) {
        fn_80337BFC(negotiation->_00);
    }
    negotiation->_00 = -1;
    negotiation->_10 = UNK_8035B548_END;
}

// TODO Name: calls fn_8035B5F4 for each negotiation
void fn_8035BADC() {
    if (lbl_80640410 == NULL || fn_80335EE8(lbl_80640410) == 0) {
        fn_8035B5F4(NULL);
        return;
    }
    for (s32 i = fn_80335EE8(lbl_80640410) - 1; i >= 0; i--) {
        fn_8035B5F4((Unk8035B548 *)fn_80335EF0(lbl_80640410, i));
    }
}
