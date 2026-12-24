#include ".unsorted/8020F998.hpp"

#include ".unsorted/80204058.hpp"
#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/80211564.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GSmodelViewStack.hpp"
#include "gs/render/GSrenderLight.hpp"
#include "gs/scene/GSparticle.hpp"
#include "main.hpp"

#include <math.h>
#include <revolution/gx.h>
#include <revolution/mtx.h>

#include "common.hpp"

extern f32 lbl_8063F48C; // the distance of the near plane
extern bool lbl_8063F490;
extern s32 lbl_8063F498;                   // the pass that is drawn
extern _UnkParticleStruct_1 *lbl_8063F4B0; // the particle effect that is updated
extern bool lbl_8063F4B4;                  // something was drawn
extern Unk8020CA38Spawn *lbl_8063F4B8;     // the values for the new particles
extern GSmtx lbl_804921F0;                 // the view matrix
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
static inline void rotateBack(GSvec &vec, const GSquat &rotation) {
    GSquat inverse;
    QUATInverse(&rotation, &inverse);
    GSmath::rotateVecByQuat(&vec, &inverse);
}

// Sets up a new particle.
void fn_8020F998(Unk8020F998Entry *entry, Unk802078B8Owner *owner, Unk8020F998Data *data, Unk8020CA38Spawn *spawn) {
    u32 flags = data->mFlags;
    fn_8020CA38(entry, owner, spawn);
    entry->mMirror = 0;
    entry->mScale = data->mScaleRange * randomFloat();
    entry->mScale += data->mScale;
    entry->mStartRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    entry->mTransform.mTranslation.set(0.0f, 0.0f, 0.0f);
    entry->mTransform.mRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    entry->mTransform.mScale = lbl_80493638;
    if (!(owner->_FC->mFlags & 0x400)) {
        GSmath::eulerToQuat(&entry->mRotation, &data->mRotation);
        if (flags & 0x1C7000) {
            GSvec rotation;
            if (flags & 0x1000) {
                rotation.x = 2.0f * PI * randomFloat();
            } else {
                rotation.x = 0.0f;
            }
            if (flags & 0x2000) {
                rotation.y = 2.0f * PI * randomFloat();
            } else {
                rotation.y = 0.0f;
            }
            if (flags & 0x4000) {
                rotation.z = 2.0f * PI * randomFloat();
            } else {
                rotation.z = 0.0f;
            }
            if ((flags & 0x40000) && randomFloat() < 0.5f) {
                entry->mMirror |= 1;
            }
            if ((flags & 0x80000) && randomFloat() < 0.5f) {
                entry->mMirror |= 2;
            }
            if ((flags & 0x100000) && randomFloat() < 0.5f) {
                entry->mMirror |= 4;
            }
            GSmath::eulerToQuat(&entry->mStartRotation, &rotation);
        }
    }
    entry->mSpin = data->mSpin;
    if (flags & 0x8000) {
        entry->mSpin.x *= randomFloat();
    }
    if (flags & 0x10000) {
        entry->mSpin.y *= randomFloat();
    }
    if (flags & 0x20000) {
        entry->mSpin.z *= randomFloat();
    }
}

// Updates a particle. Returns FALSE once it is over.
BOOL fn_8020FE14(Unk8020F998Entry *entry, Unk802078B8Owner *owner, Unk8020F998Data *data, f32 deltaTime) {
    if (fn_8020CB28(entry, owner, deltaTime) <= 0) {
        return FALSE;
    }
    f32 time = 1.0f - entry->mTimeLeft / entry->mLifetime;

    GSvec vec;
    GSquat rotation;
    if (owner->_FC->mFlags & 0x400) {
        GSvec direction = entry->mVelocity;
        if (owner->_FC->mFlags & 0x40) {
            GSmath::rotateVecByQuat(&direction, &entry->_20->mRotation);
            rotateBack(direction, lbl_8063F4B0->_120);
        }
        f32 length = direction.x * direction.x + direction.z * direction.z;
        length = length <= 0.0f ? 0.0f : (f32)sqrt(length);
        vec.x = getAngle(-direction.y, length);
        vec.y = getAngle(direction.x, direction.z);
        vec.z = 0.0f;
        GSmath::eulerToQuat(&entry->mRotation, &vec);
    } else if (data->mFlags & 0x100) {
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

    vec.x = entry->mScale.x * getCurveValue(data->mScaleCurves[0], time);
    vec.y = entry->mScale.y * getCurveValue(data->mScaleCurves[1], time);
    vec.z = entry->mScale.z * getCurveValue(data->mScaleCurves[2], time);

    fn_80211760(&entry->mColor, data->mColorCurve, time);
    entry->mColor.r += scaleColor(255 - entry->mColor.r, owner->mBrightness.r);
    entry->mColor.g += scaleColor(255 - entry->mColor.g, owner->mBrightness.g);
    entry->mColor.b += scaleColor(255 - entry->mColor.b, owner->mBrightness.b);
    entry->mColor.a = toColor(getCurveValue(data->mAlphaCurve, time), owner->mBrightness.a);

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

    Unk8020D130 local;
    local.mTranslation = entry->mPosition;
    local.mRotation = entry->mStartRotation * rotation;
    local.mScale = vec;
    fn_8020D130(&entry->mTransform, entry->_20, &local);
    return TRUE;
}

// Draws a particle.
void fn_80210450(Unk8020F998Entry *entry, Unk8020F998Data *data) {
    u32 flags = data->mFlags;
    GScolor<u8> black(0, 0, 0, 0);
    f32 distance = lbl_8049223C.dot(entry->mTransform.mTranslation - lbl_80492230);
    if (distance - VECMag(&entry->mTransform.mScale) <= 0.001f + lbl_8063F48C) {
        return;
    }
    if (FLOAT_EQUAL(entry->mTransform.mScale.x, 0.0f) || FLOAT_EQUAL(entry->mTransform.mScale.y, 0.0f) ||
        FLOAT_EQUAL(entry->mTransform.mScale.z, 0.0f)) {
        return;
    }

    GSrender::sInstance->setTevKColor(0, &entry->mColor);
    if (flags & 0x200) {
        GSrender::sInstance->setChannelColors(0, data->mAmbientColor, entry->mColor);
        if (flags & 0x400) {
            GSrender::sInstance->setChannelColors(1, black, entry->mColor);
        }
    }
    GSmtx mtx;
    entry->mTransform.getMatrix(mtx);
    GSrender::sInstance->getModelViewStack()->push(&mtx);
    switch (flags & 7) {
        case 0:  GSrender::sInstance->fn_802335FC(); break;
        case 1:  GSrender::sInstance->fn_80233620(data->mSides); break;
        case 2:  GSrender::sInstance->fn_80233654(); break;
        case 3:  GSrender::sInstance->fn_80233678(); break;
        case 4:  GSrender::sInstance->fn_8023369C(); break;
        case 7:  GSrender::sInstance->fn_802336C0(data->mTubeRadius, data->mRings, data->mSides); break;
        case 6:  GSrender::sInstance->fn_80233758(data->mSides); break;
        case 5:
        default: GSrender::sInstance->fn_80233714(data->mRings, data->mSides); break;
    }
    GSrender::sInstance->getModelViewStack()->pop();
}

u16 peShapeContainer::_unkVirtual_1(u32 count) {
    if (!_18) {
        return 0;
    }
    u16 left = fn_80207AA8(count);
    Unk8020CA38Spawn *spawn = lbl_8063F4B8;
    Unk8020F998Entry *entry = (Unk8020F998Entry *)mUsed;
    Unk8020F998Entry *next;
    u16 taken = left;
    for (; left != 0; left--) {
        next = (Unk8020F998Entry *)entry->mNext;
        fn_8020F998(entry, mOwner, mData, spawn);
        spawn++;
        entry = next;
    }
    return taken;
}

void peShapeContainer::_unkVirtual_2(f32 deltaTime) {
    if (!_18) {
        return;
    }
    Unk8020F998Entry *entry = (Unk8020F998Entry *)mUsed;
    while (entry != NULL) {
        Unk8020F998Entry *next = (Unk8020F998Entry *)entry->mNext;
        if (!fn_8020FE14(entry, mOwner, mData, deltaTime)) {
            fn_80207B34(entry);
        }
        entry = next;
    }
    fn_802113E8();
}

// Returns whether the pass that runs draws the particles.
BOOL peShapeContainer::fn_80210858() {
    if (!_18) {
        return FALSE;
    }
    if (mUsedCount == 0) {
        return FALSE;
    }
    u32 flags = mData->mFlags;
    if (lbl_8063F498 == 5) {
        if (flags & 0x200000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 6) {
        if (flags & 0x800000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 8) {
        if (flags & 0x400000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 9) {
        if (flags & 0x1000000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 10) {
        if (flags & 0x8) {
            return TRUE;
        }
    }
    return FALSE;
}

void peShapeContainer::_unkVirtual_3(GScamera *camera) {
    if (!fn_80210858()) {
        return;
    }
    u32 flags = mData->mFlags;
    if (flags & 0x800) {
        GSrender::sInstance->setCullMode(GX_CULL_BACK);
    } else {
        GSrender::sInstance->setCullMode(GX_CULL_NONE);
    }
    if (flags & 0x2000000) {
        GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    } else {
        GSrender::sInstance->setZCompare(true, GX_LESS);
    }
    if (lbl_8063F490 && lbl_8063F4B0->mParticle && lbl_8063F4B0->mParticle->getFlag7()) {
        GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    } else {
        GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    }
    fn_80205420(0,
                mData->mTexture,
                GX_CLAMP,
                GX_CLAMP,
                (flags & 0x20) ? GX_NEAR_MIP_NEAR : GX_NEAR,
                (flags & 0x40) ? GX_NEAR_MIP_NEAR : GX_NEAR);
    fn_80204FB8(2);

    if (flags & 0x200) {
        GSrenderLight *light = mData->mLight;
        u8 lightCount = 1;
        GSrenderLight *lights[2] = {light, NULL};
        GSrender::sInstance->setNumTevStages(1);
        GSrender::sInstance->setNumChannels(1);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GSrender::sInstance->setTevKAlphaSel(0, GX_TEV_KASEL_K0_A);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
        GSvec position;
        position = lbl_804921F0 * mData->mLightPosition;
        light->setPosition(position);
        GSrender::sInstance->configureColorChannel(0, 1, GX_SRC_REG, GX_SRC_REG, 1, &light, GX_AF_NONE, GX_DF_CLAMP);
        if (flags & 0x400) {
            GSrenderLight *specLight = mData->mSpecLight;
            lights[1] = specLight;
            GSrender::sInstance->setNumTevStages(2);
            lightCount = 2;
            GSrender::sInstance->setTevStage(1, 0xFF, 0xFF, 1);
            GSrender::sInstance->setTevColorOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GSrender::sInstance->setTevAlphaOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GSrender::sInstance->setTevColorIn(1, GX_CC_ZERO, GX_CC_RASC, GX_CC_ONE, GX_CC_CPREV);
            GSrender::sInstance->setTevAlphaIn(1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
            GSrender::sInstance->setNumChannels(2);
            GSrender::sInstance->configureColorChannel(1,
                                                       1,
                                                       GX_SRC_REG,
                                                       GX_SRC_REG,
                                                       1,
                                                       &specLight,
                                                       GX_AF_SPEC,
                                                       GX_DF_CLAMP);
            GSvec direction;
            if (mData->mLightPosition.isZero()) {
                direction.set(0.0f, -1.0f, 0.0f);
            } else {
                direction = -mData->mLightPosition;
                direction.normalize();
            }
            lbl_804921F0.multVecSR(direction, direction);
            specLight->setDirection(direction);
        }
        GSrender::sInstance->setLights(lightCount, lights);
    } else {
        GSrender::sInstance->setNumChannels(0);
        GSrender::sInstance->setNumTevStages(1);
        GSrender::sInstance->setTevStage(0, 0, 0, 0xFF);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevKSel(0, GX_TEV_KCSEL_K0, GX_TEV_KASEL_K0_A);
        GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    }

    GSrender::sInstance->setCurrentVertexFormat(fn_8023CF1C(4));
    for (Unk8020F998Entry *entry = (Unk8020F998Entry *)mUsed; entry != NULL; entry = (Unk8020F998Entry *)entry->mNext) {
        fn_80210450(entry, mData);
    }
    fn_80205278(1);
    lbl_8063F4B4 = true;
}

// Sorts the particles by their distance from the camera, the farthest first.
void peShapeContainer::fn_802113E8() {
    if (!_18) {
        return;
    }
    if (!(mData->mFlags & 0x80)) {
        return;
    }
    if (mUsedCount < 2) {
        return;
    }
    Unk8020F998Entry *entry = (Unk8020F998Entry *)mUsed->mNext;
    while (entry != NULL) {
        f32 distance = lbl_8049223C.dot(entry->mTransform.mTranslation - lbl_80492230);
        Unk8020F998Entry *prev = (Unk8020F998Entry *)entry->mPrev;
        Unk8020F998Entry *position = entry;
        while (prev != NULL) {
            if (lbl_8049223C.dot(prev->mTransform.mTranslation - lbl_80492230) >= distance) {
                break;
            }
            position = prev;
            prev = (Unk8020F998Entry *)prev->mPrev;
        }
        Unk8020F998Entry *next = (Unk8020F998Entry *)entry->mNext;
        if (position != entry) {
            fn_80207BDC(entry, position);
        }
        entry = next;
    }
}
