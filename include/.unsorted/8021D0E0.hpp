#pragma once

#include "gs/render/GSrenderTarget.hpp"
#include "gs/scene/GShierMemObject.hpp"

#include <revolution.h>

class GScamera;

// Name known from RTTI.
// size: 0x10
class GSeffect : public GShierMemObject {
public:
    /* 0x0 */ GSeffect *_0; // the next effect
    /* 0x4 */ u32 _4;       // the key of the render target that the effect is attached to
    /* 0x8 */ bool _8;      // whether the effect is on

    GSeffect();

    // vtable pointer: 0xC
    // TODO Names
    /* 0x08 */ virtual bool _unkVirtual_1();
    /* 0x0C */ virtual void _unkVirtual_2();
    /* 0x10 */ virtual bool _unkVirtual_3(f32 deltaTime);
    /* 0x14 */ virtual void _unkVirtual_4(GScamera *camera);
    /* 0x18 */ virtual ~GSeffect();

    // TODO Name; turns the effect off.
    void stop() {
        if (_8) {
            GSrenderTarget::_unkFunc_2(_4);
            _unkVirtual_2();
            _8 = false;
        }
    }
};

void fn_8021D1D0(f32 deltaTime);
void fn_8021D294(GScamera *camera);
