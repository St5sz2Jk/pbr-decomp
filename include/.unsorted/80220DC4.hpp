#pragma once

#include "gs/GScolor.hpp"

#include <revolution.h>

struct GSanimTrackData;
struct GSkeyframe;
struct GSquat;
struct GSvec2;
struct GSvec;

namespace GSmath {

void animInterpolateS8(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 fracBits);
void animInterpolateU8(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 fracBits);
void animInterpolateS16(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 fracBits);
void animInterpolateU16(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 fracBits);
void animInterpolateQuat(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4);
void fn_802216D8(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4);
void fn_80221A08(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4);
f32 fn_80221B2C(f32 cursor, GSanimTrackData *track, u32 arg2);
void fn_80221D28(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4);
GSvec2 fn_80221F8C(f32 cursor, GSanimTrackData *track, u32 arg2);
void animInterpolateVec(f32 cursor, GSanimTrackData *track, GSkeyframe *kf1, GSkeyframe *kf2, u32 arg4);
void animSampleVec(GSvec *dst, f32 cursor, GSanimTrackData *track, u32 arg2);
void animSampleQuat(GSquat *dst, f32 cursor, GSanimTrackData *track, u32 arg2);
s8 animSampleS8(f32 cursor, GSanimTrackData *track, u32 arg2);
u8 animSampleU8(f32 cursor, GSanimTrackData *track, u32 arg2);
s16 animSampleS16(f32 cursor, GSanimTrackData *track, u32 arg2);
u16 animSampleU16(f32 cursor, GSanimTrackData *track, u32 arg2);
GScolor<u8> fn_80223164(f32 cursor, GSanimTrackData *track, u32 arg2);

} // namespace GSmath
