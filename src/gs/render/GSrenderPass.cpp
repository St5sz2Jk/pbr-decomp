#include "gs/render/GSrenderPass.hpp"

#include "gs/GSrender.hpp"
#include "gs/render/80235A74.hpp"
#include "gs/render/GSrenderTarget.hpp"

#include "common.hpp"

GSrenderPass *GSrenderPass::sHead;
GSrenderPass *GSrenderPass::sTail;
GSrenderPass *GSrenderPass::sActiveRenderPass;

// The copy of the offsets stores the brightness of a pixel, scaled from the 0 to 255 range to 16 to 235.
// These undo that, and halve the result.
static f32 sOffsetMtx[2][3] = {
    {-16.f / 219.f * 0.5f, 255.f / 219.f * 0.5f, 0.f},
    {-16.f / 219.f * 0.5f, 255.f / 219.f * 0.5f, 0.f},
};
static f32 sFlippedOffsetMtx[2][3] = {
    {16.f / 219.f * 0.5f, -255.f / 219.f * 0.5f, 0.f},
    {16.f / 219.f * 0.5f, -255.f / 219.f * 0.5f, 0.f},
};

s8 GSdistortionPass::sScaleExp;
bool GSdistortionPass::sFlipped;

GSrenderPass::GSrenderPass(s32 id, const char *name, u32 arg2) : mId(id), mName(name), _8(arg2), mNext() {
    registerPass(this);
}

GSrenderPass::~GSrenderPass() {
    fn_802365CC(this);
    unregisterPass(this);
}

GSrenderPass *GSrenderPass::findPass(s32 id) {
    GSrenderPass *pass = sHead;
    while (pass) {
        if (pass->mId == id) {
            return pass;
        }
        pass = pass->mNext;
    }
    return NULL;
}

void GSrenderPass::registerPass(GSrenderPass *pass) {
    if (!sHead) {
        sHead = pass;
    }

    if (sTail) {
        sTail->mNext = pass;
    }

    sTail = pass;
}

void GSrenderPass::unregisterPass(GSrenderPass *pass) {
    if (pass == sHead) {
        sHead = pass->mNext;

        if (sTail == pass) {
            sTail = NULL;
        }
    } else {
        GSrenderPass *prev = sHead;
        while (prev) {
            if (prev->mNext == pass) {
                break;
            }
            prev = prev->mNext;
        }

        prev->mNext = pass->mNext;

        if (sTail == pass) {
            sTail = pass->mNext;
        }
    }

    pass->mNext = NULL;
}

// TODO Name
void GSrenderPass::fn_80236C88() {
    sActiveRenderPass = this;
}

// TODO Name
void GSrenderPass::fn_80236C90() {
    sActiveRenderPass = NULL;
}

GSdistortionPass::GSdistortionPass(s32 id, const char *name, u32 arg2)
    : GSrenderPass(id, name, arg2),
      mScreenTexture(),
      mOffsetTexture() {
    mClearColor.r = 0;
    mClearColor.g = 0;
    mClearColor.b = 0;
    mClearColor.a = 0;

    mScreenTexture = fn_8023623C(GS_TF_RGBA8, 0, 0, false, true, false);
    mOffsetTexture = fn_8023623C(GS_TF_IA8, 0, 0, true, true, false);
}

GSdistortionPass::~GSdistortionPass() {
    if (mOffsetTexture) {
        fn_8023645C(mOffsetTexture);
    }
    if (mScreenTexture) {
        fn_8023645C(mScreenTexture);
    }
}

// TODO Name; copies the screen, then clears it for the offsets
void GSdistortionPass::fn_80236C88() {
    GSrenderPass::fn_80236C88();

    if (mScreenTexture && mOffsetTexture) {
        mClearColor = GSrender::sInstance->getClearColor();
        GSrender::sInstance->setClearColor(0, 0, 0, 0);
        GSrender::sInstance->setEfbUpdate(true, true, false);
        GSrender::sInstance->fn_8023F5E8(mScreenTexture, GS_TF_RGBA8, 0, 1);
    }
}

// TODO Name; copies the offsets, then draws the saved screen with them
void GSdistortionPass::fn_80236C90() {
    if (mScreenTexture && mOffsetTexture) {
        BOOL fogEnabled = GSrender::sInstance->isFogEnabled();
        if (fogEnabled) {
            GSrender::sInstance->setFogEnabled(false);
        }

        GSrender::sInstance->pushViewport();
        GSrender::sInstance->pushScissor();
        GSrender::sInstance->fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
        GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);
        GSrender::sInstance->fn_8023F5E8(mOffsetTexture, GS_TF_IA8, 1, 0);
        GSrender::sInstance->setFlag((1 << 1) | (1 << 2));

        GSrender::sInstance->setCullMode(GX_CULL_BACK);
        GSrender::sInstance->setBlend(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE);
        GSrender::sInstance->setEfbUpdate(true, false, false);
        GSrender::sInstance->setZCompare(false, GX_LEQUAL);
        GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
        GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
        GSrender::sInstance->setNumTexGens(1);
        GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
        GSrender::sInstance->setNumChannels(0);
        GSrender::sInstance->setNumTevStages(1);
        GSrender::sInstance->setTevStage(0, GX_TEXCOORD0, GX_TEXMAP0, 0xff);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GSrender::sInstance->setNumIndStages(1);
        GSrender::sInstance->setIndTexOrder(0, GX_TEXCOORD0, GX_TEXMAP1);
        GSrender::sInstance->setIndTexScale(0, GX_ITS_2, GX_ITS_2);
        if (sFlipped) {
            GSrender::sInstance->setIndTexMtx(GX_ITM_0, sFlippedOffsetMtx, sScaleExp);
        } else {
            GSrender::sInstance->setIndTexMtx(GX_ITM_0, sOffsetMtx, sScaleExp);
        }
        GSrender::sInstance->setIndTexStageWarp(0, GX_INDTEXSTAGE0, GX_FALSE, GX_FALSE, GX_ITM_0);
        GSrender::sInstance->setTexture(0, mScreenTexture);
        GSrender::sInstance->setTexture(1, mOffsetTexture);
        GSrender::sInstance->fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
        GSrender::sInstance->setCurrentVertexFormat(fn_8023CF1C(5));
        GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);

        GSrender::sInstance->fn_8023352C(4);
        // vert 1
        GXPosition2f32(0.f, 0.f);
        GXTexCoord2f32(0.f, 0.f);
        // vert 2
        GXPosition2f32(640.f, 0.f);
        GXTexCoord2f32(1.f, 0.f);
        // vert 3
        GXPosition2f32(0.f, 480.f);
        GXTexCoord2f32(0.f, 1.f);
        // vert 4
        GXPosition2f32(640.f, 480.f);
        GXTexCoord2f32(1.f, 1.f);
        GSrender::sInstance->fn_80233580();

        GSrender::sInstance->setNumIndStages(0);
        GSrender::sInstance->setIndTexStageDirect(0);
        if (fogEnabled) {
            GSrender::sInstance->setFogEnabled(true);
        }
        GSrender::sInstance->sync();
        GSrender::sInstance->setClearColor(mClearColor);
        GSrender::sInstance->fn_802332DC(GSrenderTarget::getActiveCamera());
        GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
        GSrender::sInstance->popScissor();
        GSrender::sInstance->popViewport();
    }

    GSrenderPass::fn_80236C90();
}
