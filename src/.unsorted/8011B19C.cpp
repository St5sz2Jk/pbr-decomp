#include ".unsorted/8011B19C.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/80116708.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80131CF0.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include "gs/GSrender.hpp"

#include "common.hpp"

// TODO Name: runs the states 0x5F to 0x82 of the main menu, for fn_80106128: the single and double battles, the save of
// the game, and the reception of a team from a Nintendo DS.
void fn_8011B19C() {
    switch (lbl_8063D540->_0dc) {
        case 0x5F: {
            BOOL isEvent = FALSE;
            fn_8011C974()->_0014 = 20;
            if (fn_800E5224(8, -1) >= 20 && fn_80162A90(496) == 0) {
                fn_80162940(496, 1, true);
            }
            if (fn_800E5224(8, -1) >= 40 && fn_80162A90(498) == 0) {
                fn_80162940(498, 1, true);
            }
            if (fn_800E5224(8, -1) >= 60 && fn_80162A90(500) == 0) {
                fn_80162940(500, 1, true);
            }
            if (fn_80162A90(9) != 0 && (fn_80162A90(496) == 1 || fn_80162A90(498) == 1 || fn_80162A90(500) == 1) &&
                fn_8013A6CC()) {
                fn_80118070(lbl_8063D540, FALSE);
                lbl_8063D540->fn_8011563C(8);
                lbl_8063D540->fn_80115ECC(0);
                lbl_8063D540->_220_12 = 1;
                lbl_8063D540->_220_11 = 1;
                lbl_8063D540->_20e = 0;
                lbl_8063D540->fn_801166A4(7, 0);
                lbl_8063D540->_0dc = 0x27A;
                break;
            }
            switch (fn_80162A90(605)) {
                case 1:
                    fn_80116434();
                    lbl_8063D540->fn_80115ECC(4);
                    lbl_8063D540->_0dc = 0x267;
                    isEvent = TRUE;
                    break;
            }
            if (isEvent) {
                break;
            }
            fn_80118070(lbl_8063D540, TRUE);
            lbl_8063D540->_12c = 9;
            lbl_8063D540->fn_8011563C(8);
            fn_80162940(6, 2, true);
            lbl_8063D540->fn_801166A4(5, 1);
            fn_80253DB0(lbl_8063D540->_084[5], 10, 0);
            lbl_8063D540->_0dc = 0x60;
            switch (lbl_8063D540->_0e1) {
                case 1: lbl_8063D540->_118 = 0x2B2F; break;
                case 2: lbl_8063D540->_118 = 0x2B30; break;
                case 3: lbl_8063D540->_118 = 0x462A; break;
            }
            if (fn_80162A90(388) == 0) {
                lbl_8063D540->_118 = 0;
                lbl_8063D540->_220_8 = 1;
            }
            break;
        }
        case 0x60:
            if (fn_80253DD0(lbl_8063D540->_084[5]) == 3) {
                lbl_8063D540->_0dc = 0x61;
                fn_800598F8(0, 0);
                fn_800599C0(99);
                fn_800599C8(1, 0, 0, 2, 3, 0);
                fn_800599C8(2, 0, 1, 0, 99, 0);
                fn_800599C8(3, 1, 0, 2, 99, 0);
                fn_800599C8(99, 2, 3, 0, 0, 0);
                lbl_8063D540->_0e0 = lbl_8063D540->_0e1;
                if (fn_80162A90(388) == 0) {
                    lbl_8063D540->_0dc = 0x1AA;
                }
            }
            break;
        case 0x61: {
            u32 button = fn_80059A6C(1, lbl_8063D540->_0e0, 0, 1);
            if (button == 0) {
                break;
            }
            if (button & 0x80000000) {
                switch ((u16)button) {
                    case 1:
                        fn_80253DB0(lbl_8063D540->_084[5], 4, 0);
                        fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                        lbl_8063D540->_0dc = 0x62;
                        lbl_8063D540->_0e1 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D540->_084[5], 5, 0);
                        fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                        lbl_8063D540->_0dc = 0x62;
                        lbl_8063D540->_0e1 = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8063D540->_084[5], 6, 0);
                        fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                        lbl_8063D540->_0dc = 0x62;
                        lbl_8063D540->_0e1 = 3;
                        break;
                    case 99:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D540->_084[5], 8, 0);
                        fn_80253DB0(lbl_8063D540->_084[7], 1, 0);
                        lbl_8063D540->_0dc = 0x62;
                        lbl_8063D540->_0e1 = 0xFF;
                        break;
                }
            } else {
                switch (button) {
                    case 1:
                        fn_80253DB0(lbl_8063D540->_084[5], 0, 0);
                        fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                        lbl_8063D540->_118 = 0x2B2F;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D540->_084[5], 1, 0);
                        fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                        lbl_8063D540->_118 = 0x2B30;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8063D540->_084[5], 2, 0);
                        fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                        lbl_8063D540->_118 = 0x462A;
                        break;
                    case 99:
                        fn_80253DB0(lbl_8063D540->_084[5], 8, 0);
                        fn_80253DB0(lbl_8063D540->_084[7], 0, 0);
                        lbl_8063D540->_118 = 0;
                        break;
                }
            }
            break;
        }
        case 0x62:
            if (lbl_8063D540->_0e1 == 0xFF) {
                if (fn_80253DD0(lbl_8063D540->_084[7]) == 3) {
                    fn_80253DB0(lbl_8063D540->_084[5], 9, 0);
                    fn_80253DB0(lbl_8063D540->_084[7], 3, 0);
                    fn_80253DB0(lbl_8063D540->_084[9], 1, 0);
                    lbl_8063D540->_0dc = 0x64;
                }
            } else if (fn_80253DD0(lbl_8063D540->_084[5]) == 3) {
                if (lbl_8063D540->_0e1 == 1 && !fn_8015E610()) {
                    fn_80253DB0(lbl_8063D540->_084[5], 9, 0);
                    fn_80253DB0(lbl_8063D540->_084[7], 3, 0);
                    lbl_8063D540->_0dc = 0x63;
                    lbl_8063D540->_220_12 = 1;
                    lbl_8063D540->_220_11 = 0;
                } else {
                    fn_80056274();
                    lbl_8063D540->_0dc = 0x65;
                }
            }
            break;
        case 0x63:
            if (fn_80253DD0(lbl_8063D540->_084[5]) == 3) {
                fn_80162940(605, 1, true);
                lbl_8063D540->fn_801166A4(5, 0);
                lbl_8063D540->fn_801166A4(7, 0);
                lbl_8063D540->_0dc = 0x5F;
            }
            break;
        case 0x64:
            if (fn_80253DD0(lbl_8063D540->_084[5]) == 3) {
                lbl_8063D540->fn_801166A4(5, 0);
                lbl_8063D540->_0dc = 0x2B;
                fn_80162940(6, 9, true);
                lbl_8063D540->fn_801166A4(7, 0);
                lbl_8063D540->fn_801166A4(9, 0);
                lbl_8063D540->_0dc = 0x2B;
                lbl_8063D540->_0e1 = 4;
            }
            break;
        case 0x65:
            if (fn_800562F8()) {
                lbl_8063D540->fn_801166A4(5, 0);
                lbl_8063D540->_0dc = 0x2B;
                fn_80162940(6, 9, true);
                switch (lbl_8063D540->_0e1) {
                    case 1:
                        lbl_8063D540->_0dc = 0x66;
                        lbl_8063D540->_220_15 = 0;
                        break;
                    case 2:
                        lbl_8063D540->_0dc = 0x0;
                        fn_80162940(609, 0, true);
                        lbl_8063D540->_220_15 = 0;
                        fn_80162940(24, 1, true);
                        if (fn_800E5224(7, -1) == 0) {
                            fn_80162940(24, 2, true);
                        }
                        fn_800E6228(4, 0, 0, 1);
                        break;
                    case 3:
                        lbl_8063D540->_0dc = 0x70;
                        lbl_8063D540->fn_80114A70(false);
                        fn_800579FC(2);
                        lbl_8063D540->fn_801166A4(30, 1);
                        lbl_8063D540->fn_80116688(30, 4);
                        fn_800562BC();
                        lbl_8063D540->_220_15 = 0;
                        lbl_8063D540->_12c = 10;
                        break;
                }
            }
            break;
        case 0x66:
            if (fn_8015E610()) {
                lbl_8063D540->fn_801166A4(7, 0);
                lbl_8063D540->fn_801166A4(9, 0);
                lbl_8063D540->_220_15 = 0;
                lbl_8063D540->fn_80114A70(false);
                fn_800579FC(2);
                lbl_8063D540->fn_801166A4(17, 1);
                lbl_8063D540->fn_80116688(17, 6);
                fn_800562BC();
                lbl_8063D540->_0dc = 0x67;
                fn_80162940(605, 1, true);
            } else {
                lbl_8063D540->_0dc = 0x6E;
            }
            break;
        case 0x67:
            if (fn_80253DD0(lbl_8063D540->_084[17]) == 3 && fn_800562F8()) {
                lbl_8063D540->_0dc = 0x69;
                fn_800598F8(0, 0);
                fn_800599C8(3, 0, 4, 4, 0, 0);
                fn_800599C8(4, 0, 3, 3, 0, 0);
            }
            break;
        case 0x69: {
            u32 button = fn_80059A6C(0, 3, 0, 1);
            if (button == 0) {
                break;
            }
            if (button & 0x80000000) {
                switch ((u16)button) {
                    case 3:
                        fn_80253DB0(lbl_8063D540->_084[17], 2, 0);
                        lbl_8063D540->_0dc = 0x6A;
                        lbl_8063D540->_0e1 = 3;
                        fn_800097F0();
                        break;
                    case 4:
                        fn_80253DB0(lbl_8063D540->_084[17], 3, 0);
                        lbl_8063D540->_0dc = 0x6A;
                        lbl_8063D540->_0e1 = 4;
                        break;
                }
            } else {
                switch (button) {
                    case 3: fn_80253DB0(lbl_8063D540->_084[17], 0, 0); break;
                    case 4: fn_80253DB0(lbl_8063D540->_084[17], 1, 0); break;
                }
            }
            break;
        }
        case 0x6A:
            if (fn_80253DD0(lbl_8063D540->_084[17]) == 3) {
                if (lbl_8063D540->_0e1 == 3) {
                    fn_80253DB0(lbl_8063D540->_084[17], 5, 0);
                }
                lbl_8063D540->_0dc = 0x68;
            }
            break;
        case 0x68:
            if (lbl_8063D540->_0e1 == 3) {
                if (fn_80253DD0(lbl_8063D540->_084[17]) == 3) {
                    lbl_8063D540->fn_801166A4(17, 0);
                    lbl_8063D540->_0dc = 0x6B;
                }
            } else {
                lbl_8063D540->_0dc = 0x6E;
            }
            break;
        case 0x6B:
            fn_800097F0();
            fn_8015E634(3, TRUE);
            lbl_8063D540->_0dc = 0x6C;
            break;
        case 0x6C:
            if (fn_8015E784()) {
                lbl_8063D540->_0dc = 0x6D;
                lbl_8063D540->_1ec = 300;
                fn_800097D8();
            }
            break;
        case 0x6D:
            if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                lbl_8063D540->_1ec--;
                if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                    lbl_8063D540->_1ec = 0;
                }
                if (lbl_8063D540->_1ec == 0) {
                    lbl_8063D540->_0dc = 0x6E;
                }
            }
            break;
        case 0x6E:
            fn_80056274();
            lbl_8063D540->_0dc = 0x6F;
            break;
        case 0x6F:
            if (fn_800562F8()) {
                if (lbl_8063D540->_0e1 == 4) {
                    lbl_8063D540->fn_801166A4(17, 0);
                }
                lbl_8063D540->_0e1 = 1;
                fn_800562BC();
                lbl_8063D540->_0dc = 0x5F;
                fn_80057FB4(2);
            }
            break;
        case 0x70:
            if (fn_800562F8()) {
                fn_800097F0();
                lbl_8063EF48 = &lbl_80480650;
                lbl_8063D540->_0dc = 0x71;
                fn_800598F8(0, 0);
                fn_800599C8(10, 0, 0, 11, 0, 0);
                fn_800599C8(11, 0, 10, 99, 0, 0);
                fn_800599C8(99, 0, 11, 0, 0, 0);
                lbl_8063D540->_0e0 = 10;
            }
            break;
        case 0x71: {
            u32 button = fn_80059A6C(0x29, lbl_8063D540->_0e0, 0, 1);
            if (button & 0x80000000) {
                switch ((u16)button) {
                    case 99:
                    case 0xFFFF:
                        lbl_8063D540->fn_80116688(7, 1);
                        lbl_8063D540->fn_80116688(30, 4);
                        fn_8005A4CC(2);
                        lbl_8063D540->_0dc = 0x74;
                        fn_80056274();
                        break;
                    case 10:
                        lbl_8063D540->fn_80116688(7, 3);
                        lbl_8063D540->fn_80116688(30, 5);
                        fn_8005A4CC(1);
                        lbl_8063D540->_0dc = 0x72;
                        lbl_8063D540->_0e2 = 1;
                        break;
                    case 11:
                        lbl_8063D540->fn_80116688(7, 3);
                        lbl_8063D540->fn_80116688(30, 5);
                        fn_8005A4CC(1);
                        lbl_8063D540->_0dc = 0x72;
                        lbl_8063D540->_0e2 = 2;
                        break;
                }
            } else {
                switch ((u16)button) {
                    case 99:
                        lbl_8063D540->fn_80116688(7, 0);
                        lbl_8063D540->fn_80116688(30, 4);
                        break;
                    case 10:
                        lbl_8063D540->fn_80116688(7, 2);
                        lbl_8063D540->fn_80116688(30, 0);
                        break;
                    case 11:
                        lbl_8063D540->fn_80116688(7, 2);
                        lbl_8063D540->fn_80116688(30, 2);
                        break;
                }
            }
            break;
        }
        case 0x72:
            if (fn_80253DD0(lbl_8063D540->_084[30]) == 3) {
                lbl_8063D540->fn_801166A4(30, 0);
                lbl_8063D540->fn_801166A4(7, 0);
                lbl_8063D540->fn_801166A4(9, 0);
                if (lbl_8063D540->_0e2 == 1) {
                    fn_801613BC(lbl_8063EF48, 3, TRUE);
                } else {
                    fn_801613BC(lbl_8063EF48, 4, TRUE);
                }
                lbl_8063D540->_0dc = 0x73;
            }
            break;
        case 0x74:
            if (fn_800562F8()) {
                lbl_8063D540->_12c = 9;
                fn_800E7044();
                fn_800562BC();
                fn_800097D8();
                fn_80057FB4(2);
                lbl_8063D540->fn_80114A70(true);
                lbl_8063D540->fn_801166A4(30, 0);
                lbl_8063D540->_0e1 = 2;
                lbl_8063D540->_0dc = 0x5F;
                lbl_8063D540->_0e1 = 3;
            }
            break;
        case 0x73: {
            BOOL isDone = TRUE;
            switch (fn_80161504()) {
                case 0:
                    fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
                    fn_800564B8(1, 0x550E);
                    isDone = FALSE;
                    break;
                case 1:
                    fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
                    fn_800564B8(1, 0x550E);
                    if (lbl_8063EF48 != NULL) {
                        switch (fn_800E60BC(lbl_8063EF48, 2)) {
                            case 0: lbl_8063D540->_0dc = 0x81; break;
                            case 2: lbl_8063D540->_0e2 |= 0x80;
                            case 1:
                                lbl_8063D540->_0dc = 0x77;
                                lbl_8063EF48->_545_7_6 = 2;
                                fn_8011C99C(1, lbl_8063EF48);
                                break;
                        }
                    } else {
                        lbl_8063D540->_0dc = 0xFFFFFFFF;
                    }
                    break;
                case -1: lbl_8063D540->_0dc = 0x7A; break;
                case -2: lbl_8063D540->_0dc = 0x7B; break;
                case -3: lbl_8063D540->_0dc = 0x7C; break;
                case -5: lbl_8063D540->_0dc = 0x7E; break;
                case -6: lbl_8063D540->_0dc = 0x7F; break;
                case -7: lbl_8063D540->_0dc = 0x80; break;
                default: lbl_8063D540->_0dc = 0x7D; break;
            }
            if (isDone) {
                fn_800097D8();
            }
            break;
        }
        case 0x75:
            lbl_8063D540->_0dc = 0x74;
            fn_80056274();
            break;
        case 0x76:
            fn_800564B8(1, 0x2F16);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x77:
            fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
            fn_800564B8(1, 0x5152);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x78;
                lbl_8063EF50 = GSrender::sInstance->getTime();
            }
            break;
        case 0x78:
            lbl_8063D540->_0dc = 0x79;
            fn_8000B170(606, 0, 1.0f);
            break;
        case 0x79:
            if (lbl_8063D540->_0e2 & 0x80) {
                fn_800564B8(1, 0x5156);
            } else {
                fn_800564B8(1, 0x5155);
            }
            if (GSrender::sInstance->getTime() - lbl_8063EF50 >= 1.0 && fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x7A:
            fn_800564B8(1, 0x2F17);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x7B:
            fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
            fn_800564B8(1, 0x514D);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x7C:
            fn_800564B8(1, 0x2F17);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x7D:
            fn_800564B8(1, 0x2F17);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x7E:
            fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
            fn_800564B8(1, 0x514F);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x7F:
            fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
            fn_800564B8(1, 0x5151);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x80:
            fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
            fn_800564B8(1, 0x5150);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
        case 0x81:
            fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
            fn_800564B8(1, 0x5153);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x82;
            }
            break;
        case 0x82:
            fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D540->_0e2 & 0xF));
            fn_800564B8(1, 0x5154);
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D540->_0dc = 0x75;
            }
            break;
    }
}

// TODO Name: gives the texts of the layout 30 of the main menu, and removes the texture of its element 4;
// fn_801043E0 registers it.
void fn_8011C788(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 1, 0); break;
        case 9:
            if (fn_80058BA4() == 0) {
                element->_24[1] = -1.0f;
            }
            fn_80253EB4(handle, element, 2, 0x515E);
            break;
        case 12:
            if (fn_80058BA4() == 0) {
                element->_24[1] = -1.0f;
            }
            fn_80253EB4(handle, element, 2, 0x515F);
            break;
        case 6: fn_80253EB4(handle, element, 2, 0x5163); break;
    }
}

// TODO Name: gives the corners of the two buttons of the layout 30 of the main menu; fn_801043E0 registers it.
void fn_8011C87C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(10, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(11, &quad);
            break;
        case 8:
        case 11: break;
    }
}
