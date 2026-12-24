#pragma once

#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/80211564.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GScamera;
class GStexture;

// TODO Name; the frames of an animated texture
struct Unk8020D250Textures {
    /* 0x00 */ u32 mCount;
    /* 0x04 */ GStexture *mTextures[1];
};

// TODO Name; how the particles of a peParticleContainer look. A curve is a factor, or NULL for 1.
// size: 0x5C or more
struct Unk8020D250Data {
    // 0x7: the blend mode, 0x10: rotated before it is scaled, 0x20: can turn backwards, 0x40: random angle,
    // 0x80 and 0x100: the texture filters, 0x200: faces the camera, 0x400: but stays upright, 0x3000 and 0xC000: the
    // wrap modes, 0x10000: mAngleCurve, 0x40000: mOffset, 0x80000: sorted by the distance, 0x100000: mTextures,
    // 0x200000: random first frame, 0x400000: the frames change, 0x800000: with a transition, 0x1000000: mFrameTime is
    // a time and not a number of cycles, 0x2000000: a second color, 0x4000000: ignores the depth, 0x8000000 to
    // 0x40000000 and 0x800: the pass that draws it
    /* 0x00 */ u32 mFlags;
    /* 0x04 */ GSvec2 mSize;
    /* 0x0C */ GSvec2 mSizeRange;
    /* 0x14 */ Unk80211564Curve *mWidthCurve;
    /* 0x18 */ Unk80211564Curve *mHeightCurve;
    /* 0x1C */ GSvec2 mOffset;
    /* 0x24 */ f32 _24; // the angle around the axis to the camera, or the first of the two angles
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 mAngle;
    /* 0x30 */ f32 mSpin;
    /* 0x34 */ f32 mSpinRange;
    /* 0x38 */ f32 mFrameTime;
    /* 0x3C */ Unk80211564Curve *mAngleCurve;
    /* 0x40 */ Unk80211760Curve *mColorCurve;
    /* 0x44 */ Unk80211760Curve *mColor2Curve;
    /* 0x48 */ Unk80211564Curve *mAlphaCurve;
    /* 0x4C */ s16 mLeft;
    /* 0x4E */ s16 mTop;
    /* 0x50 */ s16 mRight;
    /* 0x52 */ s16 mBottom;
    /* 0x54 */ union {
        GStexture *mTexture;
        Unk8020D250Textures *mTextures;
        s32 mEntryId; // in the file
    };
    /* 0x58 */ f32 _58; // the chance that the frames run forwards
};

// TODO Name; a particle of a peParticleContainer
// size: 0x68
struct Unk8020D250Entry : public Unk802078B8Entry {
    /* 0x30 */ u16 mFlags; // 0x1: turns backwards, 0x2: the frames run backwards
    /* 0x32 */ u8 mFirstFrame;
    /* 0x34 */ GSvec2 mStartSize;
    /* 0x3C */ f32 mStartAngle;
    /* 0x40 */ f32 mAngle;
    /* 0x44 */ f32 mSpin;
    /* 0x48 */ GSvec mWorldPosition;
    /* 0x54 */ f32 mRotation;
    /* 0x58 */ GSvec2 mSize;
    /* 0x60 */ GScolor<u8> mColor;
    /* 0x64 */ GScolor<u8> mColor2;
};

// The name is from its RTTI. It draws each particle as a rectangle.
class peParticleContainer : public peContainer {
public:
    /* 0x20 */ Unk8020D250Data *mData;

    peParticleContainer(Unk802078B8Owner *owner, Unk8020D250Data *data, u32 count);

    // TODO Names
    /* 0x10 */ virtual u16 _unkVirtual_1(u32 count);
    /* 0x14 */ virtual void _unkVirtual_2(f32 deltaTime);
    /* 0x18 */ virtual void _unkVirtual_3(GScamera *camera);

private:
    BOOL fn_8020E554();
    void fn_8020E8F8();
};
