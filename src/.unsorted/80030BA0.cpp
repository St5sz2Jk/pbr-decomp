#include ".unsorted/80030BA0.hpp"

#include ".unsorted/800447E4.hpp"

#include "common.hpp"

// TODO Script functions of an Unk80044A04.
BOOL fn_80030BA0(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk8063EAA8 *texts = fn_80044848();
    Unk80044A04 *text;
    if (command != 1) {
        if (args[0]._0 != 0x2B) {
            return TRUE;
        }
        text = texts->get_780(args[0]._4.asInt);
        if (!text) {
            return TRUE;
        }
    } else {
        return TRUE;
    }
    switch (command) {
        case 17: text->_00 = args[1].toInt() != 0; break;
        case 18: text->_18 = args[1].toInt(); break;
        case 19: text->setPosition(args[1].toFloat(), args[2].toFloat()); break;
        case 20: text->setPosition((s16)args[1].toInt(), (s16)args[2].toInt()); break;
        case 21: {
            s32 r = args[1].toInt();
            s32 g = args[2].toInt();
            s32 b = args[3].toInt();
            s32 a = args[4].toInt();
            text->_10 = (r << 24) | (g << 16) | (b << 8) | a;
            break;
        }
        case 23: text->fn_80044A9C(args[1].toInt(), (const void *)args[2].toInt()); break;
        case 22: text->fn_80044A8C(args[1].toInt(), args[2].toInt() != 0); break;
        case 32: {
            char format[0x50];
            char buffer[0x50];
            if (fn_80027B4C(script, buffer, sizeof(buffer), toString(&args[1], format), &args[2])) {
                text->fn_80044A98(buffer);
            }
            break;
        }
    }
    return TRUE;
}
