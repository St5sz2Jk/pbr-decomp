#pragma once

#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/8020D250.hpp"
#include ".unsorted/80211564.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GScamera;
class GStexture;

// TODO Name; how a peParticleStripContainer looks. A curve is a factor, or NULL for 1.
// size: 0x38 or more
struct Unk8020EB1CData {
    // 0x7: the blend mode, 0x10 and 0x20: the texture filters, 0x300: the wrap mode, 0x400: mTextures, 0x800: random
    // first frame, 0x1000: the frames change, 0x2000: with a transition, 0x4000: the particle is in the middle of its
    // line, 0x8000 and 0x20000: mirrors the texture, 0x10000: the strip has the texture once, 0x40000: a second color,
    // 0x1000000: ignores the depth, 0x2000000: the length goes by the index and is not random, 0x4000000: mFrameTime is
    // a time and not a number of cycles, 0x100000 to 0x800000 and 0x40: the pass that draws it
    /* 0x00 */ u32 mFlags;
    /* 0x04 */ f32 mFrameTime;
    /* 0x08 */ Unk80211760Curve *mColorCurve;
    /* 0x0C */ Unk80211760Curve *mColor2Curve;
    /* 0x10 */ Unk80211564Curve *mAlphaCurve;
    /* 0x14 */ f32 mEndV;
    /* 0x18 */ f32 mStartV;
    /* 0x1C */ union {
        GStexture *mTexture;
        Unk8020D250Textures *mTextures;
        s32 mEntryId; // in the file
    };
    /* 0x20 */ GSvec mDirection;
    /* 0x2C */ f32 mLength;
    /* 0x30 */ f32 mLengthRange;
    /* 0x34 */ f32 _34; // the chance that the frames run forwards
};

// TODO Name; a particle of a peParticleStripContainer: a line across the strip
// size: 0x5C
struct Unk8020EB1CEntry : public Unk802078B8Entry {
    /* 0x30 */ GSvec mLine;
    /* 0x3C */ GSvec mStart;
    /* 0x48 */ GSvec mEnd;
    /* 0x54 */ GScolor<u8> mColor;
    /* 0x58 */ GScolor<u8> mColor2;
};

// The name is from its RTTI. It draws a strip through all of its particles.
class peParticleStripContainer : public peContainer {
public:
    /* 0x20 */ Unk8020EB1CData *mData;
    /* 0x24 */ f32 mTimeLeft;
    /* 0x28 */ u8 mFirstFrame;
    /* 0x29 */ u8 _29; // 0x1: the frames run backwards

    peParticleStripContainer(Unk802078B8Owner *owner, Unk8020EB1CData *data, u32 count);

    // TODO Names
    /* 0x0C */ virtual void fn_80207A30();
    /* 0x10 */ virtual u16 _unkVirtual_1(u32 count);
    /* 0x14 */ virtual void _unkVirtual_2(f32 deltaTime);
    /* 0x18 */ virtual void _unkVirtual_3(GScamera *camera);

private:
    BOOL fn_8020F2D4();
};
