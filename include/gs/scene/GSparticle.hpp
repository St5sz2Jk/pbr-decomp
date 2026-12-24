#pragma once

#include ".unsorted/802078B8.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/scene/GSextMemObject.hpp"
#include "gs/scene/GSnull.hpp"

#include <revolution.h>

class GScamera;
class GSparticle;

// TODO Name; a kind of node in an effect file
enum Unk80206DF4Type {
    UNK_80206DF4_EMITTER  = 0,
    UNK_80206DF4_PARTICLE = 1,
    UNK_80206DF4_MODEL    = 2,
    UNK_80206DF4_STRIP    = 3,
    UNK_80206DF4_SHAPE    = 4
};

// TODO Name; a node of the tree of emitters and containers in an effect file
// size: 0x10
struct Unk802068D0Node {
    /* 0x00 */ u32 _0;
    /* 0x04 */ s32 mType;
    /* 0x08 */ void *mData;
    /* 0x0C */ Unk802068D0Node *mNext;
};

// TODO Name; a resource of an effect file
// size: 0xC
struct Unk80206DF4Entry {
    /* 0x00 */ u8 _0;
    /* 0x01 */ u8 mFlags;
    /* 0x02 */ u8 _unk02[0x2];
    /* 0x04 */ s32 mType;
    /* 0x08 */ union {
        void *mData;
        u32 mEffect; // 1 + the index of an effect of 8021C220.cpp
    };

    // TODO Name
    void *getData() const {
        return (mFlags & 0x40) == 0x40 ? mData : NULL;
    }
};

// TODO Name; an effect file. mCount entries and a Unk802068D0Node follow.
// size: 0x10
struct Unk80206DF4File {
    /* 0x00 */ u32 mMagic;
    /* 0x04 */ u32 mVersion;
    /* 0x08 */ u16 _08;
    /* 0x0A */ u16 mCount;
    /* 0x0C */ u8 mUsers;
    /* 0x0D */ u8 _unk0D[0x3];
};

// TODO Name; an effect that a GSparticle shows
// size: 0x154
struct _UnkParticleStruct_1 : public GSextMemObject {
    /* 0x000 */ GSparticle *mParticle;
    /* 0x004 */ Unk80206DF4File *mFile;
    /* 0x008 */ Unk802078B8Owner mOwner;
    /* 0x110 */ Unk802068D0Node *mNode;
    // GSparticle's translation
    /* 0x114 */ GSvec _114;
    // GSparticle's rotation
    /* 0x120 */ GSquat _120;
    // GSparticle's scale
    /* 0x130 */ GSvec _130;
    // GSparticle's velocity
    /* 0x13C */ GSvec _13c;
    // 0x1: active, 0x2: paused, 0x4: visible, 0x8: only for target 2, 0x10: only for target 4
    /* 0x148 */ u16 _148;
    /* 0x14A */ u16 mMaxSpawnCount;
    /* 0x14C */ u32 _14C; // from GSrender::fn_8023B948
    /* 0x150 */ _UnkParticleStruct_1 *mNext;

    _UnkParticleStruct_1() {}
    ~_UnkParticleStruct_1() {}
};

// NOTE(samm) Name known from RTTI
// Size: 0x140
class GSparticle : public GSnull {
    // TODO(samm) Make private
public:
    // TODO Name. Bits 0-2: _108, _10c and _110 are counting down; update clears
    // the bit and notifies _138 when one runs out
    /* 0x104 */ u32 _104;
    /* 0x108 */ f32 _108;
    /* 0x10C */ f32 _10c;
    /* 0x110 */ f32 _110;
    // Translation at the last update
    /* 0x114 */ GSvec _114;
    // Velocity, from the change in translation over the last update
    /* 0x120 */ GSvec _120;
    /* 0x12C */ GScamera *_12c;
    /* 0x130 */ GSparticleData *_130;
    /* 0x134 */ void *_134;
    /* 0x138 */ _UnkParticleStruct_1 *_138;
    /* 0x13C */ u32 _13c;

public:
    GSparticle(void *arg0);
    GSparticle(GSobject *parentObject, GSnodeData *data);

    // vtable pointer: 0x100
    /* 0x08 */ virtual ~GSparticle();
    /* 0x0C */ virtual void update(f32 deltaTime);

    // TODO Name
    GScamera *fn_801FA044();

    _UnkParticleStruct_1 *get_138() const {
        return _138;
    }

    // TODO Name
    bool getFlag7() const {
        return (_104 & (1 << 7)) == (1 << 7);
    }

    // TODO Name
    void setFlag1(bool enable) {
        if (enable) {
            mFlags |= (1 << 1);
        } else {
            mFlags &= ~(1 << 1);
        }
    }

    void start(f32 delay) {
        _104 = (_104 | (1 << 0)) & ~((1 << 1) | (1 << 2));
        _108 = delay;
    }

    void stop(f32 delay) {
        _104 |= (1 << 2);
        _110 = delay;
    }

    // TODO(samm) Name
    bool _unkCondition1() const {
        // TODO(samm) Really??
        if ((_104 & (1 << 0))) {
            return true;
        }
        if (_138 && (_138->_148 & (1 << 0))) {
            return true;
        }
        return false;
    }

    // TODO Name
    bool _unkCondition2() const {
        if (_138 && (_138->_148 & (1 << 0))) {
            return true;
        }
        return false;
    }
};
