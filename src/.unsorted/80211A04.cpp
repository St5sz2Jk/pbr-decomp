#include ".unsorted/80211A04.hpp"

#include ".unsorted/80213694.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <string.h>

#include "common.hpp"

// the identity
extern GSmtx lbl_804932B0;

f32 fn_80211AF8(f32 t, f32 p0, f32 p1, f32 p2, f32 p3);
f32 fn_80211B44(s32 count, const Unk80211A04Key *keys, f32 time);

// TODO Name: finds the frames around a time, and how far it is between them
BOOL Unk80211A04::fn_80211A04(f32 time, Unk80211A04Frame **frame, Unk80211A04Frame **next, f32 *t) {
    for (u32 i = 0; i < mData->mFrameCount; i++) {
        if (time <= (f32)mFrames[i]->mTime) {
            u32 previous = i;
            if (i != 0) {
                previous = i - 1;
            }
            *frame = mFrames[previous];
            *next = mFrames[i];
            if (i != previous) {
                *t = (time - (f32)(*frame)->mTime) / (f32)((*next)->mTime - (*frame)->mTime);
            } else {
                *t = 0.0f;
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: a point of a Bezier curve
f32 fn_80211AF8(f32 t, f32 p0, f32 p1, f32 p2, f32 p3) {
    f32 inv = 1.0f - t;
    f32 inv2 = inv * inv;
    f32 t2 = t * t;
    return p0 * (inv2 * inv) + p1 * (3.0f * t * inv2) + p2 * (3.0f * t2 * inv) + p3 * (t2 * t);
}

// TODO Name: the value of a curve at a time
f32 fn_80211B44(s32 count, const Unk80211A04Key *keys, f32 time) {
    s32 i;
    count = (count - 1) / 3 + 1;
    for (i = 0; i < count; i++) {
        const s32 point = i * 3;
        if (time < keys[point].mTime) {
            break;
        }
    }
    if (i == 0) {
        return keys[0].mValue;
    }
    if (i == count) {
        const s32 point = (count - 1) * 3;
        return keys[point].mValue;
    }
    const s32 point0 = (i - 1) * 3;
    const s32 point1 = point0 + 1;
    const s32 point2 = point0 + 2;
    const s32 point3 = i * 3;
    f32 t = (time - keys[point0].mTime) / (keys[point3].mTime - keys[point0].mTime);
    return fn_80211AF8(t, keys[point0].mValue, keys[point1].mValue, keys[point2].mValue, keys[point3].mValue);
}

// TODO Name: the color of the surface
GScolor<u8> Unk80211A04::fn_80211C24(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    GScolor<u8> result;
    f32 channels[4];
    const u8 *color = (const u8 *)&frame->mColor;
    const u8 *nextColor = (const u8 *)&next->mColor;
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 4; i++) {
        if (frame->mColorKeyCounts[i] != 0) {
            channels[i] = 255.0f * fn_80211B44(frame->mColorKeyCounts[i], frame->mColorKeys[i], t);
            if (channels[i] < 0.0f) {
                channels[i] = 0.0f;
            } else if (channels[i] > 255.0f) {
                channels[i] = 255.0f;
            }
        } else {
            channels[i] = inv * (f32)color[i] + t * (f32)nextColor[i];
        }
    }
    result.r = channels[0];
    result.g = channels[1];
    result.b = channels[2];
    result.a = channels[3];
    return result;
}

// TODO Name: the alpha of the surface, from 0 to 1
f32 Unk80211A04::fn_80211DC4(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    f32 alpha;
    f32 inv = 1.0f - t;
    if (frame->mColorKeyCounts[3] != 0) {
        alpha = 255.0f * fn_80211B44(frame->mColorKeyCounts[3], frame->mColorKeys[3], t);
        if (alpha < 0.0f) {
            alpha = 0.0f;
        } else if (alpha > 255.0f) {
            alpha = 255.0f;
        }
    } else {
        alpha = inv * (f32)frame->mColor.a + t * (f32)next->mColor.a;
    }
    return alpha / 255.0f;
}

// TODO Name: the size of the surface
BOOL Unk80211A04::fn_80211E6C(
    f32 *width, f32 *height, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    f32 *values[2];
    f32 inv = 1.0f - t;
    values[0] = width;
    values[1] = height;
    for (s32 i = 0; i < 2; i++) {
        if (frame->mSizeKeyCounts[i] != 0) {
            *values[i] = mData->mSizeFactor * fn_80211B44(frame->mSizeKeyCounts[i], frame->mSizeKeys[i], t);
            if (*values[i] < 0.0f) {
                *values[i] = 0.0f;
            }
        } else {
            *values[i] = inv * frame->mSize[i] + t * next->mSize[i];
        }
    }
    return TRUE;
}

// TODO Name: the angles of a cylinder, a ring or a sphere
BOOL Unk80211A04::fn_80211F78(
    f32 *angle, f32 *angle2, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    f32 *values[2];
    f32 inv = 1.0f - t;
    values[0] = angle;
    values[1] = angle2;
    for (s32 i = 0; i < 2; i++) {
        if (frame->mAngleKeyCounts[i] != 0) {
            *values[i] = mData->mAngleFactor * fn_80211B44(frame->mAngleKeyCounts[i], frame->mAngleKeys[i], t);
        } else {
            *values[i] = inv * frame->mAngles[i] + t * next->mAngles[i];
        }
    }
    return TRUE;
}

// TODO Name: the scale of a texture layer
GSvec2 Unk80211A04::fn_8021205C(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, s32 index, f32 t) {
    f32 values[2];
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 2; i++) {
        if (frame->mTexScaleKeyCounts[index][i] != 0) {
            values[i] = mData->mTexScaleFactor *
                        fn_80211B44(frame->mTexScaleKeyCounts[index][i], frame->mTexScaleKeys[index][i], t);
        } else {
            values[i] =
                inv * ((const f32 *)&frame->mTexScale[index])[i] + t * ((const f32 *)&next->mTexScale[index])[i];
        }
    }
    return *(GSvec2 *)values;
}

// TODO Name: the offset of a texture layer
GSvec2 Unk80211A04::fn_80212148(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, s32 index, f32 t) {
    f32 values[2];
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 2; i++) {
        if (frame->mTexOffsetKeyCounts[index][i] != 0) {
            values[i] = mData->mTexOffsetFactor *
                        fn_80211B44(frame->mTexOffsetKeyCounts[index][i], frame->mTexOffsetKeys[index][i], t);
        } else {
            values[i] =
                inv * ((const f32 *)&frame->mTexOffset[index])[i] + t * ((const f32 *)&next->mTexOffset[index])[i];
        }
    }
    return *(GSvec2 *)values;
}

// TODO Name: the first color of a texture layer
GScolor<u8> Unk80211A04::fn_80212234(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, s32 index, f32 t) {
    GScolor<u8> result;
    if (!mData->_1C[index]) {
        result.r = mFrames[0]->_9C[index].r;
        result.g = mFrames[0]->_9C[index].g;
        result.b = mFrames[0]->_9C[index].b;
        result.a = mFrames[0]->_9C[index].a;
        return result;
    }
    f32 channels[4];
    const u8 *color = (const u8 *)&frame->_9C[index];
    const u8 *nextColor = (const u8 *)&next->_9C[index];
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 4; i++) {
        if (frame->_9CKeyCounts[index][i] != 0) {
            channels[i] = 255.0f * fn_80211B44(frame->_9CKeyCounts[index][i], frame->_9CKeys[index][i], t);
            if (channels[i] < 0.0f) {
                channels[i] = 0.0f;
            } else if (channels[i] > 255.0f) {
                channels[i] = 255.0f;
            }
        } else {
            channels[i] = inv * (f32)color[i] + t * (f32)nextColor[i];
        }
    }
    result.r = channels[0];
    result.g = channels[1];
    result.b = channels[2];
    result.a = channels[3];
    return result;
}

// TODO Name: the second color of a texture layer
GScolor<u8> Unk80211A04::fn_8021242C(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, s32 index, f32 t) {
    GScolor<u8> result;
    if (!mData->_1C[index]) {
        result.r = mFrames[0]->_AC[index].r;
        result.g = mFrames[0]->_AC[index].g;
        result.b = mFrames[0]->_AC[index].b;
        result.a = mFrames[0]->_AC[index].a;
        return result;
    }
    f32 channels[4];
    const u8 *color = (const u8 *)&frame->_AC[index];
    const u8 *nextColor = (const u8 *)&next->_AC[index];
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 4; i++) {
        if (frame->_ACKeyCounts[index][i] != 0) {
            channels[i] = 255.0f * fn_80211B44(frame->_ACKeyCounts[index][i], frame->_ACKeys[index][i], t);
            if (channels[i] < 0.0f) {
                channels[i] = 0.0f;
            } else if (channels[i] > 255.0f) {
                channels[i] = 255.0f;
            }
        } else {
            channels[i] = inv * (f32)color[i] + t * (f32)nextColor[i];
        }
    }
    result.r = channels[0];
    result.g = channels[1];
    result.b = channels[2];
    result.a = channels[3];
    return result;
}

// TODO Name: columns at even distances
BOOL Unk80211A04::fn_80212624(f32 *columns, const Unk80211A04Frame *frame) {
    u32 i;
    u32 count = frame->mColumnCount;
    f32 last = (f32)(count - 1);
    for (i = 0; i < count; i++) {
        columns[i] = (f32)i / last;
    }
    return TRUE;
}

// TODO Name: rows at even distances
BOOL Unk80211A04::fn_8021278C(f32 *rows, const Unk80211A04Frame *frame) {
    u32 i;
    u32 count = frame->mRowCount;
    f32 last = (f32)(count - 1);
    for (i = 0; i < count; i++) {
        rows[i] = (f32)i / last;
    }
    return TRUE;
}

// TODO Name: the columns of the frame
BOOL Unk80211A04::fn_802128F4(f32 *columns, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    const f32 *values;
    const f32 *nextValues;
    u32 i;
    u32 count;
    count = frame->mColumnCount;
    values = frame->mColumns;
    nextValues = next->mColumns;
    for (i = 0; i < count; i++) {
        columns[i] = (1.0f - t) * values[i] + t * nextValues[i];
    }
    return TRUE;
}

// TODO Name: the rows of the frame
BOOL Unk80211A04::fn_80212A6C(f32 *rows, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    const f32 *values;
    const f32 *nextValues;
    u32 i;
    u32 count;
    count = frame->mRowCount;
    values = frame->mRows;
    nextValues = next->mRows;
    for (i = 0; i < count; i++) {
        rows[i] = (1.0f - t) * values[i] + t * nextValues[i];
    }
    return TRUE;
}

// TODO Name: the offsets of the frame
BOOL Unk80211A04::fn_80212BE4(f32 *offsets, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    const f32 *values;
    const f32 *nextValues;
    u32 i;
    u32 count;
    count = frame->mOffsetCount;
    values = frame->mOffsets;
    nextValues = next->mOffsets;
    for (i = 0; i < count; i++) {
        offsets[i] = (1.0f - t) * values[i] + t * nextValues[i];
    }
    return TRUE;
}

// TODO Name: the colors of the rows or columns
BOOL Unk80211A04::fn_80212D5C(
    u8 *byRow, u8 *colors, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    const u8 *values;
    const u8 *nextValues;
    u32 count;
    f32 inv;
    *byRow = frame->mColorsByRow;
    if (!frame->mColorsByRow) {
        values = (const u8 *)frame->mColumnColors;
        nextValues = (const u8 *)next->mColumnColors;
        count = frame->mColumnColorCount;
    } else {
        values = (const u8 *)frame->mRowColors;
        nextValues = (const u8 *)next->mRowColors;
        count = frame->mRowColorCount;
    }
    inv = 1.0f - t;
    for (u32 i = 0; i < count; i++) {
        colors[0] = inv * (f32)values[0] + t * (f32)nextValues[0];
        colors[1] = inv * (f32)values[1] + t * (f32)nextValues[1];
        colors[2] = inv * (f32)values[2] + t * (f32)nextValues[2];
        colors[3] = inv * (f32)values[3] + t * (f32)nextValues[3];
        colors += 4;
        values += 4;
        nextValues += 4;
    }
    return TRUE;
}

// TODO Name: the scale
GSvec Unk80211A04::fn_80212EBC(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    GSvec result;
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 3; i++) {
        if (frame->mScaleKeyCounts[i] != 0) {
            ((f32 *)&result)[i] = mData->mScaleFactor * fn_80211B44(frame->mScaleKeyCounts[i], frame->mScaleKeys[i], t);
        } else {
            ((f32 *)&result)[i] = inv * ((const f32 *)&frame->mScale)[i] + t * ((const f32 *)&next->mScale)[i];
        }
    }
    return result;
}

// TODO Name: the translation
GSvec Unk80211A04::fn_80212F94(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    GSvec result;
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 3; i++) {
        if (frame->mTranslationKeyCounts[i] != 0) {
            ((f32 *)&result)[i] =
                mData->mTranslationFactor * fn_80211B44(frame->mTranslationKeyCounts[i], frame->mTranslationKeys[i], t);
        } else {
            ((f32 *)&result)[i] =
                inv * ((const f32 *)&frame->mTranslation)[i] + t * ((const f32 *)&next->mTranslation)[i];
        }
    }
    return result;
}

// TODO Name: the point around which the surface turns and is scaled
GSvec Unk80211A04::fn_8021306C(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    GSvec result;
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 3; i++) {
        if (frame->mPivotKeyCounts[i] != 0) {
            ((f32 *)&result)[i] = mData->mPivotFactor * fn_80211B44(frame->mPivotKeyCounts[i], frame->mPivotKeys[i], t);
        } else {
            ((f32 *)&result)[i] = inv * ((const f32 *)&frame->mPivot)[i] + t * ((const f32 *)&next->mPivot)[i];
        }
    }
    return result;
}

// TODO Name: the rotation
GSvec Unk80211A04::fn_80213144(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t) {
    GSvec result;
    f32 inv = 1.0f - t;
    for (s32 i = 0; i < 3; i++) {
        if (frame->mRotationKeyCounts[i] != 0) {
            ((f32 *)&result)[i] =
                mData->mRotationFactor * fn_80211B44(frame->mRotationKeyCounts[i], frame->mRotationKeys[i], t);
        } else {
            ((f32 *)&result)[i] = inv * ((const f32 *)&frame->mRotation)[i] + t * ((const f32 *)&next->mRotation)[i];
        }
    }
    return result;
}

static inline void setScale(GSmtx *mtx, f32 x, f32 y, f32 z) {
    MTXScale(mtx->mMatrix, x, y, z);
}

static inline void translateBy(GSmtx *mtx, GSvec translation) {
    mtx->translate(translation);
}

static inline void rotateAxis(GSmtx *mtx, GSvec axis, f32 rad) {
    GSmtx rotation;
    rotation.setRotAxisRad(axis, rad);
    mtx->preConcat(rotation);
}

// TODO Name: the matrices of the surface: the scale and the rotations of its data, and the steps in their order
BOOL Unk80211A04::fn_8021321C(GSmtx *mtx,
                              GSmtx *mtx2,
                              const Unk80213694Data *surface,
                              s32 count,
                              const u8 *order,
                              const Unk80211A04Frame *frame,
                              const Unk80211A04Frame *next,
                              f32 t) {
    GSvec scale = fn_80212EBC(frame, next, t);
    GSvec translation = fn_80212F94(frame, next, t);
    GSvec pivot = fn_8021306C(frame, next, t);
    GSvec rotation = fn_80213144(frame, next, t);
    GSvec toPivot;
    toPivot.x = -pivot.x;
    toPivot.y = -pivot.y;
    toPivot.z = -pivot.z;
    bool isScaleLast = true;
    memcpy(mtx2, &lbl_804932B0, sizeof(GSmtx));
    for (s32 i = 0; i < count; i++) {
        switch (order[i]) {
            case 4:
                if (i != 0 &&
                    (fabsf(scale.x - 1.0f) > 1e-5f || fabsf(scale.y - 1.0f) > 1e-5f || fabsf(scale.z - 1.0f) > 1e-5f)) {
                    mtx2->translate(toPivot);
                    mtx2->scale(scale);
                    mtx2->translate(pivot);
                    isScaleLast = false;
                }
                break;
            case 0: mtx2->translate(translation); break;
            case 1:
                if (fabsf(rotation.x) > 1e-5f) {
                    mtx2->translate(toPivot);
                    mtx2->rotate('X', DEG_TO_RAD * rotation.x);
                    mtx2->translate(pivot);
                }
                break;
            case 2:
                if (fabsf(rotation.y) > 1e-5f) {
                    mtx2->translate(toPivot);
                    mtx2->rotate('Y', DEG_TO_RAD * rotation.y);
                    mtx2->translate(pivot);
                }
                break;
            case 3:
                if (fabsf(rotation.z) > 1e-5f) {
                    mtx2->translate(toPivot);
                    mtx2->rotate('Z', DEG_TO_RAD * rotation.z);
                    mtx2->translate(pivot);
                }
                break;
        }
    }
    if (isScaleLast == true) {
        setScale(mtx, scale.x, scale.z, scale.y);
    } else {
        memcpy(mtx, &lbl_804932B0, sizeof(GSmtx));
    }
    if (surface->_6D) {
        if (surface->_6F) {
            rotateAxis(mtx, surface->_A0, surface->_B0);
        }
        if (surface->_6E) {
            rotateAxis(mtx, surface->_94, surface->_AC);
        }
        translateBy(mtx, surface->_70);
    }
    return TRUE;
}
