#include ".unsorted/8020B4F8.hpp"

#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/80211564.hpp"
#include ".unsorted/8021C220.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GSmodelViewStack.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/scene/GSmaterial.hpp"
#include "gs/scene/GSmesh.hpp"
#include "gs/scene/GSmodel.hpp"
#include "gs/scene/GSparticle.hpp"
#include "main.hpp"

#include <math.h>
#include <revolution/mtx.h>

#include "common.hpp"

extern u32 lbl_8063F498;                   // the pass that is drawn
extern _UnkParticleStruct_1 *lbl_8063F4B0; // the particle effect that is updated
extern bool lbl_8063F4B4;                  // a model was drawn
extern Unk8020CA38Spawn *lbl_8063F4B8;     // the values for the new particles
extern GSvec lbl_80492230;                 // the position of the camera
extern GSvec lbl_8049223C;                 // the direction of the camera
extern GSvec lbl_80493638;                 // (1, 1, 1)

void fn_80205278(u32);

static inline f32 randomFloat() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (f32)(*seed >> 16) / 65536.f;
}

static inline f32 getAngle(f32 y, f32 x) {
    return atan2(y, x);
}

// TODO Name
static inline f32 getCurveValue(Unk80211564Curve *curve, f32 time) {
    if (curve == NULL || !(curve->mCount & 3)) {
        return 1.0f;
    }
    f32 difference = curve->mTime - time;
    if ((difference > 0.0f ? difference : -difference) <= EPSILON) {
        return curve->mValue;
    }
    return fn_80211564(curve, time);
}

// TODO Names
static inline u8 scaleColor(u8 color, const f32 &scale) {
    f32 value = u8tof32(color);
    return f32tou8(0.5f + value * scale);
}

static inline u8 toColor(f32 value, f32 scale) {
    return f32tou8(0.5f + 255.0f * (value * scale));
}

// Sets up a new particle.
void fn_8020B4F8(Unk8020B4F8Entry *entry, Unk802078B8Owner *owner, Unk8020B4F8Data *data, Unk8020CA38Spawn *spawn) {
    u32 flags = data->mFlags;
    fn_8020CA38(entry, owner, spawn);
    entry->mMirror = 0;
    entry->mScale = data->mScaleRange * randomFloat();
    entry->mScale += data->mScale;
    entry->mStartRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    entry->mTransform.mTranslation.set(0.0f, 0.0f, 0.0f);
    entry->mTransform.mRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    entry->mTransform.mScale = lbl_80493638;
    entry->mColor.r = 0;
    entry->mColor.g = 0;
    entry->mColor.b = 0;
    entry->mColor.a = 0;
    entry->mBaseAlpha = 0;
    if (!(owner->_FC->mFlags & 0x400)) {
        GSmath::eulerToQuat(&entry->mRotation, &data->mRotation);
        if (flags & 0xE380) {
            GSvec rotation;
            if (flags & 0x80) {
                rotation.x = 2.0f * PI * randomFloat();
            } else {
                rotation.x = 0.0f;
            }
            if (flags & 0x100) {
                rotation.y = 2.0f * PI * randomFloat();
            } else {
                rotation.y = 0.0f;
            }
            if (flags & 0x200) {
                rotation.z = 2.0f * PI * randomFloat();
            } else {
                rotation.z = 0.0f;
            }
            if ((flags & 0x2000) && randomFloat() < 0.5f) {
                entry->mMirror |= 1;
            }
            if ((flags & 0x4000) && randomFloat() < 0.5f) {
                entry->mMirror |= 2;
            }
            if ((flags & 0x8000) && randomFloat() < 0.5f) {
                entry->mMirror |= 4;
            }
            GSmath::eulerToQuat(&entry->mStartRotation, &rotation);
        }
    }
    entry->mSpin = data->mSpin;
    if (flags & 0x400) {
        entry->mSpin.x *= randomFloat();
    }
    if (flags & 0x800) {
        entry->mSpin.y *= randomFloat();
    }
    if (flags & 0x1000) {
        entry->mSpin.z *= randomFloat();
    }
    if (data->mFlags & 1) {
        entry->mUser = fn_8021C52C(data->mEffect - 1);
    }
}

// Updates a particle. Returns FALSE once it is over.
BOOL fn_8020B9A4(Unk8020B4F8Entry *entry, Unk802078B8Owner *owner, Unk8020B4F8Data *data, f32 deltaTime) {
    u32 flags = data->mFlags;
    if (fn_8020CB28(entry, owner, deltaTime) <= 0) {
        return FALSE;
    }
    if ((flags & 8) && entry->mLifetime - entry->mTimeLeft >= data->_5C) {
        return FALSE;
    }
    f32 time = 1.0f - entry->mTimeLeft / entry->mLifetime;

    GSvec vec;
    GSquat rotation;
    if (owner->_FC->mFlags & 0x400) {
        GSvec direction = entry->mVelocity;
        if (owner->_FC->mFlags & 0x40) {
            rotation = entry->_20->mRotation / lbl_8063F4B0->_120;
            GSmath::rotateVecByQuat(&direction, &rotation);
        }
        f32 length = direction.x * direction.x + direction.z * direction.z;
        length = length <= 0.0f ? 0.0f : (f32)sqrt(length);
        vec.x = getAngle(-direction.y, length);
        vec.y = getAngle(direction.x, direction.z);
        vec.z = 0.0f;
        GSmath::eulerToQuat(&entry->mRotation, &vec);
    } else if (flags & 0x20) {
        vec.x = data->mRotation.x * getCurveValue(data->mRotationCurves[0], time);
        vec.y = data->mRotation.y * getCurveValue(data->mRotationCurves[1], time);
        vec.z = data->mRotation.z * getCurveValue(data->mRotationCurves[2], time);
        GSmath::eulerToQuat(&entry->mRotation, &vec);
    } else {
        GSquat spin;
        vec = entry->mSpin * deltaTime;
        GSmath::eulerToQuat(&spin, &vec);
        entry->mRotation *= spin;
    }

    if (entry->mMirror & 1) {
        rotation.x = -entry->mRotation.x;
    } else {
        rotation.x = entry->mRotation.x;
    }
    if (entry->mMirror & 2) {
        rotation.y = -entry->mRotation.y;
    } else {
        rotation.y = entry->mRotation.y;
    }
    if (entry->mMirror & 4) {
        rotation.z = -entry->mRotation.z;
    } else {
        rotation.z = entry->mRotation.z;
    }
    rotation.w = entry->mRotation.w;

    if (!(data->mFlags & 1)) {
        fn_80211760(&entry->mColor, data->mColorCurve, time);
        entry->mColor.r += scaleColor(255 - entry->mColor.r, owner->mBrightness.r);
        entry->mColor.g += scaleColor(255 - entry->mColor.g, owner->mBrightness.g);
        entry->mColor.b += scaleColor(255 - entry->mColor.b, owner->mBrightness.b);
        entry->mColor.a = toColor(getCurveValue(data->mAlphaCurve, time), owner->mBrightness.a);
        entry->mBaseAlpha = toColor(getCurveValue(data->mBaseAlphaCurve, time), owner->mBrightness.a);
    }

    vec.x = entry->mScale.x * getCurveValue(data->mScaleCurves[0], time);
    vec.y = entry->mScale.y * getCurveValue(data->mScaleCurves[1], time);
    vec.z = entry->mScale.z * getCurveValue(data->mScaleCurves[2], time);

    Unk8020D130 local;
    local.mTranslation = entry->mPosition;
    local.mRotation = entry->mStartRotation * rotation;
    local.mScale = vec;
    fn_8020D130(&entry->mTransform, entry->_20, &local);
    return TRUE;
}

// Draws a particle.
void fn_8020C0B4(Unk8020B4F8Entry *entry, GScamera *camera, Unk8020B4F8Data *data) {
    if ((entry->mTransform.mScale.x < EPSILON && entry->mTransform.mScale.x > -EPSILON) ||
        (entry->mTransform.mScale.y < EPSILON && entry->mTransform.mScale.y > -EPSILON) ||
        (entry->mTransform.mScale.z < EPSILON && entry->mTransform.mScale.z > -EPSILON)) {
        return;
    }
    if (data->mFlags & 1) {
        GSmtx mtx;
        GSmtx rotation;
        MTXQuat(rotation, &entry->mTransform.mRotation);
        MTXScale(mtx, entry->mTransform.mScale.x, entry->mTransform.mScale.y, entry->mTransform.mScale.z);
        MTXConcat(rotation, mtx, mtx);
        MTXTransApply(mtx,
                      mtx,
                      entry->mTransform.mTranslation.x,
                      entry->mTransform.mTranslation.y,
                      entry->mTransform.mTranslation.z);
        GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
        u16 effect = data->mEffect - 1;
        fn_8021C428(effect, entry->mLifetime - entry->mTimeLeft, entry->mUser);
        GSrender::sInstance->getModelViewStack()->push(&mtx);
        fn_8021C450(effect, entry->mUser, GSrenderTarget::getActiveKey());
        GSrender::sInstance->getModelViewStack()->pop();
    } else {
        u8 alpha = entry->mBaseAlpha;
        u16 count = data->mModel->countMeshes();
        for (u16 i = 0; i < count; i++) {
            GSmesh *mesh = data->mModel->getMesh(i);
            if (mesh != NULL) {
                GSmaterial *material = mesh->getMaterial();
                if (material != NULL) {
                    material->setBaseColor(GScolor<u8>(128, 128, 128, alpha));
                    material->set_2c(entry->mColor);
                    material->refreshAnimation();
                }
            }
        }
        data->mModel->setLocalScale(entry->mTransform.mScale);
        data->mModel->setLocalRotation(entry->mTransform.mRotation);
        data->mModel->setLocalTranslation(entry->mTransform.mTranslation);
        data->mModel->refreshAnimation();
        data->mModel->update(0.0f);
        if (entry->mBaseAlpha == 255) {
            data->mModel->fn_801F0B7C(camera, true);
        }
        data->mModel->fn_801F0B7C(camera, false);
    }
}

void fn_8020C600(Unk8020B4F8Entry *entry, Unk8020B4F8Data *data) {
    if (data->mFlags & 1) {
        fn_8021C564(data->mEffect - 1, entry->mUser);
    }
}

u16 peModelContainer::_unkVirtual_1(u32 count) {
    if (!_18) {
        return 0;
    }
    u16 left = fn_80207AA8(count);
    Unk8020CA38Spawn *spawn = lbl_8063F4B8;
    Unk8020B4F8Entry *entry = (Unk8020B4F8Entry *)mUsed;
    Unk8020B4F8Entry *next;
    u16 taken = left;
    for (; left != 0; left--) {
        next = (Unk8020B4F8Entry *)entry->mNext;
        fn_8020B4F8(entry, mOwner, mData, spawn);
        spawn++;
        entry = next;
    }
    return taken;
}

void peModelContainer::_unkVirtual_2(f32 deltaTime) {
    if (!_18) {
        return;
    }
    Unk8020B4F8Entry *entry = (Unk8020B4F8Entry *)mUsed;
    while (entry != NULL) {
        Unk8020B4F8Entry *next = (Unk8020B4F8Entry *)entry->mNext;
        if (!fn_8020B9A4(entry, mOwner, mData, deltaTime)) {
            fn_8020C600(entry, mData);
            fn_80207B34(entry);
        }
        entry = next;
    }
    fn_8020C8B8();
}

// Returns whether the pass that runs draws the particles.
BOOL peModelContainer::fn_8020C750() {
    if (!_18) {
        return FALSE;
    }
    if (mUsedCount == 0) {
        return FALSE;
    }
    u32 flags = mData->mFlags;
    if (flags & 0x20000) {
        return lbl_8063F498 == 10;
    }
    if (flags & 0x40000) {
        return lbl_8063F498 == 5;
    }
    return lbl_8063F498 == 8;
}

void peModelContainer::_unkVirtual_3(GScamera *camera) {
    if (!fn_8020C750()) {
        return;
    }
    for (Unk8020B4F8Entry *entry = (Unk8020B4F8Entry *)mUsed; entry != NULL; entry = (Unk8020B4F8Entry *)entry->mNext) {
        fn_8020C0B4(entry, camera, mData);
    }
    fn_80205278(1);
    lbl_8063F4B4 = true;
}

void peModelContainer::fn_80207A3C() {
    if (!_18) {
        return;
    }
    _18 = false;
    Unk8020B4F8Entry *entry = (Unk8020B4F8Entry *)mUsed;
    while (entry != NULL) {
        Unk8020B4F8Entry *next = (Unk8020B4F8Entry *)entry->mNext;
        fn_8020C600(entry, mData);
        entry = next;
    }
    fn_80207B8C();
}

// Sorts the particles by their distance from the camera, the farthest first.
void peModelContainer::fn_8020C8B8() {
    if (!_18) {
        return;
    }
    if (mUsedCount < 2 || !(mData->mFlags & 0x10000)) {
        return;
    }
    Unk8020B4F8Entry *entry = (Unk8020B4F8Entry *)mUsed->mNext;
    while (entry != NULL) {
        f32 distance = lbl_8049223C.dot(entry->mTransform.mTranslation - lbl_80492230);
        Unk8020B4F8Entry *prev = (Unk8020B4F8Entry *)entry->mPrev;
        Unk8020B4F8Entry *position = entry;
        while (prev != NULL) {
            if (lbl_8049223C.dot(prev->mTransform.mTranslation - lbl_80492230) >= distance) {
                break;
            }
            position = prev;
            prev = (Unk8020B4F8Entry *)prev->mPrev;
        }
        Unk8020B4F8Entry *next = (Unk8020B4F8Entry *)entry->mNext;
        if (position != entry) {
            fn_80207BDC(entry, position);
        }
        entry = next;
    }
}
