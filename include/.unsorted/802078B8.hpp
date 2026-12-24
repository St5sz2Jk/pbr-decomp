#pragma once

#include ".unsorted/8020CA38.hpp"
#include "gs/GScolor.hpp"
#include "gs/scene/GSextMemObject.hpp"

#include <revolution/types.h>

class GScamera;

struct Unk80211564Curve;
struct Unk80211760Curve;
struct Unk802068D0Node;
class peContainer;
class peRecoilContainer;

// TODO Name; where new particles start (in Unk802078B8FC::mPositionShape) or how they fly off (mVelocityShape). The
// kinds have their own data after the flags.
struct Unk80207C4CShape {
    // for a position: 0x3: the kind (0: circle, 1: cone, 3: ring), 0x10 to 0x80: a value goes along with the time and
    // is not random, 0x100: does not move with the emitter
    // for a velocity: 0x2: along the direction of the position, 0x10: is not turned with the emitter, 0x20: the speed
    // goes along with the time and is not random
    /* 0x00 */ u16 mFlags;
    /* 0x02 */ u8 _unk02[0x2];
};

// TODO Name; the data of an emitter
// size: 0x158
struct Unk802078B8FC {
    // 0x1: starts again at the end, 0x2: does not turn, 0x4: gives its velocity to the particles, 0x8 to 0x20: random
    // rotation, 0x40: each entry of the container has its own transform of the emitter, 0x80: mRotation changes, 0x100:
    // the target of the pull is not turned with the emitter, 0x200: collides with volumes, 0x400: the entries turn
    // towards their velocity, 0x800: reports the collisions, 0x10000: pulls towards a point, 0x20000: the target is
    // scaled with the emitter, 0x40000: sorted by the distance, 0x100000 to 0x400000: random mirroring, 0x2000, 0x4000,
    // 0x8000, 0x800000 and 0x1000000: the pass that draws it
    /* 0x00 */ u32 mFlags;
    /* 0x04 */ u32 mMaxCount;
    /* 0x08 */ f32 _08;    // the time between two particles
    /* 0x0C */ f32 mCount; // particles per second, or at once if the two times are 0
    /* 0x10 */ f32 mCountRange;
    /* 0x14 */ Unk80211564Curve *mCountCurve;
    /* 0x18 */ f32 mStartTime;
    /* 0x1C */ f32 _1C; // how long it creates particles
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 mParticleLifetime;
    /* 0x28 */ f32 mParticleLifetimeRange;
    /* 0x2C */ f32 mLifetime;
    /* 0x30 */ f32 mParticlePull;
    /* 0x34 */ f32 mParticlePullRange;
    /* 0x38 */ Unk80207C4CShape mPositionShape;
    /* 0x3C */ u8 _unk3C[0x3C];
    /* 0x78 */ Unk80207C4CShape mVelocityShape;
    /* 0x7C */ u8 _unk7C[0x28];
    /* 0xA4 */ f32 mDrag;
    /* 0xA8 */ f32 mBounce;
    /* 0xAC */ f32 mPull;
    /* 0xB0 */ GSvec mTarget;
    /* 0xBC */ Unk80211564Curve *mTargetCurves[3];
    /* 0xC8 */ GSvec mOffset;
    /* 0xD4 */ Unk80211564Curve *mOffsetCurves[3];
    /* 0xE0 */ GSvec mRotation;
    /* 0xEC */ Unk80211564Curve *mRotationCurves[3];
    /* 0xF8 */ GSvec mSpin;
    /* 0x104 */ GSvec mSpinRange;
    /* 0x110 */ Unk80211564Curve *mSpinCurves[3];
    /* 0x11C */ GSvec mScale;
    /* 0x128 */ Unk80211564Curve *mScaleCurves[3];
    /* 0x134 */ Unk80211760Curve *mColorCurve;
    /* 0x138 */ Unk80211564Curve *mAlphaCurve;
    /* 0x13C */ Unk802068D0Node *mChildren;
    /* 0x140 */ Unk802068D0Node *mContainer; // the emitter that is started by a collision
    /* 0x144 */ Unk80211564Curve *mShapeCurves[5];
};

// TODO Name; an entry of a container. The kinds of containers add their own data after it.
// size: 0x30
struct Unk802078B8Entry {
    /* 0x00 */ f32 mLifetime;
    /* 0x04 */ f32 mTimeLeft;
    /* 0x08 */ GSvec mPosition;
    /* 0x14 */ GSvec mVelocity;
    /* 0x20 */ Unk8020D130 *_20; // the transform of the emitter, for all entries or for this one
    /* 0x24 */ f32 mPull;
    /* 0x28 */ Unk802078B8Entry *mNext;
    /* 0x2C */ Unk802078B8Entry *mPrev;

    Unk802078B8Entry() {
        _20 = NULL;
        mNext = NULL;
        mPrev = NULL;
    }
};

// TODO Name; an emitter, which owns the containers of its particles. It can be a particle of another emitter.
// size: 0x108
struct Unk802078B8Owner : public Unk802078B8Entry {
    /* 0x30 */ f32 mDuration; // how long it creates particles
    /* 0x34 */ f32 mAge;
    /* 0x38 */ f32 mFraction;            // the part of a particle that is left over
    /* 0x3C */ GScolor<f32> mBrightness; // moves the colors towards white; the alpha is a factor
    // 0x1 to 0x4: mirrored, 0x8: started, 0x10: creates particles, 0x20: the curves change, 0x40: stops, 0x80: without
    // its parent, 0x100: creates no more particles
    /* 0x4C */ u16 _4C;
    /* 0x4E */ u16 _4E; // the index of the next particle
    /* 0x50 */ GSvec mBaseScale;
    /* 0x5C */ GSvec mScale;
    /* 0x68 */ GSquat mRotation;
    /* 0x78 */ GSvec mOffset;
    /* 0x84 */ GSquat mStartRotation;
    /* 0x94 */ GSvec mSpin;
    /* 0xA0 */ GSvec _A0; // a direction or a point that the particles are pulled to
    /* 0xAC */ Unk8020D130 _AC;
    /* 0xD4 */ Unk8020D130 mPrevTransform;
    /* 0xFC */ Unk802078B8FC *_FC;
    /* 0x100 */ peContainer *mContainers;
    /* 0x104 */ peRecoilContainer *_104; // gets the collisions

    Unk802078B8Owner() {
        _FC = NULL;
        mContainers = NULL;
        _104 = NULL;
    }
};

// A pool of entries, with a list of the free ones and one of those in use. The name is from its RTTI.
// size: 0x20
class peContainer : public GSextMemObject {
public:
    /* 0x00 */ Unk802078B8Owner *mOwner;
    /* 0x04 */ peContainer *_04; // the next container of the owner
    /* 0x08 */ void *mBuffer;
    /* 0x0C */ Unk802078B8Entry *mFree;
    /* 0x10 */ Unk802078B8Entry *mUsed;
    /* 0x14 */ u16 mUsedCount;
    /* 0x16 */ u16 mMaxCount;
    /* 0x18 */ u8 _18; // whether it is active

    peContainer(Unk802078B8Owner *owner, u32 entrySize, u32 count);

    // vtable pointer: 0x1C
    // TODO Names
    /* 0x08 */ virtual ~peContainer();
    /* 0x0C */ virtual void fn_80207A30();
    /* 0x10 */ virtual u16 _unkVirtual_1(u32 count) = 0;
    /* 0x14 */ virtual void _unkVirtual_2(f32 deltaTime) = 0;
    /* 0x18 */ virtual void _unkVirtual_3(GScamera *camera) = 0;
    /* 0x1C */ virtual void fn_80207A3C();

    Unk802078B8Entry *fn_80207A58();
    u16 fn_80207AA8(u32 count);
    void fn_80207B34(Unk802078B8Entry *entry);
    void fn_80207B8C();
    void fn_80207BDC(Unk802078B8Entry *entry, Unk802078B8Entry *position);
};
