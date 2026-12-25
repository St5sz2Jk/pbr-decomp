#include ".unsorted/8005018C.hpp"

#include ".unsorted/80032FE8.hpp"
#include ".unsorted/801FB42C.hpp"
#include "gs/GScache.hpp"

#include "common.hpp"

// TODO Name: called with 1 or 2 by six units
void fn_8005018C(s32 arg0, f32 arg1) {
    if (GSfilterModule::sInstance->_458._10) {
        GSfilterModule::sInstance->fn_801FEF68();
    }

    // Each group of stores reads GSfilterModule::sInstance again, as if the original wrote it through four inline
    // accessors.
    switch (arg0) {
        case 1: {
            GSfilterModule *object = GSfilterModule::sInstance;
            object->_458._0 = arg1;
            object->_458._8 = 0;
            object->_458._9 = 0;
            object = GSfilterModule::sInstance;
            object->_458._a = 0x17;
            object->_458._4 = arg1;
            object = GSfilterModule::sInstance;
            object->_458._3c.r = 0;
            object->_458._3c.g = 0;
            object->_458._3c.b = 0;
            object->_458._3c.a = 0xFF;
            GStexture *file = (GStexture *)GScache::getCachedFile(10, 0x1B7A0C00);
            object = GSfilterModule::sInstance;
            object->_458._44 = 0;
            object->_458._48 = file;
            break;
        }
        case 2: {
            GSfilterModule *object = GSfilterModule::sInstance;
            object->_458._0 = arg1;
            object->_458._8 = 1;
            object->_458._9 = 1;
            object = GSfilterModule::sInstance;
            object->_458._a = 0x17;
            object->_458._4 = arg1;
            object = GSfilterModule::sInstance;
            object->_458._3c.r = 0;
            object->_458._3c.g = 0;
            object->_458._3c.b = 0;
            object->_458._3c.a = 0xFF;
            GStexture *file = (GStexture *)GScache::getCachedFile(10, 0x1B7A0C00);
            object = GSfilterModule::sInstance;
            object->_458._44 = 0;
            object->_458._48 = file;
            break;
        }
        default: return;
    }

    GSfilterModule::sInstance->fn_801FEE2C(true);
}

// TODO Name: polled by six units; fn_801FEFFC advances 0x474 up to 0x478, which fn_801FEE2C copies from 0x458
BOOL fn_800502BC() {
    if (GSfilterModule::sInstance->_458._10) {
        f32 diff = GSfilterModule::sInstance->_458._1c - GSfilterModule::sInstance->_458._20;
        return diff < 1e-5f && diff > -1e-5f;
    }
    return FALSE;
}
