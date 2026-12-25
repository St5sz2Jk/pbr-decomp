#pragma once

#include ".unsorted/80211A04.hpp"
#include ".unsorted/80213694.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GStexture.hpp"

#include <revolution/types.h>

// TODO Name: size of all copies
extern u32 lbl_8063F520;

// The file of an effect: the pointers in it are offsets from its start, until it is loaded.
struct Unk80219E48Animations {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ u32 mFrameCount;
    /* 0x08 */ u32 mFrameRate;
    /* 0x0C */ u16 mCount;
    /* 0x0E */ u8 _unk0e[0x2];
    /* 0x10 */ u32 mOffset;
    /* 0x14 */ u8 mLoopMode; // 1: starts again, 2: stays at the last frame
    /* 0x15 */ u8 mStepCount;
    /* 0x16 */ u8 _unk16[0x2];
    /* 0x18 */ u8 mSteps[1]; // the order of the translation, the rotations and the scale
};

struct Unk80219E48Section {
    /* 0x0 */ u8 _unk0[0x4];
    /* 0x4 */ u16 mCount;
    /* 0x6 */ u8 _unk6[0x2];
    /* 0x8 */ u32 mOffset;
};

struct Unk80219E48File {
    /* 0x00 */ u8 _unk00[0xC];
    /* 0x0C */ u32 mAnimations;
    /* 0x10 */ u32 mSurfaces;
    /* 0x14 */ u32 mTextures;
};

// An effect made of animated surfaces. It can have up to 256 users, each with two copies of the points of the surfaces:
// one is drawn while the other one changes.
// size: 0xD64
class Unk80219E48 {
public:
    /* 0x000 */ bool mLoaded;
    /* 0x004 */ u32 mTime;
    /* 0x008 */ f32 mFrame;
    /* 0x00C */ s32 _C;
    /* 0x010 */ u32 _10;
    /* 0x014 */ Unk80219E48Animations *mAnimations;
    /* 0x018 */ u16 mElementCount;
    /* 0x01C */ Unk80211A04 *mElements;
    /* 0x020 */ u16 mSurfaceCount;
    /* 0x024 */ Unk80213694 *mSurfaces;
    /* 0x028 */ u16 mTextureCount;
    /* 0x02C */ Unk80213694Texture *mTextures;
    // the values of the current frame, for the surface that has the most of them
    /* 0x030 */ u16 mColumnCount;
    /* 0x032 */ u16 mRowCount;
    /* 0x034 */ u16 mOffsetCount;
    /* 0x036 */ u16 mColorCount;
    /* 0x038 */ f32 *mColumns;
    /* 0x03C */ f32 *mRows;
    /* 0x040 */ f32 *mOffsets;
    /* 0x044 */ u8 *mColors;
    /* 0x048 */ GStexture *mScreen; // what is behind the surfaces that refract
    /* 0x04C */ s16 mUserCount;
    /* 0x04E */ s16 mNextUser;
    /* 0x050 */ u8 mUsed[256];
    /* 0x150 */ u8 _150;
    /* 0x151 */ u8 mBuffer;
    /* 0x154 */ u32 mSyncs[2][256]; // the commands that use the copies
    /* 0x954 */ u32 mTriangleCount;
    /* 0x958 */ u32 mSize;
    /* 0x95C */ u32 mUserSize;
    /* 0x960 */ s16 mRemovedCounts[2];
    /* 0x964 */ s16 mRemoved[2][256]; // users to remove when the buffer is not used any more

    // TODO Names
    void fn_80219E48();
    void fn_80219FBC();
    BOOL fn_8021A254(Unk80219E48File *file);
    void fn_8021AA88(f32 time, s32 user);
    void fn_8021B534(s32 user, u32 pass);
    s32 fn_8021BBE4();
    void fn_8021BE4C(s32 user);
    u32 fn_8021BE68(f32 time, f32 *frame) const;
    u32 fn_8021BF78();
    u32 fn_8021BF80();
    void fn_8021BF88();
    void fn_8021BF9C(s32 user);
    void fn_8021C03C();
    void fn_8021C0A4();

private:
    void clear() {
        mLoaded = false;
        mTime = 0;
        mFrame = 0.0f;
        _C = -1;
        mAnimations = NULL;
    }

    // TODO Name
    void removeCopies(s32 surface, s32 user) {
        if (mSurfaces[surface].fn_80219D90(user) == TRUE) {
            u32 size = mSurfaces->getCopySize();
            mUserSize -= size;
            lbl_8063F520 -= size;
        }
    }
};
