#pragma once

#include "gs/GScolor.hpp"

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
