#include ".unsorted/801FB42C.hpp"

#include ".unsorted/8024052C.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSvideo.hpp"
#include "gs/render/80235A74.hpp"
#include "gs/render/8023B9F4.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"

#include <cstring>

#include "common.hpp"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

extern GSvec2 lbl_8063F5B8;

GSfilterModule *GSfilterModule::sInstance;

GSfilterModule::GSfilterModule(u32 count) : GSrenderModule("filter"), _10(), _14() {
    _3ec = NULL;
    _3f0 = NULL;
    _40c = 0;
    _40d = 0;
    _40e = 0;
    _40f = 0;
    _410 = 0;
    _411 = 255;
    _412 = 0;
    _413 = 255;
    _414 = NULL;
    _418 = NULL;
    sInstance = this;

    u32 size = count * (sizeof(Unk801FB80C) + sizeof(GXColor));
    u8 *buffer = (u8 *)GSmem::alloc(size);
    if (buffer) {
        memset(buffer, 0, size);
        _40c = count;
        _3ec = (Unk801FB80C *)buffer;
        buffer += _40c * sizeof(Unk801FB80C);
        _3f0 = (GXColor *)buffer;

        _3f4[0][0] = 0;
        _3f4[0][1] = 0;
        _3f4[1][0] = SCREEN_WIDTH;
        _3f4[1][1] = 0;
        _3f4[2][0] = SCREEN_WIDTH;
        _3f4[2][1] = SCREEN_HEIGHT;
        _3f4[3][0] = 0;
        _3f4[3][1] = SCREEN_HEIGHT;
        _404[0][0] = 0;
        _404[0][1] = 0;
        _404[1][0] = 1;
        _404[1][1] = 0;
        _404[2][0] = 1;
        _404[2][1] = 1;
        _404[3][0] = 0;
        _404[3][1] = 1;
        fn_801FB83C();

        Unk801FB80C *entry = _3ec;
        for (u32 i = 0; i < count; i++, entry++) {
            entry->_0 = i;
        }
    }

    _418 = fn_8023623C(GS_TF_RGBA8, 0, 0, false, false, false);
    _414 = fn_8023623C(GS_CTF_Z16, 0, 0, false, true, false);
    _41c = fn_8023623C(GS_TF_IA8, 0, 0, false, true, true);
    _420 = fn_8023623C(GS_TF_RGBA8, 0, 0, false, true, false);

    _450 = 0.1f;
    _454 = false;
    _42c = 1.f;
    _424.x = 0.f;
    _424.y = 0.f;
    _430 = 0;
    _431 = 25;
    _434 = 0;
    _440 = 1.f;
    _444 = 1.f;
    _438.x = 0.f;
    _438.y = 0.f;
    _448 = 30;
    _44c = 0;

    _458._f = false;
    _458._e = false;
    _458._10 = false;
    _458._12 = true;
    _458._c = 0;
    _458._14 = 0.f;
    _458._18 = 0.f;
    _458._1c = 0.f;
    _458._20 = 0.f;
    _458._24 = 0.f;
    _458._28 = 0.f;
    _458._2c = false;
    _458._2d = false;
    _458._30 = 0.f;
    _458._34 = 0.f;
    _458._38 = 0.f;
    _458._2e = false;
    _458._2f = false;
    _458._3c.r = 0;
    _458._3c.g = 0;
    _458._3c.b = 0;
    _458._3c.a = 0;
    _458._40 = NULL;
    _458._48 = NULL;
    _458._44 = 0;
}

GSfilterModule::~GSfilterModule() {
    if (_420) {
        fn_8023645C(_420);
    }
    if (_41c) {
        fn_8023645C(_41c);
    }
    if (_414) {
        fn_8023645C(_414);
    }
    if (_418) {
        fn_8023645C(_418);
    }
    if (_3ec) {
        GSmem::free(_3ec);
    }
    _18.fn_8023CA6C();
    sInstance = NULL;
}

// Returns the first entry that is not in use, or NULL.
Unk801FB80C *GSfilterModule::fn_801FB80C() {
    Unk801FB80C *entry = _3ec;
    for (u32 i = 0; i < _40c; i++, entry++) {
        if (!entry->_1) {
            return entry;
        }
    }
    return NULL;
}

// Sets up the vertex format for the corners of the screen.
void GSfilterModule::fn_801FB83C() {
    _18.fn_8023C908();
    _18.fn_8023CAD8(GX_VA_POS, GX_POS_XY, GX_U16, 0);
    _18.fn_8023CAD8(GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    _18.fn_8023CAD8(GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    _18.fn_8023CC30(GX_VA_POS, GX_INDEX8, _3f4, sizeof(_3f4[0]), sizeof(_3f4));
    _18.fn_8023CC30(GX_VA_TEX0, GX_INDEX8, _404, sizeof(_404[0]), sizeof(_404));
}

// Draws a quad over the screen.
void GSfilterModule::fn_801FB8EC() {
    GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(0.f, 480.f);
    GXTexCoord2f32(0.f, 1.f);
    GXPosition2f32(0.f, 0.f);
    GXTexCoord2f32(0.f, 0.f);
    GXPosition2f32(640.f, 480.f);
    GXTexCoord2f32(1.f, 1.f);
    GXPosition2f32(640.f, 0.f);
    GXTexCoord2f32(1.f, 0.f);
    GSrender::sInstance->fn_80233580();
}

// Draws the last frame over the screen.
void GSfilterModule::fn_801FB9AC() {
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->setNumTexGens(1);
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->setTevKSel(0, GX_TEV_KCSEL_K0, GX_TEV_KASEL_K0_A);
    GSrender::sInstance->setNumTevStages(1);
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(5));
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setTexture(0, _418);
    GSrender::sInstance->setIndTexStageDirect(0);
    GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
    GSrender::sInstance->setTevSwapMode(0, 0, 0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);

    GScolor<u8> color(255, 255, 255, f32tou8(0.5f + 255.f * _450));
    GSrender::sInstance->setTevKColor(0, &color);
    fn_801FB8EC();
}

// TODO Name; writes a corner of the screen, with its own texture coordinates for the depth
static inline void drawCorner(u16 x, u16 y, u8 alpha, bool depth, f32 u, f32 v) {
    GXPosition2u16(x, y);
    GXColor4u8(255, 255, 255, alpha);
    if (depth) {
        GXTexCoord2f32(u, v);
    }
}

// TODO: some registers or the order of some instructions differ.
// Draws the screen blurred along the lines from a center.
void GSfilterModule::fn_801FBEEC(const GSvec2 *center, u8 size, f32 strength, bool depth) {
    const f32 weights[2] = {0.352064f, 0.241971f};
    f32 step = 0.1f * u8tof32(size);
    GSvec2 inner = lbl_8063F5B8;
    GSvec2 outer = lbl_8063F5B8;
    GSvec2 middle;
    middle.x = 0.5f + 0.5f * center->x;
    middle.y = 0.5f - 0.5f * center->y;
    GSvec2 coord;
    GSrender::sInstance->fn_8023352C(8);
    for (int i = 0; i < 2; i++) {
        u8 alpha = f32tou8(0.5f + 255.f * (strength * weights[i]));
        f32 dx = (1.f / 640.f) * step;
        f32 dy = (1.f / 480.f) * step;
        inner.x -= dx;
        inner.y -= dy;
        outer.x += dx;
        outer.y += dy;
        drawCorner(0, 0, alpha, depth, 0.f, 0.f);
        coord.x = 0.f - middle.x;
        coord.y = 0.f - middle.y;
        coord.x *= inner.x;
        coord.y *= inner.y;
        coord += middle;
        GXTexCoord2f32(coord.x, coord.y);
        coord.x = 0.f - middle.x;
        coord.y = 0.f - middle.y;
        coord.x *= outer.x;
        coord.y *= outer.y;
        coord += middle;
        GXTexCoord2f32(coord.x, coord.y);
        drawCorner(640, 0, alpha, depth, 1.f, 0.f);
        coord.x = 1.f - middle.x;
        coord.y = 0.f - middle.y;
        coord.x *= inner.x;
        coord.y *= inner.y;
        coord += middle;
        GXTexCoord2f32(coord.x, coord.y);
        coord.x = 1.f - middle.x;
        coord.y = 0.f - middle.y;
        coord.x *= outer.x;
        coord.y *= outer.y;
        coord += middle;
        GXTexCoord2f32(coord.x, coord.y);
        drawCorner(640, 480, alpha, depth, 1.f, 1.f);
        coord.x = 1.f - middle.x;
        coord.y = 1.f - middle.y;
        coord.x *= inner.x;
        coord.y *= inner.y;
        coord += middle;
        GXTexCoord2f32(coord.x, coord.y);
        coord.x = 1.f - middle.x;
        coord.y = 1.f - middle.y;
        coord.x *= outer.x;
        coord.y *= outer.y;
        coord += middle;
        GXTexCoord2f32(coord.x, coord.y);
        drawCorner(0, 480, alpha, depth, 0.f, 1.f);
        coord.x = 0.f - middle.x;
        coord.y = 1.f - middle.y;
        coord.x *= inner.x;
        coord.y *= inner.y;
        coord += middle;
        GXTexCoord2f32(coord.x, coord.y);
        coord.x = 0.f - middle.x;
        coord.y = 1.f - middle.y;
        coord.x *= outer.x;
        coord.y *= outer.y;
        coord += middle;
        GXTexCoord2f32(coord.x, coord.y);
    }
    GSrender::sInstance->fn_80233580();
}

// Draws the screen blurred in all directions.
void GSfilterModule::fn_801FC264(u8 size, f32 strength, bool depth) {
    f32 weight = 0.241971f;
    f32 step = 0.1f * u8tof32(size);
    f32 x = (1.f / 640.f) * step;
    f32 y = (1.f / 480.f) * step;

    GSrender::sInstance->fn_8023352C(16);
    u8 alpha = f32tou8(0.5f + 255.f * (strength * weight));
    drawCorner(0, 0, alpha, depth, 0.f, 0.f);
    GXTexCoord2f32(-x, 0.f);
    GXTexCoord2f32(0.f, -y);
    drawCorner(640, 0, alpha, depth, 1.f, 0.f);
    GXTexCoord2f32(1.f - x, 0.f);
    GXTexCoord2f32(1.f, -y);
    drawCorner(640, 480, alpha, depth, 1.f, 1.f);
    GXTexCoord2f32(1.f - x, 1.f);
    GXTexCoord2f32(1.f, 1.f - y);
    drawCorner(0, 480, alpha, depth, 0.f, 1.f);
    GXTexCoord2f32(-x, 1.f);
    GXTexCoord2f32(0.f, 1.f - y);
    drawCorner(0, 0, alpha, depth, 0.f, 0.f);
    GXTexCoord2f32(x, 0.f);
    GXTexCoord2f32(0.f, y);
    drawCorner(640, 0, alpha, depth, 1.f, 0.f);
    GXTexCoord2f32(1.f + x, 0.f);
    GXTexCoord2f32(1.f, y);
    drawCorner(640, 480, alpha, depth, 1.f, 1.f);
    GXTexCoord2f32(1.f + x, 1.f);
    GXTexCoord2f32(1.f, 1.f + y);
    drawCorner(0, 480, alpha, depth, 0.f, 1.f);
    GXTexCoord2f32(x, 1.f);
    GXTexCoord2f32(0.f, 1.f + y);

    alpha = f32tou8(0.5f + 255.f * (weight * (strength * weight)));
    drawCorner(0, 0, alpha, depth, 0.f, 0.f);
    GXTexCoord2f32(-x, -y);
    GXTexCoord2f32(-x, y);
    drawCorner(640, 0, alpha, depth, 1.f, 0.f);
    GXTexCoord2f32(1.f - x, -y);
    GXTexCoord2f32(1.f - x, y);
    drawCorner(640, 480, alpha, depth, 1.f, 1.f);
    GXTexCoord2f32(1.f - x, 1.f - y);
    GXTexCoord2f32(1.f - x, 1.f + y);
    drawCorner(0, 480, alpha, depth, 0.f, 1.f);
    GXTexCoord2f32(-x, 1.f - y);
    GXTexCoord2f32(-x, 1.f + y);
    drawCorner(0, 0, alpha, depth, 0.f, 0.f);
    GXTexCoord2f32(x, -y);
    GXTexCoord2f32(x, y);
    drawCorner(640, 0, alpha, depth, 1.f, 0.f);
    GXTexCoord2f32(1.f + x, -y);
    GXTexCoord2f32(1.f + x, y);
    drawCorner(640, 480, alpha, depth, 1.f, 1.f);
    GXTexCoord2f32(1.f + x, 1.f - y);
    GXTexCoord2f32(1.f + x, 1.f + y);
    drawCorner(0, 480, alpha, depth, 0.f, 1.f);
    GXTexCoord2f32(x, 1.f - y);
    GXTexCoord2f32(x, 1.f + y);
    GSrender::sInstance->fn_80233580();
}

// Draws the glow, or a motion blur.
void GSfilterModule::fn_801FC920() {
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, _430 ? GX_BL_INVSRCALPHA : GX_BL_ONE);
    GSrender::sInstance->setTexture(0, _418);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->setDrawVertexFormat(
        fn_8023CF30(GX_POS_XY, GX_U16, false, GX_NRM_XYZ, 1, GX_RGBA8, 2, GX_TEX_ST, GX_F32));
    GSrender::sInstance->setNumChannels(1);
    GSrender::sInstance->configureColorChannel(0, 3, GX_SRC_VTX, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);
    GSrender::sInstance->setNumTexGens(2);
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->configureTexCoordGen(1, GX_TG_MTX2x4, GX_TG_TEX1, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setNumTevStages(2);
    GSrender::sInstance->setTevStage(0, 0, 0, 0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GSrender::sInstance->setTevStage(1, 1, 0, 0xff);
    GSrender::sInstance->setTevColorOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(1, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GSrender::sInstance->setTevAlphaIn(1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);

    if (_434 == 1) {
        fn_801FBEEC(&_424, _431, _42c, false);
    } else {
        fn_801FC264(_431, _42c, false);
    }
}

// TODO: some registers or the order of some instructions differ.
// Draws the depth of field: a blur where the depth is behind a limit.
void GSfilterModule::fn_801FCEE4() {
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->setTexture(0, _414);
    GSrender::sInstance->setTexture(1, _418);
    GSrender::sInstance->setDrawVertexFormat(
        fn_8023CF30(GX_POS_XY, GX_U16, false, GX_NRM_XYZ, 1, GX_RGBA8, 3, GX_TEX_ST, GX_F32));
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->setNumChannels(1);
    GSrender::sInstance->configureColorChannel(0, 3, GX_SRC_VTX, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);
    GSrender::sInstance->setNumTexGens(3);
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->configureTexCoordGen(1, GX_TG_MTX2x4, GX_TG_TEX1, NULL, GX_FALSE, NULL);
    GSrender::sInstance->configureTexCoordGen(2, GX_TG_MTX2x4, GX_TG_TEX2, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setNumTevStages(4);

    u8 limit;
    if (_444 >= 1.f) {
        limit = 0;
    } else {
        u32 depth = (u32)(16777215.f * _444);
        if (depth < 0xff0000) {
            depth = 0xff0000;
        }
        limit = depth >> 8;
    }
    GScolor<u8> limitColor(limit, limit, limit, limit);
    GSrender::sInstance->setTevKColor(0, &limitColor);
    GScolor<u8> maxColor(254, 254, 254, 254);
    GSrender::sInstance->setTevKColor(1, &maxColor);

    GSrender::sInstance->setTevSwapModTable(GX_TEV_SWAP2, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
    GSrender::sInstance->setTevSwapModTable(GX_TEV_SWAP3, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_RED);
    GSrender::sInstance->setIndTexStageDirect(0);
    GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
    GSrender::sInstance->setTevSwapMode(0, 2, 2);
    GSrender::sInstance->setTevKSel(0, GX_TEV_KCSEL_K0, GX_TEV_KASEL_K0_A);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GSrender::sInstance->setIndTexStageDirect(1);
    GSrender::sInstance->setTevStage(1, 0, 0, 0xff);
    GSrender::sInstance->setTevSwapMode(1, 3, 3);
    GSrender::sInstance->setTevKSel(1, GX_TEV_KCSEL_K1, GX_TEV_KASEL_K1_A);
    GSrender::sInstance->setTevColorOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaOp(1, GX_TEV_COMP_A8_GT, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(1, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV, GX_CA_ZERO);
    GSrender::sInstance->setTevStage(2, 1, 1, 0);
    GSrender::sInstance->setTevColorOp(2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(2, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GSrender::sInstance->setTevAlphaOp(2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(2, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
    GSrender::sInstance->setTevStage(3, 2, 1, 0xff);
    GSrender::sInstance->setTevColorOp(3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(3, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GSrender::sInstance->setTevAlphaOp(3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);

    if (_44c == 1) {
        fn_801FBEEC(&_438, _448, _440, true);
    } else {
        fn_801FC264(_448, _440, true);
    }
}

// TODO: some registers or the order of some instructions differ.
// Draws the entries that are in use.
void GSfilterModule::fn_801FDA58(bool first) {
    u32 i;
    u32 texturedCount;
    Unk801FB80C *entry;
    u32 count;
    u32 plainCount;
    GXColor *color;
    entry = _3ec;
    count = 0;
    texturedCount = 0;
    plainCount = 0;
    for (i = 0; i < _40c; i++, entry++) {
        if (entry->_1 && entry->_3 == first) {
            if (entry->_4) {
                texturedCount++;
            }
            if (!entry->_4) {
                plainCount++;
            }
            count++;
        }
    }
    if (count == 0) {
        return;
    }

    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setEfbUpdate(true, true, false);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setNumTevStages(1);
    GSrender::sInstance->setNumChannels(1);
    GSrender::sInstance->configureColorChannel(0, 3, GX_SRC_VTX, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);
    GSrender::sInstance->setDrawVertexFormat(&_18);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);

    if (plainCount) {
        GSrender::sInstance->setNumTexGens(0);
        GSrender::sInstance->setTevSwapMode(0, 0, 0);
        GSrender::sInstance->setTevStage(0, 0xff, 0xff, 0);
        GSrender::sInstance->configureTevStage(0, GS_TEV_MODE_PASSCLR);
        GSrender::sInstance->fn_8023352C(plainCount * 4);

        entry = _3ec;
        color = _3f0;
        for (i = 0; i < _40c; i++, entry++, color++) {
            if (entry->_1 && entry->_3 == first && !entry->_4) {
                GXPosition1x8(0);
                GXColor1u32(*(u32 *)color);
                GXTexCoord1x8(0);
                GXPosition1x8(1);
                GXColor1u32(*(u32 *)color);
                GXTexCoord1x8(1);
                GXPosition1x8(2);
                GXColor1u32(*(u32 *)color);
                GXTexCoord1x8(2);
                GXPosition1x8(3);
                GXColor1u32(*(u32 *)color);
                GXTexCoord1x8(3);
            }
        }
        GSrender::sInstance->fn_80233580();
    }

    if (texturedCount) {
        GSrender::sInstance->setNumTexGens(1);
        GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
        GSrender::sInstance->setTevStage(0, 0, 0, 0);
        GSrender::sInstance->setTevSwapMode(0, 0, 0);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);

        entry = _3ec;
        color = _3f0;
        for (i = 0; i < _40c; i++, entry++, color++) {
            if (entry->_1 && entry->_3 == first && entry->_4) {
                if (entry->_2) {
                    GSrender::sInstance->setTevColorIn(0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_RASC, GX_CC_ZERO);
                } else {
                    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
                }
                GSrender::sInstance->setTexture(0, entry->_4);
                GSrender::sInstance->fn_8023352C(4);
                GXPosition1x8(0);
                GXColor1u32(*(u32 *)color);
                GXTexCoord1x8(0);
                GXPosition1x8(1);
                GXColor1u32(*(u32 *)color);
                GXTexCoord1x8(1);
                GXPosition1x8(2);
                GXColor1u32(*(u32 *)color);
                GXTexCoord1x8(2);
                GXPosition1x8(3);
                GXColor1u32(*(u32 *)color);
                GXTexCoord1x8(3);
                GSrender::sInstance->fn_80233580();
            }
        }
    }
}

// Copies the screen and draws the effects that need the copy.
void GSfilterModule::fn_801FE14C() {
    if (_418) {
        if (_40e && _454) {
            fn_801FB9AC();
        }
        _454 = false;

        bool depth = false;
        u8 glow = _40d;
        if (_414 && _40f) {
            GSsplitTarget *target = static_cast<GSsplitTarget *>(GSrenderTarget::findTarget(2));
            if (target) {
                depth = target->mMode == 0;
            }
        }

        if (glow || depth) {
            if (depth) {
                GSrender::sInstance->fn_8023F5E8(_414, GS_CTF_Z16, 0, 0);
            }
            GSrender::sInstance->fn_8023F5E8(_418, GS_TF_RGBA8, 0, 0);
            _454 = true;
            GSrender::sInstance->invalidateAfterCopy();
            if (glow) {
                fn_801FC920();
            }
            if (depth) {
                fn_801FCEE4();
            }
        } else if (_40e) {
            GSrender::sInstance->fn_8023F5E8(_418, GS_TF_RGBA8, 0, 0);
            _454 = true;
            GSrender::sInstance->invalidateAfterCopy();
        }
    } else {
        _454 = false;
    }
}

// TODO: some registers or the order of some instructions differ.
// Copies the screen into two textures and draws them over it.
void GSfilterModule::fn_801FE2BC() {
    if (!_410 && !_412) {
        return;
    }

    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setNumTexGens(1);
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(5));

    if (_410 && _411 && _420) {
        GSrender::sInstance->fn_8023F5E8(_420, GS_TF_RGBA8, 0, 0);
        GSrender::sInstance->invalidateAfterCopy();
        GSrender::sInstance->setTexture(0, _420);
        GScolor<u8> color(0, 0, 0, _411);
        GSrender::sInstance->setTevKColor(0, &color);
        GSrender::sInstance->setIndTexStageDirect(0);
        GSrender::sInstance->setTevSwapMode(0, 0, 0);
        GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
        GSrender::sInstance->setTevKAlphaSel(0, GX_TEV_KASEL_K0_A);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(0, GX_CC_ONE, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ZERO);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
        GSrender::sInstance->setNumTevStages(1);
        fn_801FB8EC();
    }

    if (_412 && _413 && _41c) {
        GSrender::sInstance->fn_8023F5E8(_41c, GS_TF_IA8, 0, 0);
        GSrender::sInstance->invalidateAfterCopy();
        GSrender::sInstance->setTexture(0, _41c);
        GScolor<u8> color(0, 0, 0, _413);
        GSrender::sInstance->setTevKColor(0, &color);
        GSrender::sInstance->setIndTexStageDirect(0);
        GSrender::sInstance->setTevSwapMode(0, 0, 0);
        GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
        GSrender::sInstance->setTevKAlphaSel(0, GX_TEV_KASEL_K0_A);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
        GSrender::sInstance->setNumTevStages(1);
        fn_801FB8EC();
    }
}

// Draws the fade.
void GSfilterModule::fn_801FEAE0(bool first) {
    if (!_458._10 || _458._f != first) {
        return;
    }

    GSrender::sInstance->fn_80234DF8(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
    if (_458._c) {
        if (_458._2c) {
            GSrender::sInstance->fn_8023F5E8(_458._40, GS_TF_RGBA8, 0, 0);
            GSrender::sInstance->invalidateAfterCopy();
            _458._2c = false;
        }
        if (_458._c == 23) {
            fn_801FFBE4(&_458);
        } else {
            _458._c = 0;
        }
        if (_458._2d && !GSrender::sInstance->_unkCondition1()) {
            GSrender::sInstance->fn_8023F5E8(_458._40, GS_TF_RGBA8, 0, 0);
            GSrender::sInstance->invalidateAfterCopy();
        }
    }

    if (_458._11) {
        GScolor<u8> color = _458._3c;
        f32 ratio;
        if (_458._20 < EPSILON) {
            ratio = 0.f;
        } else {
            ratio = _458._1c / _458._20;
        }
        if (!_458._12) {
            ratio = 1.f - ratio;
        }
        ratio *= u8tof32(color.a);
        ratio += 0.5f;
        color.a = f32tou8(ratio);

        GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
        GSrender::sInstance->setEfbUpdate(true, true, false);
        GSrender::sInstance->setZCompare(false, GX_LEQUAL);
        GSrender::sInstance->setCullMode(GX_CULL_NONE);
        GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
        GSrender::sInstance->fn_802380BC(fn_8023CF1C(2));
        GSrender::sInstance->fn_8023352C(4);
        GXPosition2f32(0.f, 0.f);
        GXColor1u32(*(u32 *)&color);
        GXPosition2f32(640.f, 0.f);
        GXColor1u32(*(u32 *)&color);
        GXPosition2f32(0.f, 480.f);
        GXColor1u32(*(u32 *)&color);
        GXPosition2f32(640.f, 480.f);
        GXColor1u32(*(u32 *)&color);
        GSrender::sInstance->fn_80233580();
    }
    GSrender::sInstance->fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
}

// Starts the fade that is set up.
void GSfilterModule::fn_801FEE2C(bool first) {
    if (_458._10) {
        fn_801FEF68();
    }

    _458._20 = _458._0;
    _458._28 = _458._4;
    _458._12 = _458._8;
    _458._e = _458._9;
    _458._c = _458._a;
    _458._f = first;
    _458._14 = 0.f;
    _458._18 = 0.f;
    _458._1c = 0.f;
    _458._24 = 0.f;
    _458._10 = true;
    _458._2c = false;
    _458._2d = false;
    _458._2e = false;
    _458._2f = false;
    _458._30 = 0.f;
    _458._34 = 0.f;
    _458._38 = 0.f;
    _458._11 = true;
    if (_458._c == 23) {
        fn_801FFBC0(&_458);
    } else {
        _458._c = 0;
    }
    if (_458._c && _458._2c && !_458._40) {
        _458._40 = fn_8023623C(GS_TF_RGBA8, 0, 0, false, false, true);
    }
    GSrenderTarget::_unkFunc_1(_458._f ? _10 : _14);
}

// Stops the fade.
void GSfilterModule::fn_801FEF68() {
    if (_458._10) {
        GSrenderTarget::_unkFunc_2(_458._f ? _10 : _14);
        _458._10 = false;
        _458._2c = false;
        _458._2d = false;
        _458._c = 0;
        if (_458._40) {
            fn_8023645C(_458._40);
            _458._40 = NULL;
        }
    }
}

void GSfilterModule::update(f32 deltaTime) {
    if (!_458._10) {
        return;
    }
    if (GSrender::sInstance->_unkCondition1()) {
        return;
    }

    _458._14 = deltaTime * (f32)GSvideo::getInstance()->getRefreshRate();
    _458._18 += _458._14;
    _458._1c += deltaTime;
    if (_458._1c > _458._20) {
        _458._1c = _458._20;
        if (!_458._e) {
            fn_801FEF68();
            return;
        }
    }

    if (_458._c) {
        _458._34 += _458._30 * _458._14;
        if (_458._30 >= 0.f) {
            if (_458._34 > _458._38) {
                _458._34 = _458._38;
            }
        } else if (_458._34 < _458._38) {
            _458._34 = _458._38;
        }
        _458._24 += deltaTime;
        if (_458._24 >= _458._28) {
            _458._24 = _458._28;
            if (!_458._e) {
                _458._c = 0;
            }
        }
    }
}

// TODO: some registers or the order of some instructions differ.
void GSfilterModule::fn_80236AE4(GScamera *camera) {
    bool fog = GSrender::sInstance->isFogEnabled();
    if (fog) {
        GSrender::sInstance->setFogEnabled(false);
    }

    GSrender::sInstance->fn_80234FE0(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
    bool first = GSrenderTarget::getActiveKey() == _10;
    if (!first) {
        fn_801FE14C();
    }
    fn_801FDA58(first);
    fn_801FEAE0(first);
    if (!first) {
        fn_801FE2BC();
    }
    GSrender::sInstance->fn_802332DC(camera);

    if (fog) {
        GSrender::sInstance->setFogEnabled(true);
    }
}
