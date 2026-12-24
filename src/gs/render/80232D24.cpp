#include "gs/GSrender.hpp"
#include "gs/render/8023283C.hpp"
#include "gs/render/GSmodelViewStack.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/scene/GScamera.hpp"

#include <cstring>

#include "common.hpp"

// Projects points to the screen with the current matrices. The result is 2 when every point is in front of the
// camera, 0 when none is, 1 when only some are, and -1 without a camera.
s32 GSrender::fn_80232D24(GSvec *dst, const GSvec *points, u32 count) {
    if (_16ec == NULL) {
        return -1;
    }

    GSvec dir;
    GSvec eye;
    GSvec delta;
    GSvec mirror;
    GSvec2 center;
    f32 nearDepth;
    GSmodelViewStack *stack = mModelViewStack;
    u32 remaining = count;
    s32 result = 2;
    GSmtx *mtx = &stack->mHead->mPosMtx;
    const GSmtx &inverse = stack->getInverseMtx();
    f32 *projection = mState->mCurr.mProjectionParams;
    eye = inverse.getColumn(3);
    dir = inverse.getColumn(2);
    nearDepth = EPSILON + -projection[6];
    center.x = _a8.fval + 0.5f * mViewportWidth.fval;
    center.y = _ac.fval + 0.5f * mViewportHeight.fval;
    mirror.x = 2.f * center.x;
    mirror.y = 2.f * center.y;
    mirror.z = 2.f * _b8.fval + _bc.fval;
    for (u32 i = 0; i < count; i++, points++, dst++) {
        delta = eye - *points;
        f32 depth = dir.dot(delta);
        if (depth < EPSILON + nearDepth && depth > -(EPSILON + nearDepth)) {
            result = 1;
            remaining--;
            dst->x = center.x;
            dst->y = center.y;
            dst->z = -1.f;
        } else {
            GXProject(points->x, points->y, points->z, *mtx, projection, &_a8.fval, &dst->x, &dst->y, &dst->z);
            if (depth < nearDepth) {
                *dst = mirror - *dst;
                result = 1;
                remaining--;
            }
        }
    }

    if (remaining == 0) {
        result = 0;
    }
    return result;
}

// The same with the matrices of a camera
s32 GSrender::fn_80232FB8(f32 *viewport, GScamera *camera, GSvec *dst, const GSvec *points, u32 count) {
    if (camera == NULL) {
        return -1;
    }

    GSvec dir;
    GSvec eye;
    GSvec delta;
    GSvec mirror;
    GSvec2 center;
    f32 nearDepth;
    u32 remaining = count;
    s32 result = 2;
    camera->fn_801DE1F8();
    camera->updateTransform();
    GSmtx *mtx = &camera->_1d4;
    f32 *projection = camera->_14c;
    eye = camera->_204.getColumn(3);
    dir = camera->_204.getColumn(2);
    nearDepth = EPSILON + -projection[6];
    center.x = viewport[0] + 0.5f * viewport[2];
    center.y = viewport[1] + 0.5f * viewport[3];
    mirror.x = 2.f * center.x;
    mirror.y = 2.f * center.y;
    mirror.z = 2.f * viewport[4] + viewport[5];
    for (u32 i = 0; i < count; i++, points++, dst++) {
        delta = eye - *points;
        f32 depth = dir.dot(delta);
        if (depth < EPSILON + nearDepth && depth > -(EPSILON + nearDepth)) {
            result = 1;
            remaining--;
            dst->x = center.x;
            dst->y = center.y;
            dst->z = -1.f;
        } else {
            GXProject(points->x, points->y, points->z, *mtx, projection, viewport, &dst->x, &dst->y, &dst->z);
            if (depth < nearDepth) {
                *dst = mirror - *dst;
                result = 1;
                remaining--;
            }
        }
    }

    if (remaining == 0) {
        result = 0;
    }
    return result;
}

// Whether projected points are in the viewport: 2 when all of them are, 0 when they are all outside of the same
// side, 1 otherwise
s32 GSrender::fn_80233220(const f32 *viewport, const GSvec *points, u32 count) {
    u8 any = 0;
    u8 all = 0x1f;
    f32 left = viewport[0];
    f32 top = viewport[1];
    f32 right = left + viewport[2];
    f32 bottom = top + viewport[3];

    for (u32 i = 0; i < count; i++) {
        u8 sides;
        if (points->x < left) {
            sides = (1 << 0);
        } else if (points->x > right) {
            sides = (1 << 1);
        } else {
            sides = 0;
        }
        if (points->y < top) {
            sides |= (1 << 2);
        } else if (points->y > bottom) {
            sides |= (1 << 3);
        }
        if (points->z < EPSILON) {
            sides |= (1 << 4);
        }
        any |= sides;
        all &= sides;
        points++;
    }

    if (any == 0) {
        return 2;
    }
    return all == 0;
}

// Uses the matrices of a camera
void GSrender::fn_802332DC(GScamera *camera) {
    if (camera == NULL) {
        return;
    }
    if ((mModelViewStack->top()->mFlags & (1 << 3)) == (1 << 3) && camera == _16ec && !camera->isDirty()) {
        return;
    }

    camera->fn_801DE1F8();
    camera->updateTransform();
    setProjection(camera->_14c, camera->_17c, camera->_180);

    GSmodelViewStack *stack = mModelViewStack;
    stack->setMatrices(camera->_1d4, camera->_204, camera->_234);
    stack->top()->mFlags &= ~(1 << 3);
    stack->top()->mFlags |= (1 << 3);
    _16ec = camera;
}

void GSrender::fn_8023352C(u16 nVerts) {
    sync();
    GXBegin((GXPrimitive)mPrimitiveType, mVertexFormat->mVtxFmt, nVerts);
    _16fa = true;
}

void GSrender::fn_80233580() {
    _16fa = false;
}

void GSrender::callDisplayList(GSdisplayList *displayList) {
    GSvertexFormat *prev = mVertexFormat;

    mVertexFormat = displayList->getVertexFormat();
    sync();
    displayList->call();

    mVertexFormat = prev;
}

void GSrender::fn_802335FC() {
    sync();
    GXDrawCube();
}

void GSrender::fn_80233620(u8 sides) {
    sync();
    GXDrawCylinder(sides);
}

void GSrender::fn_80233654() {
    sync();
    GXDrawDodeca();
}

void GSrender::fn_80233678() {
    sync();
    GXDrawIcosahedron();
}

void GSrender::fn_8023369C() {
    sync();
    GXDrawOctahedron();
}

void GSrender::fn_802336C0(f32 radius, u8 ringCount, u8 tubeCount) {
    sync();
    GXDrawTorus(radius, ringCount, tubeCount);
}

void GSrender::fn_80233714(u8 sectors, u8 stacks) {
    sync();
    GXDrawSphere(stacks, sectors);
}

void GSrender::fn_80233758(u8 depth) {
    sync();
    GXDrawSphere1(depth);
}

void GSrender::configureColorChannel(u32 channel,
                                     u32 chanFlags,
                                     GXColorSrc ambSrc,
                                     GXColorSrc matSrc,
                                     u32 lightCount,
                                     GSrenderLight **lights,
                                     GXAttnFn attnFn,
                                     GXDiffuseFn diffFn) {
    u32 colorChan = channel;
    u32 alphaChan = channel + 2;
    bool enable = lights && lightCount;

    if (!enable) {
        attnFn = GX_AF_NONE;
        diffFn = GX_DF_NONE;
    } else if (attnFn == GX_AF_SPEC) {
        diffFn = GX_DF_NONE;
    } else if (attnFn == GX_AF_NONE) {
        for (u32 i = 0; i < lightCount; i++) {
            if (lights[i] && lights[i]->mType == GS_LIGHT_SPOT) {
                attnFn = GX_AF_SPOT;
                break;
            }
        }
    }

    if ((chanFlags & (1 << 0))) {
        // TODO(samm) Certainly not, right?
        mState->mCurr.mChannels[colorChan].mEnable = enable;
        mState->mCurr.mChannels[colorChan].mAmbSrc = ambSrc;
        mState->mCurr.mChannels[colorChan].mMatSrc = matSrc;
        mState->mCurr.mChannels[colorChan].mLightMask = GX_LIGHT_NULL;
        mState->mCurr.mChannels[colorChan].mDiffFn = diffFn;
        mState->mCurr.mChannels[colorChan].mAttnFn = attnFn;

        if (enable) {
            // TODO(samm) #define max lights
            for (u32 i = 0; i < 8; i++) {
                if (i < lightCount) {
                    mState->mCurr.mChannels[colorChan].mLights[i] = lights[i];
                } else {
                    mState->mCurr.mChannels[colorChan].mLights[i] = NULL;
                }
            }
        } else {
            memset(mState->mCurr.mChannels[colorChan].mLights, 0, sizeof(mState->mCurr.mChannels[colorChan].mLights));
        }

        mState->mChanCtrlFlags |= (1 << colorChan);
    }

    if ((chanFlags & (1 << 1))) {
        // TODO(samm) Certainly not, right?
        mState->mCurr.mChannels[alphaChan].mEnable = enable;
        mState->mCurr.mChannels[alphaChan].mAmbSrc = ambSrc;
        mState->mCurr.mChannels[alphaChan].mMatSrc = matSrc;
        mState->mCurr.mChannels[alphaChan].mLightMask = GX_LIGHT_NULL;
        mState->mCurr.mChannels[alphaChan].mDiffFn = diffFn;
        mState->mCurr.mChannels[alphaChan].mAttnFn = attnFn;

        if (enable) {
            // TODO(samm) #define max lights
            for (u32 i = 0; i < 8; i++) {
                if (i < lightCount) {
                    mState->mCurr.mChannels[alphaChan].mLights[i] = lights[i];
                } else {
                    mState->mCurr.mChannels[alphaChan].mLights[i] = NULL;
                }
            }
        } else {
            memset(mState->mCurr.mChannels[alphaChan].mLights, 0, sizeof(mState->mCurr.mChannels[colorChan].mLights));
        }

        mState->mChanCtrlFlags |= (1 << alphaChan);
    }

    mState->_0 |= (1 << 2);
}

void GSrender::configureTevStage(u8 stage, GStevMode mode) {
    switch (mode) {
        case GS_TEV_MODE_MODULATE:
            // Color = RASC * TEXC
            setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevColorIn(stage, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
            // Alpha = RASA * TEXA
            setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
            break;
        case GS_TEV_MODE_DECAL:
            // Color = (1 - TEXA) * RASC + TEXA * TEXC
            setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevColorIn(stage, GX_CC_RASC, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
            // Alpha = RASA
            setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
            break;
        case GS_TEV_MODE_BLEND:
            // Color = (1 - TEXC) * RASC + TEXC
            setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevColorIn(stage, GX_CC_RASC, GX_CC_ONE, GX_CC_TEXC, GX_CC_ZERO);
            // Color = TEXA * RASA
            setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
            break;
        case GS_TEV_MODE_REPLACE:
            // Color = TEXC
            setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
            // Alpha = TEXA
            setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
            break;
        case GS_TEV_MODE_PASSCLR:
            // Color = RASC
            setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
            // Alpha = RASA
            setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
            break;
        case GS_TEV_MODE_ADD_TEX:
            // Color = CPREV + TEXC
            setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
            // Alpha = APREV + TEXA
            setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevAlphaIn(stage, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
            break;
        case GS_TEV_MODE_ADD_RAS:
            // Color = CPREV + RASC
            setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevColorIn(stage, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
            // Alpha = APREV + RASA
            setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevAlphaIn(stage, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
            break;
        case GS_TEV_MODE_ADD_MODULATE:
            // Color = CPREV + TEXC * RASC
            setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevColorIn(stage, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_CPREV);
            // Alpha = APREV + TEXA * RASA
            setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_APREV);
            break;
    }
}

void GSrender::configureTexCoordGen(
    u8 texCoord, u8 type, GXTexGenSrc src, GSmtx *texMtx, GXBool normalize, GSmtx *postMtx) {
    bool hasMtx = false;

    mState->mCurr.mTexCoordGens[texCoord].mType = (GXTexGenType)type;
    mState->mCurr.mTexCoordGens[texCoord].mSrc = (GXTexGenSrc)src;
    mState->mCurr.mTexCoordGens[texCoord].mNormalize = normalize;
    mState->mCurr.mTexCoordGens[texCoord].mLight = NULL;

    if (!texMtx) {
        mState->mCurr.mTexCoordGens[texCoord].mTexMtx = GX_IDENTITY;
    } else {
        mState->mCurr.mTexCoordGens[texCoord].mTexMtx = GX_TEXMTX0 + texCoord * 3;
        hasMtx = true;
    }

    if (!postMtx) {
        mState->mCurr.mTexCoordGens[texCoord].mPostMtx = GX_PTIDENTITY;
    } else {
        mState->mCurr.mTexCoordGens[texCoord].mPostMtx = GX_PTTEXMTX0 + texCoord * 3;
        hasMtx = true;
    }

    if (hasMtx) {
        if (texMtx) {
            if ((GXTexGenType)type == GX_TG_MTX2x4) {
                GXLoadTexMtxImm(*texMtx, mState->mCurr.mTexCoordGens[texCoord].mTexMtx, GX_MTX2x4);
            } else {
                GXLoadTexMtxImm(*texMtx, mState->mCurr.mTexCoordGens[texCoord].mTexMtx, GX_MTX3x4);
            }
        }

        if (postMtx) {
            GXLoadTexMtxImm(*postMtx, mState->mCurr.mTexCoordGens[texCoord].mPostMtx, GX_MTX3x4);
        }
    }

    mState->mTexGenFlags |= (1 << texCoord);
    mState->_0 |= (1 << 0);
}

void GSrender::loadMatrix(u32 mtxId, GSmtx *mtx, bool loadNrm) {
    switch (mtxId) {
        case GS_POS_MTX_0:
        case GS_POS_MTX_1:
        case GS_POS_MTX_2:
        case GS_POS_MTX_3:
        case GS_POS_MTX_4:
        case GS_POS_MTX_5:
        case GS_POS_MTX_6:
        case GS_POS_MTX_7:
        case GS_POS_MTX_8:
            GXLoadPosMtxImm(*mtx, mtxId * 3);
            if (loadNrm) {
                GXLoadNrmMtxImm(mtx->invXpose(), mtxId * 3);
            }
            break;
        case GS_TEX_MTX_0:
        case GS_TEX_MTX_1:          GXLoadTexMtxImm(*mtx, GX_TEXMTX0 + (mtxId - 2) * 3, GX_MTX3x4); break;
        case GS_PTTEX_MTX_0:
        case GS_PTTEX_MTX_1:
        case GS_PTTEX_MTX_2:
        case GS_PTTEX_MTX_3:
        case GS_PTTEX_MTX_4:
        case GS_PTTEX_MTX_5:
        case GS_PTTEX_MTX_6:
        case GS_PTTEX_MTX_7:
        case GS_PTTEX_MTX_8:
        case GS_PTTEX_MTX_9:
        case GS_PTTEX_MTX_10:
        case GS_PTTEX_MTX_11:       GXLoadTexMtxImm(*mtx, GX_PTTEXMTX0 + (mtxId - 5) * 3, GX_MTX3x4); break;
        case GS_POS_MTX_MODELVIEW:
        case GS_TEX_MTX_IDENTITY:
        case GS_PTTEX_MTX_IDENTITY: return;
    }

    mState->mMatrixFlags |= (1 << mtxId);
}

void GSrender::setTexCoordGen(u8 texCoord, u8 type, u8 src, u32 texMtx, bool normalize, u32 postMtx) {
    u32 gxTexMtx;
    switch (texMtx) {
        case GS_POS_MTX_0:
        case GS_POS_MTX_1:
        case GS_POS_MTX_2:
        case GS_POS_MTX_3:
        case GS_POS_MTX_4:
        case GS_POS_MTX_5:
        case GS_POS_MTX_6:
        case GS_POS_MTX_7:
        case GS_POS_MTX_8:         gxTexMtx = texMtx * 3; break;
        case GS_TEX_MTX_0:
        case GS_TEX_MTX_1:         gxTexMtx = GX_TEXMTX0 + (texMtx - 2) * 3; break;
        case GS_POS_MTX_MODELVIEW: gxTexMtx = GX_PNMTX9; break;
        case GS_TEX_MTX_IDENTITY:  gxTexMtx = GX_IDENTITY; break;
        default:                   gxTexMtx = GX_IDENTITY; break;
    }

    u32 gxPostMtx;
    switch (postMtx) {
        case GS_PTTEX_MTX_0:
        case GS_PTTEX_MTX_1:
        case GS_PTTEX_MTX_2:
        case GS_PTTEX_MTX_3:
        case GS_PTTEX_MTX_4:
        case GS_PTTEX_MTX_5:
        case GS_PTTEX_MTX_6:
        case GS_PTTEX_MTX_7:
        case GS_PTTEX_MTX_8:
        case GS_PTTEX_MTX_9:
        case GS_PTTEX_MTX_10:
        case GS_PTTEX_MTX_11:       gxPostMtx = GX_PTTEXMTX0 + (postMtx - 5) * 3; break;
        case GS_PTTEX_MTX_IDENTITY: gxPostMtx = GX_PTIDENTITY; break;
        default:                    gxPostMtx = GX_PTIDENTITY; break;
    }

    setTexCoordGen(texCoord, type, src, normalize, NULL, gxTexMtx, gxPostMtx);
}

void GSrender::setIndTexMtx(GXIndTexMtxID id, const f32 mtx[2][3], s8 scaleExp) {
    GXSetIndTexMtx(id, mtx, scaleExp);
}

// Clears the screen by drawing over it
void GSrender::fn_8023481C(bool clearColor, bool clearAlpha, bool clearZ) {
    if (!clearColor && !clearAlpha && !clearZ) {
        return;
    }

    bool fogEnable = isFogEnabled();
    if (fogEnable) {
        setFogEnabled(false);
    }
    setEfbUpdate(clearColor, clearAlpha, clearZ);
    fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 10000.f);
    setBlend(GX_LO_NOOP);
    setZCompare(false, GX_LEQUAL);
    setAlphaCompare(false, 0, 0);
    setCullMode(GX_CULL_BACK);
    setClipMode(GX_CLIP_DISABLE);
    fn_802380BC(fn_8023CF1C(0));
    setPrimitiveType(GX_TRIANGLESTRIP);
    fn_8023352C(4);
    GXPosition3f32(0.f, 0.f, 10000.f);
    GXColor4u8(mClearColor.r, mClearColor.g, mClearColor.b, mClearColor.a);
    GXPosition3f32(640.f, 0.f, 10000.f);
    GXColor4u8(mClearColor.r, mClearColor.g, mClearColor.b, mClearColor.a);
    GXPosition3f32(0.f, 480.f, 10000.f);
    GXColor4u8(mClearColor.r, mClearColor.g, mClearColor.b, mClearColor.a);
    GXPosition3f32(640.f, 480.f, 10000.f);
    GXColor4u8(mClearColor.r, mClearColor.g, mClearColor.b, mClearColor.a);
    fn_80233580();
    if (fogEnable) {
        setFogEnabled(fogEnable);
    }
    GSrender::sInstance->fn_802332DC(GSrenderTarget::getActiveCamera());
}

// An orthographic projection that keeps the shape of the image on a widescreen display. This one also shrinks it to
// leave a border.
void GSrender::fn_80234BF8(f32 left, f32 top, f32 right, f32 bottom, f32 near, f32 far) {
    GSrenderState *state = mState;
    GSmtx44 mtx;
    if (get_7a()) {
        f32 offset = 0.5f * ((1.f - 1.334375f / 1.0625f) * (right + left));
        GSmtx44Ortho(&mtx,
                     15.f + top / 1.0625f,
                     15.f + bottom / 1.0625f,
                     1.334375f * (left / 1.0625f) + offset,
                     1.334375f * (right / 1.0625f) + offset,
                     -near,
                     -far);
    } else {
        GSmtx44Ortho(&mtx, top, bottom, left, right, -near, -far);
    }
    setOrtho(state, mtx, near, far);
}

void GSrender::fn_80234DF8(f32 left, f32 top, f32 right, f32 bottom, f32 near, f32 far) {
    GSrenderState *state = mState;
    GSmtx44 mtx;
    if (get_7a()) {
        f32 offset = 0.5f * ((1.f - 1.f / 1.334375f) * (bottom + top));
        GSmtx44Ortho(&mtx, top / 1.334375f + offset, bottom / 1.334375f + offset, left, right, -near, -far);
    } else {
        GSmtx44Ortho(&mtx, top, bottom, left, right, -near, -far);
    }
    setOrtho(state, mtx, near, far);
}

void GSrender::fn_80234FE0(f32 left, f32 top, f32 right, f32 bottom, f32 near, f32 far) {
    GSrenderState *state = mState;
    GSmtx44 mtx;
    GSmtx44Ortho(&mtx, top, bottom, left, right, -near, -far);
    setOrtho(state, mtx, near, far);
}

// Sets the scissor, or resets it to the whole screen
void GSrender::fn_80235178(bool enable, u16 origX, u16 origY, u16 width, u16 height) {
    if (enable) {
        mState->mCurr.mScissor.mOrigX = origX;
        mState->mCurr.mScissor.mOrigY = origY;
        mState->mCurr.mScissor.mWidth = width;
        mState->mCurr.mScissor.mHeight = height;
    } else {
        mState->mCurr.mScissor.mOrigX = 0;
        mState->mCurr.mScissor.mOrigY = 0;
        getRenderDimensions(&mState->mCurr.mScissor.mWidth, &mState->mCurr.mScissor.mHeight);
    }
    mState->_10 |= (1 << 0);
    mState->_0 |= (1 << 1);
}

// Sets the viewport, or resets it to the whole screen
void GSrender::fn_80235204(u32 enable, f32 origX, f32 origY, f32 width, f32 height) {
    if (!enable) {
        GSvec2 size = GSvideo::getInstance()->getRenderSize();
        origY = 0.f;
        origX = 0.f;
        width = size.x;
        height = size.y;
    }
    mState->mCurr.mViewport.mOrigX = origX;
    mState->mCurr.mViewport.mOrigY = origY;
    mState->mCurr.mViewport.mWidth = width;
    mState->mCurr.mViewport.mHeight = height;
    mState->_10 |= (1 << 4);
    mState->_0 |= (1 << 1);
}

// The viewport, after a change to it is applied
f32 *GSrender::fn_802352BC() {
    GSrenderState *state = mState;
    if (_16f9 && (state->_0 & (1 << 1)) && (state->_10 & (1 << 4))) {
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
            mState->_10 &= ~(1 << 4);
        }
    }
    return &_a8.fval;
}
