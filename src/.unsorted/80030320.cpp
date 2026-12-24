#include ".unsorted/80030320.hpp"

#include ".unsorted/800447E4.hpp"

#include "common.hpp"

// TODO Script functions of an Unk80044B64.
BOOL fn_80030320(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk8063EAA8 *texts = fn_80044848();
    Unk80044B64 *text;
    if (command != 1) {
        if (args[0]._0 != 0x2A) {
            return TRUE;
        }
        text = texts->get_000(args[0]._4.asInt);
        if (!text) {
            return TRUE;
        }
    } else {
        return TRUE;
    }
    switch (command) {
        case 17: text->fn_80044C20(args[1].toInt()); break;
        case 18: text->_00 = args[1].toInt() != 0; break;
        case 19: {
            f32 x = args[1].toFloat();
            f32 y = args[2].toFloat();
            text->_08 = x;
            text->_0c = y;
            break;
        }
        case 20: text->fn_80044D14(args[1].toFloat(), args[2].toFloat(), args[3].toFloat(), args[4].toInt()); break;
        case 21: text->_1c = args[1].toInt(); break;
        case 23: {
            s32 r = args[1].toInt();
            s32 g = args[2].toInt();
            s32 b = args[3].toInt();
            s32 a = args[4].toInt();
            text->_10.r = r;
            text->_10.g = g;
            text->_10.b = b;
            text->_10.a = a;
            break;
        }
        case 24: text->_01 = args[1].toInt(); break;
        case 25: {
            s32 r = args[1].toInt();
            s32 g = args[2].toInt();
            s32 b = args[3].toInt();
            s32 a = args[4].toInt();
            text->_14.r = r;
            text->_14.g = g;
            text->_14.b = b;
            text->_14.a = a;
            break;
        }
        case 26: {
            s32 r = args[1].toInt();
            s32 g = args[2].toInt();
            s32 b = args[3].toInt();
            s32 a = args[4].toInt();
            text->_18.r = r;
            text->_18.g = g;
            text->_18.b = b;
            text->_18.a = a;
            break;
        }
        case 27: text->fn_80044C98(args[1].toInt()); break;
        case 28:
            if (args[1].toInt()) {
                text->_20 |= 1;
            } else {
                text->_20 &= ~1;
            }
            break;
        case 29:
            if (args[1].toInt() == 0) {
                text->_20 &= ~0x80;
            } else {
                text->_20 |= 0x80;
            }
            break;
        case 30: result->setInt(text->fn_80044CD0()); break;
        case 31: text->fn_80044C8C(args[1].toInt(), (const void *)args[2].toInt()); break;
    }
    return TRUE;
}
