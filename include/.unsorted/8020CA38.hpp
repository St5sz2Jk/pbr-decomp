#pragma once

#include "gs/GSmath.hpp"

// A translation/rotation/scale transform. fn_8020B9A4 and fn_8020FE14 build
// them on the stack.
struct Unk8020D130 {
    /* 0x00 */ GSvec mTranslation;
    /* 0x0C */ GSquat mRotation;
    /* 0x1C */ GSvec mScale;
    // size: 0x28

    Unk8020D130 &operator=(const Unk8020D130 &other) {
        mTranslation = other.mTranslation;
        mRotation = other.mRotation;
        mScale = other.mScale;
        return *this;
    }

    // TODO Name
    void getMatrix(GSmtx &mtx) const {
        GSmtx rotation;
        rotation.setQuat(mRotation);
        mtx.setScale(mScale);
        mtx.preConcat(rotation);
        mtx.translate(mTranslation);
    }
};

struct Unk802078B8Entry;
struct Unk802078B8Owner;

// TODO Name; the values that an emitter gives to a new particle
// size: 0x48
struct Unk8020CA38Spawn {
    /* 0x00 */ f32 mLifetime;
    /* 0x04 */ f32 mPull;
    /* 0x08 */ GSvec mPosition;
    /* 0x14 */ GSvec mVelocity;
    /* 0x20 */ Unk8020D130 mTransform;

    Unk8020CA38Spawn() {}
    ~Unk8020CA38Spawn() {}
};

// TODO Names
void fn_8020CA38(Unk802078B8Entry *entry, Unk802078B8Owner *owner, Unk8020CA38Spawn *spawn);
// Moves a particle. Returns 0 once its time is over.
s32 fn_8020CB28(Unk802078B8Entry *entry, Unk802078B8Owner *owner, f32 deltaTime);
void fn_8020D130(Unk8020D130 *dst, Unk8020D130 *parent, Unk8020D130 *local);
