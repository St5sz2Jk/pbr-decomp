#include ".unsorted/80259AA4.hpp"

#include "gs/GSrender.hpp"
#include "gs/render/GStexture.hpp"

#include "common.hpp"

extern "C" {
void fn_80234FE0(GSrender *render, f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void fn_8023DF24(GStexture *texture, u16 width, u16 height, void *data, u32 format, u32 arg5, u32 arg6);
}

// textures of the picture that is drawn
static GStexture sTextureY;
static GStexture sTextureU;
static GStexture sTextureV;

// TODO Name: sets the render state that draws YUV textures as RGB, THPGXYuv2RgbSetup of the SDK sample
void fn_80259AA4() {
    GSrender::sInstance->fn_8023481C(true, true, true);
    fn_80234FE0(GSrender::sInstance, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setBlend(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setTevSwapModTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GSrender::sInstance->setTevColorS10(GX_TEVREG0, -90, 0, -114, 135);
    GScolor<u8> kColor0(0, 0, 226, 88);
    GSrender::sInstance->setTevKColor(0, &kColor0);
    GScolor<u8> kColor1(179, 0, 0, 182);
    GSrender::sInstance->setTevKColor(1, &kColor1);
    GScolor<u8> kColor2(255, 0, 255, 128);
    GSrender::sInstance->setTevKColor(2, &kColor2);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->configureTexCoordGen(1, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setNumTexGens(2);
    GSrender::sInstance->setFlag(GS_RENDER_INVALIDATE_TEXTURE_CACHE);
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(5));
    GSrender::sInstance->setNumTevStages(4);

    GSrender::sInstance->setTevSwapMode(0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GSrender::sInstance->setTevKSel(0, GX_TEV_KCSEL_K0, GX_TEV_KASEL_K0_A);
    GSrender::sInstance->setTevStage(0, 1, 1, 0xff);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_C0);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_A0);

    GSrender::sInstance->setTevSwapMode(1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GSrender::sInstance->setTevKSel(1, GX_TEV_KCSEL_K1, GX_TEV_KASEL_K1_A);
    GSrender::sInstance->setTevStage(1, 1, 2, 0xff);
    GSrender::sInstance->setTevColorOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
    GSrender::sInstance->setTevAlphaOp(1, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);

    GSrender::sInstance->setTevSwapMode(2, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GSrender::sInstance->setTevStage(2, 0, 0, 0xff);
    GSrender::sInstance->setTevColorOp(2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ONE, GX_CC_CPREV);
    GSrender::sInstance->setTevAlphaOp(2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(2, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);

    GSrender::sInstance->setTevSwapMode(3, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GSrender::sInstance->setTevKColorSel(3, GX_TEV_KCSEL_K2);
    GSrender::sInstance->setTevStage(3, 0xff, 0xff, 0xff);
    GSrender::sInstance->setTevColorOp(3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(3, GX_CC_APREV, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaOp(3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
}

// TODO Name: draws a picture over the whole screen, THPGXYuv2RgbDraw of the SDK sample
void fn_8025A434(void *texY, void *texU, void *texV, u16 width, u16 height, u8 widescreen) {
    f32 left = 0.0f;
    f32 top = 0.0f;
    f32 right = 640.0f;
    f32 bottom = 480.0f;
    if (widescreen != GSrender::sInstance->get_7a()) {
        if (widescreen) {
            // cut off the sides
            left = -53.5f;
            right = 693.5f;
            top = 30.070267f;
            bottom = 449.92975f;
        } else {
            left = 80.18736f;
            right = 559.8126f;
        }
    }

    fn_8023DF24(&sTextureY, width, height, texY, GS_TF_I8, 0, 0);
    fn_8023E3C8(&sTextureY, GX_NEAR_MIP_NEAR, GX_NEAR_MIP_NEAR, (1 << 1));
    GSrender::sInstance->setTexture(0, &sTextureY);
    fn_8023DF24(&sTextureU, width >> 1, height >> 1, texU, GS_TF_I8, 0, 0);
    fn_8023E3C8(&sTextureU, GX_NEAR_MIP_NEAR, GX_NEAR_MIP_NEAR, (1 << 1));
    GSrender::sInstance->setTexture(1, &sTextureU);
    fn_8023DF24(&sTextureV, width >> 1, height >> 1, texV, GS_TF_I8, 0, 0);
    fn_8023E3C8(&sTextureV, GX_NEAR_MIP_NEAR, GX_NEAR_MIP_NEAR, (1 << 1));
    GSrender::sInstance->setTexture(2, &sTextureV);

    GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left, top);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(right, top);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(left, bottom);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2f32(right, bottom);
    GXTexCoord2f32(1.0f, 1.0f);
    GSrender::sInstance->fn_80233580();
}
