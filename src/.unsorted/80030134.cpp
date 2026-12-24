#include ".unsorted/80030134.hpp"

#include ".unsorted/800447E4.hpp"

#include "common.hpp"

// TODO Script functions that get one of the texts of Unk8063EAA8 by its index.
BOOL fn_80030134(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk8063EAA8 *texts = fn_80044848();
    switch (command) {
        case 17:
            if (texts->get_000(args[1].toInt())) {
                result->_0 = 0x2A;
                result->_2 = 0;
                result->_4.asInt = args[1].toInt();
            }
            break;
        case 18:
            if (texts->get_780(args[1].toInt())) {
                // Not 0x2B, which fn_80030BA0 asks for
                result->_0 = 0x2A;
                result->_2 = 0;
                result->_4.asInt = args[1].toInt();
            }
            break;
    }
    return TRUE;
}
