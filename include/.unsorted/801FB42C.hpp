#pragma once

#include ".unsorted/801FF308.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GSrenderModule.hpp"

#include <revolution.h>

class GStexture;

// A color that is drawn over the screen, or that is multiplied with it
// size: 0x8
struct Unk801FB80C {
    /* 0x0 */ u8 _0;
    /* 0x1 */ bool _1; // in use
    /* 0x2 */ u8 _2;
    /* 0x3 */ bool _3; // drawn with the first key of the module, else the second
    /* 0x4 */ GStexture *_4;
};

// Name known from RTTI
// Draws effects over the whole screen.
// size: 0x4A4
class GSfilterModule : public GSrenderModule {
public:
    /* 0x010 */ u32 _10;
    /* 0x014 */ u32 _14;
    /* 0x018 */ GSvertexFormat _18;
    /* 0x3EC */ Unk801FB80C *_3ec;
    /* 0x3F0 */ GXColor *_3f0;
    // The corners of the screen
    /* 0x3F4 */ s16 _3f4[4][2];
    /* 0x404 */ u8 _404[4][2];
    /* 0x40C */ u8 _40c; // the number of entries
    /* 0x40D */ u8 _40d; // draw the glow
    /* 0x40E */ u8 _40e; // draw the last frame over the screen
    /* 0x40F */ u8 _40f; // draw the depth of field
    /* 0x410 */ u8 _410;
    /* 0x411 */ u8 _411;
    /* 0x412 */ u8 _412;
    /* 0x413 */ u8 _413;
    /* 0x414 */ GStexture *_414; // the depth of the screen
    /* 0x418 */ GStexture *_418; // the color of the screen
    /* 0x41C */ GStexture *_41c;
    /* 0x420 */ GStexture *_420;
    /* 0x424 */ GSvec2 _424; // the center of the glow
    /* 0x42C */ f32 _42c;
    /* 0x430 */ u8 _430;
    /* 0x431 */ u8 _431;
    /* 0x434 */ s32 _434;
    /* 0x438 */ GSvec2 _438; // the center of the depth of field
    /* 0x440 */ f32 _440;
    /* 0x444 */ f32 _444;
    /* 0x448 */ u8 _448;
    /* 0x44C */ s32 _44c;
    /* 0x450 */ f32 _450;
    /* 0x454 */ bool _454; // _418 has a frame
    /* 0x458 */ Unk801FF308 _458;

    static GSfilterModule *sInstance;

    GSfilterModule(u32 count);

    /* 0x08 */ virtual void update(f32 deltaTime);
    /* 0x10 */ virtual void fn_80236AE4(GScamera *camera);
    /* 0x14 */ virtual ~GSfilterModule();

    // TODO Names
    Unk801FB80C *fn_801FB80C();
    void fn_801FB83C();
    void fn_801FB8EC();
    void fn_801FB9AC();
    void fn_801FBEEC(const GSvec2 *center, u8 size, f32 strength, bool depth);
    void fn_801FC264(u8 size, f32 strength, bool depth);
    void fn_801FC920();
    void fn_801FCEE4();
    void fn_801FDA58(bool first);
    void fn_801FE14C();
    void fn_801FE2BC();
    void fn_801FEAE0(bool first);
    void fn_801FEE2C(bool first);
    void fn_801FEF68();

    void set_10(u32 key) {
        _10 = key;
    }

    void set_14(u32 key) {
        _14 = key;
    }

    void set_40e(u8 arg0) {
        if (_418) {
            _40e = arg0;
        } else {
            _40e = 0;
        }
    }

    GXColor *getColor(Unk801FB80C *entry) {
        return entry->_1 ? &_3f0[entry->_0] : NULL;
    }
};
