#include ".unsorted/8020D250.hpp"

#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/80211564.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/8023B9F4.hpp"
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
extern GSvec lbl_80492230;                 // the position of the camera
extern GSvec lbl_8049223C;                 // the direction of the camera
extern GSvec lbl_80492248;                 // its up vector
extern GSvec lbl_80492254;                 // its right vector

void fn_80204814(BOOL force, bool twoColors, bool transition, bool arg3);
void fn_80204FB8(u32 blendMode);
void fn_80205420(u32 slot,
                 GStexture *texture,
                 GXTexWrapMode wrapS,
                 GXTexWrapMode wrapT,
                 GXTexFilter minFilter,
                 GXTexFilter magFilter);

// TODO Names
GSvertexFormat lbl_804922DC;
GSvertexFormat lbl_804926BC;

static inline f32 randomFloat() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (f32)(*seed >> 16) / 65536.f;
}

static inline f32 getAngle(f32 y, f32 x) {
    return atan2(y, x);
}

// TODO Name
static inline f32 getNonzero(const f32 &x) {
    if (x < EPSILON && x > -EPSILON) {
        return x < 0.0f ? -EPSILON : EPSILON;
    }
    return x;
}

// TODO Name
static inline GSvec rotate(const GSvec &vec, GSquat &rotation) {
    GSvec result = vec;
    GSmath::rotateVecByQuat(&result, &rotation);
    return result;
}

// TODO Name
static inline void setTexture(u32 slot, GStexture *texture, u32 flags) {
    fn_80205420(slot,
                texture,
                (GXTexWrapMode)((flags >> 12) & 3),
                (GXTexWrapMode)((flags >> 14) & 3),
                (flags & 0x80) ? GX_NEAR_MIP_NEAR : GX_NEAR,
                (flags & 0x100) ? GX_NEAR_MIP_NEAR : GX_NEAR);
}

// TODO Name
static inline void multiply(GSvec &vec, const GSvec &scale) {
    vec.x *= scale.x;
    vec.y *= scale.y;
    vec.z *= scale.z;
}

// Updates the look of a particle.
void fn_8020D250(Unk8020D250Entry *entry, Unk802078B8Owner *owner, Unk8020D250Data *data, f32 time) {
    u32 flags = data->mFlags;
    entry->mWorldPosition = GSvec(entry->mPosition.x * entry->_20->mScale.x,
                                  entry->mPosition.y * entry->_20->mScale.y,
                                  entry->mPosition.z * entry->_20->mScale.z);
    GSmath::rotateVecByQuat(&entry->mWorldPosition, &entry->_20->mRotation);
    entry->mWorldPosition += entry->_20->mTranslation;
    if (flags & 0x200) {
        entry->mRotation = data->_24;
    } else {
        entry->mRotation = 0.0f;
    }
    if (entry->mFlags & 1) {
        entry->mRotation -= entry->mStartAngle + entry->mAngle;
    } else {
        entry->mRotation += entry->mStartAngle + entry->mAngle;
    }
    entry->mSize.x = entry->mStartSize.x * getCurveValue(data->mWidthCurve, time);
    entry->mSize.y = entry->mStartSize.y * getCurveValue(data->mHeightCurve, time);
    fn_80211760(&entry->mColor, data->mColorCurve, time);
    entry->mColor.r += scaleColor(255 - entry->mColor.r, owner->mBrightness.r);
    entry->mColor.g += scaleColor(255 - entry->mColor.g, owner->mBrightness.g);
    entry->mColor.b += scaleColor(255 - entry->mColor.b, owner->mBrightness.b);
    entry->mColor.a = toColor(getCurveValue(data->mAlphaCurve, time), owner->mBrightness.a);
    if (flags & 0x2000000) {
        fn_80211760(&entry->mColor2, data->mColor2Curve, time);
        entry->mColor2.r += scaleColor(255 - entry->mColor2.r, owner->mBrightness.r);
        entry->mColor2.g += scaleColor(255 - entry->mColor2.g, owner->mBrightness.g);
        entry->mColor2.b += scaleColor(255 - entry->mColor2.b, owner->mBrightness.b);
        entry->mColor2.a = entry->mColor.a;
    }
}

// Sets up a new particle.
void fn_8020D614(Unk8020D250Entry *entry, Unk802078B8Owner *owner, Unk8020D250Data *data, Unk8020CA38Spawn *spawn) {
    u32 flags = data->mFlags;
    fn_8020CA38(entry, owner, spawn);
    entry->mFlags = 0;
    f32 size = randomFloat();
    entry->mStartSize.x = data->mSizeRange.x * size;
    entry->mStartSize.y = data->mSizeRange.y * size;
    entry->mStartSize += data->mSize;
    if (flags & 0x40) {
        entry->mStartAngle = 2.0f * PI * randomFloat();
    } else {
        entry->mStartAngle = 0.0f;
    }
    if ((flags & 0x20) && randomFloat() < 0.5f) {
        entry->mFlags |= 1;
    }
    entry->mAngle = data->mAngle;
    entry->mSpin = data->mSpin + data->mSpinRange * randomFloat();
    entry->mFirstFrame = 0;
    if (flags & 0x100000) {
        if (randomFloat() > data->_58) {
            entry->mFlags |= 2;
        }
        if (flags & 0x200000) {
            entry->mFirstFrame = f32tou8(u16tof32(data->mTextures->mCount) * randomFloat());
        }
    }
}

// Updates a particle. Returns FALSE once it is over.
BOOL fn_8020D8C4(Unk8020D250Entry *entry, Unk802078B8Owner *owner, Unk8020D250Data *data, f32 deltaTime) {
    if (fn_8020CB28(entry, owner, deltaTime) <= 0) {
        return FALSE;
    }
    f32 time = 1.0f - entry->mTimeLeft / entry->mLifetime;
    if (data->mFlags & 0x10000) {
        entry->mAngle = data->mAngle * getCurveValue(data->mAngleCurve, time);
    }
    entry->mAngle += entry->mSpin * deltaTime;
    fn_8020D250(entry, owner, data, time);
    return TRUE;
}

// TODO Name
static inline void sendVertex(Unk8020D250Entry *entry, const GSvec &position, const GSvec &normal, bool twoColors) {
    GXPosition3f32(position.x, position.y, position.z);
    f32 z = normal.z;
    f32 y = normal.y;
    f32 x = normal.x;
    GXNormal3f32(x, y, z);
    GXColor1u32(*(u32 *)&entry->mColor);
    if (twoColors) {
        GXColor1u32(*(u32 *)&entry->mColor2);
    }
}

// Draws a particle.
void fn_8020D9F0(Unk8020D250Entry *entry, Unk802078B8Owner *owner, Unk8020D250Data *data) {
    u32 flags = data->mFlags;
    bool twoColors = (flags & 0x2000000) != 0;
    bool hasFrames = (flags & 0x100000) != 0;
    if ((flags & 0x600) == 0x200) {
        if (lbl_8049223C.dot(entry->mWorldPosition - lbl_80492230) <= 0.01f + lbl_8063F48C) {
            return;
        }
    }
    if (FLOAT_EQUAL(entry->_20->mScale.x, 0.0f) || FLOAT_EQUAL(entry->_20->mScale.y, 0.0f) ||
        FLOAT_EQUAL(entry->_20->mScale.z, 0.0f) || FLOAT_EQUAL(entry->mSize.x, 0.0f) ||
        FLOAT_EQUAL(entry->mSize.y, 0.0f)) {
        return;
    }

    if (hasFrames) {
        Unk8020D250Textures *textures = data->mTextures;
        u16 count;
        u16 frame = entry->mFirstFrame;
        count = textures->mCount;
        if (flags & 0x400000) {
            f32 frames = u16tof32(count);
            bool transition = (flags & 0x800000) != 0;
            if (transition) {
                frames -= 1.0f;
            }
            f32 position;
            if (flags & 0x1000000) {
                position = frames * (entry->mLifetime - entry->mTimeLeft) / getNonzero(data->mFrameTime);
            } else {
                position = data->mFrameTime * (frames * (1.0f - entry->mTimeLeft / entry->mLifetime));
            }
            position = fmod(position + u16tof32(frame), frames);
            frame = f32tou16(position);
            frame %= count;
            if (transition) {
                u8 weight = f32tou8(255.0f * (position - u16tof32(frame)));
                GScolor<u8> color;
                color.r = color.g = color.b = color.a = weight;
                GSrender::sInstance->setTevKColor(0, &color);
                GStexture *next;
                if (entry->mFlags & 2) {
                    next = textures->mTextures[count - frame - 2];
                    frame = count - frame - 1;
                } else {
                    next = textures->mTextures[frame + 1];
                }
                setTexture(1, next, flags);
            }
        }
        setTexture(0, textures->mTextures[frame], flags);
    }

    GSvec right;
    GSvec up;
    GSvec normal;
    GSvec position;
    GSvec corner;
    GSquat rotation;
    if (flags & 0x200) {
        if (flags & 0x400) {
            up = GSmath::sYAxis;
        } else {
            up = lbl_80492248;
        }
        right = lbl_80492254;
        normal = -lbl_8049223C;
    } else {
        QUATRotAxisRad(&rotation, &GSmath::sYAxis, data->_24);
        GSquat second;
        QUATRotAxisRad(&second, &GSmath::sZAxis, data->_28);
        second *= rotation;
        right = rotate(GSmath::sXAxis, second);
        up = rotate(GSmath::sYAxis, second);
        if (owner->_FC->mFlags & 0x400) {
            GSvec euler;
            GSvec direction = entry->mVelocity;
            euler.x = getAngle(-direction.y, safe_sqrt(direction.x * direction.x + direction.z * direction.z));
            euler.y = getAngle(direction.x, direction.z);
            euler.z = 0.0f;
            GSmath::eulerToQuat(&rotation, &euler);
            GSmath::rotateVecByQuat(&right, &rotation);
            GSmath::rotateVecByQuat(&up, &rotation);
        }
        GSmath::rotateVecByQuat(&right, &entry->_20->mRotation);
        GSmath::rotateVecByQuat(&up, &entry->_20->mRotation);
        normal = right.cross(&up);
    }

    if (flags & 0x10) {
        if ((entry->mRotation > 0.0f ? entry->mRotation : -entry->mRotation) > EPSILON) {
            QUATRotAxisRad(&rotation, &normal, entry->mRotation);
            GSmath::rotateVecByQuat(&up, &rotation);
            GSmath::rotateVecByQuat(&right, &rotation);
        }
    }
    rotation = entry->_20->mRotation.inverse();
    corner = rotate(right, rotation);
    multiply(corner, entry->_20->mScale);
    GSmath::rotateVecByQuat(&corner, &entry->_20->mRotation);
    right *= right.dot(corner);
    corner = rotate(up, rotation);
    multiply(corner, entry->_20->mScale);
    GSmath::rotateVecByQuat(&corner, &entry->_20->mRotation);
    up *= up.dot(corner);
    right *= entry->mSize.x;
    up *= entry->mSize.y;
    if (!(flags & 0x10)) {
        if ((entry->mRotation > 0.0f ? entry->mRotation : -entry->mRotation) > EPSILON) {
            QUATRotAxisRad(&rotation, &normal, entry->mRotation);
            GSmath::rotateVecByQuat(&up, &rotation);
            GSmath::rotateVecByQuat(&right, &rotation);
        }
    }
    position = entry->mWorldPosition;
    if (flags & 0x40000) {
        position += right * data->mOffset.x;
        position += up * data->mOffset.y;
    }

    GSrender::sInstance->fn_8023352C(4);
    corner = position;
    corner -= right;
    corner += up;
    sendVertex(entry, corner, normal, twoColors);
    GXTexCoord2s16(data->mLeft, data->mTop);
    corner += right;
    corner += right;
    sendVertex(entry, corner, normal, twoColors);
    GXTexCoord2s16(data->mRight, data->mTop);
    corner -= up;
    corner -= up;
    sendVertex(entry, corner, normal, twoColors);
    GXTexCoord2s16(data->mRight, data->mBottom);
    corner -= right;
    corner -= right;
    sendVertex(entry, corner, normal, twoColors);
    GXTexCoord2s16(data->mLeft, data->mBottom);
    GSrender::sInstance->fn_80233580();
}

peParticleContainer::peParticleContainer(Unk802078B8Owner *owner, Unk8020D250Data *data, u32 count)
    : peContainer(owner, sizeof(Unk8020D250Entry), count) {
    mData = data;
}

u16 peParticleContainer::_unkVirtual_1(u32 count) {
    if (!_18) {
        return 0;
    }
    u16 left = fn_80207AA8(count);
    Unk8020CA38Spawn *spawn = lbl_8063F4B8;
    Unk8020D250Entry *entry = (Unk8020D250Entry *)mUsed;
    Unk8020D250Entry *next;
    u16 taken = left;
    for (; left != 0; left--) {
        next = (Unk8020D250Entry *)entry->mNext;
        fn_8020D614(entry, mOwner, mData, spawn);
        spawn++;
        entry = next;
    }
    return taken;
}

void peParticleContainer::_unkVirtual_2(f32 deltaTime) {
    if (!_18) {
        return;
    }
    Unk8020D250Entry *entry = (Unk8020D250Entry *)mUsed;
    while (entry != NULL) {
        Unk8020D250Entry *next = (Unk8020D250Entry *)entry->mNext;
        if (!fn_8020D8C4(entry, mOwner, mData, deltaTime)) {
            fn_80207B34(entry);
        }
        entry = next;
    }
}

// Returns whether the pass that runs draws the particles.
BOOL peParticleContainer::fn_8020E554() {
    if (!_18) {
        return FALSE;
    }
    if (mUsedCount == 0) {
        return FALSE;
    }
    u32 flags = mData->mFlags;
    if (lbl_8063F498 == 5) {
        if (flags & 0x8000000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 6) {
        if (flags & 0x20000000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 8) {
        if (flags & 0x10000000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 9) {
        if (flags & 0x40000000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 10) {
        if (flags & 0x800) {
            return TRUE;
        }
    }
    return FALSE;
}

void peParticleContainer::_unkVirtual_3(GScamera *camera) {
    if (!fn_8020E554()) {
        return;
    }
    fn_8020E8F8();

    u32 flags = mData->mFlags;
    bool twoColors = (flags & 0x2000000) != 0;
    bool arg3 = (flags & 0x80000000) != 0;
    bool hasFrames = (flags & 0x100000) != 0;
    if (flags & 0x200) {
        GSrender::sInstance->setCullMode(GX_CULL_BACK);
    } else {
        GSrender::sInstance->setCullMode(GX_CULL_NONE);
    }
    if ((flags & 0x600) == 0x200) {
        if (lbl_8063F490 && lbl_8063F4B0->mParticle && lbl_8063F4B0->mParticle->getFlag7()) {
            GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
        } else {
            GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
        }
    } else {
        GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    }
    if (flags & 0x4000000) {
        GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    } else {
        GSrender::sInstance->setZCompare(true, GX_LESS);
    }
    fn_80204FB8(flags & 7);
    GSvertexFormat *format = &lbl_804922DC;
    if (twoColors) {
        format = &lbl_804926BC;
    }
    GSrender::sInstance->setCurrentVertexFormat(format);
    if (hasFrames) {
        fn_80204814(FALSE, twoColors, (flags & 0xC00000) == 0xC00000, arg3);
    } else {
        fn_80204814(FALSE, twoColors, false, arg3);
        fn_80205420(0,
                    mData->mTexture,
                    (GXTexWrapMode)((flags >> 12) & 3),
                    (GXTexWrapMode)((flags >> 14) & 3),
                    (flags & 0x80) ? GX_NEAR_MIP_NEAR : GX_NEAR,
                    (flags & 0x100) ? GX_NEAR_MIP_NEAR : GX_NEAR);
    }
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    for (Unk8020D250Entry *entry = (Unk8020D250Entry *)mUsed; entry != NULL; entry = (Unk8020D250Entry *)entry->mNext) {
        fn_8020D9F0(entry, mOwner, mData);
    }
    lbl_8063F4B4 = true;
}

// Sorts the particles by their distance from the camera, the farthest first.
void peParticleContainer::fn_8020E8F8() {
    if (!_18) {
        return;
    }
    if (mUsedCount < 2 || !(mData->mFlags & 0x80000)) {
        return;
    }
    Unk8020D250Entry *entry = (Unk8020D250Entry *)mUsed->mNext;
    while (entry != NULL) {
        f32 distance = lbl_8049223C.dot(entry->mWorldPosition - lbl_80492230);
        Unk8020D250Entry *prev = (Unk8020D250Entry *)entry->mPrev;
        Unk8020D250Entry *position = entry;
        while (prev != NULL) {
            if (lbl_8049223C.dot(prev->mWorldPosition - lbl_80492230) >= distance) {
                break;
            }
            position = prev;
            prev = (Unk8020D250Entry *)prev->mPrev;
        }
        Unk8020D250Entry *next = (Unk8020D250Entry *)entry->mNext;
        if (position != entry) {
            fn_80207BDC(entry, position);
        }
        entry = next;
    }
}
