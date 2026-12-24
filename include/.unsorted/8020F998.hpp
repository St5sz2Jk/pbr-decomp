#pragma once

#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/80211564.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GScamera;
class GSrenderLight;
class GStexture;

// TODO Name; how the particles of a peShapeContainer look. A curve is a factor, or NULL for 1.
// size: 0x80 or more
struct Unk8020F998Data {
    // 0x7: the shape, 0x20 and 0x40: the texture filters, 0x80: sorted by the distance, 0x100: mRotationCurves,
    // 0x200: lit, 0x400: with highlights, 0x800: hides the back faces, 0x1000 to 0x4000: random rotation,
    // 0x8000 to 0x20000: random spin, 0x40000 to 0x100000: random mirroring, 0x200000 to 0x1000000 and 0x8: the pass
    // that draws it, 0x2000000: ignores the depth
    /* 0x00 */ u32 mFlags;
    /* 0x04 */ GSvec mRotation;
    /* 0x10 */ GSvec mSpin;
    /* 0x1C */ GSvec mScale;
    /* 0x28 */ GSvec mScaleRange;
    /* 0x34 */ Unk80211564Curve *mRotationCurves[3];
    /* 0x40 */ Unk80211564Curve *mScaleCurves[3];
    /* 0x4C */ Unk80211760Curve *mColorCurve;
    /* 0x50 */ Unk80211564Curve *mAlphaCurve;
    /* 0x54 */ f32 mTubeRadius;
    /* 0x58 */ u8 mRings;
    /* 0x59 */ u8 mSides;
    /* 0x5C */ GSvec mLightPosition;
    /* 0x68 */ GScolor<u8> mAmbientColor;
    /* 0x6C */ GScolor<u8> mLightColor;
    /* 0x70 */ f32 mShininess;
    /* 0x74 */ union {
        GStexture *mTexture;
        s32 mEntryId; // in the file
    };
    /* 0x78 */ GSrenderLight *mLight;
    /* 0x7C */ GSrenderLight *mSpecLight;
};

// TODO Name; a particle of a peShapeContainer
// size: 0x98
struct Unk8020F998Entry : public Unk802078B8Entry {
    /* 0x30 */ Unk8020D130 mTransform;
    /* 0x58 */ GSquat mStartRotation;
    /* 0x68 */ GSquat mRotation;
    /* 0x78 */ GSvec mScale;
    /* 0x84 */ u32 mMirror; // bits 0 to 2: x, y, z
    /* 0x88 */ GSvec mSpin;
    /* 0x94 */ GScolor<u8> mColor;
};

// The name is from its RTTI. It draws each particle as a solid shape.
class peShapeContainer : public peContainer {
public:
    /* 0x20 */ Unk8020F998Data *mData;

    peShapeContainer(Unk802078B8Owner *owner, Unk8020F998Data *data, u32 count)
        : peContainer(owner, sizeof(Unk8020F998Entry), count) {
        mData = data;
    }

    // TODO Names
    /* 0x10 */ virtual u16 _unkVirtual_1(u32 count);
    /* 0x14 */ virtual void _unkVirtual_2(f32 deltaTime);
    /* 0x18 */ virtual void _unkVirtual_3(GScamera *camera);

private:
    BOOL fn_80210858();
    void fn_802113E8();
};
