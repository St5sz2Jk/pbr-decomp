#include ".unsorted/80220DC4.hpp"

#include "gs/GSmath.hpp"
#include "gs/GSsceneData.hpp"

#include "common.hpp"

#define GS_INTERP_NONE 0
#define GS_INTERP_LINEAR 1
#define GS_INTERP_CUBIC 2

#define GET_BYTE(track, idx) (((s8 *)(track)->mValues)[idx])
#define GET_UBYTE(track, idx) (((u8 *)(track)->mValues)[idx])
#define GET_FLOAT(track, idx) (((f32 *)(track)->mValues)[idx])
#define GET_COLOR(track, idx) (((GScolor<u8> *)(track)->mValues)[idx])
#define GET_VEC2(track, idx) (((GSvec2 *)(track)->mValues)[idx])
#define GET_SHORT(track, idx) (((s16 *)(track)->mValues)[idx])
#define GET_USHORT(track, idx) (((u16 *)(track)->mValues)[idx])
#define GET_VEC(track, idx) (((GSvec *)(track)->mValues)[idx])
#define GET_QUAT(track, idx) (((GSquat *)(track)->mValues)[idx])

#define GET_FLOAT_CONTROL(track, idx) (((f32 *)(track)->mControls)[idx])
#define GET_COLOR_CONTROL(track, idx) (((GScolor<f32> *)(track)->mControls)[idx])
#define GET_VEC2_CONTROL(track, idx) (((GSvec2 *)(track)->mControls)[idx])
#define GET_VEC_CONTROL(track, idx) (((GSvec *)(track)->mControls)[idx])

#define CACHED_COLOR(track) (*(GScolor<u8> *)&(track)->mCachedByte)
#define CACHED_VEC2(track) (*(GSvec2 *)(track)->mCachedFloats)
#define CACHED_VEC(track) (*(GSvec *)(track)->mCachedFloats)
#define CACHED_QUAT(track) (*(GSquat *)(track)->mCachedFloats)

namespace GSmath {

// Hermite basis functions at t: the weights of the two values and of their tangents.
static inline void calcHermiteBasis(f32 t, f32 &h00, f32 &h01, f32 &h10, f32 &h11) {
    f32 t3;
    f32 t2;
    t2 = t * t;
    t3 = t2 * t;
    h11 = t3 - t2;
    h01 = t2 + t2 - t3 - h11;
    h00 = 1.f - h01;
    h10 = h11 - t2 + t;
}

static inline f32 getValueS8(const GSanimTrackData *track, u16 idx, u32 fracBits) {
    return GET_BYTE(track, idx) / (f32)(1 << fracBits);
}

static inline f32 getValueU8(const GSanimTrackData *track, u16 idx, u32 fracBits) {
    return GET_UBYTE(track, idx) / (f32)(1 << fracBits);
}

static inline f32 getValueS16(const GSanimTrackData *track, u16 idx, u32 fracBits) {
    return GET_SHORT(track, idx) / (f32)(1 << fracBits);
}

static inline f32 getValueU16(const GSanimTrackData *track, u16 idx, u32 fracBits) {
    return GET_USHORT(track, idx) / (f32)(1 << fracBits);
}

void animInterpolateS8(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 fracBits) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            f32 value = (1.f - t) * getValueS8(track, valueIdx, fracBits);
            value += t * getValueS8(track, kf2->mValueIdx, fracBits);
            track->mCachedByte = value * (f32)(1 << fracBits);
        } break;
        case GS_INTERP_CUBIC: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            f32 h11, h01, h00, h10;
            calcHermiteBasis(t, h00, h01, h10, h11);
            f32 value = h00 * getValueS8(track, valueIdx, fracBits);
            value += h01 * getValueS8(track, kf2->mValueIdx, fracBits);
            // unused: only the presence of an f32 read with this index is certain
            f32 value2 = GET_FLOAT(track, kf2->mValueIdx);
            value += h10 * GET_FLOAT_CONTROL(track, kf1->mControlIdxR);
            value += h11 * GET_FLOAT_CONTROL(track, kf2->mControlIdxL);
            track->mCachedByte = value * (f32)(1 << fracBits);
        } break;
        case GS_INTERP_NONE:
        default:             track->mCachedByte = GET_BYTE(track, valueIdx); break;
    }
}

void animInterpolateU8(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 fracBits) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            f32 value = (1.f - t) * getValueU8(track, valueIdx, fracBits);
            value += t * getValueU8(track, kf2->mValueIdx, fracBits);
            track->mCachedUByte = value * (f32)(1 << fracBits);
        } break;
        case GS_INTERP_CUBIC: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            f32 h11, h01, h00, h10;
            calcHermiteBasis(t, h00, h01, h10, h11);
            f32 value = h00 * getValueU8(track, valueIdx, fracBits);
            value += h01 * getValueU8(track, kf2->mValueIdx, fracBits);
            // unused: only the presence of an f32 read with this index is certain
            f32 value2 = GET_FLOAT(track, kf2->mValueIdx);
            value += h10 * GET_FLOAT_CONTROL(track, kf1->mControlIdxR);
            value += h11 * GET_FLOAT_CONTROL(track, kf2->mControlIdxL);
            track->mCachedUByte = value * (f32)(1 << fracBits);
        } break;
        case GS_INTERP_NONE:
        default:             track->mCachedUByte = GET_UBYTE(track, valueIdx); break;
    }
}

void animInterpolateS16(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 fracBits) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            f32 value = (1.f - t) * getValueS16(track, valueIdx, fracBits);
            value += t * getValueS16(track, kf2->mValueIdx, fracBits);
            track->mCachedShort = value * (f32)(1 << fracBits);
        } break;
        case GS_INTERP_CUBIC: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            f32 h11, h01, h00, h10;
            calcHermiteBasis(t, h00, h01, h10, h11);
            f32 value = h00 * getValueS16(track, valueIdx, fracBits);
            value += h01 * getValueS16(track, kf2->mValueIdx, fracBits);
            // unused: only the presence of an f32 read with this index is certain
            f32 value2 = GET_FLOAT(track, kf2->mValueIdx);
            value += h10 * GET_FLOAT_CONTROL(track, kf1->mControlIdxR);
            value += h11 * GET_FLOAT_CONTROL(track, kf2->mControlIdxL);
            track->mCachedShort = value * (f32)(1 << fracBits);
        } break;
        case GS_INTERP_NONE:
        default:             track->mCachedShort = GET_SHORT(track, valueIdx); break;
    }
}

void animInterpolateU16(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 fracBits) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            f32 value = (1.f - t) * getValueU16(track, valueIdx, fracBits);
            value += t * getValueU16(track, kf2->mValueIdx, fracBits);
            track->mCachedUShort = value * (f32)(1 << fracBits);
        } break;
        case GS_INTERP_CUBIC: {
            f32 h11, h01, h00, h10;
            calcHermiteBasis((cursor - kf1->mTime) / (kf2->mTime - kf1->mTime), h00, h01, h10, h11);
            f32 value = h00 * getValueU16(track, valueIdx, fracBits);
            value += h01 * getValueU16(track, kf2->mValueIdx, fracBits);
            value += h10 * GET_FLOAT_CONTROL(track, kf1->mControlIdxR);
            value += h11 * GET_FLOAT_CONTROL(track, kf2->mControlIdxL);
            track->mCachedUShort = value * (f32)(1 << fracBits);
        } break;
        case GS_INTERP_NONE:
        default:             track->mCachedUShort = GET_USHORT(track, valueIdx); break;
    }
}

void animInterpolateQuat(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            CACHED_QUAT(track) = GET_QUAT(track, valueIdx).slerp(GET_QUAT(track, kf2->mValueIdx), t);
        } break;
        case GS_INTERP_CUBIC: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            // NOTE(samm) The args appear to be in the wrong order (control values should be in the middle)
            CACHED_QUAT(track) = GET_QUAT(track, valueIdx)
                                     .squad(GET_QUAT(track, kf2->mValueIdx),
                                            GET_QUAT(track, kf1->mControlIdxR),
                                            GET_QUAT(track, kf2->mControlIdxL),
                                            t);
        } break;
        case GS_INTERP_NONE:
        default:             CACHED_QUAT(track) = GET_QUAT(track, valueIdx); break;
    }
}

// TODO: Interpolates a colour
static inline GScolor<u8> &getColor(GSkeyframe *kf, GSanimTrackData *const track) {
    return GET_COLOR(track, kf->mValueIdx);
}

void fn_802216D8(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            GScolor<u8> &from = GET_COLOR(track, valueIdx);
            GScolor<u8> &to = getColor(kf2, track);
            f32 value;
            value = (1.f - t) * u8tof32(from.r);
            value += t * u8tof32(to.r);
            CACHED_COLOR(track).r = f32tou8(0.5f + value);
            value = (1.f - t) * u8tof32(from.g);
            value += t * u8tof32(to.g);
            CACHED_COLOR(track).g = f32tou8(0.5f + value);
            value = (1.f - t) * u8tof32(from.b);
            value += t * u8tof32(to.b);
            CACHED_COLOR(track).b = f32tou8(0.5f + value);
            value = (1.f - t) * u8tof32(from.a);
            value += t * u8tof32(to.a);
            CACHED_COLOR(track).a = f32tou8(0.5f + value);
        } break;
        case GS_INTERP_CUBIC: {
            f32 h11, h01, h00, h10;
            calcHermiteBasis((cursor - kf1->mTime) / (kf2->mTime - kf1->mTime), h00, h01, h10, h11);
            GScolor<f32> &controlFrom = GET_COLOR_CONTROL(track, kf1->mControlIdxR);
            GScolor<f32> &controlTo = GET_COLOR_CONTROL(track, kf2->mControlIdxL);
            GScolor<u8> &from = GET_COLOR(track, valueIdx);
            GScolor<u8> &to = getColor(kf2, track);
            CACHED_COLOR(track).r =
                f32tou8(0.5f + (from.r * h00 + to.r * h01 + controlFrom.r * h10 + controlTo.r * h11));
            CACHED_COLOR(track).g =
                f32tou8(0.5f + (from.g * h00 + to.g * h01 + controlFrom.g * h10 + controlTo.g * h11));
            CACHED_COLOR(track).b =
                f32tou8(0.5f + (from.b * h00 + to.b * h01 + controlFrom.b * h10 + controlTo.b * h11));
            CACHED_COLOR(track).a =
                f32tou8(0.5f + (from.a * h00 + to.a * h01 + controlFrom.a * h10 + controlTo.a * h11));
        } break;
        case GS_INTERP_NONE:
        default:             CACHED_COLOR(track) = GET_COLOR(track, valueIdx); break;
    }
}

// TODO: Interpolates a float
void fn_80221A08(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            track->mCachedFloats[0] = GET_FLOAT(track, valueIdx) * (1.f - t);
            track->mCachedFloats[0] += GET_FLOAT(track, kf2->mValueIdx) * t;
        } break;
        case GS_INTERP_CUBIC: {
            f32 h11, h01, h00, h10;
            calcHermiteBasis((cursor - kf1->mTime) / (kf2->mTime - kf1->mTime), h00, h01, h10, h11);
            track->mCachedFloats[0] = GET_FLOAT(track, valueIdx) * h00;
            track->mCachedFloats[0] += GET_FLOAT(track, kf2->mValueIdx) * h01;
            track->mCachedFloats[0] += GET_FLOAT_CONTROL(track, kf1->mControlIdxR) * h10;
            track->mCachedFloats[0] += GET_FLOAT_CONTROL(track, kf2->mControlIdxL) * h11;
        } break;
        case GS_INTERP_NONE:
        default:             track->mCachedFloats[0] = GET_FLOAT(track, valueIdx); break;
    }
}

f32 fn_80221B2C(f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            return track->mCachedFloats[0];
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                track->mCachedFloats[0] = GET_FLOAT(track, 0);
            } else if (index >= track->mValueCount) {
                track->mCachedFloats[0] = GET_FLOAT(track, track->mValueCount - 1);
            } else {
                track->mCachedFloats[0] = GET_FLOAT(track, index);
            }

            return track->mCachedFloats[0];
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            return GET_FLOAT(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            return GET_FLOAT(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            return track->mCachedFloats[0];
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            fn_80221A08(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            return track->mCachedFloats[0];
        }
    }
}

// TODO: Interpolates a GSvec2
void fn_80221D28(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            CACHED_VEC2(track) = GET_VEC2(track, valueIdx) * (1.f - t);
            CACHED_VEC2(track) += GET_VEC2(track, kf2->mValueIdx) * t;
        } break;
        case GS_INTERP_CUBIC: {
            f32 h11, h01, h00, h10;
            calcHermiteBasis((cursor - kf1->mTime) / (kf2->mTime - kf1->mTime), h00, h01, h10, h11);
            CACHED_VEC2(track) = GET_VEC2(track, valueIdx) * h00;
            CACHED_VEC2(track) += GET_VEC2(track, kf2->mValueIdx) * h01;
            CACHED_VEC2(track) += GET_VEC2_CONTROL(track, kf1->mControlIdxR) * h10;
            CACHED_VEC2(track) += GET_VEC2_CONTROL(track, kf2->mControlIdxL) * h11;
        } break;
        case GS_INTERP_NONE:
        default:             CACHED_VEC2(track) = GET_VEC2(track, valueIdx); break;
    }
}

GSvec2 fn_80221F8C(f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            return CACHED_VEC2(track);
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                CACHED_VEC2(track) = GET_VEC2(track, 0);
            } else if (index >= track->mValueCount) {
                CACHED_VEC2(track) = GET_VEC2(track, track->mValueCount - 1);
            } else {
                CACHED_VEC2(track) = GET_VEC2(track, index);
            }

            return CACHED_VEC2(track);
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            return GET_VEC2(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            return GET_VEC2(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            return CACHED_VEC2(track);
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            fn_80221D28(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            return CACHED_VEC2(track);
        }
    }
}

void animInterpolateVec(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4) {
    u16 valueIdx = kf1->mValueIdx;
    switch (kf1->mInterpType) {
        case GS_INTERP_LINEAR: {
            f32 t = (cursor - kf1->mTime) / (kf2->mTime - kf1->mTime);
            CACHED_VEC(track) = GET_VEC(track, valueIdx) * (1.f - t);
            CACHED_VEC(track) += GET_VEC(track, kf2->mValueIdx) * t;
        } break;
        case GS_INTERP_CUBIC: {
            f32 h11, h01, h00, h10;
            calcHermiteBasis((cursor - kf1->mTime) / (kf2->mTime - kf1->mTime), h00, h01, h10, h11);
            CACHED_VEC(track) = GET_VEC(track, valueIdx) * h00;
            CACHED_VEC(track) += GET_VEC(track, kf2->mValueIdx) * h01;
            CACHED_VEC(track) += GET_VEC_CONTROL(track, kf1->mControlIdxR) * h10;
            CACHED_VEC(track) += GET_VEC_CONTROL(track, kf2->mControlIdxL) * h11;
        } break;
        case GS_INTERP_NONE:
        default:             CACHED_VEC(track) = GET_VEC(track, valueIdx); break;
    }
}

void animSampleVec(GSvec *dst, f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            *dst = CACHED_VEC(track);
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                CACHED_VEC(track) = GET_VEC(track, 0);
            } else if (index >= track->mValueCount) {
                CACHED_VEC(track) = GET_VEC(track, track->mValueCount - 1);
            } else {
                CACHED_VEC(track) = GET_VEC(track, index);
            }

            *dst = CACHED_VEC(track);
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            *dst = GET_VEC(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            *dst = GET_VEC(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            *dst = CACHED_VEC(track);
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            animInterpolateVec(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            *dst = CACHED_VEC(track);
        }
    }
}

void animSampleQuat(GSquat *dst, f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            *dst = CACHED_QUAT(track);
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                CACHED_QUAT(track) = GET_QUAT(track, 0);
            } else if (index >= track->mValueCount) {
                CACHED_QUAT(track) = GET_QUAT(track, track->mValueCount - 1);
            } else {
                CACHED_QUAT(track) = GET_QUAT(track, index);
            }

            *dst = CACHED_QUAT(track);
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            *dst = GET_QUAT(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            *dst = GET_QUAT(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            *dst = CACHED_QUAT(track);
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            animInterpolateQuat(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            *dst = CACHED_QUAT(track);
        }
    }
}

s8 animSampleS8(f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            return track->mCachedByte;
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                track->mCachedByte = GET_BYTE(track, 0);
            } else if (index >= track->mValueCount) {
                track->mCachedByte = GET_BYTE(track, track->mValueCount - 1);
            } else {
                track->mCachedByte = GET_BYTE(track, index);
            }

            return track->mCachedByte;
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            return GET_BYTE(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            return GET_BYTE(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            return track->mCachedByte;
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            animInterpolateS8(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            return track->mCachedByte;
        }
    }
}

u8 animSampleU8(f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            return track->mCachedByte;
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                track->mCachedByte = GET_BYTE(track, 0);
            } else if (index >= track->mValueCount) {
                track->mCachedByte = GET_BYTE(track, track->mValueCount - 1);
            } else {
                track->mCachedByte = GET_BYTE(track, index);
            }

            return track->mCachedByte;
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            return GET_BYTE(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            return GET_BYTE(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            return track->mCachedByte;
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            animInterpolateU8(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            return track->mCachedByte;
        }
    }
}

s16 animSampleS16(f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            return track->mCachedShort;
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                track->mCachedShort = GET_SHORT(track, 0);
            } else if (index >= track->mValueCount) {
                track->mCachedShort = GET_SHORT(track, track->mValueCount - 1);
            } else {
                track->mCachedShort = GET_SHORT(track, index);
            }

            return track->mCachedShort;
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            return GET_SHORT(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            return GET_SHORT(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            return track->mCachedShort;
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            animInterpolateS16(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            return track->mCachedShort;
        }
    }
}

u16 animSampleU16(f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            return track->mCachedUShort;
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                track->mCachedUShort = GET_SHORT(track, 0);
            } else if (index >= track->mValueCount) {
                track->mCachedUShort = GET_SHORT(track, track->mValueCount - 1);
            } else {
                track->mCachedUShort = GET_SHORT(track, index);
            }

            return track->mCachedUShort;
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            return GET_SHORT(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            return GET_SHORT(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            return track->mCachedUShort;
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            animInterpolateU16(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            return track->mCachedUShort;
        }
    }
}

// TODO: Samples a colour
GScolor<u8> fn_80223164(f32 cursor, GSanimTrackData *track, u32 arg2) {
    if (!track->mKeyframes) {
        if (track->mCachedTime == cursor) {
            return CACHED_COLOR(track);
        } else {
            int index = 0.5f + cursor * (s32)(u8)track->mCachedIndex;
            if (index <= 0) {
                CACHED_COLOR(track) = GET_COLOR(track, 0);
            } else if (index >= track->mValueCount) {
                CACHED_COLOR(track) = GET_COLOR(track, track->mValueCount - 1);
            } else {
                CACHED_COLOR(track) = GET_COLOR(track, index);
            }

            return CACHED_COLOR(track);
        }
    } else {
        if (cursor <= 0.f && !track->mKeyframes[0].mInterpType) {
            return GET_COLOR(track, track->mKeyframes[0].mValueIdx);
        } else if (cursor >= track->mDuration) {
            return GET_COLOR(track, track->mKeyframes[track->mKeyframCount - 1].mValueIdx);
        } else if (FLOAT_EQUAL(cursor, track->mCachedTime)) {
            return CACHED_COLOR(track);
        } else {
            if (track->mCachedIndex > 0 && cursor < track->mKeyframes[track->mCachedIndex].mTime) {
                track->mCachedIndex = 0;
            }

            GSkeyframe *kf1 = &track->mKeyframes[track->mCachedIndex];
            GSkeyframe *kf2 = kf1 + 1;
            if (kf2->mTime < cursor) {
                while (kf2->mTime < cursor) {
                    track->mCachedIndex++;
                    kf2++;
                }
                kf1 = kf2 - 1;
            }

            fn_802216D8(cursor, track, kf1, kf2, arg2);
            track->mCachedTime = cursor;
            return CACHED_COLOR(track);
        }
    }
}

} // namespace GSmath
