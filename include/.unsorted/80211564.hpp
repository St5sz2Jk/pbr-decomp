#pragma once

#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

// TODO Name; a value that changes over the life of a particle. It keeps the last value that it returned. The keys
// follow it: mCount values, then for each part between two keys its length, 1 / length and the data of the
// interpolation.
struct Unk80211564Curve {
    // 0x3: the interpolation (0: none, 1: linear, 2: step, 3: hermite), 0x4: the value can be negative
    /* 0x00 */ u8 mFlags;
    /* 0x01 */ u8 mCount;
    /* 0x02 */ u8 _unk02[0x2];
    /* 0x04 */ f32 mValue;
    /* 0x08 */ f32 mTime; // the time of mValue
};

// TODO Name; the same for a color. The keys follow it: mCount colors, their times, then 1 / length of each part.
struct Unk80211760Curve {
    /* 0x00 */ u8 mCount;
    /* 0x01 */ u8 mIndex; // the last part that was used
    /* 0x02 */ u8 _unk02[0x2];
    /* 0x04 */ GScolor<u8> mValue;
    /* 0x08 */ f32 mTime;
};

// TODO Names; time goes from 0 to 1
f32 fn_80211564(Unk80211564Curve *curve, f32 time);
void fn_80211760(GScolor<u8> *color, Unk80211760Curve *curve, f32 time);

// TODO Name; the value of a curve, or 1 without one
static inline f32 getCurveValue(Unk80211564Curve *curve, f32 time) {
    if (curve == NULL || !(curve->mFlags & 3)) {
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
