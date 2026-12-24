#pragma once

#include ".unsorted/8020CA38.hpp"
#include "gs/GScolor.hpp"
#include "gs/scene/GSextMemObject.hpp"

#include <revolution/types.h>

class GScamera;

// TODO Name
// size: unknown
struct Unk802078B8FC {
    // 0x40: each entry of the container has its own transform of the emitter, 0x100: the target of the pull is not
    // turned with the emitter, 0x200: collides with volumes, 0x400: the entries turn towards their velocity,
    // 0x800: reports the collisions, 0x10000: pulls towards a point, 0x20000: the target is scaled with the emitter
    /* 0x00 */ u32 mFlags;
    /* 0x04 */ u8 _unk04[0x4];
    /* 0x08 */ f32 _08;    // the time between two particles
    /* 0x0C */ f32 mCount; // particles per second, or at once if the two times are 0
    /* 0x10 */ f32 mCountRange;
    /* 0x14 */ struct Unk80211564Curve *_14;
    /* 0x18 */ u8 _unk18[0x4];
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 _20;
    /* 0x24 */ u8 _unk24[0x8];
    /* 0x2C */ f32 mLifetime;
    /* 0x30 */ u8 _unk30[0x74];
    /* 0xA4 */ f32 mDrag;
    /* 0xA8 */ f32 mBounce;
    /* 0xAC */ f32 mPull;
    /* 0xB0 */ u8 _unkB0[0xC];
    /* 0xBC */ struct Unk80211564Curve *_BC[3];
    /* 0xC8 */ u8 _unkC8[0xC];
    /* 0xD4 */ struct Unk80211564Curve *_D4[3];
    /* 0xE0 */ u8 _unkE0[0xC];
    /* 0xEC */ struct Unk80211564Curve *_EC[3];
    /* 0xF8 */ u8 _unkF8[0x18];
    /* 0x110 */ struct Unk80211564Curve *_110[3];
    /* 0x11C */ u8 _unk11C[0xC];
    /* 0x128 */ struct Unk80211564Curve *_128[3];
    /* 0x134 */ struct Unk80211564Curve *_134[2];
    /* 0x13C */ struct Unk802068D0Node *mChildren;
    /* 0x140 */ struct Unk802068D0Node *mContainer;
    /* 0x144 */ struct Unk80211564Curve *_144[3];
    /* 0x150 */ struct Unk80211564Curve *_150[2];
};

// TODO Name; the owner of a container
// size: 0x108
struct Unk802078B8Owner {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ f32 mTime;
    /* 0x08 */ u8 _unk08[0xC];
    /* 0x14 */ GSvec mVelocity;
    /* 0x20 */ void *mTransform; // points to a Unk8020D130
    /* 0x24 */ u8 _unk24[0x4];
    /* 0x28 */ void *_28;
    /* 0x2C */ void *_2C;
    /* 0x30 */ u8 _unk30[0xC];
    /* 0x3C */ GScolor<f32> mBrightness; // moves the colors towards white; the alpha is a factor
    /* 0x4C */ u16 _4C;
    /* 0x4E */ u16 _4E; // the index of the next particle
    /* 0x50 */ u8 _unk50[0x50];
    /* 0xA0 */ GSvec _A0; // a direction or a point that the particles are pulled to
    /* 0xAC */ Unk8020D130 _AC;
    /* 0xD4 */ u8 _unkD4[0x28];
    /* 0xFC */ Unk802078B8FC *_FC;
    /* 0x100 */ void *_100;
    /* 0x104 */ void *_104; // gets the collisions

    Unk802078B8Owner() {
        mTransform = NULL;
        _28 = NULL;
        _2C = NULL;
        _FC = NULL;
        _100 = NULL;
        _104 = NULL;
    }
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
};

// A pool of entries, with a list of the free ones and one of those in use. The name is from its RTTI.
// size: 0x20
class peContainer : public GSextMemObject {
public:
    /* 0x00 */ Unk802078B8Owner *mOwner;
    /* 0x04 */ u32 _04;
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
