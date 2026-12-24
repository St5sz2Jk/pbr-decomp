#include "gs/GSrender.hpp"
#include "gs/render/8023B9F4.hpp"
#include "gs/render/GSmodelViewStack.hpp"

#include <cstddef>
#include <cstring>
#include <revolution.h>

#include "common.hpp"

/* lbl_80496760 */ static f32 sProjectionMatrix[4][4];

void GSrender::setupFlatTranslucentTexture() {
    GScolor<u8> translucentGray(128, 128, 128, 128);

    setNumChannels(1);
    setNumTexGens(0);
    setNumTevStages(1);
    setNumIndStages(0);

    setChannelColors(0, translucentGray, translucentGray);

    configureColorChannel(0, (1 << 0) | (1 << 1), GX_SRC_REG, GX_SRC_REG, 0, NULL, GX_AF_NONE, GX_DF_NONE);

    setIndTexStageDirect(0);

    // TODO(samm) I feel like these names are too similar to each other
    setTevStage(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, 0);
    configureTevStage(0, GS_TEV_MODE_PASSCLR);

    setTevSwapMode(0, GX_TEV_SWAP0, GX_TEV_SWAP0);
}

void GSrender::setupAdditiveMultiTexture(u8 textureCount) {
    setNumChannels(0);
    setNumTexGens(textureCount);
    setNumTevStages(textureCount);
    setNumIndStages(0);

    u8 i;
    for (i = 0; i < textureCount; i++) {
        configureTexCoordGen(i, GX_TG_MTX2x4, (GXTexGenSrc)(GX_TG_TEX0 + i), NULL, GX_FALSE, NULL);
    }
    for (i = 0; i < textureCount; i++) {
        setIndTexStageDirect(i);

        setTevStage(i, i, i, GX_COLOR_NULL);

        if (i == 0) {
            configureTevStage(i, GS_TEV_MODE_REPLACE);
        } else {
            configureTevStage(i, GS_TEV_MODE_ADD_TEX);
        }

        setTevSwapMode(i, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
}

void GSrender::setupVertexColoring() {
    setNumChannels(1);
    setNumTexGens(0);
    setNumTevStages(1);
    setNumIndStages(0);

    configureColorChannel(0, (1 << 0) | (1 << 1), GX_SRC_REG, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);

    setIndTexStageDirect(0);

    setTevStage(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, 0);
    configureTevStage(0, GS_TEV_MODE_PASSCLR);

    setTevSwapMode(0, GX_TEV_SWAP0, GX_TEV_SWAP0);
}

void GSrender::setupMultiplicativeMultiTexture(u8 textureCount) {
    setNumChannels(1);
    setNumTexGens(textureCount);
    setNumTevStages(textureCount);
    setNumIndStages(0);

    configureColorChannel(0, (1 << 0) | (1 << 1), GX_SRC_REG, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);

    u8 i;
    for (i = 0; i < textureCount; i++) {
        configureTexCoordGen(i, GX_TG_MTX2x4, (GXTexGenSrc)(GX_TG_TEX0 + i), NULL, GX_FALSE, NULL);
    }
    for (i = 0; i < textureCount; i++) {
        setIndTexStageDirect(i);

        setTevStage(i, i, i, 0);

        if (i == 0) {
            configureTevStage(i, GS_TEV_MODE_MODULATE);
        } else {
            configureTevStage(i, GS_TEV_MODE_ADD_MODULATE);
        }

        setTevSwapMode(i, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
}

void GSrender::fn_80237FA4() {
    setupFlatTranslucentTexture();
}

void GSrender::fn_80237FA8(u8 textureCount) {
    setupAdditiveMultiTexture(textureCount);
}

void GSrender::fn_80237FAC() {
    setupVertexColoring();
}

void GSrender::fn_80237FB0(u8 textureCount) {
    setupMultiplicativeMultiTexture(textureCount);
}

// Sets up the default stages for a vertex format
void GSrender::fn_80237FB4(bool hasColor, u8 textureCount, bool hasNormal) {
    if (!hasNormal) {
        if (!hasColor) {
            if (textureCount == 0) {
                setupFlatTranslucentTexture();
            } else {
                setupAdditiveMultiTexture(textureCount);
            }
        } else {
            if (textureCount == 0) {
                setupVertexColoring();
            } else {
                setupMultiplicativeMultiTexture(textureCount);
            }
        }
    } else {
        if (!hasColor) {
            if (textureCount == 0) {
                fn_80237FA4();
            } else {
                fn_80237FA8(textureCount);
            }
        } else {
            if (textureCount == 0) {
                fn_80237FAC();
            } else {
                fn_80237FB0(textureCount);
            }
        }
    }
}

void GSrender::fn_8023801C(GSvertexFormat *format) {
    u8 textureCount;
    u8 colorCount;
    colorCount = format->_2;
    textureCount = format->_3;
    bool hasNormal = false;
    if (fn_8023CAA8(format, GX_VA_NRM) || fn_8023CAA8(format, GX_VA_NBT)) {
        hasNormal = true;
    }
    if (colorCount == 0) {
        fn_80237FB4(false, textureCount, hasNormal);
    } else {
        fn_80237FB4(true, textureCount, hasNormal);
    }
}

void GSrender::fn_802380BC(GSvertexFormat *format) {
    fn_8023801C(format);
    mVertexFormat = format;
}

void GSrender::loadLights() {
    GSrenderLight **light;
    u32 i;
    u8 nLights;

    if ((mState->_0 & (1 << 2)) == 0) {
        return;
    }

    if ((mState->_14 & (1 << 4)) == 0) {
        return;
    }

    nLights = mState->mLightCount;
    light = mState->mLights;
    for (i = 0; (u8)i < nLights; i++, light++) {
        (*light)->load(i, _16ec);
    }

    mState->_14 &= ~(1 << 4);
}

void GSrender::setVertexFormat(GSvertexFormat *format) {
    GSvtxAttrArray *array;

    GXClearVtxDesc();
    GXSetVtxDescv(format->mVtxDescList);

    if (mState->mActiveFormat != format || (format->mFlags & GS_VERTEX_UPDATE_ARRAYS) == GS_VERTEX_UPDATE_ARRAYS) {
        array = format->mAttrArrayList;
        while (array->mAttr != GX_VA_NULL) {
            GXSetArray((GXAttr)array->mAttr, array->mBasePtr, array->mStride);
            mFlags |= GS_RENDER_INVALIDATE_CACHE;
            array++;
        }
        mState->mActiveFormat = format;
    }

    GXVtxFmt vtxFmt = format->mVtxFmt;
    if (mState->mVertexFormats[vtxFmt] != format ||
        (format->mFlags & GS_VERTEX_UPDATE_FORMAT) == GS_VERTEX_UPDATE_FORMAT) {
        GXSetVtxAttrFmtv(vtxFmt, format->mVtxAttrFmtList);
        mState->mVertexFormats[vtxFmt] = format;
    }

    bool pendingStore = false;

    array = format->mAttrArrayList;
    while (array->mAttr != GX_VA_NULL) {
        if (array->mDirty) {
            DCStoreRangeNoSync(array->mBasePtr, array->mSize);
            array->mDirty = false;
            pendingStore = true;
        }
        array++;
    }

    if (pendingStore) {
        PPCSync();
    }

    if ((mFlags & GS_RENDER_INVALIDATE_CACHE) != 0 ||
        (format->mFlags & GS_VERTEX_INVALIDATE_CACHE) == GS_VERTEX_INVALIDATE_CACHE) {
        GXInvalidateVtxCache();
        mFlags &= ~GS_RENDER_INVALIDATE_CACHE;
    }

    format->mFlags &= ~(GS_VERTEX_UPDATE_ARRAYS | GS_VERTEX_UPDATE_FORMAT);
}

// TODO(samm) Name local variables
void GSrender::loadModelViewMatrix() {
    GSmodelView *modelView = mModelViewStack->mHead;
    if ((modelView->mFlags & (1 << 2)) || modelView != mState->mModelView) {
        GXLoadPosMtxImm(mModelViewStack->top()->mPosMtx, GX_PNMTX9);

        GSmodelViewStack *modelViewStack = mModelViewStack;
        modelViewStack->updateNormalMtx();
        GXLoadNrmMtxImm(modelViewStack->top()->mNrmMtx, GX_PNMTX9);

        mState->mModelView = modelView;
        modelView->mFlags &= ~(1 << 2);
    }

    if (!mState->mModelViewActive) {
        GXSetCurrentMtx(GX_PNMTX9);
        mState->mModelViewActive = true;
    }
}

void GSrender::loadTextures() {
    GStexture *texture;
    GStexture **textureList;
    s32 i;
    u32 textureFlags;

    textureFlags = mState->mTextureFlags;

    if (!textureFlags || mState->mCurr.mNumTexGens == 0) {
        return;
    }

    i = 0;
    textureList = mState->mTextures;

    for (; i < 8; i++, textureList++) {
        if (textureFlags & (1 << i)) {
            texture = *textureList;
            if (texture->mTlutData) {
                GXInitTexObjTlut(&texture->mTexObj, (u8)i);
                GXLoadTlut(&texture->mTlutObj, (u8)i);
            }
            GXLoadTexObj(&texture->mTexObj, (GXTexMapID)(u8)i);
            texture->mFlags &= ~(1 << 0);
        }
    }

    mState->mTextureFlags = 0;
}

void GSrender::syncRenderSettings() {
    // Having all these up here is almost certainly a false match, but at this point, idc :)
    s32 i;
    bool zCompEnable;
    GXCompare zCompFunc;
    u32 chanMatColorFlags;

    GSrenderState *state = mState;

    if (mState->_0 == 0) {
        return;
    }

    if ((mState->_0 & (1 << 0)) != 0) {
        u32 texGenFlags;
        u32 texOffsetFlags;
        u8 nTexGens;

        nTexGens = state->mCurr.mNumTexGens;
        if ((mState->_4 & (1 << 0)) != 0) {
            if (state->mPrev.mNumTexGens != nTexGens) {
                GXSetNumTexGens(nTexGens);
                state->mPrev.mNumTexGens = nTexGens;
            }
        }

        texGenFlags = mState->mTexGenFlags;
        if (texGenFlags != 0) {
            GStexGen *curr = state->mCurr.mTexCoordGens;
            GStexGen *prev = state->mPrev.mTexCoordGens;
            for (i = 0; i < nTexGens; i++, curr++, prev++) {
                if ((texGenFlags & (1 << i)) == 0) {
                    continue;
                }

                if (curr->mLight != NULL) {
                    curr->mType = (GXTexGenType)(GX_TG_BUMP0 + curr->mLight->mIndex);
                }

                if (prev->mType != curr->mType || prev->mSrc != curr->mSrc || prev->mTexMtx != curr->mTexMtx ||
                    prev->mNormalize != curr->mNormalize || prev->mPostMtx != curr->mPostMtx) {
                    GXSetTexCoordGen2((GXTexCoordID)i,
                                      curr->mType,
                                      curr->mSrc,
                                      curr->mTexMtx,
                                      curr->mNormalize,
                                      curr->mPostMtx);

                    prev->mType = curr->mType;
                    prev->mSrc = curr->mSrc;
                    prev->mTexMtx = curr->mTexMtx;
                    prev->mNormalize = curr->mNormalize;
                    prev->mPostMtx = curr->mPostMtx;
                }
            }

            mState->mTexGenFlags = 0;
        }

        if ((mState->_4 & (1 << 2)) != 0) {
            if (state->mPrev.mLineWidth != state->mCurr.mLineWidth ||
                state->mPrev.mLineTexOffsets != state->mCurr.mLineTexOffsets) {
                GXSetLineWidth(state->mCurr.mLineWidth, state->mCurr.mLineTexOffsets);
                state->mPrev.mLineWidth = state->mCurr.mLineWidth;
                state->mPrev.mLineTexOffsets = state->mCurr.mLineTexOffsets;
            }
        }

        if ((mState->_4 & (1 << 3)) != 0) {
            if (state->mPrev.mPointSize != state->mCurr.mPointSize ||
                state->mPrev.mPointTexOffsets != state->mCurr.mPointTexOffsets) {
                GXSetPointSize(state->mCurr.mPointSize, state->mCurr.mPointTexOffsets);
                state->mPrev.mPointSize = state->mCurr.mPointSize;
                state->mPrev.mPointTexOffsets = state->mCurr.mPointTexOffsets;
            }
        }

        texOffsetFlags = mState->mTexOffsetFlags;
        if (texOffsetFlags != 0) {
            s32 i = 0;
            GStexOffsetEnable *curr = state->mCurr.mTexOffsetsEnabled;
            GStexOffsetEnable *prev = state->mPrev.mTexOffsetsEnabled;
            for (; i < nTexGens; i++, curr++, prev++) {
                if ((texOffsetFlags & (1 << i)) == 0) {
                    continue;
                }

                if (prev->mLineEnable != curr->mLineEnable || prev->mPointEnable != curr->mPointEnable) {
                    GXEnableTexOffsets((GXTexCoordID)i, curr->mLineEnable, curr->mPointEnable);
                    prev->mLineEnable = curr->mLineEnable;
                    prev->mPointEnable = curr->mPointEnable;
                }
            }
            mState->mTexOffsetFlags = 0;
        }

        if ((mState->_4 & (1 << 5)) != 0) {
            GXSetProjectionv(state->mCurr.mProjectionParams);
            for (u32 i = 0; i < 7; i++) {
                state->mPrev.mProjectionParams[i] = state->mCurr.mProjectionParams[i];
            }
        }

        mState->_4 = 0;
    }

    if ((mState->_0 & (1 << 1)) != 0) {
        if ((mState->_10 & (1 << 3)) != 0) {
            if (state->mPrev.mCoPlanar != state->mCurr.mCoPlanar) {
                GXSetCoPlanar(state->mCurr.mCoPlanar);
                state->mPrev.mCoPlanar = state->mCurr.mCoPlanar;
            }
        }

        if ((mState->_10 & (1 << 1)) != 0) {
            if (state->mPrev.mCullMode != state->mCurr.mCullMode) {
                GXSetCullMode(state->mCurr.mCullMode);
                state->mPrev.mCullMode = state->mCurr.mCullMode;
            }
        }

        if ((mState->_10 & (1 << 2)) != 0) {
            if (state->mPrev.mClipMode != state->mCurr.mClipMode) {
                GXSetClipMode(state->mCurr.mClipMode);
                state->mPrev.mClipMode = state->mCurr.mClipMode;
            }
        }

        if ((mState->_10 & (1 << 0)) != 0) {
            if (state->mPrev.mScissor.mOrigX != state->mCurr.mScissor.mOrigX ||
                state->mPrev.mScissor.mOrigY != state->mCurr.mScissor.mOrigY ||
                state->mPrev.mScissor.mWidth != state->mCurr.mScissor.mWidth ||
                state->mPrev.mScissor.mHeight != state->mCurr.mScissor.mHeight) {
                setScissor(state->mCurr.mScissor.mOrigX,
                           state->mCurr.mScissor.mOrigY,
                           state->mCurr.mScissor.mWidth,
                           state->mCurr.mScissor.mHeight);
                state->mPrev.mScissor.mOrigX = state->mCurr.mScissor.mOrigX;
                state->mPrev.mScissor.mOrigY = state->mCurr.mScissor.mOrigY;
                state->mPrev.mScissor.mWidth = state->mCurr.mScissor.mWidth;
                state->mPrev.mScissor.mHeight = state->mCurr.mScissor.mHeight;

                GSscissor *scissor = &mState->_14cc[mState->_14aa];
                scissor->mOrigX = state->mCurr.mScissor.mOrigX;
                scissor->mOrigY = state->mCurr.mScissor.mOrigY;
                scissor->mWidth = state->mCurr.mScissor.mWidth;
                scissor->mHeight = state->mCurr.mScissor.mHeight;
            }
        }

        if ((mState->_10 & (1 << 4)) != 0) {
            if (state->mPrev.mViewport.mOrigX != state->mCurr.mViewport.mOrigX ||
                state->mPrev.mViewport.mOrigY != state->mCurr.mViewport.mOrigY ||
                state->mPrev.mViewport.mWidth != state->mCurr.mViewport.mWidth ||
                state->mPrev.mViewport.mHeight != state->mCurr.mViewport.mHeight) {
                setViewport(state->mCurr.mViewport.mOrigX,
                            state->mCurr.mViewport.mOrigY,
                            state->mCurr.mViewport.mWidth,
                            state->mCurr.mViewport.mHeight,
                            0.f,
                            1.f);
                state->mPrev.mViewport.mOrigX = state->mCurr.mViewport.mOrigX;
                state->mPrev.mViewport.mOrigY = state->mCurr.mViewport.mOrigY;
                state->mPrev.mViewport.mWidth = state->mCurr.mViewport.mWidth;
                state->mPrev.mViewport.mHeight = state->mCurr.mViewport.mHeight;

                GSviewport *viewport = &mState->_14ac[mState->_14a8];
                viewport->mOrigX = state->mCurr.mViewport.mOrigX;
                viewport->mOrigY = state->mCurr.mViewport.mOrigY;
                viewport->mWidth = state->mCurr.mViewport.mWidth;
                viewport->mHeight = state->mCurr.mViewport.mHeight;
            }
        }

        mState->_10 = 0;
    }

    if ((mState->_0 & (1 << 2)) != 0) {
        u8 nChans = state->mCurr.mNumChans;
        if ((mState->_14 & (1 << 0)) != 0) {
            if (state->mPrev.mNumChans != nChans) {
                GXSetNumChans(nChans);
                state->mPrev.mNumChans = nChans;
            }
        }

        u32 chanCtrlFlags = mState->mChanCtrlFlags;
        if (chanCtrlFlags != 0) {
            GScolorChannel *curr = state->mCurr.mChannels;
            GScolorChannel *prev = state->mPrev.mChannels;

            for (i = 0; i < 4; i++, curr++, prev++) {
                if ((chanCtrlFlags & (1 << i)) == 0) {
                    continue;
                }

                bool enable = (curr->mEnable != GX_FALSE);
                if (i % 2 >= nChans) {
                    enable = false;
                }

                if (enable) {
                    GSrenderLight **lights;
                    u32 lightMask = 0;
                    GXAttnFn attnFn = curr->mAttnFn;
                    for (lights = curr->mLights; *lights != NULL; lights++) {
                        if (attnFn != GX_AF_SPEC || (*lights)->mType == GS_LIGHT_SPEC) {
                            lightMask |= (1 << (*lights)->mIndex);
                        }
                    }
                    curr->mLightMask = (GXLightID)lightMask;
                } else {
                    curr->mLightMask = GX_LIGHT_NULL;
                }

                if (prev->mEnable != enable || prev->mAmbSrc != curr->mAmbSrc || prev->mMatSrc != curr->mMatSrc ||
                    prev->mLightMask != curr->mLightMask || prev->mDiffFn != curr->mDiffFn ||
                    prev->mAttnFn != curr->mAttnFn) {
                    GXSetChanCtrl((GXChannelID)i,
                                  enable,
                                  curr->mAmbSrc,
                                  curr->mMatSrc,
                                  curr->mLightMask,
                                  curr->mDiffFn,
                                  curr->mAttnFn);
                    prev->mEnable = enable;
                    prev->mAmbSrc = curr->mAmbSrc;
                    prev->mMatSrc = curr->mMatSrc;
                    prev->mLightMask = curr->mLightMask;
                    prev->mDiffFn = curr->mDiffFn;
                    prev->mAttnFn = curr->mAttnFn;
                }
            }

            mState->mChanCtrlFlags = 0;
        }

        u32 chanAmbColorFlags = mState->mChanAmbColorFlags;
        if (chanAmbColorFlags != 0) {
            GXColor *curr = state->mCurr.mChanAmbColors;
            GXColor *prev = state->mPrev.mChanAmbColors;

            for (i = 0; i < nChans; i++, curr++, prev++) {
                if ((chanAmbColorFlags & (1 << i)) == 0) {
                    continue;
                }

                // TODO(samm) Revisit this
                if (*(s32 *)prev != *(s32 *)curr) {
                    GXSetChanAmbColor((GXChannelID)(GX_COLOR0A0 + i), *curr);
                    prev->r = curr->r;
                    prev->g = curr->g;
                    prev->b = curr->b;
                    prev->a = curr->a;
                }
            }

            mState->mChanAmbColorFlags = 0;
        }

        chanMatColorFlags = mState->mChanMatColorFlags;
        if (chanMatColorFlags != 0) {
            GXColor *curr = state->mCurr.mChanMatColors;
            GXColor *prev = state->mPrev.mChanMatColors;

            for (i = 0; i < nChans; i++, curr++, prev++) {
                if ((chanMatColorFlags & (1 << i)) == 0) {
                    continue;
                }

                // TODO revisit this casting (GScolor<u8>?)
                if (*(s32 *)prev != *(s32 *)curr) {
                    GXSetChanMatColor((GXChannelID)(GX_COLOR0A0 + i), *curr);
                    prev->r = curr->r;
                    prev->g = curr->g;
                    prev->b = curr->b;
                    prev->a = curr->a;
                }
            }

            mState->mChanMatColorFlags = 0;
        }

        mState->_14 = 0;
    }

    u8 nTevStages = state->mCurr.mNumTevStages;
    if ((mState->_0 & (1 << 3)) != 0) {
        if ((mState->_24 & (1 << 0)) != 0) {
            if (state->mPrev.mNumTevStages != nTevStages) {
                GXSetNumTevStages(nTevStages);
                state->mPrev.mNumTevStages = nTevStages;
            }
        }

        u32 tevStageFlags = mState->mTevStageFlags;
        if (tevStageFlags != 0) {
            GStevStage *curr = state->mCurr.mTevStages;
            GStevStage *prev = state->mPrev.mTevStages;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((tevStageFlags & (1 << i)) == 0) {
                    continue;
                }

                if (prev->mTexCoord != curr->mTexCoord || prev->mTexMap != curr->mTexMap ||
                    prev->mChannel != curr->mChannel) {
                    GXSetTevOrder((GXTevStageID)i, curr->mTexCoord, curr->mTexMap, curr->mChannel);
                    prev->mTexCoord = curr->mTexCoord;
                    prev->mTexMap = curr->mTexMap;
                    prev->mChannel = curr->mChannel;
                }
            }

            mState->mTevStageFlags = 0;
        }

        u32 tevColorInFlags = mState->mTevColorInFlags;
        if (tevColorInFlags != 0) {
            GStevColorIn *curr = state->mCurr.mTevColorIns;
            GStevColorIn *prev = state->mPrev.mTevColorIns;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((tevColorInFlags & (1 << i)) == 0) {
                    continue;
                }

                if (prev->mArgA != curr->mArgA || prev->mArgB != curr->mArgB || prev->mArgC != curr->mArgC ||
                    prev->mArgD != curr->mArgD) {
                    GXSetTevColorIn((GXTevStageID)i, curr->mArgA, curr->mArgB, curr->mArgC, curr->mArgD);
                    prev->mArgA = curr->mArgA;
                    prev->mArgB = curr->mArgB;
                    prev->mArgC = curr->mArgC;
                    prev->mArgD = curr->mArgD;
                }
            }

            mState->mTevColorInFlags = 0;
        }

        u32 tevAlphaInFlags = mState->mTevAlphaInFlags;
        if (tevAlphaInFlags != 0) {
            GStevAlphaIn *curr = state->mCurr.mTevAlphaIns;
            GStevAlphaIn *prev = state->mPrev.mTevAlphaIns;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((tevAlphaInFlags & (1 << i)) == 0) {
                    continue;
                }

                if (prev->mArgA != curr->mArgA || prev->mArgB != curr->mArgB || prev->mArgC != curr->mArgC ||
                    prev->mArgD != curr->mArgD) {
                    GXSetTevAlphaIn((GXTevStageID)i, curr->mArgA, curr->mArgB, curr->mArgC, curr->mArgD);
                    prev->mArgA = curr->mArgA;
                    prev->mArgB = curr->mArgB;
                    prev->mArgC = curr->mArgC;
                    prev->mArgD = curr->mArgD;
                }
            }

            mState->mTevAlphaInFlags = 0;
        }

        u32 tevColorOpFlags = mState->mTevColorOpFlags;
        if (tevColorOpFlags != 0) {
            GStevOp *curr = state->mCurr.mTevColorOps;
            GStevOp *prev = state->mPrev.mTevColorOps;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((tevColorOpFlags & (1 << i)) == 0) {
                    continue;
                }

                if (i == nTevStages - 1) {
                    curr->mClamp = GX_TRUE;
                }

                if (prev->mOp != curr->mOp || prev->mBias != curr->mBias || prev->mScale != curr->mScale ||
                    prev->mClamp != curr->mClamp || prev->mReg != curr->mReg) {
                    GXSetTevColorOp((GXTevStageID)i, curr->mOp, curr->mBias, curr->mScale, curr->mClamp, curr->mReg);
                    prev->mOp = curr->mOp;
                    prev->mBias = curr->mBias;
                    prev->mScale = curr->mScale;
                    prev->mClamp = curr->mClamp;
                    prev->mReg = curr->mReg;
                }
            }

            mState->mTevColorOpFlags = 0;
        }

        u32 tevAlphaOpFlags = mState->mTevAlphaOpFlags;
        if (tevAlphaOpFlags != 0) {
            GStevOp *curr = state->mCurr.mTevAlphaOps;
            GStevOp *prev = state->mPrev.mTevAlphaOps;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((tevAlphaOpFlags & (1 << i)) == 0) {
                    continue;
                }

                if (i == nTevStages - 1) {
                    curr->mClamp = GX_TRUE;
                }

                if (prev->mOp != curr->mOp || prev->mBias != curr->mBias || prev->mScale != curr->mScale ||
                    prev->mClamp != curr->mClamp || prev->mReg != curr->mReg) {
                    GXSetTevAlphaOp((GXTevStageID)i, curr->mOp, curr->mBias, curr->mScale, curr->mClamp, curr->mReg);
                    prev->mOp = curr->mOp;
                    prev->mBias = curr->mBias;
                    prev->mScale = curr->mScale;
                    prev->mClamp = curr->mClamp;
                    prev->mReg = curr->mReg;
                }
            }

            mState->mTevAlphaOpFlags = 0;
        }

        u32 tevColorFlags = mState->mTevColorFlags;
        if (tevColorFlags != 0) {
            GStevColor *curr = state->mCurr.mTevColors;

            for (i = 0; i < GX_MAX_TEVREG; i++, curr++) {
                if ((tevColorFlags & (1 << i)) == 0) {
                    continue;
                }

                if (curr->mType == GS_TEV_COLOR_U8) {
                    GXSetTevColor((GXTevRegID)i, curr->mColor);
                } else {
                    GXSetTevColorS10((GXTevRegID)i, curr->mColorS10);
                }
            }

            mState->mTevColorFlags = 0;
        }

        u32 indTexStageFlags = mState->mIndTexStageFlags;
        if (indTexStageFlags != 0) {
            GSindTexStage *curr = state->mCurr.mIndTexStages;
            GSindTexStage *prev = state->mPrev.mIndTexStages;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((indTexStageFlags & (1 << i)) == 0) {
                    continue;
                }

                switch (curr->mType) {
                    case GS_TEV_DIRECT:
                        if (prev->mType != curr->mType) {
                            GXSetTevDirect((GXTevStageID)i);
                        }
                        break;

                    case GS_TEV_INDIRECT:
                        GXSetTevIndirect((GXTevStageID)i,
                                         curr->mIndStage,
                                         curr->indirect.mFormat,
                                         curr->indirect.mBiasSel,
                                         curr->indirect.mMatrixSel,
                                         curr->indirect.mWrapS,
                                         curr->indirect.mWrapT,
                                         curr->indirect.mAddPrev,
                                         curr->indirect.mUtcLod,
                                         curr->indirect.mAlphaSel);
                        break;

                    case GS_TEV_IND_WARP:
                        GXSetTevIndWarp((GXTevStageID)i,
                                        curr->mIndStage,
                                        curr->warp.mSignedOffsets,
                                        curr->warp.mReplaceMode,
                                        curr->warp.mMatrixSel);
                        break;

                    case GS_TEV_IND_TILE:
                        GXSetTevIndTile((GXTevStageID)i,
                                        curr->mIndStage,
                                        curr->tile.mTileSizeS,
                                        curr->tile.mTileSizeT,
                                        curr->tile.mTileSpacingS,
                                        curr->tile.mTileSpacingT,
                                        curr->tile.mFormat,
                                        curr->tile.mMatrixSel,
                                        curr->tile.mBiasSel,
                                        curr->tile.mAlphaSel);
                        break;

                    case GS_TEV_IND_BUMP_ST:
                        GXSetTevIndBumpST((GXTevStageID)i, curr->mIndStage, curr->bump.mMatrixSel);
                        break;

                    case GS_TEV_IND_BUMP_XYZ:
                        GXSetTevIndBumpXYZ((GXTevStageID)i, curr->mIndStage, curr->bump.mMatrixSel);
                        break;

                    case GS_TEV_IND_REPEAT:
                        if (prev->mType != curr->mType) {
                            GXSetTevIndRepeat((GXTevStageID)i);
                        }
                        break;

                    case GS_TEV_NULL:
                    default:          break;
                }

                prev->mType = curr->mType;
            }

            mState->mIndTexStageFlags = 0;
        }

        if ((mState->_24 & (1 << 8)) != 0) {
            if (state->mPrev.mZTexOp != state->mCurr.mZTexOp || state->mPrev.mZTexFmt != state->mCurr.mZTexFmt ||
                state->mPrev.mZTexBias != state->mCurr.mZTexBias) {
                GXSetZTexture(state->mCurr.mZTexOp, state->mCurr.mZTexFmt, state->mCurr.mZTexBias);
                state->mPrev.mZTexOp = state->mCurr.mZTexOp;
                state->mPrev.mZTexFmt = state->mCurr.mZTexFmt;
                state->mPrev.mZTexBias = state->mCurr.mZTexBias;
            }
        }

        mState->_24 = 0;
    }

    if ((mState->_0 & (1 << 7)) != 0) {
        u8 nIndStages = state->mCurr.mNumIndStages;
        if ((mState->_44 & (1 << 0)) != 0) {
            if (state->mPrev.mNumIndStages != nIndStages) {
                GXSetNumIndStages(nIndStages);
                state->mPrev.mNumIndStages = nIndStages;
            }
        }

        u32 indTexOrderFlags = mState->mIndTexOrderFlags;
        if (indTexOrderFlags != 0) {
            GSindTexOrder *curr = state->mCurr.mIndTexOrders;
            GSindTexOrder *prev = state->mPrev.mIndTexOrders;

            for (i = 0; i < nIndStages; i++, curr++, prev++) {
                if ((indTexOrderFlags & (1 << i)) == 0) {
                    continue;
                }

                if (prev->mTexCoord != curr->mTexCoord || prev->mTexMap != curr->mTexMap) {
                    GXSetIndTexOrder((GXIndTexStageID)i, curr->mTexCoord, curr->mTexMap);
                    prev->mTexCoord = curr->mTexCoord;
                    prev->mTexMap = curr->mTexMap;
                }
            }

            mState->mIndTexOrderFlags = 0;
        }

        u32 indTexScaleFlags = mState->mIndTexScaleFlags;
        if (indTexScaleFlags != 0) {
            GSindTexScale *curr = state->mCurr.mIndTexScales;
            GSindTexScale *prev = state->mPrev.mIndTexScales;

            for (i = 0; i < nIndStages; i++, curr++, prev++) {
                if ((indTexScaleFlags & (1 << i)) == 0) {
                    continue;
                }

                if (prev->mScaleS != curr->mScaleS || prev->mScaleT != curr->mScaleT) {
                    GXSetIndTexCoordScale((GXIndTexStageID)i, curr->mScaleS, curr->mScaleT);
                    prev->mScaleS = curr->mScaleS;
                    prev->mScaleT = curr->mScaleT;
                }
            }

            mState->mIndTexScaleFlags = 0;
        }

        mState->_44 = 0;
    }

    if ((mState->_0 & (1 << 4)) != 0) {
        u32 tevKColorFlags = mState->mTevKColorFlags;
        if (tevKColorFlags != 0) {
            GXColor *curr = state->mCurr.mTevKColors;
            GXColor *prev = state->mPrev.mTevKColors;

            for (i = 0; i < GX_MAX_KCOLOR; i++, curr++, prev++) {
                if ((tevKColorFlags & (1 << i)) == 0) {
                    continue;
                }

                // TODO revisit this casting (GScolor<u8>?)
                if (*(s32 *)prev != *(s32 *)curr) {
                    GXSetTevKColor((GXTevKColorID)i, *curr);
                    (*prev).r = (*curr).r;
                    (*prev).g = (*curr).g;
                    (*prev).b = (*curr).b;
                    (*prev).a = (*curr).a;
                }
            }

            mState->mTevKColorFlags = 0;
        }

        u32 tevKColorSelFlags = mState->mTevKColorSelFlags;
        if (tevKColorSelFlags != 0) {
            GXTevKColorSel *curr = state->mCurr.mTevKColorSels;
            GXTevKColorSel *prev = state->mPrev.mTevKColorSels;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((tevKColorSelFlags & (1 << i)) == 0) {
                    continue;
                }

                if (*prev != *curr) {
                    GXSetTevKColorSel((GXTevStageID)i, *curr);
                    *prev = *curr;
                }
            }

            mState->mTevKColorSelFlags = 0;
        }

        u32 tevKAlphaSelFlags = mState->mTevKAlphaSelFlags;
        if (tevKAlphaSelFlags != 0) {
            GXTevKAlphaSel *curr = state->mCurr.mTevKAlphaSels;
            GXTevKAlphaSel *prev = state->mPrev.mTevKAlphaSels;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((tevKAlphaSelFlags & (1 << i)) == 0) {
                    continue;
                }

                if (*prev != *curr) {
                    GXSetTevKAlphaSel((GXTevStageID)i, *curr);
                    *prev = *curr;
                }
            }

            mState->mTevKAlphaSelFlags = 0;
        }
    }

    if ((mState->_0 & (1 << 5)) != 0) {
        u32 tevSwapModeFlags = mState->mTevSwapModeFlags;
        if (tevSwapModeFlags != 0) {
            GStevSwapMode *curr = state->mCurr.mTevSwapModes;
            GStevSwapMode *prev = state->mPrev.mTevSwapModes;

            for (i = 0; i < nTevStages; i++, curr++, prev++) {
                if ((tevSwapModeFlags & (1 << i)) == 0) {
                    continue;
                }

                if (prev->mRasSel != curr->mRasSel || prev->mTexSel != curr->mTexSel) {
                    GXSetTevSwapMode((GXTevStageID)i, curr->mRasSel, curr->mTexSel);
                    prev->mRasSel = curr->mRasSel;
                    prev->mTexSel = curr->mTexSel;
                }
            }

            mState->mTevSwapModeFlags = 0;
        }

        u32 tevSwapModeTableFlags = mState->mTevSwapModeTableFlags;
        if (tevSwapModeTableFlags != 0) {
            GStevSwapModeTable *curr = state->mCurr.mTevSwapModeTables;
            GStevSwapModeTable *prev = state->mPrev.mTevSwapModeTables;

            for (i = 0; i < GX_MAX_TEVSWAP; i++, curr++, prev++) {
                if ((tevSwapModeTableFlags & (1 << i)) == 0) {
                    continue;
                }

                if (prev->mRed != curr->mRed || prev->mGreen != curr->mGreen || prev->mBlue != curr->mBlue ||
                    prev->mAlpha != curr->mAlpha) {
                    GXSetTevSwapModeTable((GXTevSwapSel)i, curr->mRed, curr->mGreen, curr->mBlue, curr->mAlpha);
                    prev->mRed = curr->mRed;
                    prev->mGreen = curr->mGreen;
                    prev->mBlue = curr->mBlue;
                    prev->mAlpha = curr->mAlpha;
                }
            }

            mState->mTevSwapModeTableFlags = 0;
        }
    }

    if ((mState->_0 & (1 << 6)) != 0) {
        zCompEnable = (state->mCurr.mZCompareEnable != GX_FALSE);
        zCompFunc = state->mCurr.mZCompareFunc;
        if (state->mCurr.mZUpdateEnable == GX_TRUE && !zCompEnable) {
            zCompEnable = true;
            zCompFunc = GX_ALWAYS;
        }

        if ((mState->_64 & (1 << 0)) != 0) {
            if (state->mPrev.mBlendMode != state->mCurr.mBlendMode ||
                state->mPrev.mBlendSrcFactor != state->mCurr.mBlendSrcFactor ||
                state->mPrev.mBlendDstFactor != state->mCurr.mBlendDstFactor ||
                state->mPrev.mBlendOp != state->mCurr.mBlendOp) {
                GXSetBlendMode(state->mCurr.mBlendMode,
                               state->mCurr.mBlendSrcFactor,
                               state->mCurr.mBlendDstFactor,
                               state->mCurr.mBlendOp);
                state->mPrev.mBlendMode = state->mCurr.mBlendMode;
                state->mPrev.mBlendSrcFactor = state->mCurr.mBlendSrcFactor;
                state->mPrev.mBlendDstFactor = state->mCurr.mBlendDstFactor;
                state->mPrev.mBlendOp = state->mCurr.mBlendOp;
            }
        }

        if ((mState->_64 & (1 << 1)) != 0) {
            if (state->mPrev.mDstAlphaEnable != state->mCurr.mDstAlphaEnable ||
                state->mPrev.mDstAlpha != state->mCurr.mDstAlpha) {
                GXSetDstAlpha(state->mCurr.mDstAlphaEnable, state->mCurr.mDstAlpha);
                state->mPrev.mDstAlphaEnable = state->mCurr.mDstAlphaEnable;
                state->mPrev.mDstAlpha = state->mCurr.mDstAlpha;
            }
        }

        if ((mState->_64 & (1 << 2)) != 0) {
            if (state->mPrev.mColorUpdateEnable != state->mCurr.mColorUpdateEnable) {
                GXSetColorUpdate(state->mCurr.mColorUpdateEnable);
                state->mPrev.mColorUpdateEnable = state->mCurr.mColorUpdateEnable;
            }

            if (state->mPrev.mAlphaUpdateEnable != state->mCurr.mAlphaUpdateEnable) {
                GXSetAlphaUpdate(state->mCurr.mAlphaUpdateEnable);
                state->mPrev.mAlphaUpdateEnable = state->mCurr.mAlphaUpdateEnable;
            }
        }

        if ((mState->_64 & ((1 << 2) | (1 << 3))) != 0) {
            if (state->mPrev.mZCompareEnable != zCompEnable || state->mPrev.mZCompareFunc != zCompFunc ||
                state->mPrev.mZUpdateEnable != state->mCurr.mZUpdateEnable) {
                GXSetZMode(zCompEnable, zCompFunc, state->mCurr.mZUpdateEnable);
                state->mPrev.mZCompareEnable = zCompEnable;
                state->mPrev.mZCompareFunc = zCompFunc;
                state->mPrev.mZUpdateEnable = state->mCurr.mZUpdateEnable;
            }
        }

        if ((mState->_64 & (1 << 4)) != 0) {
            if (state->mPrev.mAlphaComp0 != state->mCurr.mAlphaComp0 ||
                state->mPrev.mAlphaRef0 != state->mCurr.mAlphaRef0 || state->mPrev.mAlphaOp != state->mCurr.mAlphaOp ||
                state->mPrev.mAlphaComp1 != state->mCurr.mAlphaComp1 ||
                state->mPrev.mAlphaRef1 != state->mCurr.mAlphaRef1) {
                GXSetAlphaCompare(state->mCurr.mAlphaComp0,
                                  state->mCurr.mAlphaRef0,
                                  state->mCurr.mAlphaOp,
                                  state->mCurr.mAlphaComp1,
                                  state->mCurr.mAlphaRef1);
                state->mPrev.mAlphaComp0 = state->mCurr.mAlphaComp0;
                state->mPrev.mAlphaRef0 = state->mCurr.mAlphaRef0;
                state->mPrev.mAlphaOp = state->mCurr.mAlphaOp;
                state->mPrev.mAlphaComp1 = state->mCurr.mAlphaComp1;
                state->mPrev.mAlphaRef1 = state->mCurr.mAlphaRef1;
            }

            if (state->mPrev.mZCompBeforeTex != state->mCurr.mZCompBeforeTex) {
                GXSetZCompLoc(state->mCurr.mZCompBeforeTex);
                state->mPrev.mZCompBeforeTex = state->mCurr.mZCompBeforeTex;
            }
        }

        if ((mState->_64 & (1 << 5)) != 0) {
            if (state->mPrev.mDitherEnable != state->mCurr.mDitherEnable) {
                GXSetDither(state->mCurr.mDitherEnable);
                state->mPrev.mDitherEnable = state->mCurr.mDitherEnable;
            }
        }

        if ((mState->_64 & (1 << 6)) != 0) {
            GXFogType fogType;

            if (state->mCurr.mFogEnable) {
                fogType = state->mCurr.mFogType;

                if (fogType == GX_FOG_NONE) {
                    state->mCurr.mFogEnable = false;
                } else if (state->mCurr.mProjectionType == GX_ORTHOGRAPHIC) {
                    fogType = (GXFogType)(fogType + (GX_FOG_ORTHO_LIN - GX_FOG_PERSP_LIN));
                }
            } else {
                fogType = GX_FOG_NONE;
            }

            if (state->mPrev.mFogType != fogType ||
                fogType != GX_FOG_NONE && (state->mPrev.mFogStartZ != state->mCurr.mFogStartZ ||
                                           state->mPrev.mFogEndZ != state->mCurr.mFogEndZ ||
                                           state->mPrev.mFogNearZ != state->mCurr.mFogNearZ ||
                                           state->mPrev.mFogFarZ != state->mCurr.mFogFarZ
                                           // TODO revisit this casting (GScolor<u8>?)
                                           || *(s32 *)(&state->mPrev.mFogColor) != *(s32 *)(&state->mCurr.mFogColor))) {
                GXSetFog(fogType,
                         state->mCurr.mFogStartZ,
                         state->mCurr.mFogEndZ,
                         state->mCurr.mFogNearZ,
                         state->mCurr.mFogFarZ,
                         state->mCurr.mFogColor);
                state->mPrev.mFogType = fogType;
                state->mPrev.mFogStartZ = state->mCurr.mFogStartZ;
                state->mPrev.mFogEndZ = state->mCurr.mFogEndZ;
                state->mPrev.mFogNearZ = state->mCurr.mFogNearZ;
                state->mPrev.mFogFarZ = state->mCurr.mFogFarZ;
                state->mPrev.mFogColor.r = state->mCurr.mFogColor.r;
                state->mPrev.mFogColor.g = state->mCurr.mFogColor.g;
                state->mPrev.mFogColor.b = state->mCurr.mFogColor.b;
                state->mPrev.mFogColor.a = state->mCurr.mFogColor.a;
            }
        } else if ((mState->_64 & (1 << 7)) != 0) {
            // TODO revisit this casting (GScolor<u8>?)
            if (*(s32 *)(&state->mPrev.mFogColor) != *(s32 *)(&state->mCurr.mFogColor)) {
                GXSetFogColor(state->mCurr.mFogColor);
                state->mPrev.mFogColor.r = state->mCurr.mFogColor.r;
                state->mPrev.mFogColor.g = state->mCurr.mFogColor.g;
                state->mPrev.mFogColor.b = state->mCurr.mFogColor.b;
                state->mPrev.mFogColor.a = state->mCurr.mFogColor.a;
            }
        }

        bool doFogRangeAdj = false;
        if ((mState->_64 & (1 << 8)) != 0) {
            sProjectionMatrix[0][0] = state->mCurr.mProjectionParams[1];
            sProjectionMatrix[1][1] = state->mCurr.mProjectionParams[3];
            sProjectionMatrix[2][2] = state->mCurr.mProjectionParams[5];
            sProjectionMatrix[2][3] = state->mCurr.mProjectionParams[6];

            if (state->mCurr.mProjectionType == GX_PERSPECTIVE) {
                sProjectionMatrix[0][2] = state->mCurr.mProjectionParams[2];
                sProjectionMatrix[0][3] = 0.f;
                sProjectionMatrix[1][2] = state->mCurr.mProjectionParams[4];
                sProjectionMatrix[1][3] = 0.f;
                sProjectionMatrix[3][2] = -1.f;
                sProjectionMatrix[3][3] = 0.f;
            } else {
                sProjectionMatrix[0][2] = 0.f;
                sProjectionMatrix[0][3] = state->mCurr.mProjectionParams[2];
                sProjectionMatrix[1][2] = 0.f;
                sProjectionMatrix[1][3] = state->mCurr.mProjectionParams[4];
                sProjectionMatrix[3][2] = 0.f;
                sProjectionMatrix[3][3] = 1.f;
            }

            u16 width;
            OSf32tou16(&mViewportWidth.fval, &width);
            GXInitFogAdjTable(&state->mCurr.mFogAdjTable, width, sProjectionMatrix);

            doFogRangeAdj = (state->mCurr.mFogRangeAdjEnable != GX_FALSE);
        }

        if (doFogRangeAdj ||
            (mState->_64 & (1 << 9)) && (state->mPrev.mFogRangeAdjEnable != state->mCurr.mFogRangeAdjEnable ||
                                         state->mPrev.mFogRangeAdjCenter != state->mCurr.mFogRangeAdjCenter)) {
            u16 center;
            if (mState->mCurr.mFogRangeAdjCenter == 0xffff) {
                f32 w = 0.5f * mViewportWidth.fval + 0.5f;
                OSf32tou16(&w, &center);
            } else {
                center = state->mCurr.mFogRangeAdjCenter;
            }

            GXSetFogRangeAdj(state->mCurr.mFogRangeAdjEnable, center, &state->mCurr.mFogAdjTable);
            state->mPrev.mFogRangeAdjCenter = center;
            state->mPrev.mFogRangeAdjEnable = state->mCurr.mFogRangeAdjEnable;
        }

        mState->_64 = 0;
    }

    mState->_0 = 0;
}

// Forgets a vertex format that gets destroyed
void GSrender::fn_80239D84(GSvertexFormat *format) {
    if (format == mVertexFormat) {
        mVertexFormat = NULL;
    }
    if (mState->mActiveFormat == format) {
        mState->mActiveFormat = NULL;
    }
    for (s32 i = 0; i < GX_MAX_VTXFMT; i++) {
        if (mState->mVertexFormats[i] == format) {
            mState->mVertexFormats[i] = NULL;
        }
    }
}

// Sets every setting to its default
void GSrender::fn_80239E58() {
    int i;
    GXColor black = {0, 0, 0, 0};
    GXColor white = {255, 255, 255, 255};

    fn_8023A95C();

    mState->mCurr.mNumTexGens = 1;
    for (i = 0; i < 8; i++) {
        mState->mCurr.mTexCoordGens[i].mType = GX_TG_MTX2x4;
        mState->mCurr.mTexCoordGens[i].mSrc = (GXTexGenSrc)(GX_TG_TEX0 + i);
        mState->mCurr.mTexCoordGens[i].mTexMtx = GX_IDENTITY;
        mState->mCurr.mTexCoordGens[i].mNormalize = GX_FALSE;
        mState->mCurr.mTexCoordGens[i].mPostMtx = GX_PTIDENTITY;
    }
    mState->mCurr.mLineWidth = 6;
    mState->mCurr.mLineTexOffsets = GX_TO_ZERO;
    mState->mCurr.mPointSize = 6;
    mState->mCurr.mPointTexOffsets = GX_TO_ZERO;
    for (i = 0; i < 8; i++) {
        mState->mCurr.mTexOffsetsEnabled[i].mLineEnable = GX_FALSE;
        mState->mCurr.mTexOffsetsEnabled[i].mPointEnable = GX_FALSE;
    }

    mState->mCurr.mCoPlanar = GX_FALSE;
    mState->mCurr.mCullMode = GX_CULL_BACK;
    mState->mCurr.mClipMode = GX_CLIP_ENABLE;
    mState->mCurr.mScissor.mOrigX = 0;
    mState->mCurr.mScissor.mOrigY = 0;
    mState->mCurr.mScissor.mWidth = GSvideo::getScreenWidthU16();
    mState->mCurr.mScissor.mHeight = GSvideo::getScreenHeightU16();
    mState->mCurr.mViewport.mOrigX = 0.f;
    mState->mCurr.mViewport.mOrigY = 0.f;
    mState->mCurr.mViewport.mWidth = GSvideo::getScreenWidth();
    mState->mCurr.mViewport.mHeight = GSvideo::getScreenHeight();
    mState->_14a8 = 0;
    mState->_14ac[0].mOrigX = 0.f;
    mState->_14ac[0].mOrigY = 0.f;
    mState->_14ac[0].mWidth = mState->mCurr.mViewport.mWidth;
    mState->_14ac[0].mHeight = mState->mCurr.mViewport.mHeight;
    mState->_14aa = 0;
    mState->_14cc[0].mOrigX = 0;
    mState->_14cc[0].mOrigY = 0;
    mState->_14cc[0].mWidth = mState->mCurr.mScissor.mWidth;
    mState->_14cc[0].mHeight = mState->mCurr.mScissor.mHeight;

    mState->mCurr.mNumChans = 0;
    for (i = 0; i < 4; i++) {
        mState->mCurr.mChannels[i].mEnable = GX_FALSE;
        mState->mCurr.mChannels[i].mAmbSrc = GX_SRC_REG;
        mState->mCurr.mChannels[i].mMatSrc = GX_SRC_VTX;
        mState->mCurr.mChannels[i].mLightMask = GX_LIGHT_NULL;
        mState->mCurr.mChannels[i].mDiffFn = GX_DF_NONE;
        mState->mCurr.mChannels[i].mAttnFn = GX_AF_NONE;
    }
    mState->mCurr.mChanAmbColors[0] = black;
    mState->mCurr.mChanAmbColors[1] = black;
    mState->mCurr.mChanMatColors[0] = white;
    mState->mCurr.mChanMatColors[1] = white;

    mState->mCurr.mNumTevStages = 1;
    for (i = 0; i < GX_MAX_TEVSTAGE; i++) {
        if (i < 8) {
            mState->mCurr.mTevStages[i].mTexCoord = (GXTexCoordID)i;
            mState->mCurr.mTevStages[i].mTexMap = (GXTexMapID)i;
            mState->mCurr.mTevStages[i].mChannel = GX_COLOR0A0;
        } else {
            mState->mCurr.mTevStages[i].mTexCoord = GX_TEXCOORD_NULL;
            mState->mCurr.mTevStages[i].mTexMap = GX_TEXMAP_NULL;
            mState->mCurr.mTevStages[i].mChannel = GX_COLOR_NULL;
        }
    }
    mState->mCurr.mTevColorIns[0].mArgA = GX_CC_ZERO;
    mState->mCurr.mTevColorIns[0].mArgB = GX_CC_ZERO;
    mState->mCurr.mTevColorIns[0].mArgC = GX_CC_ZERO;
    mState->mCurr.mTevColorIns[0].mArgD = GX_CC_TEXC;
    mState->mCurr.mTevColorOps[0].mOp = GX_TEV_ADD;
    mState->mCurr.mTevColorOps[0].mBias = GX_TB_ZERO;
    mState->mCurr.mTevColorOps[0].mScale = GX_CS_SCALE_1;
    mState->mCurr.mTevColorOps[0].mClamp = GX_FALSE;
    mState->mCurr.mTevColorOps[0].mReg = GX_TEVPREV;
    mState->mCurr.mTevAlphaIns[0].mArgA = GX_CA_ZERO;
    mState->mCurr.mTevAlphaIns[0].mArgB = GX_CA_ZERO;
    mState->mCurr.mTevAlphaIns[0].mArgC = GX_CA_ZERO;
    mState->mCurr.mTevAlphaIns[0].mArgD = GX_CA_TEXA;
    mState->mCurr.mTevAlphaOps[0].mOp = GX_TEV_ADD;
    mState->mCurr.mTevAlphaOps[0].mBias = GX_TB_ZERO;
    mState->mCurr.mTevAlphaOps[0].mScale = GX_CS_SCALE_1;
    mState->mCurr.mTevAlphaOps[0].mClamp = GX_FALSE;
    mState->mCurr.mTevAlphaOps[0].mReg = GX_TEVPREV;
    // The array has only GX_MAX_INDTEXSTAGE entries; the loop also clears settings after it, which are set below
    for (i = 0; i < GX_MAX_TEVSTAGE; i++) {
        mState->mCurr.mIndTexStages[i].mType = GS_TEV_DIRECT;
    }
    mState->mCurr.mZTexOp = GX_ZT_DISABLE;
    mState->mCurr.mZTexFmt = GX_TF_Z8;
    mState->mCurr.mZTexBias = 0;

    mState->mCurr.mNumIndStages = 0;
    for (i = 0; i < GX_MAX_INDTEXSTAGE; i++) {
        mState->mCurr.mIndTexScales[i].mScaleS = GX_ITS_1;
        mState->mCurr.mIndTexScales[i].mScaleT = GX_ITS_1;
    }

    for (i = 0; i < GX_MAX_TEVSTAGE; i++) {
        mState->mCurr.mTevKColorSels[i] = GX_TEV_KCSEL_1_4;
    }
    for (i = 0; i < GX_MAX_TEVSTAGE; i++) {
        mState->mCurr.mTevKAlphaSels[i] = GX_TEV_KASEL_1;
    }

    for (i = 0; i < GX_MAX_TEVSTAGE; i++) {
        mState->mCurr.mTevSwapModes[i].mRasSel = GX_TEV_SWAP0;
        mState->mCurr.mTevSwapModes[i].mTexSel = GX_TEV_SWAP0;
    }
    mState->mCurr.mTevSwapModeTables[0].mRed = GX_CH_RED;
    mState->mCurr.mTevSwapModeTables[0].mGreen = GX_CH_GREEN;
    mState->mCurr.mTevSwapModeTables[0].mBlue = GX_CH_BLUE;
    mState->mCurr.mTevSwapModeTables[0].mAlpha = GX_CH_ALPHA;
    mState->mCurr.mTevSwapModeTables[1].mRed = GX_CH_RED;
    mState->mCurr.mTevSwapModeTables[1].mGreen = GX_CH_RED;
    mState->mCurr.mTevSwapModeTables[1].mBlue = GX_CH_RED;
    mState->mCurr.mTevSwapModeTables[1].mAlpha = GX_CH_ALPHA;
    mState->mCurr.mTevSwapModeTables[2].mRed = GX_CH_GREEN;
    mState->mCurr.mTevSwapModeTables[2].mGreen = GX_CH_GREEN;
    mState->mCurr.mTevSwapModeTables[2].mBlue = GX_CH_GREEN;
    mState->mCurr.mTevSwapModeTables[2].mAlpha = GX_CH_ALPHA;
    mState->mCurr.mTevSwapModeTables[3].mRed = GX_CH_BLUE;
    mState->mCurr.mTevSwapModeTables[3].mGreen = GX_CH_BLUE;
    mState->mCurr.mTevSwapModeTables[3].mBlue = GX_CH_BLUE;
    mState->mCurr.mTevSwapModeTables[3].mAlpha = GX_CH_ALPHA;
    mState->mCurr.mZCompareEnable = GX_TRUE;
    mState->mCurr.mZCompareFunc = GX_LEQUAL;
    mState->mCurr.mZUpdateEnable = GX_TRUE;
    mState->mCurr.mBlendMode = GX_BM_NONE;
    mState->mCurr.mBlendSrcFactor = GX_BL_SRCALPHA;
    mState->mCurr.mBlendDstFactor = GX_BL_INVSRCALPHA;
    mState->mCurr.mBlendOp = GX_LO_CLEAR;
    mState->mCurr.mDstAlphaEnable = GX_FALSE;
    mState->mCurr.mDstAlpha = 0;
    mState->mCurr.mColorUpdateEnable = GX_TRUE;
    mState->mCurr.mAlphaUpdateEnable = GX_TRUE;
    mState->mCurr.mAlphaComp0 = GX_ALWAYS;
    mState->mCurr.mAlphaRef0 = 0;
    mState->mCurr.mAlphaOp = GX_AOP_AND;
    mState->mCurr.mAlphaComp1 = GX_ALWAYS;
    mState->mCurr.mAlphaRef1 = 0;
    mState->mCurr.mZCompBeforeTex = GX_TRUE;
    mState->mCurr.mDitherEnable = GX_TRUE;

    mState->mCurr.mFogEnable = false;
    mState->mCurr.mFogType = GX_FOG_NONE;
    mState->mCurr.mFogStartZ = 0.f;
    mState->mCurr.mFogEndZ = 1.f;
    mState->mCurr.mFogNearZ = 0.1f;
    mState->mCurr.mFogFarZ = 1.f;
    mState->mCurr.mFogColor = black;
    mState->mCurr.mFogRangeAdjEnable = GX_FALSE;
    mState->mCurr.mFogRangeAdjCenter = 0;
}

// Clears the state, and sets the settings that a frame starts with
void GSrender::fn_8023A95C() {
    memset(mState, 0, offsetof(GSrenderState, mCurr));
    // No setting has this value, so all of them are sent
    memset(&mState->mPrev, 0xEFEFEFEF, sizeof(mState->mPrev));
    memset(mState->mVertexFormats, 0, sizeof(mState->mVertexFormats));
    mState->mActiveFormat = NULL;
    mState->mModelView = NULL;
    mState->mModelViewActive = false;
    mState->mMatrixFlags = 0;
    mState->mTextureFlags = 0;
    memset(mState->mTextures, 0, sizeof(mState->mTextures));
    mState->mLightCount = 0;
    memset(mState->mLights, 0, sizeof(mState->mLights));
    _16ec = NULL;
    for (s32 i = 0; i < 4; i++) {
        memset(mState->mPrev.mChannels[i].mLights, 0, sizeof(mState->mPrev.mChannels[i].mLights));
    }

    setFlag(1 << 3);
    setLightsDirty();
    setFlag(GS_RENDER_INVALIDATE_CACHE);
    invalidateTextureCache();
    setFlag(1 << 2);

    setBlend(GX_LO_NOOP);
    setDstAlpha(false, 255);
    setEfbUpdate(true, true, true);
    setZCompare(true, GX_LEQUAL);
    setAlphaCompare(false, 0, 0);
    setDither(true);
    setPointSize(6, GX_TO_ZERO);
    setLineWidth(6, GX_TO_ZERO);
    setCullMode(GX_CULL_BACK);
    setClipMode(GX_CLIP_DISABLE);
    setCoPlanar(false);
    setFog(GX_FOG_LIN, 0.f, 1000.f, &gColorWhite);
    setFogRangeAdj(false, -1);
    setFogEnabled(false);
    fn_802380BC(fn_8023CF1C(2));
    setZTexture(NULL, 0, 0);
    fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
    fn_80235178(false, 0, 0, 640, 480);
    fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
}

void GSrender::sync() {
    GXGetFifoPtrs(mGraphicsFifo.mFifoObj, &mGraphicsFifo.mReadPtr, &mGraphicsFifo.mWritePtr);
    GXGetGPStatus(&mGraphicsFifo.mOverhi,
                  &mGraphicsFifo.mUnderlow,
                  &mGraphicsFifo.mReadIdle,
                  &mGraphicsFifo.mCmdIdle,
                  &mGraphicsFifo.mBrkpt);

    _16fc = false;

    if (mFlags & (1 << 4)) {
        mFlags &= ~(1 << 4);
    }

    if (mFlags & (1 << 2)) {
        GXPixModeSync();
        mFlags &= ~(1 << 2);
    }

    if (mFlags & (1 << 1)) {
        GXInvalidateTexAll();
        mFlags &= ~(1 << 1);
    }

    if (mFlags & (1 << 3)) {
        GXTexModeSync();
        mFlags &= ~(1 << 3);
    }

    loadLights();
    syncRenderSettings();
    loadTextures();

    if (mVertexFormat) {
        setVertexFormat(mVertexFormat);

        if (!fn_8023CAA8(mVertexFormat, GX_VA_PNMTXIDX)) {
            loadModelViewMatrix();
        }
    } else {
        loadModelViewMatrix();
    }

    GXFlush();
}
