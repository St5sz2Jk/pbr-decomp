#include ".unsorted/80219E48.hpp"

#include ".unsorted/80211A04.hpp"
#include ".unsorted/80213694.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/80235A74.hpp"
#include "gs/render/GSmodelViewStack.hpp"
#include "gs/render/GStexture.hpp"
#include "main.hpp"

#include <string.h>

#include "common.hpp"

// the identity
extern GSmtx lbl_804932B0;

/* 0x8063F520 */ u32 lbl_8063F520;

// TODO Name: sets the members
void Unk80219E48::fn_80219E48() {
    clear();
    mElementCount = 0;
    mElements = NULL;
    mSurfaceCount = 0;
    mSurfaces = NULL;
    mTextureCount = 0;
    mTextures = NULL;
    mColumnCount = 0;
    mColumns = NULL;
    mRowCount = 0;
    mRows = NULL;
    mOffsetCount = 0;
    mOffsets = NULL;
    mColorCount = 0;
    mColors = NULL;
    mScreen = NULL;
    mUserCount = 0;
    mNextUser = 0;
    memset(mUsed, 0, sizeof(mUsed));
    mBuffer = 0;
    _150 = 255;
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 256; j++) {
            mSyncs[i][j] = 0;
        }
    }
    mTriangleCount = 0;
    mSize = 0;
    mUserSize = 0;
    mRemovedCounts[0] = 0;
    mRemovedCounts[1] = 0;
}

// TODO Name: frees everything
void Unk80219E48::fn_80219FBC() {
    clear();
    s32 j;
    s32 i;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 256; j++) {
            if (mSyncs[i][j] != 0) {
                GSrender::sInstance->fn_8023B88C(mSyncs[i][j]);
                mSyncs[i][j] = 0;
            }
        }
    }
    for (s32 i = 0; i < mSurfaceCount; i++) {
        Unk80213694 *surface = &mSurfaces[i];
        surface->_4.fn_8023CA6C();
        surface->clearCopies();
        surface->fn_80218134();
    }
    for (s32 i = 0; i < 256; i++) {
        if (mUsed[i] == 1) {
            for (s32 j = 0; j < mSurfaceCount; j++) {
                removeCopies(j, (s16)i);
                mUsed[i] = 0;
            }
        }
        mUserCount = 0;
    }
    if (mElements != NULL) {
        GSmem::freeToHeap(gUnkHeap2, mElements);
        mElementCount = 0;
        mElements = NULL;
    }
    if (mSurfaces != NULL) {
        GSmem::freeToHeap(gUnkHeap2, mSurfaces);
        mSurfaceCount = 0;
        mSurfaces = NULL;
    }
    if (mTextures != NULL) {
        GSmem::freeToHeap(gUnkHeap2, mTextures);
        mTextureCount = 0;
        mTextures = NULL;
    }
    if (mColumns != NULL) {
        GSmem::freeToHeap(gUnkHeap2, mColumns);
        mColumnCount = 0;
        mColumns = NULL;
    }
    if (mRows != NULL) {
        GSmem::freeToHeap(gUnkHeap2, mRows);
        mRowCount = 0;
        mRows = NULL;
    }
    if (mOffsets != NULL) {
        GSmem::freeToHeap(gUnkHeap2, mOffsets);
        mOffsetCount = 0;
        mOffsets = NULL;
    }
    if (mColors != NULL) {
        GSmem::freeToHeap(gUnkHeap2, mColors);
        mColorCount = 0;
        mColors = NULL;
    }
    if (mScreen != NULL) {
        mScreen->fn_8023E2D0();
        mScreen = NULL;
    }
    mTriangleCount = 0;
    mSize = 0;
    mUserSize = 0;
    mRemovedCounts[0] = 0;
    mRemovedCounts[1] = 0;
}

// Turns an offset from the start of the file into a pointer.
#define RELOCATE(pointer, base) ((pointer) = (__typeof__(pointer))((u8 *)(pointer) + (u32)(base)))

// TODO Name: loads a file
BOOL Unk80219E48::fn_8021A254(Unk80219E48File *file) {
    Unk80211A04Data *data;
    s32 i;
    const u32 *offsets;
    Unk80213694 *surface;
    s32 j;
    const Unk80219E48Section *surfaces;
    const Unk80219E48Section *textures;
    s32 k;
    Unk80213694TextureInfo *info;
    mLoaded = false;
    fn_80219FBC();
    _10 = GShierarchyModule::getInstance()->get_144();
    mAnimations = (Unk80219E48Animations *)((u8 *)file + file->mAnimations);
    offsets = (const u32 *)((u8 *)file + mAnimations->mOffset);
    mElementCount = mAnimations->mCount;
    mElements = (Unk80211A04 *)GSmem::allocFromHeap(gUnkHeap2, mAnimations->mCount * sizeof(Unk80211A04));
    u16 columnCount = 0;
    u16 rowCount = 0;
    u16 offsetCount = 0;
    u16 colorCount = 0;
    for (i = 0; i < mElementCount; i++) {
        Unk80211A04 *element = &mElements[i];
        element->mData = (Unk80211A04Data *)((u8 *)file + offsets[i]);
        data = element->mData;
        element->mFrames = (Unk80211A04Frame **)((u8 *)file + (u32)data->mFrames);
        for (j = 0; j < element->mData->mFrameCount; j++) {
            Unk80211A04Frame *frame = (Unk80211A04Frame *)((u8 *)file + (u32)element->mFrames[j]);
            element->mFrames[j] = frame;
            for (k = 0; k < 3; k++) {
                RELOCATE(frame->mScaleKeys[k], file);
            }
            for (k = 0; k < 3; k++) {
                RELOCATE(frame->mTranslationKeys[k], file);
            }
            for (k = 0; k < 3; k++) {
                RELOCATE(frame->mPivotKeys[k], file);
            }
            for (k = 0; k < 3; k++) {
                RELOCATE(frame->mRotationKeys[k], file);
            }
            for (k = 0; k < 4; k++) {
                RELOCATE(frame->mColorKeys[k], file);
            }
            for (k = 0; k < 2; k++) {
                RELOCATE(frame->mSizeKeys[k], file);
            }
            for (k = 0; k < 2; k++) {
                RELOCATE(frame->_14C[k], file);
            }
            for (k = 0; k < 2; k++) {
                RELOCATE(frame->mAngleKeys[k], file);
            }
            for (k = 0; k < 4; k++) {
                RELOCATE(frame->mTexScaleKeys[k][0], file);
                RELOCATE(frame->mTexScaleKeys[k][1], file);
                RELOCATE(frame->mTexOffsetKeys[k][0], file);
                RELOCATE(frame->mTexOffsetKeys[k][1], file);
                RELOCATE(frame->_9CKeys[k][0], file);
                RELOCATE(frame->_9CKeys[k][1], file);
                RELOCATE(frame->_9CKeys[k][2], file);
                RELOCATE(frame->_9CKeys[k][3], file);
                RELOCATE(frame->_ACKeys[k][0], file);
                RELOCATE(frame->_ACKeys[k][1], file);
                RELOCATE(frame->_ACKeys[k][2], file);
                RELOCATE(frame->_ACKeys[k][3], file);
            }
            RELOCATE(frame->mColumns, file);
            RELOCATE(frame->mRows, file);
            RELOCATE(frame->mOffsets, file);
            RELOCATE(frame->mColumnColors, file);
            RELOCATE(frame->mRowColors, file);
            if (data->_15 == 1 || data->_11 == 1 || data->_E == 1 || data->_10 == 1) {
                if (columnCount < frame->mColumnCount) {
                    columnCount = frame->mColumnCount;
                }
                if (rowCount < frame->mRowCount) {
                    rowCount = frame->mRowCount;
                }
            }
            if (data->_11) {
                if (offsetCount < frame->mOffsetCount) {
                    offsetCount = frame->mOffsetCount;
                }
            }
            if (data->_13 && data->_14 == 1) {
                if (!frame->mColorsByRow) {
                    if (colorCount < frame->mColumnColorCount) {
                        colorCount = frame->mColumnColorCount;
                    }
                } else {
                    if (colorCount < frame->mRowColorCount) {
                        colorCount = frame->mRowColorCount;
                    }
                }
            }
        }
    }
    surfaces = (const Unk80219E48Section *)((u8 *)file + file->mSurfaces);
    const u32 *surfaceOffsets = (const u32 *)((u8 *)file + surfaces->mOffset);
    mSurfaceCount = surfaces->mCount;
    mSurfaces = (Unk80213694 *)GSmem::allocFromHeap(gUnkHeap2, mSurfaceCount * sizeof(Unk80213694));
    bool refracts = false;
    for (i = 0; i < mSurfaceCount; i++) {
        Unk80213694Data *data = (Unk80213694Data *)((u8 *)file + *surfaceOffsets);
        mSurfaces[i]._0 = data;
        RELOCATE(data->mPositions, file);
        RELOCATE(data->mColors, file);
        RELOCATE(data->mTexCoords, file);
        if (data->mNormals != NULL) {
            RELOCATE(data->mNormals, file);
        }
        for (j = 0; j < data->mTexCoordCount; j++) {
            if (data->mLayers[j] != NULL) {
                RELOCATE(data->mLayers[j], file);
            }
        }
        if (data->_4 == 1 && data->_8 == 8) {
            refracts = true;
        }
        memset(mSurfaces[i]._438, 0, sizeof(mSurfaces[i]._438));
        surfaceOffsets++;
    }
    textures = (const Unk80219E48Section *)((u8 *)file + file->mTextures);
    const u32 *textureOffsets = (const u32 *)((u8 *)file + textures->mOffset);
    mTextureCount = textures->mCount;
    if (mTextureCount != 0) {
        mTextures = (Unk80213694Texture *)GSmem::allocFromHeap(gUnkHeap2, mTextureCount * sizeof(Unk80213694Texture));
    } else {
        mTextures = NULL;
    }
    for (i = 0; i < mTextureCount; i++) {
        info = (Unk80213694TextureInfo *)((u8 *)file + *textureOffsets);
        mTextures[i]._0 = info;
        mTextures[i].mTexture = fn_8023D6CC((u8 *)file + info->mTexture);
        fn_8023E36C(mTextures[i].mTexture, GX_REPEAT, GX_REPEAT);
        textureOffsets++;
    }
    for (i = 0; i < mSurfaceCount; i++) {
        u8 stageCount = 0;
        for (j = 0; j < mSurfaces[i]._0->mTexCoordCount; j++) {
            const Unk80213694Layer *layer = mSurfaces[i]._0->mLayers[j];
            stageCount++;
            if (j < 2) {
                if (mTextures[layer->mTexture]._0->_E) {
                    stageCount += 2;
                } else {
                    stageCount += 1;
                }
            }
        }
        if (stageCount != 0) {
            stageCount++;
        }
        mSurfaces[i].mTevStageCount = stageCount;
    }
    for (i = 0; i < mSurfaceCount; i++) {
        const GXAttr texCoordAttrs[4] = {GX_VA_TEX0, GX_VA_TEX1, GX_VA_TEX2, GX_VA_TEX3};
        surface = &mSurfaces[i];
        Unk80213694Data *data = surface->_0;
        surface->clearCopies();
        memset(&surface->_4, 0, sizeof(GSvertexFormat));
        surface->_4.fn_8023C8B4();
        surface->_4.fn_8023CAD8(GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        surface->_4.fn_8023CAD8(GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        for (j = 0; j < data->mTexCoordCount; j++) {
            surface->_4.fn_8023CAD8(texCoordAttrs[j], GX_TEX_ST, GX_F32, 0);
        }
        surface->mDisplayList = NULL;
        surface->fn_80218050();
    }
    if (columnCount != 0) {
        mColumnCount = columnCount;
        mColumns = (f32 *)GSmem::allocFromHeap(gUnkHeap2, columnCount * sizeof(f32));
    }
    if (rowCount != 0) {
        mRowCount = rowCount;
        mRows = (f32 *)GSmem::allocFromHeap(gUnkHeap2, rowCount * sizeof(f32));
    }
    if (offsetCount != 0) {
        mOffsetCount = offsetCount;
        mOffsets = (f32 *)GSmem::allocFromHeap(gUnkHeap2, offsetCount * sizeof(f32));
    }
    if (colorCount != 0) {
        mColorCount = colorCount;
        mColors = (u8 *)GSmem::allocFromHeap(gUnkHeap2, colorCount * 4);
    }
    if (refracts == TRUE) {
        mScreen = fn_8023623C((GStextureFormat)69, 0, 0, false, true, false);
    }
    mTriangleCount = 0;
    for (i = 0; i < mSurfaceCount; i++) {
        mTriangleCount += mSurfaces[i].fn_80219DFC();
    }
    mLoaded = true;
    mSize = sizeof(Unk80219E48) + mElementCount * sizeof(Unk80211A04);
    mSize += mSurfaceCount * sizeof(Unk80213694);
    mSize += mTextureCount * sizeof(Unk80213694Texture);
    if (mScreen != NULL) {
        mSize += 640 * 480 * 4 + 128;
    }
    mUserSize = 0;
    mRemovedCounts[0] = 0;
    mRemovedCounts[1] = 0;
    return TRUE;
}

static inline void setSwapXY(GSmtx *mtx) {
    mtx->mMatrix[0][0] = 0.0f;
    mtx->mMatrix[0][1] = 1.0f;
    mtx->mMatrix[0][2] = 0.0f;
    mtx->mMatrix[0][3] = 0.0f;
    mtx->mMatrix[1][0] = 1.0f;
    mtx->mMatrix[1][1] = 0.0f;
    mtx->mMatrix[1][2] = 0.0f;
    mtx->mMatrix[1][3] = 0.0f;
    mtx->mMatrix[2][0] = 0.0f;
    mtx->mMatrix[2][1] = 0.0f;
    mtx->mMatrix[2][2] = 1.0f;
    mtx->mMatrix[2][3] = 0.0f;
}

// TODO Name: goes to a time, and changes the points for a user
// TODO Name
static inline bool movesGrid(const Unk80211A04Data *data) {
    if (data->_15 == 1 && data->_16 == 1) {
        return true;
    }
    return false;
}
// TODO Names of the helpers for texture matrices
static inline void setTranslation(GSmtx *mtx, f32 x, f32 y) {
    MTXTrans(*mtx, x, y, 0.0f);
}

static inline void applyTranslation(GSmtx *mtx, f32 x, f32 y) {
    MTXTransApply(*mtx, *mtx, x, y, 0.0f);
}

static inline void setScale(GSmtx *mtx, f32 x, f32 y) {
    MTXScale(*mtx, x, y, 0.0f);
}

static inline void applyScale(GSmtx *mtx, f32 x, f32 y) {
    MTXScaleApply(*mtx, *mtx, x, y, 0.0f);
}

void Unk80219E48::fn_8021AA88(f32 time, s32 user) {
    bool hasGrid;
    u8 byRow;
    Unk80211A04Frame *frame;
    Unk80211A04Frame *next;
    u32 offset;
    s32 i;
    Unk80211A04 *element;
    f32 t;
    Unk80211A04Data *animation;
    Unk80213694 *surface;
    Unk80213694Data *data;
    s32 j;
    Unk80213694Layer *layer;
    bool hasOffsets;
    bool hasTexGrid;
    bool hasTexOffsets;
    if (!mLoaded) {
        return;
    }
    if (mAnimations == NULL) {
        return;
    }
    mTime = fn_8021BE68(time, &mFrame);
    if (mTime >= mAnimations->mFrameCount) {
        return;
    }
    if (user >= 0 && user < 256 && mSyncs[mBuffer][user] != 0) {
        GSrender::sInstance->fn_8023B88C(mSyncs[mBuffer][user]);
        mSyncs[mBuffer][user] = 0;
    }
    for (i = 0; i < mElementCount; i++) {
        element = &mElements[i];
        animation = element->mData;
        surface = &mSurfaces[animation->mSurface];
        data = surface->_0;
        if (!data->_4) {
            continue;
        }
        if (!element->fn_80211A04(mFrame, &frame, &next, &t)) {
            continue;
        }
        element->mVisible = frame->mVisible != 0;
        if (!frame->mVisible) {
            continue;
        }
        if (user >= 0 && user < 256 && surface->_438[user] != NULL) {
            u8 *copies = (u8 *)surface->_438[user];
            s32 count = data->mPointCount;
            offset = 0;
            if (mBuffer != 0) {
                offset = count * (data->mTexCoordCount * sizeof(GSvec2) + 16);
            }
            u8 *copy = (u8 *)(offset + (u32)copies);
            surface->mPositions = (GSvec *)copy;
            copy += count * sizeof(GSvec);
            surface->mColors = copy;
            for (j = 0; j < 4; j++) {
                if (j < data->mTexCoordCount) {
                    surface->mTexCoords[j] = (GSvec2 *)(copy + count * (4 + j * sizeof(GSvec2)));
                }
            }
        } else {
            surface->clearCopies();
        }
        hasGrid = movesGrid(animation);
        if (animation->_11 == 1 && animation->_12 == 1) {
            hasOffsets = true;
        } else {
            hasOffsets = false;
        }
        if (hasGrid == TRUE || hasOffsets == TRUE || animation->_E == 1 || animation->_10 == 1) {
            if (hasGrid == TRUE) {
                element->fn_802128F4(mColumns, frame, next, t);
                element->fn_80212A6C(mRows, frame, next, t);
            } else {
                element->fn_80212624(mColumns, frame);
                element->fn_8021278C(mRows, next);
            }
            f32 width = 0.0f;
            f32 height = 0.0f;
            f32 angle = 0.0f;
            f32 angle2 = 0.0f;
            if (animation->_E == 1) {
                element->fn_80211E6C(&width, &height, frame, next, t);
            }
            if (animation->_10 == 1) {
                element->fn_80211F78(&angle, &angle2, frame, next, t);
            }
            if (hasOffsets == TRUE) {
                element->fn_80212BE4(mOffsets, frame, next, t);
            }
            surface->fn_80214AC4(hasGrid,
                                 mColumns,
                                 mRows,
                                 animation->_E != 0,
                                 width,
                                 height,
                                 animation->_10 != 0,
                                 angle,
                                 angle2,
                                 hasOffsets,
                                 mOffsets);
        }
        element->fn_8021321C(&element->_CC,
                             &element->_FC,
                             data,
                             mAnimations->mStepCount,
                             mAnimations->mSteps,
                             frame,
                             next,
                             t);
        if (animation->_15 == 1 && !animation->_16) {
            hasTexGrid = true;
        } else {
            hasTexGrid = false;
        }
        if (animation->_11 == 1 && !animation->_12) {
            hasTexOffsets = true;
        } else {
            hasTexOffsets = false;
        }
        for (u8 j = 0; j < data->mTexCoordCount; j++) {
            if ((hasTexGrid == TRUE || hasTexOffsets == TRUE) && (mScreen == NULL || j != 0)) {
                if (hasTexGrid) {
                    element->fn_802128F4(mColumns, frame, next, t);
                    element->fn_80212A6C(mRows, frame, next, t);
                }
                if (hasTexOffsets) {
                    element->fn_80212BE4(mOffsets, frame, next, t);
                }
                surface->fn_802165DC(j, hasTexGrid, mColumns, mRows, hasTexOffsets, mOffsets);
            }
            if (data->_8 == 10 && data->mTexCoordCount != 0) {
                GSvec2 offset = element->fn_80212148(frame, next, 0, t);
                GSvec2 scale = element->fn_8021205C(frame, next, 0, t);
                offset.x *= scale.x;
                offset.y *= scale.y;
                surface->fn_802168CC(offset.x, offset.y, j, &element->_CC, FALSE);
            }
            layer = surface->_0->mLayers[j];
            if (data->_8 == 8 && j == 0) {
                memcpy(element->getTexMtx(j), &lbl_804932B0, sizeof(GSmtx));
            } else if (animation->mTexMoves[j] == 1) {
                GSvec2 offset;
                GSvec2 scale;
                if (animation->mTexMoves[j] == 1) {
                    offset = element->fn_80212148(frame, next, j, t);
                    scale = element->fn_8021205C(frame, next, j, t);
                }
                if (frame->_C[j]) {
                    if (!layer->_B) {
                        GSmtx *mtx = element->getTexMtx(j);
                        setSwapXY(mtx);
                        applyTranslation(mtx, -offset.x, -offset.y);
                        applyScale(mtx, scale.x, scale.y);
                    } else {
                        GSmtx *mtx = element->getTexMtx(j);
                        setSwapXY(mtx);
                        applyScale(mtx, scale.x, scale.y);
                        applyTranslation(mtx, -offset.x, -offset.y);
                    }
                } else {
                    if (!layer->_B) {
                        GSmtx *mtx = element->getTexMtx(j);
                        setTranslation(mtx, -offset.x, -offset.y);
                        applyScale(mtx, scale.x, scale.y);
                    } else {
                        GSmtx *mtx = element->getTexMtx(j);
                        setScale(mtx, scale.x, scale.y);
                        applyTranslation(mtx, -offset.x, -offset.y);
                    }
                }
            } else {
                GSmtx *mtx = element->getTexMtx(j);
                setScale(mtx, layer->mRight - layer->mLeft, layer->mBottom - layer->mTop);
                applyTranslation(mtx, layer->mLeft, layer->mTop);
            }
        }
        if (!data->_9) {
            if (animation->_13 == 1) {
                if (!animation->_14) {
                    GXColor color = element->fn_80211C24(frame, next, t);
                    surface->fn_80213694(color, 1);
                } else {
                    f32 alpha = element->fn_80211DC4(frame, next, t);
                    element->fn_80212D5C(&byRow, mColors, frame, next, t);
                    surface->fn_80214804(alpha, byRow, mColors, data->_8, 1);
                }
            } else {
                f32 alpha = element->fn_80211DC4(frame, next, t);
                surface->fn_802137F4(alpha, animation->_14, data->_8, 1);
            }
        }
        const GScolor<u8> &color = element->fn_80212234(frame, next, 0, t);
        surface->mTevColors[0].r = color.r;
        surface->mTevColors[0].g = color.g;
        surface->mTevColors[0].b = color.b;
        surface->mTevColors[0].a = color.a;
        const GScolor<u8> &color2 = element->fn_8021242C(frame, next, 0, t);
        surface->mTevColors[1].r = color2.r;
        surface->mTevColors[1].g = color2.g;
        surface->mTevColors[1].b = color2.b;
        surface->mTevColors[1].a = 255;
        if (data->mTexCoordCount > 1) {
            const GScolor<u8> &color3 = element->fn_80212234(frame, next, 1, t);
            surface->mTevColors[2].r = color3.r;
            surface->mTevColors[2].g = color3.g;
            surface->mTevColors[2].b = color3.b;
            surface->mTevColors[2].a = color3.a;
            const GScolor<u8> &color4 = element->fn_8021242C(frame, next, 1, t);
            surface->mTevColors[3].r = color4.r;
            surface->mTevColors[3].g = color4.g;
            surface->mTevColors[3].b = color4.b;
            surface->mTevColors[3].a = color4.a;
        }
    }
}

// TODO Name: draws the surfaces for a user
// TODO Name
static inline bool isTurned(const Unk80213694Data *data) {
    return data->_CD >= 1 && data->_CD <= 3;
}
void Unk80219E48::fn_8021B534(s32 user, u32) {
    if (!mLoaded) {
        return;
    }
    if (mTime >= mAnimations->mFrameCount) {
        return;
    }
    f32 distance = 0.1f;
    GSrender *render = GSrender::sInstance;
    GSmtx *view = &render->getModelViewStack()->top()->mPosMtx;
    s32 i;
    if (view == NULL) {
        return;
    }
    for (i = 0; i < mElementCount; i++) {
        Unk80211A04 *element = &mElements[i];
        Unk80211A04Data *animation = element->mData;
        Unk80213694 *surface = &mSurfaces[animation->mSurface];
        Unk80213694Data *data = surface->_0;
        if (!data->_4 || !element->mVisible) {
            continue;
        }
        bool turns = isTurned(data);
        if (turns == TRUE) {
            surface->fn_80217018(distance, view);
        }
        GSmtx *mtx = turns == TRUE ? &surface->mMtx : view;
        if (data->_9 && surface->_0->mNormals != NULL) {
            Unk80211A04Frame *frame;
            Unk80211A04Frame *next;
            f32 t;
            if (!element->fn_80211A04(mFrame, &frame, &next, &t)) {
                continue;
            }
            if (animation->_13 == 1) {
                if (!animation->_14) {
                    GXColor color = element->fn_80211C24(frame, next, t);
                    surface->fn_80213694(color, 0);
                } else {
                    u8 byRow;
                    f32 alpha = element->fn_80211DC4(frame, next, t);
                    element->fn_80212D5C(&byRow, mColors, frame, next, t);
                    surface->fn_80214804(alpha, byRow, mColors, data->_8, 0);
                }
            } else {
                f32 alpha = element->fn_80211DC4(frame, next, t);
                surface->fn_802137F4(alpha, animation->_14, data->_8, 0);
            }
            surface->fn_80217294(distance, &element->_FC, &element->_CC, mtx, animation->_E != 0);
        }
        if (data->_8 == 8 && data->mTexCoordCount != 0) {
            Unk80211A04Frame *frame;
            Unk80211A04Frame *next;
            f32 t;
            if (!element->fn_80211A04(mFrame, &frame, &next, &t)) {
                continue;
            }
            GSvec2 offset = element->fn_80212148(frame, next, 0, t);
            GSvec2 scale = element->fn_8021205C(frame, next, 0, t);
            offset.x *= scale.x;
            offset.y *= scale.y;
            surface->fn_802177FC(offset.x, offset.y, distance, &element->_FC, &element->_CC, mtx);
        }
    }
    const GXTexGenSrc sources[8] =
        {GX_TG_TEX0, GX_TG_TEX1, GX_TG_TEX2, GX_TG_TEX3, GX_TG_TEX4, GX_TG_TEX5, GX_TG_TEX6, GX_TG_TEX7};
    for (i = 0; i < mElementCount; i++) {
        Unk80211A04 *element = &mElements[i];
        Unk80213694 *surface = &mSurfaces[element->mData->mSurface];
        Unk80213694Data *data = surface->_0;
        if (!data->_4 || !element->mVisible) {
            continue;
        }
        u8 texCoordCount = data->mTexCoordCount;
        if (texCoordCount != 0) {
            render->fn_802380BC(&surface->_4);
            render->setNumTevStages(surface->mTevStageCount);
            render->setTevKColor(0, &surface->mTevColors[0]);
            render->setTevKColor(1, &surface->mTevColors[1]);
            render->setTevKColor(2, &surface->mTevColors[2]);
            render->setTevKColor(3, &surface->mTevColors[3]);
        } else {
            render->fn_802380BC(&surface->_4);
        }
        surface->fn_8021864C(render);
        if (data->_8 == 8 && mScreen != NULL) {
            GSrender::sInstance->setEfbUpdate(true, false, false);
            GSrender::sInstance->fn_8023F5E8(mScreen, 69, 0, 0);
        }
        surface->fn_802189A4(render, mTextures, data->_8 == 8 ? mScreen : NULL);
        for (u8 j = 0; j < texCoordCount; j++) {
            render->configureTexCoordGen(j, GX_TG_MTX2x4, sources[j], element->getTexMtx(j), GX_FALSE, NULL);
        }
        bool turns = isTurned(data);
        if (turns == TRUE) {
            render->getModelViewStack()->load(&surface->mMtx);
        }
        render->getModelViewStack()->push(&element->_FC);
        render->getModelViewStack()->push(&element->_CC);
        surface->fn_802180D4(render, user, mBuffer);
        render->getModelViewStack()->pop();
        render->getModelViewStack()->pop();
        if (turns == TRUE) {
            render->getModelViewStack()->pop();
        }
        if (texCoordCount != 0) {
            render->setNumTevStages(1);
        }
    }
    if (user >= 0 && user < 256) {
        mSyncs[mBuffer][user] = GSrender::sInstance->fn_8023B948((void *)user);
    }
}

// TODO Name: adds a user
s32 Unk80219E48::fn_8021BBE4() {
    u16 i;
    fn_8021C0A4();
    for (i = 0; i < 256; i++) {
        if (!mUsed[mNextUser]) {
            mUsed[mNextUser] = 1;
            break;
        }
        mNextUser++;
        if (mNextUser >= 256) {
            mNextUser = 0;
        }
    }
    if (i == 256) {
        return -1;
    }
    if (mUserCount >= 256) {
        return -1;
    }
    mUserCount++;
    for (i = 0; i < mSurfaceCount; i++) {
        if (!mSurfaces[i].fn_80219C58(mNextUser)) {
            for (s32 j = 0; j < i; j++) {
                removeCopies(j, mNextUser);
            }
            return -1;
        }
        u32 size = mSurfaces->getCopySize();
        mUserSize += size;
        lbl_8063F520 += size;
    }
    return mNextUser;
}

// TODO Name: removes a user
void Unk80219E48::fn_8021BE4C(s32 user) {
    if (user < 0 || user >= 256) {
        return;
    }
    fn_8021BF9C(user);
}

// TODO Name: the frame at a time
u32 Unk80219E48::fn_8021BE68(f32 time, f32 *frame) const {
    if (mAnimations == NULL) {
        *frame = 0.0f;
        return 0;
    }
    *frame = time * (f32)mAnimations->mFrameRate;
    u32 result = (u32)*frame;
    if (mAnimations->mLoopMode == 1) {
        u32 last = mAnimations->mFrameCount - 1;
        u32 loops = result / last;
        if (loops != 0) {
            result -= loops * last;
            *frame -= (f32)loops;
            if (*frame < 0.0f) {
                *frame = 0.0f;
            }
        }
    } else if (mAnimations->mLoopMode == 2) {
        u32 last = mAnimations->mFrameCount - 1;
        if (result > last) {
            result = last;
            *frame = (f32)last;
        }
    }
    return result;
}

u32 Unk80219E48::fn_8021BF78() {
    return mSize;
}

u32 Unk80219E48::fn_8021BF80() {
    return mUserSize;
}

// TODO Name: goes over to the other buffer
void Unk80219E48::fn_8021BF88() {
    mBuffer = mBuffer == 0;
    fn_8021C03C();
}

// TODO Name: removes a user when the other buffer is used the next time
void Unk80219E48::fn_8021BF9C(s32 user) {
    u32 other = mBuffer == 0;
    if (mRemovedCounts[other] >= 256) {
        mBuffer = other;
        fn_8021C0A4();
        mBuffer = mBuffer == 0;
    }
    mRemoved[(u8)other][mRemovedCounts[other]] = user;
    mRemovedCounts[other]++;
}

// TODO Name
void Unk80219E48::fn_8021C03C() {
    if (_150 == mBuffer) {
        mBuffer = mBuffer == 0;
        fn_8021C0A4();
        mBuffer = mBuffer == 0;
    }
    fn_8021C0A4();
    _150 = mBuffer;
}

// TODO Name: frees the copies of the users that were removed
void Unk80219E48::fn_8021C0A4() {
    for (s16 i = 0; i < mRemovedCounts[mBuffer]; i++) {
        s32 user = mRemoved[mBuffer][i];
        if (mSyncs[mBuffer == 0][user] != 0) {
            GSrender::sInstance->fn_8023B88C(mSyncs[mBuffer == 0][user]);
        }
        if (mSyncs[mBuffer][user] != 0) {
            GSrender::sInstance->fn_8023B88C(mSyncs[mBuffer][user]);
        }
        mSyncs[0][user] = 0;
        mSyncs[1][user] = 0;
        for (u16 j = 0; j < mSurfaceCount; j++) {
            removeCopies(j, user);
        }
        mUserCount--;
        mUsed[user] = 0;
    }
    mRemovedCounts[mBuffer] = 0;
}
