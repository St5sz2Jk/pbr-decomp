#include ".unsorted/8020CA38.hpp"

#include ".unsorted/802078B8.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSvideo.hpp"
#include "gs/scene/GSparticle.hpp"
#include "main.hpp"

#include <revolution/mtx.h>

#include "common.hpp"

extern _UnkParticleStruct_1 *lbl_8063F4B0; // the particle effect that is updated

// Finds the first volume that a line hits.
BOOL fn_801FB290(
    const GSvec *from, const GSvec *to, GSvec *normal, GSvec *position, f32 *ratio, GSparticle *particle, u32);
BOOL fn_8020B028(void *arg0, GSvec *position, GSvec *normal, GSvec *velocity);

// TODO Name
static inline f32 getNonzero(const f32 &x) {
    if (x < EPSILON && x > -EPSILON) {
        return x < 0.0f ? -EPSILON : EPSILON;
    }
    return x;
}

// TODO Name
static inline f32 getNonzero2(const f32 &x) {
    if (x > -EPSILON && x < EPSILON) {
        return x < 0.0f ? -EPSILON : EPSILON;
    }
    return x;
}

// TODO Name
static inline void rotateBack(GSvec &vec, const GSquat &rotation) {
    GSquat inverse;
    QUATInverse(&rotation, &inverse);
    GSmath::rotateVecByQuat(&vec, &inverse);
}

// TODO Name
static inline void divideByScale(GSvec &vec, const GSvec &scale) {
    GSvec divisor(getNonzero(scale.x), getNonzero(scale.y), getNonzero(scale.z));
    vec.x /= divisor.x;
    vec.y /= divisor.y;
    vec.z /= divisor.z;
}

// Sets up a new particle.
void fn_8020CA38(Unk802078B8Entry *entry, Unk802078B8Owner *owner, Unk8020CA38Spawn *spawn) {
    entry->mLifetime = entry->mTimeLeft = getNonzero(spawn->mLifetime);
    entry->mPull = spawn->mPull;
    entry->mPosition = spawn->mPosition;
    entry->mVelocity = spawn->mVelocity;
    if (owner && (owner->_FC->mFlags & 0x40)) {
        entry->_20->mTranslation = spawn->mTransform.mTranslation;
        entry->_20->mRotation = spawn->mTransform.mRotation;
        entry->_20->mScale = spawn->mTransform.mScale;
    }
}

s32 fn_8020CB28(Unk802078B8Entry *entry, Unk802078B8Owner *owner, f32 deltaTime) {
    entry->mTimeLeft -= deltaTime;
    if (entry->mTimeLeft <= 0.0f) {
        return 0;
    }
    if (!owner) {
        return 1;
    }
    if (owner->_4C & 0x80) {
        return -2;
    }

    Unk802078B8FC *data = owner->_FC;
    GSvec target;
    GSvec pull;
    GSvec from;
    GSvec to;
    GSvec hit;
    GSvec normal;
    if ((entry->mPull > 0.0f ? entry->mPull : -entry->mPull) > EPSILON) {
        target = owner->_A0;
        if (!(data->mFlags & 0x100)) {
            rotateBack(target, entry->_20->mRotation);
        } else if (data->mFlags & 0x20000) {
            divideByScale(target, entry->_20->mScale);
        }
        if (data->mFlags & 0x10000) {
            pull = target - entry->mPosition;
            f32 distance = VECMag(&pull);
            if (distance > EPSILON) {
                pull *= deltaTime * (data->mPull * entry->mPull) / distance;
            }
        } else {
            pull = target * (entry->mPull * deltaTime);
        }
        entry->mVelocity += pull;
        if (data->mDrag) {
            entry->mVelocity *= 1.0f - data->mDrag * (deltaTime * (f32)GSvideo::getInstance()->getRefreshRate());
        }
    }

    from = entry->mPosition;
    entry->mPosition += entry->mVelocity * deltaTime;
    if (data->mFlags & 0x200) {
        GSmtx mtx;
        entry->_20->getMatrix(mtx);
        to = mtx * entry->mPosition;
        mtx.multVec(from, from);
        f32 ratio;
        if (fn_801FB290(&from, &to, &normal, &hit, &ratio, *(GSparticle **)lbl_8063F4B0, 1)) {
            GSmtx inverseMtx;
            inverseMtx.setQuat(entry->_20->mRotation.inverse());
            f32 x = getNonzero2(entry->_20->mScale.x);
            f32 y = getNonzero2(entry->_20->mScale.y);
            f32 z = getNonzero2(entry->_20->mScale.z);
            MTXScaleApply(inverseMtx, inverseMtx, 1.0f / x, 1.0f / y, 1.0f / z);
            entry->mPosition = hit - entry->_20->mTranslation;
            inverseMtx.multVecSR(entry->mPosition, entry->mPosition);
            mtx.multVecSR(entry->mVelocity, entry->mVelocity);
            f32 speed = VECMag(&entry->mVelocity);
            if (speed > EPSILON) {
                VECReflect(&entry->mVelocity, &normal, &entry->mVelocity);
                entry->mVelocity *= speed;
            }
            entry->mVelocity *= data->mBounce;
            inverseMtx.multVecSR(entry->mVelocity, entry->mVelocity);
            if ((data->mFlags & 0x800) && owner->_104) {
                GSmtx rotation;
                rotation.setQuat(entry->_20->mRotation.inverse());
                rotation.multVecSR(normal, normal);
                if (fn_8020B028(owner->_104, &entry->mPosition, &normal, &entry->mVelocity)) {
                    return -1;
                }
            }
            entry->mPosition += entry->mVelocity * (deltaTime * (1.0f - ratio));
        }
    }
    return 1;
}

// TODO Concatenates two transforms: local applied first, then parent.
void fn_8020D130(Unk8020D130 *dst, Unk8020D130 *parent, Unk8020D130 *local) {
    dst->mTranslation = GSvec(local->mTranslation.x * parent->mScale.x,
                              local->mTranslation.y * parent->mScale.y,
                              local->mTranslation.z * parent->mScale.z);
    GSmath::rotateVecByQuat(&dst->mTranslation, &parent->mRotation);
    dst->mTranslation += parent->mTranslation;
    dst->mRotation = parent->mRotation * local->mRotation;
    dst->mScale = GSvec(local->mScale.x * parent->mScale.x,
                        local->mScale.y * parent->mScale.y,
                        local->mScale.z * parent->mScale.z);
}
