#pragma once

#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

// A point of a curve, which is followed by its two control points.
struct Unk80211A04Key {
    /* 0x0 */ f32 mTime; // 0 to 1
    /* 0x4 */ f32 mValue;
};

// The state of a surface at one time. A value goes over to that of the next state in a straight line, or along a curve.
// size: 0x24C
struct Unk80211A04Frame {
    /* 0x000 */ u8 _unk000[0x4];
    /* 0x004 */ u32 mTime;
    /* 0x008 */ u8 mVisible;
    /* 0x009 */ u8 _unk009[0x3];
    /* 0x00C */ u8 _C[4]; // for each texture layer: it is moved and scaled
    /* 0x010 */ GSvec mScale;
    /* 0x01C */ GSvec mTranslation;
    /* 0x028 */ GSvec mPivot;
    /* 0x034 */ GSvec mRotation;
    /* 0x040 */ GScolor<u8> mColor;
    /* 0x044 */ f32 mSize[2];
    /* 0x04C */ u8 _unk04c[0x8];
    /* 0x054 */ f32 mAngles[2];
    /* 0x05C */ GSvec2 mTexScale[4];
    /* 0x07C */ GSvec2 mTexOffset[4];
    /* 0x09C */ GScolor<u8> _9C[4];
    /* 0x0AC */ GScolor<u8> _AC[4];
    // the numbers of points of the curves, 0 for a straight line
    /* 0x0BC */ u8 mScaleKeyCounts[3];
    /* 0x0BF */ u8 mTranslationKeyCounts[3];
    /* 0x0C2 */ u8 mPivotKeyCounts[3];
    /* 0x0C5 */ u8 mRotationKeyCounts[3];
    /* 0x0C8 */ u8 mColorKeyCounts[4];
    /* 0x0CC */ u8 mSizeKeyCounts[2];
    /* 0x0CE */ u8 _unk0ce[0x2];
    /* 0x0D0 */ u8 mAngleKeyCounts[2];
    /* 0x0D2 */ u8 mTexScaleKeyCounts[4][2];
    /* 0x0DA */ u8 mTexOffsetKeyCounts[4][2];
    /* 0x0E2 */ u8 _9CKeyCounts[4][4];
    /* 0x0F2 */ u8 _ACKeyCounts[4][4];
    /* 0x104 */ Unk80211A04Key *mScaleKeys[3];
    /* 0x110 */ Unk80211A04Key *mTranslationKeys[3];
    /* 0x11C */ Unk80211A04Key *mPivotKeys[3];
    /* 0x128 */ Unk80211A04Key *mRotationKeys[3];
    /* 0x134 */ Unk80211A04Key *mColorKeys[4];
    /* 0x144 */ Unk80211A04Key *mSizeKeys[2];
    /* 0x14C */ Unk80211A04Key *_14C[2];
    /* 0x154 */ Unk80211A04Key *mAngleKeys[2];
    /* 0x15C */ Unk80211A04Key *mTexScaleKeys[4][2];
    /* 0x17C */ Unk80211A04Key *mTexOffsetKeys[4][2];
    /* 0x19C */ Unk80211A04Key *_9CKeys[4][4];
    /* 0x1DC */ Unk80211A04Key *_ACKeys[4][4];
    // values for each column and row of points
    /* 0x21C */ u16 mColumnCount;
    /* 0x21E */ u16 mRowCount;
    /* 0x220 */ f32 *mColumns;
    /* 0x224 */ f32 *mRows;
    /* 0x228 */ u16 mOffsetCount;
    /* 0x22A */ u8 _unk22a[0x2];
    /* 0x22C */ f32 *mOffsets;
    /* 0x230 */ u8 _unk230[0xC];
    /* 0x23C */ u8 mColorsByRow;
    /* 0x23D */ u8 _unk23d[0x3];
    /* 0x240 */ u16 mColumnColorCount;
    /* 0x242 */ u16 mRowColorCount;
    /* 0x244 */ GScolor<u8> *mColumnColors;
    /* 0x248 */ GScolor<u8> *mRowColors;
};

// The animation of a surface.
struct Unk80211A04Data {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ u16 mSurface;
    /* 0x06 */ u16 mFrameCount;
    /* 0x08 */ Unk80211A04Frame **mFrames;
    /* 0x0C */ u8 _unk0c[0x2];
    /* 0x0E */ u8 _E; // the size changes
    /* 0x0F */ u8 _unk0f[0x1];
    /* 0x10 */ u8 _10; // the angles change
    /* 0x11 */ u8 _11; // has offsets
    /* 0x12 */ u8 _12;
    /* 0x13 */ u8 _13; // has colors
    /* 0x14 */ u8 _14; // they are for each row or column
    /* 0x15 */ u8 _15; // has positions of the columns and rows
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _unk17[0x1];
    /* 0x18 */ u8 mTexMoves[4]; // for each texture layer
    /* 0x1C */ u8 _1C[4];       // for each texture layer: its colors change
    /* 0x20 */ u8 _unk20[0x18];
    // the values of curves are multiplied by these
    /* 0x38 */ f32 mScaleFactor;
    /* 0x3C */ f32 mTranslationFactor;
    /* 0x40 */ f32 mPivotFactor;
    /* 0x44 */ f32 mRotationFactor;
    /* 0x48 */ f32 mSizeFactor;
    /* 0x4C */ f32 mAngleFactor;
    /* 0x50 */ f32 mTexOffsetFactor;
    /* 0x54 */ f32 mTexScaleFactor;
};

struct Unk80213694Data;

// A surface that is animated.
// size: 0x12C
class Unk80211A04 {
public:
    /* 0x000 */ Unk80211A04Data *mData;
    /* 0x004 */ Unk80211A04Frame **mFrames;
    /* 0x008 */ u8 mVisible;
    /* 0x00C */ GSmtx mTexMtx[4];
    /* 0x0CC */ GSmtx _CC;
    /* 0x0FC */ GSmtx _FC;

    // TODO Names
    BOOL fn_80211A04(f32 time, Unk80211A04Frame **frame, Unk80211A04Frame **next, f32 *t);
    GXColor fn_80211C24(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    f32 fn_80211DC4(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    BOOL fn_80211E6C(f32 *width, f32 *height, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    BOOL fn_80211F78(f32 *angle, f32 *angle2, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    GSvec2 fn_8021205C(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, s32 index, f32 t);
    GSvec2 fn_80212148(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, s32 index, f32 t);
    GScolor<u8> fn_80212234(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, s32 index, f32 t);
    GScolor<u8> fn_8021242C(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, s32 index, f32 t);
    BOOL fn_80212624(f32 *columns, const Unk80211A04Frame *frame);
    BOOL fn_8021278C(f32 *rows, const Unk80211A04Frame *frame);
    BOOL fn_802128F4(f32 *columns, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    BOOL fn_80212A6C(f32 *rows, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    BOOL fn_80212BE4(f32 *offsets, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    BOOL fn_80212D5C(u8 *byRow, u8 *colors, const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    GSvec fn_80212EBC(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    GSvec fn_80212F94(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    GSvec fn_8021306C(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    GSvec fn_80213144(const Unk80211A04Frame *frame, const Unk80211A04Frame *next, f32 t);
    BOOL fn_8021321C(GSmtx *mtx,
                     GSmtx *mtx2,
                     const Unk80213694Data *surface,
                     s32 count,
                     const u8 *order,
                     const Unk80211A04Frame *frame,
                     const Unk80211A04Frame *next,
                     f32 t);

    GSmtx *getTexMtx(s32 index) {
        return &mTexMtx[index];
    }
};
