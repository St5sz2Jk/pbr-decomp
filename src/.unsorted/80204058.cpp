#include ".unsorted/80204058.hpp"

#include ".unsorted/80205954.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSvideo.hpp"
#include "gs/render/GSmodelViewStack.hpp"
#include "gs/render/GSrenderPass.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GScamera.hpp"
#include "gs/scene/GSmaterial.hpp"
#include "gs/scene/GSparticle.hpp"

#include <revolution.h>
#include <revolution/mtx.h>

#include "common.hpp"

#define FRAME_TIME_COUNT 5

extern GSvertexFormat lbl_804922DC;
extern GSvertexFormat lbl_804926BC;
extern GSvertexFormat lbl_80492A9C;
extern GSvertexFormat lbl_80492E7C;
extern GSvec lbl_8049362C; // zero

extern GSmeshRenderSettings *sLastMeshRenderSettings;
extern GSmaterialData *lbl_8063F3AC;
extern u8 lbl_8063F3B0;

// TODO Names
GSmtx lbl_804921F0;
GSquat lbl_80492220;
GSvec lbl_80492230;
GSvec lbl_8049223C;
GSvec lbl_80492248;
GSvec lbl_80492254;
f32 lbl_80492260[FRAME_TIME_COUNT]; // the times of the last frames

_UnkParticleStruct_1 *lbl_8063F488;
f32 lbl_8063F48C;
bool lbl_8063F490;
Unk802054E0Callback lbl_8063F494;
s32 lbl_8063F498;
bool lbl_8063F49C;
bool lbl_8063F49D;
// The settings of the last call of fn_80204814
bool lbl_8063F49E;
bool lbl_8063F49F;
bool lbl_8063F4A0;

void fn_80204058() {
    lbl_804926BC.fn_8023C8B4();
    lbl_804926BC.fn_8023CAD8(GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    lbl_804926BC.fn_8023CAD8(GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    lbl_804926BC.fn_8023CAD8(GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    lbl_804926BC.fn_8023CAD8(GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
    lbl_804926BC.fn_8023CAD8(GX_VA_TEX0, GX_TEX_ST, GX_S16, 10);

    lbl_804922DC.fn_8023C8B4();
    lbl_804922DC.fn_8023CAD8(GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    lbl_804922DC.fn_8023CAD8(GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    lbl_804922DC.fn_8023CAD8(GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    lbl_804922DC.fn_8023CAD8(GX_VA_TEX0, GX_TEX_ST, GX_S16, 10);

    lbl_80492E7C.fn_8023C8B4();
    lbl_80492E7C.fn_8023CAD8(GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    lbl_80492E7C.fn_8023CAD8(GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    lbl_80492E7C.fn_8023CAD8(GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
    lbl_80492E7C.fn_8023CAD8(GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    lbl_80492A9C.fn_8023C8B4();
    lbl_80492A9C.fn_8023CAD8(GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    lbl_80492A9C.fn_8023CAD8(GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    lbl_80492A9C.fn_8023CAD8(GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);

    f32 frameTime = 1.0f / GSvideo::getInstance()->getRefreshRate();
    for (s32 i = 0; i < FRAME_TIME_COUNT; i++) {
        lbl_80492260[i] = frameTime;
    }
}

void fn_80204270() {
    _UnkParticleStruct_1 *effect = lbl_8063F488;
    while (effect != NULL) {
        _UnkParticleStruct_1 *next = effect->mNext;
        fn_80207018(effect);
        effect = next;
    }

    lbl_804926BC.fn_8023CA6C();
    lbl_804922DC.fn_8023CA6C();
    lbl_80492E7C.fn_8023CA6C();
    lbl_80492A9C.fn_8023CA6C();
}

// Updates the effects with the average time of the last frames.
void fn_802042E0(f32 deltaTime) {
    if (deltaTime > EPSILON) {
        f32 sum = 0.0f;
        for (s32 i = FRAME_TIME_COUNT - 1; i >= 0; i--) {
            lbl_80492260[i] = i != 0 ? lbl_80492260[i - 1] : deltaTime;
            sum += lbl_80492260[i];
        }
        deltaTime = sum / FRAME_TIME_COUNT;
    }

    for (_UnkParticleStruct_1 *effect = lbl_8063F488; effect != NULL; effect = effect->mNext) {
        fn_8020731C(effect, deltaTime);
    }
}

// Takes the view from a camera.
void fn_802043B0(GScamera *camera) {
    GSrender::sInstance->fn_802332DC(camera);
    lbl_804921F0 = camera->_1d4;
    QUATMtx(&lbl_80492220, camera->_204);
    lbl_80492230 = camera->_1ac;
    GSvec direction = camera->_1c4 - lbl_80492230;
    direction.normalize();
    lbl_8049223C = direction;
    lbl_80492248 = camera->getUp();
    lbl_80492254 = lbl_8049223C.cross(lbl_80492248);
    lbl_8063F48C = camera->_17c;
    lbl_8063F490 = false;
}

// Sets a view for effects that are drawn on the screen.
void fn_802044C4() {
    const f32 *viewport = GSrender::sInstance->fn_802352BC();
    f32 width = GSrender::sInstance->mRenderMode.fbWidth;
    f32 height = GSrender::sInstance->mRenderMode.efbHeight;
    f32 aspect = (viewport[2] * height) / (viewport[3] * width);
    GSrender::sInstance->fn_80234DF8(-80.0f * aspect, 60.0f, 80.0f * aspect, -60.0f, -0.0f, -100000.0f);

    lbl_80492230.set(0.0f, 0.0f, 50000.0f);
    lbl_80492248 = GSmath::sYAxis;
    lbl_8049223C = -GSmath::sZAxis;
    lbl_80492254 = lbl_8049223C.cross(lbl_80492248);
    lbl_8063F48C = 0.0f;
    lbl_804921F0.lookAt(lbl_80492230, lbl_80492248, lbl_8049362C);

    GSmtx inverse;
    GSmtx normal;
    inverse = lbl_804921F0.inverse();
    normal = inverse.transpose();
    QUATMtx(&lbl_80492220, inverse);
    GSmodelViewStack *stack = GSrender::sInstance->getModelViewStack();
    stack->setMatrices(lbl_804921F0, inverse, normal);
    stack->top()->mFlags &= ~(1 << 3);
    lbl_8063F490 = true;
}

// Draws the effects that belong to the current render pass.
void fn_802046E0(GScamera *camera) {
    _UnkParticleStruct_1 *effect = lbl_8063F488;
    if (effect == NULL) {
        return;
    }

    bool fogEnabled = GSrender::sInstance->isFogEnabled();
    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(false);
    }

    fn_802043B0(camera);
    lbl_8063F49D = false;
    GSrenderPass *pass = GSrenderPass::getActiveRenderPass();
    lbl_8063F498 = pass != NULL ? pass->get_0() : 0;
    fn_80205278(1);

    for (; effect != NULL; effect = effect->mNext) {
        fn_8020752C(camera, effect);
    }

    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(true);
    }
}

void fn_80204814(BOOL force, bool twoColors, bool transition, bool lit) {
    if (!force && lbl_8063F49E == twoColors && lbl_8063F49F == transition && lbl_8063F4A0 == lit) {
        return;
    }

    GSrenderLight **lights = NULL;
    u8 lightCount = 0;
    if (lit) {
        lights = GShierarchyModule::get_804920B0(&lightCount);
        if (lightCount != 0) {
            GSrender::sInstance->setLights(lights, lightCount);
        } else {
            lights = NULL;
        }
    }

    lbl_8063F49E = twoColors;
    lbl_8063F49F = transition;
    lbl_8063F4A0 = lit;

    GSrender::sInstance->setNumTexGens(1);
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->setIndTexStageDirect(0);
    GSrender::sInstance->setNumChannels(1);
    GSrender::sInstance->setChannelColors(0, GScolor<u8>(0), GScolor<u8>(0));
    GSrender::sInstance->configureColorChannel(0,
                                               1,
                                               GX_SRC_REG,
                                               GX_SRC_VTX,
                                               lightCount,
                                               lights,
                                               GX_AF_NONE,
                                               GX_DF_CLAMP);
    GSrender::sInstance->configureColorChannel(0, 2, GX_SRC_REG, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);

    if (transition) {
        GSrender::sInstance->setNumTevStages(3);
        GSrender::sInstance->setTevSwapMode(0, 0, 0);
        GSrender::sInstance->setTevKSel(0, GX_KCOLOR0);
        GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_KONST, GX_CC_ZERO);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_KONST, GX_CA_ZERO);

        GSrender::sInstance->setTevSwapMode(1, 0, 0);
        GSrender::sInstance->setTevKSel(1, GX_KCOLOR0);
        GSrender::sInstance->setTevStage(1, 0, 1, 0xff);
        GSrender::sInstance->setTevColorOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
        GSrender::sInstance->setTevAlphaOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
        GSrender::sInstance->setTevColorIn(1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
        GSrender::sInstance->setTevAlphaIn(1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);

        GSrender::sInstance->setTevSwapMode(2, 0, 0);
        GSrender::sInstance->setTevStage(2, 0xff, 0xff, 0);
        GSrender::sInstance->setTevColorOp(2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(2, GX_CC_ZERO, GX_CC_RASC, GX_CC_C0, GX_CC_ZERO);
        GSrender::sInstance->setTevAlphaIn(2, GX_CA_ZERO, GX_CA_RASA, GX_CA_A0, GX_CA_ZERO);

        if (twoColors) {
            GSrender::sInstance->setNumChannels(2);
            GSrender::sInstance->setChannelColors(1, GScolor<u8>(0), GScolor<u8>(0));
            GSrender::sInstance->configureColorChannel(1,
                                                       1,
                                                       GX_SRC_REG,
                                                       GX_SRC_VTX,
                                                       lightCount,
                                                       lights,
                                                       GX_AF_NONE,
                                                       GX_DF_CLAMP);
            GSrender::sInstance->configureColorChannel(1, 2, GX_SRC_REG, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);
            GSrender::sInstance->setNumTevStages(4);
            GSrender::sInstance->setTevSwapMode(3, 0, 0);
            GSrender::sInstance->setTevStage(3, 0xff, 0xff, 1);
            GSrender::sInstance->setTevColorOp(3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GSrender::sInstance->setTevAlphaOp(3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GSrender::sInstance->setTevColorIn(3, GX_CC_RASC, GX_CC_ZERO, GX_CC_C0, GX_CC_CPREV);
            GSrender::sInstance->setTevAlphaIn(3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        }
    } else if (twoColors) {
        GSrender::sInstance->setNumChannels(2);
        GSrender::sInstance->setChannelColors(1, GScolor<u8>(0), GScolor<u8>(0));
        GSrender::sInstance->configureColorChannel(1,
                                                   1,
                                                   GX_SRC_REG,
                                                   GX_SRC_VTX,
                                                   lightCount,
                                                   lights,
                                                   GX_AF_NONE,
                                                   GX_DF_CLAMP);
        GSrender::sInstance->configureColorChannel(1, 2, GX_SRC_REG, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);
        GSrender::sInstance->setNumTevStages(2);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GSrender::sInstance->setTevSwapMode(0, 0, 0);
        GSrender::sInstance->setTevStage(0, 0, 0, 0);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);

        GSrender::sInstance->setTevSwapMode(1, 0, 0);
        GSrender::sInstance->setTevStage(1, 0, 0, 1);
        GSrender::sInstance->setTevColorOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(1, GX_CC_RASC, GX_CC_ZERO, GX_CC_TEXC, GX_CC_CPREV);
        GSrender::sInstance->setTevAlphaIn(1, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    } else {
        GSrender::sInstance->setNumTevStages(1);
        GSrender::sInstance->setTevSwapMode(0, 0, 0);
        GSrender::sInstance->setTevStage(0, 0, 0, 0);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    }
}

void fn_80204FB8(u32 blendMode) {
    switch (blendMode) {
        case 1:  GSrender::sInstance->setBlend(GX_BM_SUBTRACT, GX_BL_SRCALPHA, GX_BL_ONE); break;
        case 2:  GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA); break;
        case 3:  GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO); break;
        case 4:  GSrender::sInstance->setBlend(GX_LO_INVAND); break;
        case 5:  GSrender::sInstance->setBlend(GX_LO_OR); break;
        case 6:  GSrender::sInstance->setBlend(GX_LO_AND); break;
        case 7:  GSrender::sInstance->setBlend(GX_LO_XOR); break;
        case 0:
        default: GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE); break;
    }
}

// TODO Prepares the renderer for the effects; the type of arg0 is a guess
void fn_80205278(u32 arg0) {
    sLastMeshRenderSettings = NULL;
    lbl_8063F3AC = NULL;
    lbl_8063F3B0 = 0;
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setZCompare(true, GX_LESS);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setDstAlpha(false, 255);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    fn_80204814(arg0, false, false, false);
    lbl_8063F49C = false;
}

void fn_80205420(u8 slot,
                 GStexture *texture,
                 GXTexWrapMode wrapS,
                 GXTexWrapMode wrapT,
                 GXTexFilter minFilter,
                 GXTexFilter magFilter) {
    fn_8023E36C(texture, wrapS, wrapT);
    fn_8023E3C8(texture, minFilter, magFilter, 0);
    GSrender::sInstance->setTexture(slot, texture);
}

// TODO Sets the function called when a particle hits a volume.
void fn_802054E0(Unk802054E0Callback callback) {
    lbl_8063F494 = callback;
}
