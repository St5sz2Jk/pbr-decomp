#include ".unsorted/8020EB1C.hpp"

#include ".unsorted/80204058.hpp"
#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/8020D250.hpp"
#include ".unsorted/80211564.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/8023B9F4.hpp"

#include <math.h>
#include <revolution/gx.h>
#include <revolution/mtx.h>

#include "common.hpp"

extern s32 lbl_8063F498;               // the pass that is drawn
extern bool lbl_8063F4B4;              // something was drawn
extern Unk8020CA38Spawn *lbl_8063F4B8; // the values for the new particles

// TODO Names
GSvertexFormat lbl_80492A9C;
GSvertexFormat lbl_80492E7C;

static inline f32 randomFloat() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (f32)(*seed >> 16) / 65536.f;
}

// TODO Name
static inline GSvec scaled(const GSvec &vec, const GSvec &scale) {
    return GSvec(vec.x * scale.x, vec.y * scale.y, vec.z * scale.z);
}

// Updates the look of a particle.
void fn_8020EB1C(Unk8020EB1CEntry *entry, Unk802078B8Owner *owner, Unk8020EB1CData *data, f32 time) {
    u32 flags = data->mFlags;
    GSvec position;
    GSvec line;
    position = GSvec(entry->mPosition.x * entry->_20->mScale.x,
                     entry->mPosition.y * entry->_20->mScale.y,
                     entry->mPosition.z * entry->_20->mScale.z);
    GSmath::rotateVecByQuat(&position, &entry->_20->mRotation);
    position += entry->_20->mTranslation;
    line = GSvec(entry->mLine.x * entry->_20->mScale.x,
                 entry->mLine.y * entry->_20->mScale.y,
                 entry->mLine.z * entry->_20->mScale.z);
    GSmath::rotateVecByQuat(&line, &entry->_20->mRotation);
    if (flags & 0x4000) {
        position -= line * 0.5f;
    }
    entry->mStart = position;
    position += line;
    entry->mEnd = position;
    fn_80211760(&entry->mColor, data->mColorCurve, time);
    entry->mColor.r += scaleColor(255 - entry->mColor.r, owner->mBrightness.r);
    entry->mColor.g += scaleColor(255 - entry->mColor.g, owner->mBrightness.g);
    entry->mColor.b += scaleColor(255 - entry->mColor.b, owner->mBrightness.b);
    entry->mColor.a = toColor(getCurveValue(data->mAlphaCurve, time), owner->mBrightness.a);
    if (flags & 0x40000) {
        fn_80211760(&entry->mColor2, data->mColor2Curve, time);
        entry->mColor2.r += scaleColor(255 - entry->mColor2.r, owner->mBrightness.r);
        entry->mColor2.g += scaleColor(255 - entry->mColor2.g, owner->mBrightness.g);
        entry->mColor2.b += scaleColor(255 - entry->mColor2.b, owner->mBrightness.b);
        entry->mColor2.a = entry->mColor.a;
    }
}

// Sets up a new particle.
void fn_8020EE6C(
    Unk8020EB1CEntry *entry, Unk802078B8Owner *owner, Unk8020EB1CData *data, Unk8020CA38Spawn *spawn, f32 ratio) {
    fn_8020CA38(entry, owner, spawn);
    f32 length = data->mLengthRange;
    if (data->mFlags & 0x2000000) {
        length *= ratio;
    } else {
        length *= randomFloat();
    }
    length += data->mLength;
    entry->mLine = data->mDirection * length;
}

// Updates a particle. Returns FALSE once it is over.
BOOL fn_8020EF5C(Unk8020EB1CEntry *entry, Unk802078B8Owner *owner, Unk8020EB1CData *data, f32 deltaTime) {
    if (fn_8020CB28(entry, owner, deltaTime) <= 0) {
        return FALSE;
    }
    fn_8020EB1C(entry, owner, data, 1.0f - entry->mTimeLeft / entry->mLifetime);
    return TRUE;
}

peParticleStripContainer::peParticleStripContainer(Unk802078B8Owner *owner, Unk8020EB1CData *data, u32 count)
    : peContainer(owner, sizeof(Unk8020EB1CEntry), count) {
    mData = data;
    mFirstFrame = 255;
}

void peParticleStripContainer::fn_80207A30() {
    if (_18) {
        return;
    }
    _18 = true;
    _29 = 0;
    mFirstFrame = 0;
    if (mData->mFlags & 0x400) {
        if (randomFloat() > mData->_34) {
            _29 |= 1;
        }
        if (mData->mFlags & 0x800) {
            mFirstFrame = f32tou8(u16tof32(mData->mTextures->mCount) * randomFloat());
        }
    }
    mTimeLeft = mOwner->_FC->mLifetime;
}

u16 peParticleStripContainer::_unkVirtual_1(u32 count) {
    if (!_18) {
        return 0;
    }
    u16 left = fn_80207AA8(count);
    Unk8020CA38Spawn *spawn = lbl_8063F4B8;
    Unk8020EB1CEntry *entry = (Unk8020EB1CEntry *)mUsed;
    Unk8020EB1CEntry *next;
    u16 taken = left;
    for (; left != 0; left--) {
        next = (Unk8020EB1CEntry *)entry->mNext;
        u16 index = mOwner->_4E + taken - left;
        fn_8020EE6C(entry, mOwner, mData, spawn, mOwner->_FC->_08 * u16tof32(index));
        spawn++;
        entry = next;
    }
    return taken;
}

void peParticleStripContainer::_unkVirtual_2(f32 deltaTime) {
    if (!_18) {
        return;
    }
    Unk8020EB1CEntry *entry = (Unk8020EB1CEntry *)mUsed;
    while (entry != NULL) {
        Unk8020EB1CEntry *next = (Unk8020EB1CEntry *)entry->mNext;
        if (!fn_8020EF5C(entry, mOwner, mData, deltaTime)) {
            fn_80207B34(entry);
        }
        entry = next;
    }
    mTimeLeft -= deltaTime;
}

// Returns whether the pass that runs draws the strip.
BOOL peParticleStripContainer::fn_8020F2D4() {
    if (!_18) {
        return FALSE;
    }
    if (mUsedCount < 2) {
        return FALSE;
    }
    u32 flags = mData->mFlags;
    if (lbl_8063F498 == 5) {
        if (flags & 0x100000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 6) {
        if (flags & 0x400000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 8) {
        if (flags & 0x200000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 9) {
        if (flags & 0x800000) {
            return TRUE;
        }
    } else if (lbl_8063F498 == 10) {
        if (flags & 0x40) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name
static inline void setTexture(u32 slot, GStexture *texture, u32 flags) {
    fn_80205420(slot,
                texture,
                GX_CLAMP,
                (GXTexWrapMode)((flags >> 8) & 3),
                (flags & 0x10) ? GX_NEAR_MIP_NEAR : GX_NEAR,
                (flags & 0x20) ? GX_NEAR_MIP_NEAR : GX_NEAR);
}

// TODO Name
static inline void sendVertex(Unk8020EB1CEntry *entry, const GSvec &position, bool twoColors) {
    GXPosition3f32(position.x, position.y, position.z);
    GXColor1u32(*(u32 *)&entry->mColor);
    if (twoColors) {
        GXColor1u32(*(u32 *)&entry->mColor2);
    }
}

void peParticleStripContainer::_unkVirtual_3(GScamera *camera) {
    if (!fn_8020F2D4()) {
        return;
    }
    u32 flags = mData->mFlags;
    bool twoColors = (flags & 0x40000) != 0;
    GSrender::sInstance->setCullMode(GX_CULL_NONE);
    GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    if (flags & 0x1000000) {
        GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    } else {
        GSrender::sInstance->setZCompare(true, GX_LESS);
    }
    fn_80204FB8(flags & 7);
    GSvertexFormat *format = &lbl_80492A9C;
    if (twoColors) {
        format = &lbl_80492E7C;
    }
    GSrender::sInstance->setCurrentVertexFormat(format);

    if (flags & 0x400) {
        Unk8020D250Textures *textures;
        u16 count;
        u16 frame = mFirstFrame;
        textures = mData->mTextures;
        count = textures->mCount;
        if (flags & 0x1000) {
            f32 frames = u16tof32(count);
            bool transition = (flags & 0x2000) != 0;
            fn_80204814(FALSE, twoColors, transition, false);
            if (transition) {
                frames -= 1.0f;
            }
            f32 position;
            if (flags & 0x4000000) {
                position = frames * (mOwner->_FC->mLifetime - mTimeLeft) / mData->mFrameTime;
            } else {
                position = mData->mFrameTime * (frames * (1.0f - mTimeLeft / mOwner->_FC->mLifetime));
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
                if (_29 & 1) {
                    next = textures->mTextures[count - frame - 2];
                    frame = count - frame - 1;
                } else {
                    next = textures->mTextures[frame + 1];
                }
                setTexture(1, next, flags);
            }
        } else {
            fn_80204814(FALSE, twoColors, false, false);
        }
        setTexture(0, textures->mTextures[frame], flags);
    } else {
        fn_80204814(FALSE, twoColors, false, false);
        fn_80205420(0,
                    mData->mTexture,
                    GX_CLAMP,
                    (GXTexWrapMode)((flags >> 8) & 3),
                    (flags & 0x10) ? GX_NEAR_MIP_NEAR : GX_NEAR,
                    (flags & 0x20) ? GX_NEAR_MIP_NEAR : GX_NEAR);
    }

    GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
    GSrender::sInstance->fn_8023352C(mUsedCount * 2);
    Unk802078B8FC *ownerData = mOwner->_FC;
    Unk8020EB1CData *data = mData;
    u16 i = 0;
    bool mirrored = (flags & 0x8000) != 0;
    bool backwards = (flags & 0x20000) != 0;
    f32 step;
    if (flags & 0x10000) {
        step = 1.0f / u16tof32(mUsedCount - 1);
    } else {
        step = ownerData->_08;
    }
    for (Unk8020EB1CEntry *entry = (Unk8020EB1CEntry *)mUsed; entry != NULL; entry = (Unk8020EB1CEntry *)entry->mNext) {
        f32 u;
        f32 x;
        if (backwards) {
            x = u16tof32(mUsedCount - i - 1);
        } else {
            x = u16tof32(i);
        }
        if (mirrored) {
            u = 1.0f - x * step;
        } else {
            u = x * step;
        }
        sendVertex(entry, entry->mStart, twoColors);
        GXTexCoord2f32(u, data->mStartV);
        sendVertex(entry, entry->mEnd, twoColors);
        GXTexCoord2f32(u, data->mEndV);
        i++;
    }
    GSrender::sInstance->fn_80233580();
    lbl_8063F4B4 = true;
}
