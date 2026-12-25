#include ".unsorted/801E0810.hpp"

#include ".unsorted/80032FE8.hpp"
#include ".unsorted/801FB42C.hpp"
#include "gs/render/GSrenderTarget.hpp"

#include <string.h>

#include "common.hpp"

// TODO role: takes a free entry from GSfilterModule::sInstance and sets its color
Unk801FB80C *fn_801E0810(GXColor *color, GStexture *arg1, u8 arg2, bool arg3) {
    if (GSfilterModule::sInstance == NULL) {
        return NULL;
    }

    Unk801FB80C *entry = GSfilterModule::sInstance->fn_801FB80C();
    if (entry == NULL) {
        return NULL;
    }

    entry->_1 = true;
    entry->_2 = arg2;
    entry->_3 = arg3;
    entry->_4 = arg1;
    if (arg3) {
        GSrenderTarget::_unkFunc_1(GSfilterModule::sInstance->_10);
    }
    *GSfilterModule::sInstance->getColor(entry) = *color;
    return entry;
}

// TODO role: gives an entry from fn_801E0810 back
void fn_801E0904(Unk801FB80C *entry) {
    if (entry->_1) {
        if (entry->_3) {
            GSrenderTarget::_unkFunc_2(GSfilterModule::sInstance->_10);
        }
        entry->_1 = false;
        entry->_4 = NULL;
    }
}

// TODO role: reads the color of an entry from fn_801E0810
void fn_801E0978(Unk801FB80C *entry, GXColor *color) {
    if (entry->_1) {
        *color = *GSfilterModule::sInstance->getColor(entry);
    } else {
        memset(color, 0, sizeof(GXColor));
    }
}

// TODO role: sets the color of an entry from fn_801E0810
void fn_801E09DC(Unk801FB80C *entry, GXColor *color) {
    if (entry->_1) {
        GXColor *dst = GSfilterModule::sInstance->getColor(entry);
        *dst = *color;
        DCFlushRange(dst, sizeof(GXColor));
    }
}
