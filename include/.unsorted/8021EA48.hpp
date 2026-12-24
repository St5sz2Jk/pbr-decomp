#pragma once

#include ".unsorted/8021D0E0.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

class GSobject;
class GStexture;

// Name known from RTTI.
// Draws a texture on every face of the volumes of an object, standing along the normal.
// size: 0x28
class Needles : public GSeffect {
public:
    /* 0x10 */ GSobject *_10;
    /* 0x14 */ GStexture *_14;
    /* 0x18 */ GScolor<u8> _18;
    /* 0x1C */ GSvec2 _1c; // width and height
    /* 0x24 */ u32 _24;    // the shape: 0 for two crossed quads, 1 for a pyramid

    Needles(GSobject *object, GStexture *texture);

    // TODO Names
    /* 0x14 */ virtual void _unkVirtual_4(GScamera *camera);
    /* 0x18 */ virtual ~Needles();

    void fn_8021EB98();
    void fn_8021F094();

    // TODO Name
    void set_18(const GScolor<u8> &value) {
        _18 = value;
    }
};
