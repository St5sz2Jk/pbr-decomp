#pragma once

#include "gs/GScolor.hpp"

#include <revolution/types.h>

class GStexture;

// TODO Names; a fade of the screen, with a transition that draws over it
// Size: 0x4C
struct Unk801FF308 {
    // The settings for the next fade
    /* 0x00 */ f32 _0; // the seconds that the fade takes
    /* 0x04 */ f32 _4; // the seconds that the transition takes
    /* 0x08 */ bool _8;
    /* 0x09 */ bool _9;
    /* 0x0A */ u16 _a;
    // The fade that runs
    /* 0x0C */ u16 _c;   // the kind of the transition, 0 for none
    /* 0x0E */ bool _e;  // the fade stays when its time is over
    /* 0x0F */ bool _f;  // drawn with the first key of the module, else the second
    /* 0x10 */ bool _10; // the fade runs
    /* 0x11 */ bool _11; // the color is drawn
    /* 0x12 */ bool _12; // fade out, else in
    /* 0x14 */ f32 _14;  // the frames that the last update took
    /* 0x18 */ f32 _18;  // the frames since the start
    /* 0x1C */ f32 _1c;  // the seconds since the start
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24; // the seconds since the start of the transition
    /* 0x28 */ f32 _28;
    /* 0x2C */ bool _2c; // the screen must be copied before the transition is drawn
    /* 0x2D */ bool _2d; // the screen is copied after the transition is drawn
    /* 0x2E */ bool _2e;
    /* 0x2F */ bool _2f;
    /* 0x30 */ f32 _30; // added to _34 per frame, until that is _38
    /* 0x34 */ f32 _34;
    /* 0x38 */ f32 _38;
    /* 0x3C */ GScolor<u8> _3c;
    /* 0x40 */ GStexture *_40; // the copy of the screen
    /* 0x44 */ u32 _44;
    /* 0x48 */ GStexture *_48; // the picture of the transition
};

struct GSvec2;

u8 fn_801FF308(f32 first, f32 second);
void fn_801FF33C(GStexture *texture);
void fn_801FF50C(f32 angle, const GSvec2 *size, const GSvec2 *scale, const GSvec2 *center, u8 alpha);
void fn_801FFBC0(Unk801FF308 *fade);
void fn_801FFBE4(Unk801FF308 *fade);
