#include ".unsorted/8024052C.hpp"

#include "gs/GSrender.hpp"
#include "gs/GSvideo.hpp"
#include "gs/render/80235A74.hpp"
#include "gs/render/GSmodelViewStack.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GScamera.hpp"

#include <cmath>

#include "common.hpp"

GSsplitTarget::GSsplitTarget(s32 id, bool arg1, bool arg2, u32 arg3)
    : GSrenderTarget(id, arg1, arg2, arg3),
      mMode(GS_SPLIT_NONE) {
    mTexture = NULL;
    mMask = NULL;
    mPosition.x = 0.f;
    mPosition.y = 0.f;
    mRotation = 0.f;
    mScale.x = 1.f;
    mScale.y = 1.f;
    mWidth = 1.f;
    mColor.r = 255;
    mColor.g = 255;
    mColor.b = 255;
    mColor.a = 255;
    mShape = 0;
    mPointCount = 0;

    mViews[0].mCamera = NULL;
    mViews[0].mX = 0.f;
    mViews[0].mY = 0.f;
    mViews[0].mWidth = 0.5f;
    mViews[0].mHeight = 1.f;
    mViews[0].mClear = false;
    mViews[0]._16 = true;
    mViews[0]._15 = false;
    mViews[0].mPointCount = 0;

    mViews[1].mCamera = NULL;
    mViews[1].mX = 0.5f;
    mViews[1].mY = 0.f;
    mViews[1].mWidth = 0.5f;
    mViews[1].mHeight = 1.f;
    mViews[1].mClear = false;
    mViews[1]._16 = true;
    mViews[1]._15 = false;
    mViews[1].mPointCount = 0;

    mTexture = fn_8023623C(GS_TF_RGBA8, 0, 0, false, false, true);
}

GSsplitTarget::~GSsplitTarget() {
    if (mTexture) {
        fn_8023645C(mTexture);
    }
}

void GSsplitTarget::fn_80240724() {
    f32 screenWidth = GSrender::sInstance->getWidth();
    f32 screenHeight = GSrender::sInstance->getHeight();

    View *view = mViews;
    for (u32 i = 0; i < 2; i++, view++) {
        sActiveCamera = view->mCamera;
        if (!sActiveCamera) {
            continue;
        }
        f32 width = view->mWidth * screenWidth;
        f32 height = view->mHeight * screenHeight;
        if (width < 1.f || height < 1.f) {
            continue;
        }

        sActiveCamera->setAspectOverride(view->mWidth / view->mHeight, view->_16);
        GSrender::sInstance->fn_80235204(1, view->mX * screenWidth, view->mY * screenHeight, width, height);
        GSrender::sInstance->fn_80235178(true,
                                         f32tou16(0.5f + view->mX * screenWidth),
                                         f32tou16(0.5f + view->mY * screenHeight),
                                         f32tou16(0.5f + width),
                                         f32tou16(0.5f + height));
        if (view->mClear) {
            GSrender::sInstance->fn_8023481C(true, true, true);
        }
        fn_8023B490(view->_15);

        sActiveCamera->setAspectOverride(1.f, false);
    }
    GSrender::sInstance->fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
    GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);
}

void GSsplitTarget::fn_80240968() {
    bool copied = false;
    f32 screenWidth = GSrender::sInstance->getWidth();
    f32 screenHeight = GSrender::sInstance->getHeight();

    View *view = mViews;
    for (u16 i = 0; i < 2; i++, view++) {
        sActiveCamera = view->mCamera;
        GSrender::sInstance->fn_80235178(true,
                                         f32tou16(0.5f + view->mX * screenWidth),
                                         f32tou16(0.5f + view->mY * screenHeight),
                                         f32tou16(0.5f + view->mWidth * screenWidth),
                                         f32tou16(0.5f + view->mHeight * screenHeight));
        fn_8023B490(view->_15);
        if (i == 0) {
            GSrender::sInstance->setEfbUpdate(true, true, true);
            GSrender::sInstance->fn_8023F5E8(mTexture, GS_TF_RGBA8, 0, 1);
            GSrender::sInstance->invalidateAfterCopy();
            copied = true;
        }
    }
    GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);
    if (!copied) {
        return;
    }
    GSrender::sInstance->fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
    GSrender::sInstance->setBlend(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE);
    GSrender::sInstance->setEfbUpdate(true, true, true);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->setTexture(0, mTexture);
    GSrender::sInstance->fn_802380BC(fn_8023CF1C(5));

    u16 count = mViews[0].mPointCount;
    switch (count) {
        case 3: GSrender::sInstance->setPrimitiveType(GX_TRIANGLES); break;
        case 4: GSrender::sInstance->setPrimitiveType(GX_QUADS); break;
        case 5: GSrender::sInstance->setPrimitiveType(GX_TRIANGLEFAN); break;
    }
    GSrender::sInstance->fn_8023352C(count);
    GSvec2 *point = mViews[0].mPoints;
    for (u16 i = 0; i < count; i++, point++) {
        GXPosition2f32(640.f * point->x, 480.f * point->y);
        GXTexCoord2f32(point->x, point->y);
    }
    GSrender::sInstance->fn_80233580();
}

// TODO Name
static inline bool isUnset(const GStexture *texture) {
    return texture == NULL;
}

void GSsplitTarget::fn_80240F54() {
    bool copied = false;
    GSrender::sInstance->fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
    GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);

    View *view = &mViews[1];
    for (u16 i = 0; i < 2; i++, view--) {
        sActiveCamera = view->mCamera;
        fn_8023B490(view->_15);
        if (i == 0) {
            GSrender::sInstance->setEfbUpdate(true, true, true);
            GSrender::sInstance->fn_8023F5E8(mTexture, GS_TF_RGBA8, 0, 1);
            GSrender::sInstance->invalidateAfterCopy();
            copied = true;
        }
    }
    if (!copied) {
        return;
    }
    if (mMask) {
        if (mScale.x < EPSILON && mScale.x > -EPSILON) {
            return;
        }
        if (mScale.y < EPSILON && mScale.y > -EPSILON) {
            return;
        }
    }
    GSrender::sInstance->fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setEfbUpdate(true, true, true);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->setTevKColor(0, &mColor);
    GSrender::sInstance->setTexture(0, mTexture);
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
    GSrender::sInstance->setTevKSel(0, GX_KCOLOR0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, isUnset(mMask), GX_TEVPREV);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, isUnset(mMask), GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);

    if (mMask) {
        fn_8023E36C(mMask, GX_REPEAT, GX_REPEAT);
        fn_8023E3C8(mMask, (GXTexFilter)2, (GXTexFilter)2, 2);
        GSmtx mtx;
        mtx.setScale(GSvec(2.f, 2.f, 1.f));
        mtx.translate(GSvec(-1.f, -1.f, 0.f));
        mtx.scale(GSvec(mScale.x, mScale.y, 1.f));
        mtx.rotate(GSquat(GSmath::sZAxis, mRotation));
        mtx.translate(GSvec(mPosition.x, mPosition.y, 0.f));
        mtx.scale(GSvec(0.5f, 0.5f, 1.f));
        mtx.translate(GSvec(0.5f, 0.5f, 0.f));
        GSrender::sInstance->configureTexCoordGen(1, GX_TG_MTX2x4, GX_TG_TEX0, &mtx, GX_FALSE, NULL);
        GSrender::sInstance->setTexture(1, mMask);
        GSrender::sInstance->setTevStage(1, 1, 1, 0xff);
        GSrender::sInstance->setTevColorOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV, GX_CC_ZERO);
        GSrender::sInstance->setTevAlphaIn(1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
        GSrender::sInstance->setNumTexGens(2);
        GSrender::sInstance->setNumTevStages(2);
    } else {
        GSrender::sInstance->setNumTexGens(1);
        GSrender::sInstance->setNumTevStages(1);
    }
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(5));
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(0.f, 0.f);
    GXTexCoord2f32(0.f, 0.f);
    GXPosition2f32(640.f, 0.f);
    GXTexCoord2f32(1.f, 0.f);
    GXPosition2f32(640.f, 480.f);
    GXTexCoord2f32(1.f, 1.f);
    GXPosition2f32(0.f, 480.f);
    GXTexCoord2f32(0.f, 1.f);
    GSrender::sInstance->fn_80233580();
}
// TODO Name; writes a vertex whose texture coordinates are its position
static inline void drawPoint(const GSvec2 &p) {
    GXPosition2f32(p.x, p.y);
    GXTexCoord2f32(p.x, p.y);
}

void GSsplitTarget::fn_80241914() {
    bool copied = false;
    GSrender::sInstance->fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
    GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);

    View *view = &mViews[1];
    for (u16 i = 0; i < 2; i++, view--) {
        sActiveCamera = view->mCamera;
        fn_8023B490(view->_15);
        if (i == 0) {
            GSrender::sInstance->setEfbUpdate(true, true, true);
            GSrender::sInstance->fn_8023F5E8(mTexture, GS_TF_RGBA8, 0, 1);
            GSrender::sInstance->invalidateAfterCopy();
            copied = true;
        }
    }
    if (!copied) {
        return;
    }
    if (mScale.x < EPSILON && mScale.x > -EPSILON) {
        return;
    }
    if (mScale.y < EPSILON && mScale.y > -EPSILON) {
        return;
    }
    GSrender::sInstance->fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setEfbUpdate(true, true, true);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->setNumTexGens(1);
    GSrender::sInstance->setNumTevStages(1);
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->setTevKColor(0, &mColor);
    GSrender::sInstance->setTexture(0, mTexture);
    GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
    GSrender::sInstance->setTevKSel(0, GX_KCOLOR0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(5));

    GSmtx mtx;
    mtx.setScale(GSvec(mScale.x, mScale.y, 1.f));
    mtx.rotate(GSquat(GSmath::sZAxis, mRotation));
    mtx.translate(GSvec(mPosition.x, mPosition.y, 0.f));

    GSmtx texMtx(mtx);
    texMtx.scale(GSvec(0.375f, 0.5f, 1.f));
    texMtx.translate(GSvec(0.5f, 0.5f, 0.f));
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, &texMtx, GX_FALSE, NULL);

    mtx.scale(GSvec(240.f, 240.f, 1.f));
    mtx.translate(GSvec(320.f, 240.f, 0.f));
    GSrender::sInstance->getModelViewStack()->push(&mtx);

    switch (mShape) {
        case 0: {
            GSrender::sInstance->setPrimitiveType(GX_TRIANGLEFAN);
            GSrender::sInstance->fn_8023352C(62);
            GXPosition2f32(0.f, 0.f);
            GXTexCoord2f32(0.f, 0.f);
            f32 x;
            f32 y;
            f32 angle = 0.f;
            for (u32 i = 0; i < 61; i++) {
                x = cos(angle);
                y = sin(angle);
                GXPosition2f32(x, y);
                GXTexCoord2f32(x, y);
                angle += 2.f * PI / 60.f;
            }
            GSrender::sInstance->fn_80233580();
            break;
        }
        case 1:
            GSrender::sInstance->setPrimitiveType(GX_TRIANGLEFAN);
            GSrender::sInstance->fn_8023352C(mPointCount + 2);
            GXPosition2f32(0.f, 0.f);
            GXTexCoord2f32(0.f, 0.f);
            for (u16 i = 0; i < mPointCount; i++) {
                drawPoint(mPoints[i]);
            }
            drawPoint(mPoints[0]);
            GSrender::sInstance->fn_80233580();
            break;
    }
    GSrender::sInstance->getModelViewStack()->pop();
}

void GSsplitTarget::fn_802421A4() {
    bool copied = false;
    GSrender::sInstance->fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
    GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);

    View *view = &mViews[1];
    for (u16 i = 0; i < 2; i++, view--) {
        sActiveCamera = view->mCamera;
        fn_8023B490(view->_15);
        if (i == 0) {
            GSrender::sInstance->setEfbUpdate(true, true, true);
            GSrender::sInstance->fn_8023F5E8(mTexture, GS_TF_RGBA8, 0, 1);
            GSrender::sInstance->invalidateAfterCopy();
            copied = true;
        }
    }
    if (!copied) {
        return;
    }
    if (mWidth < EPSILON && mWidth > -EPSILON) {
        return;
    }
    GSrender::sInstance->fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setEfbUpdate(true, true, true);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->setNumTexGens(1);
    GSrender::sInstance->setNumTevStages(1);
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->setTevKColor(0, &mColor);
    GSrender::sInstance->setTexture(0, mTexture);
    GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
    GSrender::sInstance->setTevKSel(0, GX_KCOLOR0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(5));

    GSmtx mtx;
    mtx.setScale(GSvec(mWidth, 10.f / 3.f, 1.f));
    mtx.rotate(GSquat(GSmath::sZAxis, mRotation));
    mtx.translate(GSvec(mPosition.x, mPosition.y, 0.f));

    GSmtx texMtx(mtx);
    texMtx.scale(GSvec(0.375f, 0.5f, 1.f));
    texMtx.translate(GSvec(0.5f, 0.5f, 0.f));
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, &texMtx, GX_FALSE, NULL);

    mtx.scale(GSvec(240.f, 240.f, 1.f));
    mtx.translate(GSvec(320.f, 240.f, 0.f));
    GSrender::sInstance->getModelViewStack()->push(&mtx);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(-1.f, -1.f);
    GXTexCoord2f32(-1.f, -1.f);
    GXPosition2f32(1.f, -1.f);
    GXTexCoord2f32(1.f, -1.f);
    GXPosition2f32(1.f, 1.f);
    GXTexCoord2f32(1.f, 1.f);
    GXPosition2f32(-1.f, 1.f);
    GXTexCoord2f32(-1.f, 1.f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->getModelViewStack()->pop();
}

void GSsplitTarget::fn_8023B5A0() {
    if (_6 != 0) {
        return;
    }
    sActiveTarget = this;
    switch (mMode) {
        case GS_SPLIT_VIEWPORTS: fn_80240724(); break;
        case GS_SPLIT_LINE:      fn_80240968(); break;
        case GS_SPLIT_MASK:      fn_80240F54(); break;
        case GS_SPLIT_SHAPE:     fn_80241914(); break;
        case GS_SPLIT_BAND:      fn_802421A4(); break;
        default:                 GSrenderTarget::fn_8023B5A0(); return;
    }
    if (_4 || _5) {
        GSrender::sInstance->fn_8023481C(_4, _4, _5);
    }
    sActiveTarget = NULL;
    sActiveCamera = NULL;
}

BOOL GSsplitTarget::fn_80242A00(s32 mode) {
    switch (mode) {
        case 0:
        case 1: break;
        case 2:
            if (!mTexture) {
                mMode = GS_SPLIT_NONE;
                return FALSE;
            }
            break;
        case 3:
        case 4:
        case 5: break;
    }
    mMode = mode;
    return TRUE;
}

void GSsplitTarget::fn_80242A3C(s32 index, bool arg1, bool arg2, f32 x, f32 y, f32 w, f32 h) {
    if (x < 0.f) {
        x = 0.f;
    } else if (x > 1.f) {
        x = 1.f;
    }
    if (y < 0.f) {
        y = 0.f;
    } else if (y > 1.f) {
        y = 1.f;
    }
    if (w < 0.f) {
        w = 0.f;
    }
    if (x + w > 1.f) {
        w = 1.f - x;
    }
    if (h < 0.f) {
        h = 0.f;
    }
    if (y + h > 1.f) {
        h = 1.f - y;
    }

    View *view = &mViews[index];
    View *other = &mViews[index == 0];
    view->mX = x;
    view->mY = y;
    view->mWidth = w;
    view->mHeight = h;
    view->_16 = arg2;
    view->_15 = arg1;

    if (view->mX >= other->mX + other->mWidth || view->mX + view->mWidth <= other->mX ||
        view->mY >= other->mY + other->mHeight || view->mY + view->mHeight <= other->mY) {
        view->mClear = false;
        other->mClear = false;
    } else {
        view->mClear = index != 0;
        other->mClear = index == 0;
    }
}

// TODO: the loads and stores for a single view are in another order.
void GSsplitTarget::fn_80242B88(u32 index, f32 *x, f32 *y, f32 *w, f32 *h) {
    switch (mMode) {
        case GS_SPLIT_NONE:
        case GS_SPLIT_MASK:
        case GS_SPLIT_SHAPE:
        case GS_SPLIT_BAND:
            *x = 0.f;
            *y = 0.f;
            *w = 1.f;
            *h = 1.f;
            break;
        case GS_SPLIT_VIEWPORTS:
        case GS_SPLIT_LINE:      {
            View *view = &mViews[index];
            *x = view->mX;
            *y = view->mY;
            *w = view->mWidth;
            *h = view->mHeight;
            break;
        }
    }
}

static inline GSvec2 getScreenSize() {
    GSvec2 size(GSrender::sInstance->getWidth(), GSrender::sInstance->getHeight());
    return size;
}

void GSsplitTarget::fn_80242BF4(u32 index, f32 *x, f32 *y, f32 *w, f32 *h) {
    GSvec2 screen = getScreenSize();
    fn_80242B88(index, x, y, w, h);
    *x *= screen.x;
    *w *= screen.x;
    *y *= screen.y;
    *h *= screen.y;
}

static inline void clampToScreen(f32 &x) {
    if (x < 0.f) {
        x = 0.f;
    } else if (x > 1.f) {
        x = 1.f;
    }
}
// TODO Name; an inline function does not match
#define ADD_POINT(v, X, Y)                                                                                             \
    (v)->mPoints[(v)->mPointCount].x = (X);                                                                            \
    (v)->mPoints[(v)->mPointCount++].y = (Y)

void GSsplitTarget::fn_80242CD0(const GSvec2 *start, const GSvec2 *end) {
    View *first = &mViews[0];
    View *second = &mViews[1];
    first->mClear = false;
    second->mClear = false;
    first->_15 = true;
    second->_15 = false;

    GSvec2 a;
    GSvec2 b;
    if (start->y < EPSILON) {
        a = *start;
        b = *end;
    } else if (end->y < EPSILON) {
        a = *end;
        b = *start;
    } else if (1.f - start->x < EPSILON) {
        a = *start;
        b = *end;
    } else if (1.f - end->x < EPSILON) {
        a = *end;
        b = *start;
    } else if (1.f - start->y < EPSILON) {
        a = *start;
        b = *end;
    } else {
        a = *end;
        b = *start;
    }
    clampToScreen(a.x);
    clampToScreen(a.y);
    clampToScreen(b.x);
    clampToScreen(b.y);

    bool aTop = a.y <= EPSILON;
    bool aBottom = 1.f - a.y <= EPSILON;
    bool aLeft = a.x <= EPSILON;
    bool aRight = 1.f - a.x <= EPSILON;
    bool bBottom = 1.f - b.y <= EPSILON;
    bool bLeft = b.x <= EPSILON;
    bool bRight = 1.f - b.x <= EPSILON;

    first->mPointCount = 0;
    ADD_POINT(first, 0.f, 0.f);
    if (aTop) {
        if (!aLeft) {
            if (aRight) {
                ADD_POINT(first, 1.f, 0.f);
            } else {
                ADD_POINT(first, a.x, 0.f);
            }
        }
        ADD_POINT(first, b.x, b.y);
        if (bRight) {
            if (!bBottom) {
                ADD_POINT(first, 1.f, 1.f);
            }
            ADD_POINT(first, 0.f, 1.f);
        } else if (bBottom && !bLeft) {
            ADD_POINT(first, 0.f, 1.f);
        }
    } else if (aRight) {
        ADD_POINT(first, 1.f, 0.f);
        if (aBottom) {
            ADD_POINT(first, 1.f, 1.f);
        } else {
            ADD_POINT(first, 1.f, a.y);
        }
        ADD_POINT(first, b.x, b.y);
        if (bBottom && !bLeft) {
            ADD_POINT(first, 0.f, 1.f);
        }
    } else {
        ADD_POINT(first, a.x, 1.f);
        ADD_POINT(first, 0.f, 1.f);
    }

    second->mPointCount = 0;
    ADD_POINT(second, a.x, a.y);
    if (aTop) {
        ADD_POINT(second, 1.f, 0.f);
        if (bRight) {
            ADD_POINT(second, 1.f, b.y);
        } else {
            ADD_POINT(second, 1.f, 1.f);
            if (bBottom) {
                ADD_POINT(second, b.x, 1.f);
            } else {
                ADD_POINT(second, 0.f, 1.f);
                ADD_POINT(second, 0.f, b.y);
            }
        }
    } else if (aRight) {
        ADD_POINT(second, 1.f, 1.f);
        if (bBottom) {
            ADD_POINT(second, b.x, 1.f);
        } else {
            ADD_POINT(second, 0.f, 1.f);
            ADD_POINT(second, 0.f, b.y);
        }
    } else {
        ADD_POINT(second, 0.f, 1.f);
        ADD_POINT(second, 0.f, b.y);
    }

    first->mX = 0.f;
    first->mY = 0.f;
    first->mWidth = 0.f;
    first->mHeight = 0.f;
    u32 n1 = first->mPointCount;
    GSvec2 *point = &first->mPoints[1];
    for (u32 i = 1; i < n1; i++, point++) {
        if (first->mWidth < point->x) {
            first->mWidth = point->x;
        }
        if (first->mHeight < point->y) {
            first->mHeight = point->y;
        }
    }
    second->mX = (a.x < b.x) ? a.x : b.x;
    second->mY = (a.y < b.y) ? a.y : b.y;
    second->mWidth = 0.f;
    second->mHeight = 0.f;
    u32 n2 = second->mPointCount;
    point = second->mPoints;
    for (u32 i = 0; i < n2; i++, point++) {
        if (second->mWidth < point->x - second->mX) {
            second->mWidth = point->x - second->mX;
        }
        if (second->mHeight < point->y - second->mY) {
            second->mHeight = point->y - second->mY;
        }
    }
}

// TODO Name; a random number from 0 to 1
static inline f32 randomRatio() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (*seed >> 16) / 65536.f;
}

void GSsplitTarget::fn_80243538(u16 count, f32 angleRange, f32 oddRadius, f32 oddRange, f32 evenRadius, f32 evenRange) {
    f32 angle;
    mShape = 1;
    f32 step = 2.f * PI / u16tof32(count);
    angleRange *= 0.5f * step;
    for (mPointCount = 0; mPointCount < count; mPointCount++) {
        angle = step * u16tof32(mPointCount);
        angle += angleRange * (2.f * randomRatio() - 1.f);
        f32 radius;
        if ((mPointCount & 1)) {
            radius = oddRadius + oddRange * (2.f * randomRatio() - 1.f);
        } else {
            radius = evenRadius + evenRange * (2.f * randomRatio() - 1.f);
        }
        mPoints[mPointCount].x = radius * (f32)cos(angle);
        mPoints[mPointCount].y = radius * (f32)sin(angle);
    }
}
