#include ".unsorted/800324A8.hpp"

#include ".unsorted/80036F88.hpp"
#include ".unsorted/8004F37C.hpp"

#include "common.hpp"

// TODO Script functions of the light of 8004F37C.
BOOL fn_800324A8(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk8004F424 *owner = fn_8004F41C();
    if (!owner) {
        return TRUE;
    }
    Unk8004F4D4 *light = owner->fn_8004F4C4();
    if (!light) {
        return TRUE;
    }
    GScolor<u8> color;
    switch (command) {
        case 35: light->fn_8004F62C(args[1].toInt()); break;
        case 18:
            if (args[1]._0 == 0x21 && args[1]._4.asModel) {
                light->fn_8004FA7C(args[1]._4.asModel);
            }
            break;
        case 25:
            if (args[1]._0 == 0x21 && args[1]._4.asModel) {
                light->fn_8004FBB0(args[1]._4.asModel);
            }
            break;
        case 32: light->fn_8004FB10(); break;
        case 17: light->fn_8004FA38(args[1].toInt() != 0); break;
        case 19: light->fn_8004FCE0(*toVec(&args[1])); break;
        case 22: light->fn_8004FD5C(*toVec(&args[1]), args[2].toFloat(), args[3].toInt()); break;
        case 33: light->fn_8004FDF8(*toVec(&args[1])); break;
        case 34: light->fn_8004FE58(*toVec(&args[1]), args[2].toFloat(), args[3].toInt()); break;
        case 21:
            if (args[1]._0 == 0x21 && args[1]._4.asModel) {
                Unk80036F88 *object = args[1]._4.asModel;
                s32 kind = args[2].toInt();
                s32 flags = args[3].toInt();
                light->fn_8004FC14(fn_800398EC(object, kind), flags);
            }
            break;
        case 20:
            color = GScolor<u8>(args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            light->fn_8004FEF4(color);
            break;
        case 23:
            color = GScolor<u8>(args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            light->fn_8004FF8C(color, args[5].toFloat(), args[6].toInt());
            break;
        case 24: {
            GSvec rotation = *toVec(&args[1]);
            rotation.x = DEG_TO_RAD * rotation.x;
            rotation.y = DEG_TO_RAD * rotation.y;
            rotation.z = DEG_TO_RAD * rotation.z;
            light->fn_80050020(rotation);
            break;
        }
    }
    return TRUE;
}
