#pragma once

#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/80211564.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GScamera;
class GSmodel;

// TODO Name; how the particles of a peModelContainer look. A curve is a factor, or NULL for 1.
// size: 0x60 or more
struct Unk8020B4F8Data {
    // 0x1: draws an effect of 8021C220.cpp instead of a model, 0x8: ends at the age _5C, 0x20: mRotationCurves,
    // 0x80 to 0x200: random rotation, 0x400 to 0x1000: random spin, 0x2000 to 0x8000: random mirroring,
    // 0x10000: sorted by the distance, 0x20000 and 0x40000: the pass that draws it
    /* 0x00 */ u32 mFlags;
    /* 0x04 */ GSvec mRotation;
    /* 0x10 */ GSvec mSpin;
    /* 0x1C */ GSvec mScale;
    /* 0x28 */ GSvec mScaleRange;
    /* 0x34 */ Unk80211564Curve *mRotationCurves[3];
    /* 0x40 */ Unk80211564Curve *mScaleCurves[3];
    /* 0x4C */ Unk80211760Curve *mColorCurve;
    /* 0x50 */ Unk80211564Curve *mAlphaCurve;
    /* 0x54 */ Unk80211564Curve *mBaseAlphaCurve;
    /* 0x58 */ union {
        GSmodel *mModel;
        u32 mEffect;  // 1 + the index of the effect
        s32 mEntryId; // in the file
    };
    /* 0x5C */ f32 _5C;
};

// TODO Name; a particle of a peModelContainer
// size: 0x98
struct Unk8020B4F8Entry : public Unk802078B8Entry {
    /* 0x30 */ Unk8020D130 mTransform;
    /* 0x58 */ s16 mUser;  // of the effect
    /* 0x5A */ u8 mMirror; // bits 0 to 2: x, y, z
    /* 0x5B */ u8 mBaseAlpha;
    /* 0x5C */ GScolor<u8> mColor;
    /* 0x60 */ GSquat mStartRotation;
    /* 0x70 */ GSquat mRotation;
    /* 0x80 */ GSvec mScale;
    /* 0x8C */ GSvec mSpin;
};

// The name is from its RTTI.
class peModelContainer : public peContainer {
public:
    /* 0x20 */ Unk8020B4F8Data *mData;

    peModelContainer(Unk802078B8Owner *owner, Unk8020B4F8Data *data, u32 count)
        : peContainer(owner, sizeof(Unk8020B4F8Entry), count) {
        mData = data;
    }

    // TODO Names
    /* 0x10 */ virtual u16 _unkVirtual_1(u32 count);
    /* 0x14 */ virtual void _unkVirtual_2(f32 deltaTime);
    /* 0x18 */ virtual void _unkVirtual_3(GScamera *camera);
    /* 0x1C */ virtual void fn_80207A3C();

private:
    BOOL fn_8020C750();
    void fn_8020C8B8();
};
