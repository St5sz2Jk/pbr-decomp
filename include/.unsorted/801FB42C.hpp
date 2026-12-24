#pragma once

#include "gs/render/GSrenderModule.hpp"

#include <revolution/types.h>

struct Unk8063F410;

// size: 0x8
struct Unk801FB80C {
    /* 0x0 */ u8 _0;
    /* 0x1 */ bool _1;
    /* 0x2 */ u8 _2;
    /* 0x3 */ bool _3;
    /* 0x4 */ u32 _4;
};

// TODO role: returns the first entry of module->_3ec whose _1 is clear, or NULL
Unk801FB80C *fn_801FB80C(Unk8063F410 *module);

void fn_801FEE2C(Unk8063F410 *arg0, u8 arg1);
void fn_801FEF68(Unk8063F410 *arg0);

// Name known from RTTI
// size: 0x4A4
class GSfilterModule : public GSrenderModule {
    /* 0x010 */ u32 _10;
    /* 0x014 */ u32 _14;
    /* 0x018 */ u8 _unk18[0x48C];

public:
    GSfilterModule(u32 arg0);

    void set_10(u32 key) {
        _10 = key;
    }

    void set_14(u32 key) {
        _14 = key;
    }
};
