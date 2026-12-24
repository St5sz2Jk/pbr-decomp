#include ".unsorted/80207C4C.hpp"

#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020B4F8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/8020D250.hpp"
#include ".unsorted/8020EB1C.hpp"
#include ".unsorted/8020F998.hpp"
#include ".unsorted/80211564.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"
#include "gs/scene/GSparticle.hpp"

#include <math.h>
#include <revolution/mtx.h>

#include "common.hpp"

// TODO Names; the kinds of Unk80207C4CShape
struct Unk80207C4CCircle : public Unk80207C4CShape {
    /* 0x04 */ GSvec mCenter;
    /* 0x10 */ GSvec mLine;
    /* 0x1C */ GSvec mNormal;
    /* 0x28 */ GSvec mStart;
    /* 0x34 */ f32 mRadius;
    /* 0x38 */ f32 mRadiusRange;
    /* 0x3C */ f32 mTurns;
};

struct Unk80207C4CCone : public Unk80207C4CShape {
    /* 0x04 */ GSvec mDirection;
    /* 0x10 */ GSvec mAxis;
    /* 0x1C */ f32 mRadius;
    /* 0x20 */ f32 mRadiusRange;
    /* 0x24 */ f32 mAngle;
    /* 0x28 */ f32 mAngleRange;
    /* 0x2C */ f32 mAngleTurns;
    /* 0x30 */ f32 mTurns;
};

struct Unk80207C4CRing : public Unk80207C4CShape {
    /* 0x04 */ GSvec mCenter;
    /* 0x10 */ GSvec mNormal;
    /* 0x1C */ GSvec mStart;
    /* 0x28 */ f32 mRadius;
    /* 0x2C */ f32 mRadiusRange;
    /* 0x30 */ f32 mTurns;
};

struct Unk80208650Direction : public Unk80207C4CShape {
    /* 0x04 */ f32 mSpeed;
    /* 0x08 */ f32 mSpeedRange;
};

extern GSquat lbl_80492220;
extern GSvec lbl_80492230;                 // the position of the camera
extern GSvec lbl_8049223C;                 // the direction of the camera
extern GSvec lbl_8049362C;                 // zero
extern GSvec lbl_80493638;                 // (1, 1, 1)
extern s32 lbl_8063F498;                   // the pass that is drawn
extern _UnkParticleStruct_1 *lbl_8063F4B0; // the particle effect that is updated
extern Unk8020CA38Spawn *lbl_8063F4B8;     // the values for the new particles
extern u16 lbl_8063F4BC;                   // how many there are

static inline f32 randomFloat() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (f32)(*seed >> 16) / 65536.f;
}

// TODO Name
static inline f32 getNonzero(const f32 &x) {
    if (x < EPSILON && x > -EPSILON) {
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

// TODO Name; the value of a curve, or the time without one
static inline f32 getCurveValueOrTime(Unk80211564Curve *curve, f32 time) {
    if (curve != NULL && (curve->mFlags & 3)) {
        return getCurveValue(curve, time);
    }
    return time;
}

// Finds the position of a new particle, and the direction that it has from the middle of the shape.
void fn_80207C4C(GSvec *position, GSvec *direction, Unk80207C4CShape *shape, Unk80211564Curve **curves, f32 time) {
    GSvec line;
    GSquat rotation;
    switch (shape->mFlags & 3) {
        case 0: {
            Unk80207C4CCircle *circle = static_cast<Unk80207C4CCircle *>(shape);
            *direction = circle->mNormal;
            if ((abs(circle->mRadius) > EPSILON || abs(circle->mRadiusRange) > EPSILON) && !direction->isZero()) {
                f32 turns;
                if (shape->mFlags & 0x80) {
                    turns = getCurveValueOrTime(curves[3], time);
                    turns *= circle->mTurns;
                } else {
                    turns = randomFloat();
                }
                turns *= 2.0f * PI;
                rotation.setRotAxisRad(*direction, turns);
                *position = circle->mStart;
                GSmath::rotateVecByQuat(position, &rotation);
                f32 radius;
                if (shape->mFlags & 0x20) {
                    radius = getCurveValueOrTime(curves[1], time);
                } else {
                    radius = randomFloat();
                }
                radius *= circle->mRadiusRange;
                radius += circle->mRadius;
                *position *= radius;
            } else {
                position->set(0.0f, 0.0f, 0.0f);
            }
            line = circle->mLine;
            f32 length;
            if (shape->mFlags & 0x10) {
                length = getCurveValueOrTime(curves[0], time);
            } else {
                length = randomFloat();
            }
            line *= length;
            GSvec center = circle->mCenter;
            line += center;
            *position += line;
            if (!position->isZero()) {
                GSvec normal;
                VECNormalize(position, &normal);
                *direction = normal;
            } else {
                direction->set(0.0f, 0.0f, 0.0f);
            }
            break;
        }
        case 1: {
            Unk80207C4CCone *cone = static_cast<Unk80207C4CCone *>(shape);
            f32 angle;
            if (shape->mFlags & 0x40) {
                angle = getCurveValueOrTime(curves[2], time);
                angle *= cone->mAngleTurns;
            } else {
                angle = randomFloat();
            }
            angle *= cone->mAngleRange;
            angle += cone->mAngle;
            rotation.setRotAxisRad(GSvec(cone->mAxis), angle);
            *direction = cone->mDirection;
            GSmath::rotateVecByQuat(direction, &rotation);
            f32 turns;
            if (shape->mFlags & 0x80) {
                turns = getCurveValueOrTime(curves[3], time);
                turns *= cone->mTurns;
            } else {
                turns = randomFloat();
            }
            turns *= 2.0f * PI;
            rotation.setRotAxisRad(GSvec(cone->mDirection), turns);
            GSmath::rotateVecByQuat(direction, &rotation);
            f32 radius;
            if (shape->mFlags & 0x20) {
                radius = getCurveValueOrTime(curves[1], time);
            } else {
                radius = randomFloat();
            }
            radius *= cone->mRadiusRange;
            radius += cone->mRadius;
            *position = *direction * radius;
            break;
        }
        case 3: {
            Unk80207C4CRing *ring = static_cast<Unk80207C4CRing *>(shape);
            *direction = ring->mNormal;
            f32 turns;
            if (shape->mFlags & 0x80) {
                turns = getCurveValueOrTime(curves[3], time);
                turns *= ring->mTurns;
            } else {
                turns = randomFloat();
            }
            turns *= 2.0f * PI;
            rotation.setRotAxisRad(*direction, turns);
            *position = ring->mStart;
            GSmath::rotateVecByQuat(position, &rotation);
            f32 radius;
            if (shape->mFlags & 0x20) {
                radius = getCurveValueOrTime(curves[1], time);
            } else {
                radius = randomFloat();
            }
            radius *= ring->mRadiusRange;
            radius += ring->mRadius;
            *position *= radius;
            *position += GSvec(ring->mCenter);
            break;
        }
        default:
            position->set(0.0f, 0.0f, 0.0f);
            direction->set(0.0f, 0.0f, 0.0f);
            break;
    }
}

// Finds the velocity of a new particle.
void fn_80208650(GSvec *velocity, GSvec *direction, Unk80207C4CShape *shape, Unk80211564Curve **curves, f32 time) {
    switch (shape->mFlags & 2) {
        case 0: {
            Unk80207C4CCone *cone = static_cast<Unk80207C4CCone *>(shape);
            GSquat rotation;
            rotation.setRotAxisRad(GSvec(cone->mAxis), cone->mAngle + cone->mAngleRange * randomFloat());
            *velocity = cone->mDirection;
            GSmath::rotateVecByQuat(velocity, &rotation);
            rotation.setRotAxisRad(GSvec(cone->mDirection), PI * (2.0f * randomFloat()));
            GSmath::rotateVecByQuat(velocity, &rotation);
            f32 speed;
            if (shape->mFlags & 0x20) {
                speed = getCurveValueOrTime(curves[4], time);
            } else {
                speed = randomFloat();
            }
            speed *= cone->mRadiusRange;
            speed += cone->mRadius;
            *velocity *= speed;
            break;
        }
        case 2: {
            Unk80208650Direction *data = static_cast<Unk80208650Direction *>(shape);
            f32 speed;
            if (shape->mFlags & 0x20) {
                speed = getCurveValueOrTime(curves[4], time);
            } else {
                speed = randomFloat();
            }
            speed *= data->mSpeedRange;
            speed += data->mSpeed;
            *velocity = *direction * speed;
            break;
        }
        default: velocity->set(0.0f, 0.0f, 0.0f); break;
    }
}

// TODO Name
static inline GSvec interpolate(const GSvec &from, const GSvec &to, f32 ratio) {
    return (to - from) * ratio + from;
}

// Fills lbl_8063F4B8 for the new particles. They are spread over the time since the last update.
void fn_802089C4(Unk802078B8Owner *owner, u16 count, f32 deltaTime) {
    Unk8020CA38Spawn *spawn;
    bool ownTransforms = (owner->_FC->mFlags & 0x40) != 0;
    bool addVelocity = (owner->_FC->mFlags & 0x4) != 0;
    f32 period = owner->_FC->_08;
    f32 time = period * u16tof32(owner->_4E + count);
    f32 step = 1.0f / u16tof32(count);
    f32 ratio = 1.0f;
    f32 age = 0.0f;
    f32 ageStep = deltaTime * step;
    Unk80207C4CShape *positionShape = &owner->_FC->mPositionShape;
    spawn = lbl_8063F4B8;
    Unk80207C4CShape *velocityShape = &owner->_FC->mVelocityShape;
    while (count-- != 0) {
        GSvec direction;
        fn_80207C4C(&spawn->mPosition, &direction, positionShape, owner->_FC->mShapeCurves, time);
        fn_80208650(&spawn->mVelocity, &direction, velocityShape, owner->_FC->mShapeCurves, time);
        direction = spawn->mVelocity * age;
        spawn->mPosition += direction;
        spawn->mLifetime = owner->_FC->mParticleLifetime + owner->_FC->mParticleLifetimeRange * randomFloat() - age;
        spawn->mPull = owner->_FC->mParticlePull + owner->_FC->mParticlePullRange * randomFloat();
        if (ownTransforms) {
            spawn->mTransform.mTranslation =
                interpolate(owner->mPrevTransform.mTranslation, owner->_AC.mTranslation, ratio);
            spawn->mTransform.mRotation = owner->mPrevTransform.mRotation.slerp(owner->_AC.mRotation, ratio);
            spawn->mTransform.mScale = interpolate(owner->mPrevTransform.mScale, owner->_AC.mScale, ratio);
            if (positionShape->mFlags & 0x100) {
                spawn->mPosition -= spawn->mTransform.mTranslation;
                rotateBack(spawn->mPosition, spawn->mTransform.mRotation);
                divideByScale(spawn->mPosition, spawn->mTransform.mScale);
            }
            if (velocityShape->mFlags & 0x10) {
                rotateBack(spawn->mVelocity, spawn->mTransform.mRotation);
            }
            if (addVelocity) {
                spawn->mVelocity += owner->mVelocity;
                spawn->mVelocity += owner->mSpin.cross(spawn->mPosition - spawn->mTransform.mTranslation);
            }
        } else {
            if (positionShape->mFlags & 0x100) {
                spawn->mPosition -= owner->_AC.mTranslation;
                rotateBack(spawn->mPosition, owner->_AC.mRotation);
                divideByScale(spawn->mPosition, owner->_AC.mScale);
            }
            if (velocityShape->mFlags & 0x10) {
                rotateBack(spawn->mVelocity, owner->_AC.mRotation);
            }
        }
        time -= period;
        spawn++;
        ratio -= step;
        age += ageStep;
    }
}

// Returns how many particles are created now.
u16 fn_80209000(Unk802078B8Owner *owner, f32 deltaTime, f32 time) {
    if (owner->_4C & 0x40) {
        return 0;
    }
    if (!(owner->_4C & 0x8) && owner->mAge < owner->_FC->mStartTime) {
        return 0;
    }
    owner->_4C |= 0x8;
    if ((owner->_4C & 0x10) && owner->mAge > owner->_FC->mStartTime + owner->mDuration) {
        owner->_4C |= 0x100;
        return 0;
    }
    owner->_4C |= 0x10;
    f32 count = owner->_FC->mCount + owner->_FC->mCountRange * randomFloat();
    count *= getCurveValue(owner->_FC->mCountCurve, time);
    if (owner->mDuration < EPSILON) {
        owner->mFraction = 0.0f;
        return f32tou16(count);
    }
    count *= deltaTime;
    count += owner->mFraction;
    u16 result = f32tou16(count);
    owner->mFraction = count - u16tof32(result);
    if (result == 0 && owner->_4E == 0) {
        result = 1;
        owner->mFraction = 0.0f;
    }
    return result;
}

// Updates the transform of an emitter.
void fn_80209204(Unk802078B8Owner *owner) {
    owner->mPrevTransform = owner->_AC;
    if (owner->_4C & 1) {
        owner->_AC.mRotation.x = -owner->mRotation.x;
    } else {
        owner->_AC.mRotation.x = owner->mRotation.x;
    }
    if (owner->_4C & 2) {
        owner->_AC.mRotation.y = -owner->mRotation.y;
    } else {
        owner->_AC.mRotation.y = owner->mRotation.y;
    }
    if (owner->_4C & 4) {
        owner->_AC.mRotation.z = -owner->mRotation.z;
    } else {
        owner->_AC.mRotation.z = owner->mRotation.z;
    }
    owner->_AC.mRotation.w = owner->mRotation.w;
    Unk8020D130 local;
    local.mTranslation = owner->mPosition + owner->mOffset;
    local.mRotation = owner->mStartRotation * owner->_AC.mRotation;
    local.mScale = owner->mScale;
    fn_8020D130(&owner->_AC, owner->_20, &local);
    if (owner->_4E == 0) {
        owner->mPrevTransform = owner->_AC;
    }
}

// Lets an emitter that repeats come to its end.
void fn_802093CC(Unk802078B8Owner *owner) {
    if (owner->_4C & 0x40) {
        return;
    }
    if (!(owner->_FC->mFlags & 1)) {
        return;
    }
    owner->_4C |= 0x40;
    Unk802078B8FC *data = owner->_FC;
    f32 end = data->mStartTime + owner->mDuration;
    if (owner->mTimeLeft < data->mLifetime - end) {
        owner->mTimeLeft = data->mLifetime - end;
        owner->mAge = end;
    }
}

// Starts an emitter.
void fn_8020941C(Unk802078B8Owner *owner, Unk802078B8Owner *parent, Unk802078B8FC *data, Unk8020CA38Spawn *spawn) {
    u32 flags = data->mFlags;
    fn_8020CA38(owner, parent, spawn);
    owner->mDuration = owner->_FC->_1C + owner->_FC->_20 * randomFloat();
    if (parent == NULL && (flags & 1)) {
        owner->mTimeLeft = data->mStartTime + owner->mDuration;
    } else {
        owner->mTimeLeft = data->mLifetime;
    }
    owner->mLifetime = getNonzero(data->mLifetime);
    owner->mAge = 0.0f;
    owner->mFraction = 0.0f;
    owner->mBrightness.a = 0.0f;
    owner->_4E = 0;
    owner->_4C = 0x20;
    owner->mRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    owner->mStartRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    owner->mPrevTransform.mTranslation.set(0.0f, 0.0f, 0.0f);
    owner->mPrevTransform.mRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    owner->mPrevTransform.mScale = lbl_80493638;
    owner->_AC.mTranslation.set(0.0f, 0.0f, 0.0f);
    owner->_AC.mRotation.set(0.0f, 0.0f, 0.0f, 1.0f);
    owner->_AC.mScale = lbl_80493638;
    if (!(flags & 2) && (parent == NULL || !(parent->_FC->mFlags & 0x400))) {
        if (!(flags & 0x80)) {
            GSmath::eulerToQuat(&owner->mRotation, &data->mRotation);
        }
        if (flags & 0x700038) {
            GSvec rotation;
            if (flags & 0x8) {
                rotation.x = 2.0f * PI * randomFloat();
            } else {
                rotation.x = 0.0f;
            }
            if (flags & 0x10) {
                rotation.y = 2.0f * PI * randomFloat();
            } else {
                rotation.y = 0.0f;
            }
            if (flags & 0x20) {
                rotation.z = 2.0f * PI * randomFloat();
            } else {
                rotation.z = 0.0f;
            }
            if ((flags & 0x100000) && randomFloat() < 0.5f) {
                owner->_4C |= 1;
                rotation.x = -rotation.x;
            }
            if ((flags & 0x200000) && randomFloat() < 0.5f) {
                owner->_4C |= 2;
                rotation.y = -rotation.y;
            }
            if ((flags & 0x400000) && randomFloat() < 0.5f) {
                owner->_4C |= 4;
                rotation.z = -rotation.z;
            }
            GSmath::eulerToQuat(&owner->mStartRotation, &rotation);
        }
    }
    if (!(flags & 0x80)) {
        owner->mSpin.x = data->mSpin.x + data->mSpinRange.x * randomFloat();
        owner->mSpin.y = data->mSpin.y + data->mSpinRange.y * randomFloat();
        owner->mSpin.z = data->mSpin.z + data->mSpinRange.z * randomFloat();
    }
    owner->mBaseScale = data->mScale;
    for (peContainer *container = owner->mContainers; container != NULL; container = container->_04) {
        container->fn_80207A30();
    }
    if (owner->_104 != NULL) {
        owner->_104->fn_80207A30();
    }
}

u32 fn_802099CC(Unk802078B8Owner *owner, Unk802078B8Owner *parent, Unk802078B8FC *data, f32 deltaTime) {
    u32 flags = data->mFlags;
    s32 state = fn_8020CB28(owner, owner->_4C & 0x80 ? NULL : parent, deltaTime);
    if (state == 0) {
        if (parent == NULL && (flags & 1)) {
            if (owner->_4C & 0x40) {
                return 0;
            }
            owner->mTimeLeft += owner->mDuration;
            owner->mAge -= data->mLifetime - data->mStartTime;
            owner->_4E = 0;
        } else {
            return 0;
        }
        owner->_4C &= ~0x20;
    }
    if (state == -1) {
        owner->_4C |= 0x80;
    }
    if (state == -2) {
        owner->_4C |= 0x100;
    }
    if (owner->_4C & 0x100) {
        u16 count = 0;
        for (peContainer *container = owner->mContainers; container != NULL; container = container->_04) {
            count += container->mUsedCount;
        }
        if (owner->_104 != NULL) {
            count += owner->_104->mUsedCount;
        }
        if (count == 0) {
            return 0;
        }
    }

    f32 time;
    if (owner->_4C & 0x20) {
        time = 1.0f - owner->mTimeLeft / owner->mLifetime;
    } else {
        time = 1.0f;
    }
    GScolor<u8> color;
    fn_80211760(&color, data->mColorCurve, time);
    owner->mBrightness.r = (1.0f / 256.0f) * u8tof32(color.r);
    owner->mBrightness.g = (1.0f / 256.0f) * u8tof32(color.g);
    owner->mBrightness.b = (1.0f / 256.0f) * u8tof32(color.b);
    owner->mBrightness.a = getCurveValue(data->mAlphaCurve, time);
    if (parent != NULL) {
        owner->mBrightness.r *= 1.0f - parent->mBrightness.r;
        owner->mBrightness.r += parent->mBrightness.r;
        owner->mBrightness.g *= 1.0f - parent->mBrightness.g;
        owner->mBrightness.g += parent->mBrightness.g;
        owner->mBrightness.b *= 1.0f - parent->mBrightness.b;
        owner->mBrightness.b += parent->mBrightness.b;
        owner->mBrightness.a *= parent->mBrightness.a;
    }

    if (!(flags & 2)) {
        GSvec rotation;
        GSquat turn;
        if (parent != NULL && (parent->_FC->mFlags & 0x400)) {
            GSvec velocity = owner->mVelocity;
            if (parent->_FC->mFlags & 0x40) {
                turn = owner->_20->mRotation / lbl_8063F4B0->_120;
                GSmath::rotateVecByQuat(&velocity, &turn);
            }
            f32 length = safe_sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
            rotation.x = atan2f(-velocity.y, length);
            rotation.y = atan2f(velocity.x, velocity.z);
            rotation.z = 0.0f;
            GSmath::eulerToQuat(&owner->mRotation, &rotation);
        } else if (flags & 0x80) {
            rotation.x = data->mRotation.x * getCurveValue(data->mRotationCurves[0], time);
            rotation.y = data->mRotation.y * getCurveValue(data->mRotationCurves[1], time);
            rotation.z = data->mRotation.z * getCurveValue(data->mRotationCurves[2], time);
            GSmath::eulerToQuat(&owner->mRotation, &rotation);
        } else {
            rotation.x = deltaTime * (owner->mSpin.x * getCurveValue(data->mSpinCurves[0], time));
            rotation.y = deltaTime * (owner->mSpin.y * getCurveValue(data->mSpinCurves[1], time));
            rotation.z = deltaTime * (owner->mSpin.z * getCurveValue(data->mSpinCurves[2], time));
            GSmath::eulerToQuat(&turn, &rotation);
            owner->mRotation *= turn;
        }
    }
    owner->mScale.x = owner->mBaseScale.x * getCurveValue(data->mScaleCurves[0], time);
    owner->mScale.y = owner->mBaseScale.y * getCurveValue(data->mScaleCurves[1], time);
    owner->mScale.z = owner->mBaseScale.z * getCurveValue(data->mScaleCurves[2], time);
    owner->mOffset.x = data->mOffset.x * getCurveValue(data->mOffsetCurves[0], time);
    owner->mOffset.y = data->mOffset.y * getCurveValue(data->mOffsetCurves[1], time);
    owner->mOffset.z = data->mOffset.z * getCurveValue(data->mOffsetCurves[2], time);
    owner->_A0.x = data->mTarget.x * getCurveValue(data->mTargetCurves[0], time);
    owner->_A0.y = data->mTarget.y * getCurveValue(data->mTargetCurves[1], time);
    owner->_A0.z = data->mTarget.z * getCurveValue(data->mTargetCurves[2], time);
    fn_80209204(owner);

    if (!(owner->_4C & 0x100)) {
        u16 count = fn_80209000(owner, deltaTime, time);
        if (count != 0) {
            if (count > lbl_8063F4BC) {
                count = lbl_8063F4BC;
            }
            fn_802089C4(owner, count, owner->mDuration > EPSILON ? deltaTime : 0.0f);
            for (peContainer *container = owner->mContainers; container != NULL; container = container->_04) {
                owner->_4E += container->_unkVirtual_1(count);
            }
        }
    }
    for (peContainer *container = owner->mContainers; container != NULL; container = container->_04) {
        container->_unkVirtual_2(deltaTime);
    }
    if (owner->_104 != NULL) {
        owner->_104->_unkVirtual_2(deltaTime);
    }
    owner->mAge += deltaTime;
    return 1;
}

// Draws the particles of an emitter.
void fn_8020A4E0(Unk802078B8Owner *owner, GScamera *camera, Unk802078B8FC *data) {
    peContainer *container = owner->mContainers;
    if (owner->_4E == 0) {
        return;
    }
    GSquat prevRotation;
    GSquat rotation;
    if (owner->_FC->mFlags & 2) {
        prevRotation = owner->mPrevTransform.mRotation;
        rotation = owner->_AC.mRotation;
        owner->mPrevTransform.mRotation *= lbl_80492220;
        owner->_AC.mRotation *= lbl_80492220;
    }
    for (; container != NULL; container = container->_04) {
        container->_unkVirtual_3(camera);
    }
    if (owner->_104 != NULL) {
        owner->_104->_unkVirtual_3(camera);
    }
    if (owner->_FC->mFlags & 2) {
        owner->mPrevTransform.mRotation = prevRotation;
        owner->_AC.mRotation = rotation;
    }
}

// Stops an emitter.
void fn_8020A640(Unk802078B8Owner *owner, Unk802078B8FC *data) {
    for (peContainer *container = owner->mContainers; container != NULL; container = container->_04) {
        container->fn_80207A3C();
    }
    if (owner->_104 != NULL) {
        owner->_104->fn_80207A3C();
    }
}

// Creates the containers of an emitter.
void fn_8020A6B4(Unk802078B8Owner *owner, Unk802078B8FC *data) {
    void *nodeData;
    peContainer *container;
    u16 maxCount;
    u16 containerCount;
    Unk802068D0Node *node;
    owner->_FC = data;

    maxCount = data->mMaxCount;
    containerCount = 0;
    for (node = data->mChildren; node != NULL; node = node->mNext) {
        nodeData = node->mData;
        if (nodeData == NULL) {
            continue;
        }
        container = NULL;
        switch (node->mType) {
            case UNK_80206DF4_EMITTER: {
                if (((Unk802078B8FC *)nodeData)->mChildren != NULL) {
                    container = new peEmitterContainer(owner, (Unk802078B8FC *)nodeData, maxCount);
                }
                break;
            }
            case UNK_80206DF4_PARTICLE: {
                if (((Unk8020D250Data *)nodeData)->mTexture != NULL) {
                    container = new peParticleContainer(owner, (Unk8020D250Data *)nodeData, maxCount);
                }
                break;
            }
            case UNK_80206DF4_STRIP: {
                if (((Unk8020EB1CData *)nodeData)->mTexture != NULL) {
                    container = new peParticleStripContainer(owner, (Unk8020EB1CData *)nodeData, maxCount);
                }
                break;
            }
            case UNK_80206DF4_MODEL: {
                if (((Unk8020B4F8Data *)nodeData)->mModel != NULL) {
                    container = new peModelContainer(owner, (Unk8020B4F8Data *)nodeData, maxCount);
                }
                break;
            }
            case UNK_80206DF4_SHAPE: {
                if (((Unk8020F998Data *)nodeData)->mTexture != NULL) {
                    container = new peShapeContainer(owner, (Unk8020F998Data *)nodeData, maxCount);
                }
                break;
            }
        }
        if (container != NULL) {
            containerCount++;
            if (owner->mContainers == NULL) {
                owner->mContainers = container;
            } else {
                peContainer *last = owner->mContainers;
                while (last->_04 != NULL) {
                    last = last->_04;
                }
                last->_04 = container;
            }
        }
    }
    if (containerCount != 0) {
        node = owner->_FC->mContainer;
        if (node != NULL) {
            Unk802078B8FC *recoilData = (Unk802078B8FC *)node->mData;
            if (recoilData != NULL) {
                owner->_104 = new peRecoilContainer(owner, recoilData, (u16)(maxCount * containerCount));
            }
        }
    }
}

// Deletes the containers of an emitter.
void fn_8020A994(Unk802078B8Owner *owner) {
    peContainer *next;
    peContainer *container = owner->mContainers;
    while (container != NULL) {
        next = container->_04;
        container->fn_80207A3C();
        delete container;
        container = next;
    }
    owner->mContainers = NULL;
    if (owner->_104 != NULL) {
        delete owner->_104;
        owner->_104 = NULL;
    }
}

peEmitterContainer::peEmitterContainer(Unk802078B8Owner *owner, Unk802078B8FC *data, u32 count)
    : peContainer(owner, sizeof(Unk802078B8Owner), count) {
    mData = data;
    Unk802078B8Owner *emitter = (Unk802078B8Owner *)mFree;
    while (emitter != NULL) {
        Unk802078B8Owner *next = (Unk802078B8Owner *)emitter->mNext;
        fn_8020A6B4(emitter, data);
        emitter = next;
    }
}

peEmitterContainer::~peEmitterContainer() {
    Unk802078B8Owner *emitter = (Unk802078B8Owner *)mFree;
    while (emitter != NULL) {
        Unk802078B8Owner *next = (Unk802078B8Owner *)emitter->mNext;
        fn_8020A994(emitter);
        emitter = next;
    }
}

// Starts up to count emitters.
u16 peEmitterContainer::_unkVirtual_1(u32 count) {
    if (!_18) {
        return 0;
    }
    u16 taken = fn_80207AA8(count);
    Unk8020CA38Spawn *spawn = lbl_8063F4B8;
    Unk802078B8Owner *emitter = (Unk802078B8Owner *)mUsed;
    Unk802078B8Owner *next;
    u16 result = taken;
    while (taken != 0) {
        next = (Unk802078B8Owner *)emitter->mNext;
        fn_8020941C(emitter, mOwner, mData, spawn);
        emitter = next;
        taken--;
        spawn++;
    }
    return result;
}

// Updates the emitters.
void peEmitterContainer::_unkVirtual_2(f32 deltaTime) {
    if (!_18) {
        return;
    }
    Unk802078B8Owner *emitter = (Unk802078B8Owner *)mUsed;
    while (emitter != NULL) {
        Unk802078B8Owner *next = (Unk802078B8Owner *)emitter->mNext;
        if (fn_802099CC(emitter, mOwner, mData, deltaTime) == 0) {
            fn_8020A640(emitter, mData);
            fn_80207B34(emitter);
        }
        emitter = next;
    }
}

// Whether the current pass draws it.
BOOL peEmitterContainer::fn_8020ACD8() {
    if (!_18) {
        return FALSE;
    }
    u32 flags = mData->mFlags;
    if (mUsedCount == 0) {
        return FALSE;
    }
    if (flags & 0x80000000) {
        return FALSE;
    }
    if (lbl_8063F498 == 5) {
        if (flags & 0x2000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 6) {
        if (flags & 0x800000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 8) {
        if (flags & 0x4000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 9) {
        if (flags & 0x1000000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 10) {
        if (flags & 0x8000) {
            return TRUE;
        }
    }
    return FALSE;
}

// Draws the emitters.
void peEmitterContainer::_unkVirtual_3(GScamera *camera) {
    if (!fn_8020ACD8()) {
        return;
    }
    fn_8020AE80();
    for (Unk802078B8Owner *emitter = (Unk802078B8Owner *)mUsed; emitter != NULL;
         emitter = (Unk802078B8Owner *)emitter->mNext) {
        fn_8020A4E0(emitter, camera, mData);
    }
}

// Turns the container off and stops all emitters.
void peEmitterContainer::fn_80207A3C() {
    if (_18) {
        _18 = false;
        Unk802078B8Owner *emitter = (Unk802078B8Owner *)mUsed;
        while (emitter != NULL) {
            Unk802078B8Owner *next = (Unk802078B8Owner *)emitter->mNext;
            fn_8020A640(emitter, mData);
            emitter = next;
        }
        fn_80207B8C();
    }
}

// Sorts the emitters by their distance to the camera, the farthest first.
void peEmitterContainer::fn_8020AE80() {
    if (!_18 || mUsedCount < 2 || !(mData->mFlags & 0x40000)) {
        return;
    }
    Unk802078B8Owner *entry = (Unk802078B8Owner *)mUsed->mNext;
    while (entry != NULL) {
        f32 distance = lbl_8049223C.dot(entry->_AC.mTranslation - lbl_80492230);
        Unk802078B8Owner *prev = (Unk802078B8Owner *)entry->mPrev;
        Unk802078B8Owner *position = entry;
        while (prev != NULL) {
            if (lbl_8049223C.dot(prev->_AC.mTranslation - lbl_80492230) >= distance) {
                break;
            }
            position = prev;
            prev = (Unk802078B8Owner *)prev->mPrev;
        }
        Unk802078B8Owner *next = (Unk802078B8Owner *)entry->mNext;
        if (position != entry) {
            fn_80207BDC(entry, position);
        }
        entry = next;
    }
}

// Its emitters are started by fn_8020B028.
u16 peRecoilContainer::_unkVirtual_1(u32 count) {
    return 0;
}

void peRecoilContainer::_unkVirtual_2(f32 deltaTime) {
    if (!_18) {
        return;
    }
    Unk802078B8Owner *emitter = (Unk802078B8Owner *)mUsed;
    while (emitter != NULL) {
        Unk802078B8Owner *next = (Unk802078B8Owner *)emitter->mNext;
        if (fn_802099CC(emitter, NULL, mData, deltaTime) == 0) {
            fn_8020A640(emitter, mData);
            fn_80207B34(emitter);
        }
        emitter = next;
    }
}

// TODO Name; the rotation that turns from to to
static inline void setRotationBetween(GSquat &rotation, const GSvec &from, const GSvec &to) {
    GSvec axis;
    VECCrossProduct(&from, &to, &axis);
    if (axis.isZero()) {
        if (from.isEqual(to)) {
            rotation.set(0.0f, 0.0f, 0.0f, 1.0f);
        } else {
            rotation.setRotAxisRad(GSmath::sXAxis, PI);
        }
    } else {
        f32 cosine = from.dot(to);
        f32 angle;
        if (cosine >= 1.0f) {
            angle = 0.0f;
        } else if (cosine <= -1.0f) {
            angle = PI;
        } else {
            angle = acos(cosine);
        }
        rotation.setRotAxisRad(axis, angle);
    }
}

// Starts an emitter where a particle hits something, turned to the normal of the surface.
BOOL peRecoilContainer::fn_8020B028(const GSvec *position, const GSvec *normal, const GSvec *velocity) {
    GSvec worldPosition = *position;
    GSquat rotation;
    setRotationBetween(rotation, GSmath::sZAxis, *normal);
    GSmath::rotateVecByQuat(&worldPosition, &mOwner->_AC.mRotation);
    const GSvec &scale = mOwner->_AC.mScale;
    worldPosition.x *= scale.x;
    worldPosition.y *= scale.y;
    worldPosition.z *= scale.z;

    Unk8020CA38Spawn spawn;
    spawn.mTransform.mTranslation = mOwner->_AC.mTranslation + worldPosition;
    spawn.mTransform.mRotation = mOwner->_AC.mRotation * rotation;
    spawn.mTransform.mScale = mOwner->_AC.mScale;
    spawn.mPosition = lbl_8049362C;
    spawn.mVelocity.x = velocity->x * spawn.mTransform.mScale.x;
    spawn.mVelocity.y = velocity->y * spawn.mTransform.mScale.y;
    spawn.mVelocity.z = velocity->z * spawn.mTransform.mScale.z;
    GSmath::rotateVecByQuat(&spawn.mVelocity, &mOwner->_AC.mRotation);
    rotateBack(spawn.mVelocity, spawn.mTransform.mRotation);
    divideByScale(spawn.mVelocity, spawn.mTransform.mScale);
    spawn.mLifetime = mData->mParticleLifetime + mData->mParticleLifetimeRange * randomFloat();
    spawn.mPull = mData->mParticlePull + mData->mParticlePullRange * randomFloat();
    Unk802078B8Owner *emitter = (Unk802078B8Owner *)fn_80207A58();
    if (emitter == NULL) {
        return FALSE;
    }
    fn_8020941C(emitter, mOwner, mData, &spawn);
    return TRUE;
}
