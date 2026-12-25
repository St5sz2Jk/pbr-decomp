#pragma once

#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"
#include "gs/render/GSrenderTarget.hpp"

#include <revolution/gx.h>

class GScamera;
class GStexture;

// TODO Names; how a target puts its two views on the screen
enum GSsplitMode {
    GS_SPLIT_NONE,
    GS_SPLIT_VIEWPORTS, // each view has its part of the screen
    GS_SPLIT_LINE,      // a line through two points divides the screen
    GS_SPLIT_MASK,      // the first view is on top, with the shape of a texture
    GS_SPLIT_SHAPE,     // the first view is on top, in a circle or a polygon
    GS_SPLIT_BAND       // the first view is on top, in a band
};

// NOTE Name known from RTTI. The render target with id 2, which can draw two views.
// size: 0x1D0
class GSsplitTarget : public GSrenderTarget {
public:
    using GSrenderTarget::_c;

    struct View {
        /* 0x00 */ GScamera *mCamera;
        /* 0x04 */ f32 mX;
        /* 0x08 */ f32 mY;
        /* 0x0C */ f32 mWidth;
        /* 0x10 */ f32 mHeight;
        /* 0x14 */ bool mClear; // whether to clear the screen after the view was drawn
        /* 0x15 */ bool _15;
        /* 0x16 */ bool _16;
        /* 0x17 */ u8 mPointCount;
        /* 0x18 */ GSvec2 mPoints[5]; // the part of the screen that the view is on

        View() {}
    };

    /* 0x020 */ s32 mMode;
    /* 0x024 */ View mViews[2];
    /* 0x0A4 */ GStexture *mTexture; // the picture of one of the views
    /* 0x0A8 */ GStexture *mMask;    // for GS_SPLIT_MASK
                                     // Where the second picture goes
    /* 0x0AC */ GSvec2 mPosition;
    /* 0x0B4 */ f32 mRotation;
    /* 0x0B8 */ GSvec2 mScale;
    /* 0x0C0 */ f32 mWidth; // for GS_SPLIT_BAND
    /* 0x0C4 */ GScolor<u8> mColor;
    /* 0x0C8 */ s32 mShape; // for GS_SPLIT_SHAPE: 0 for a circle, 1 for mPoints
    /* 0x0CC */ u32 mPointCount;
    /* 0x0D0 */ GSvec2 mPoints[32];

    GSsplitTarget(s32 id, bool arg1, bool arg2, u32 arg3);
    /* 0x0C */ virtual void fn_8023B5A0();
    /* 0x10 */ virtual ~GSsplitTarget();

    // TODO Names; these draw the views for each mode
    void fn_80240724();
    void fn_80240968();
    void fn_80240F54();
    void fn_80241914();
    void fn_802421A4();

    // TODO Name; the only camera to draw with
    void setCamera(GScamera *camera) {
        mMode = GS_SPLIT_NONE;
        _c = camera;
    }

    // TODO Name; sets the mode, except to GS_SPLIT_LINE without a texture: the mode is then reset and FALSE returned
    BOOL fn_80242A00(s32 arg0);
    // TODO Name; sets the viewport of camera index, clamped to the screen, and its flags
    void fn_80242A3C(s32 index, bool arg1, bool arg2, f32 x, f32 y, f32 w, f32 h);
    // TODO Name; fills the viewport of camera index, the whole screen for some modes
    void fn_80242B88(u32 index, f32 *x, f32 *y, f32 *w, f32 *h) const;
    // TODO Name; fills the viewport of camera index, scaled to the screen
    void fn_80242BF4(u32 index, f32 *x, f32 *y, f32 *w, f32 *h);
    // TODO Name; takes two points on the borders of the screen, in the 0 to 1 range
    void fn_80242CD0(const GSvec2 *arg0, const GSvec2 *arg1);
    // TODO Name; makes a polygon with random corners
    void fn_80243538(u16 count, f32 angleRange, f32 oddRadius, f32 oddRange, f32 evenRadius, f32 evenRange);

    GScamera *getCamera(u32 index) {
        return mMode == GS_SPLIT_NONE ? _c : (index == 0 ? mViews[0].mCamera : mViews[1].mCamera);
    }
};
