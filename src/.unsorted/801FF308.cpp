#include ".unsorted/801FF308.hpp"

#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"

#include <cmath>

#include "common.hpp"

// TODO: every function matches, but the unit does not link: the game had more transitions here, which the linker
// stripped. Only their constants are left (60, 75, 32, 26.666666 and 65), and these change the order of the others.

// TODO Names; the code that uses these was stripped
struct Unk80491AB8 {
    GSvec2 _0;
    GSvec2 _8;

    Unk80491AB8() {}
};

struct Unk80491C38 {
    GSvec2 _0;
    GSvec _8;

    Unk80491C38() {}
};

struct Unk80491EF8 {
    GSvec2 _0;
    GSvec2 _8;

    Unk80491EF8() {}
};

// The opacity of the color that is behind two others
u8 fn_801FF308(f32 first, f32 second) {
    return f32tou8(0.5f + 255.f * (1.f - second) * (1.f - first));
}

// Sets up the drawing of a texture over the screen.
void fn_801FF33C(GStexture *texture) {
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setEfbUpdate(true, true, false);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setCullMode(GX_CULL_NONE);
    GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
    GSrender::sInstance->fn_802380BC(fn_8023CF1C(7));
    GSrender::sInstance->setTexture(0, texture);
}

// Draws a quad over the screen, with the texture turned and scaled around a center.
void fn_801FF50C(f32 angle, const GSvec2 *size, const GSvec2 *scale, const GSvec2 *center, u8 alpha) {
    f32 cosine = cos(0.017453292f * angle);
    f32 sine = sin(0.017453292f * angle);
    GSvec2 coord;

    GSrender::sInstance->fn_8023352C(4);

    coord.x = -size->x / 480.f;
    coord.y = -size->y / 640.f;
    coord.rotate(cosine, sine);
    coord /= *scale * 0.5f;
    coord.x += center->x / 640.f;
    coord.y += center->y / 480.f;
    GXPosition2f32(0.f, 0.f);
    GXColor4u8(255, 255, 255, alpha);
    GXTexCoord2f32(coord.x, coord.y);

    coord.x = size->x / 480.f;
    coord.y = -size->y / 640.f;
    coord.rotate(cosine, sine);
    coord /= *scale * 0.5f;
    coord.x += center->x / 640.f;
    coord.y += center->y / 480.f;
    GXPosition2f32(640.f, 0.f);
    GXColor4u8(255, 255, 255, alpha);
    GXTexCoord2f32(coord.x, coord.y);

    coord.x = -size->x / 480.f;
    coord.y = size->y / 640.f;
    coord.rotate(cosine, sine);
    coord /= *scale * 0.5f;
    coord.x += center->x / 640.f;
    coord.y += center->y / 480.f;
    GXPosition2f32(0.f, 480.f);
    GXColor4u8(255, 255, 255, alpha);
    GXTexCoord2f32(coord.x, coord.y);

    coord.x = size->x / 480.f;
    coord.y = size->y / 640.f;
    coord.rotate(cosine, sine);
    coord /= *scale * 0.5f;
    coord.x += center->x / 640.f;
    coord.y += center->y / 480.f;
    GXPosition2f32(640.f, 480.f);
    GXColor4u8(255, 255, 255, alpha);
    GXTexCoord2f32(coord.x, coord.y);

    GSrender::sInstance->fn_80233580();
}

void fn_801FFBC0(Unk801FF308 *fade) {
    fade->_30 = 0.05f;
    fade->_38 = 8.f;
    fade->_34 = 0.f;
    fade->_11 = false;
}

// Draws the transition: a picture that turns and grows.
void fn_801FFBE4(Unk801FF308 *fade) {
    f32 fadeRatio = fade->_1c / fade->_20;
    if (!fade->_48) {
        return;
    }

    fn_801FF33C(fade->_48);
    f32 ratio = fade->_24 / fade->_28;
    GSvec2 center(320.f, 240.f);
    GSrender::sInstance->configureColorChannel(0, 3, GX_SRC_VTX, GX_SRC_VTX, 0, NULL, GX_AF_NONE, GX_DF_NONE);
    GSrender::sInstance->setNumChannels(1);
    GSrender::sInstance->configureTexCoordGen(0, GX_TG_MTX2x4, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setNumTexGens(1);
    GSrender::sInstance->setTexture(0, fade->_48);
    GSrender::sInstance->setTevStage(0, 0, 0, 0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_ZERO, fade->_12 ? GX_BL_INVSRCALPHA : GX_BL_SRCALPHA);
    GSrender::sInstance->setNumTevStages(1);

    f32 angle = 90.f * (640.f * ratio) / 376.99112f;
    GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
    u8 alpha = fn_801FF308(fadeRatio, 0.f);
    center.x = 320.f;
    center.y = 240.f;
    f32 zoom = 30.f * ratio * ratio + 0.01f;
    GSvec2 scale(zoom, zoom);
    GSvec2 size(400.f, 400.f);
    fn_801FF50C(angle, &size, &scale, &center, alpha);
}

// TODO Names; the settings of transitions whose code was stripped
u8 lbl_80491AA0[24];
Unk80491AB8 lbl_80491AB8[24];
Unk80491C38 lbl_80491C38[16];
u8 lbl_80491D78[384];
Unk80491EF8 lbl_80491EF8[24];
u8 lbl_80492078[24];
GSvec2 lbl_8063F420(320.f, 240.f);
GSvec2 lbl_8063F428(128.f, 128.f);
GSvec2 lbl_8063F430(75.f, 75.f);
GSvec2 lbl_8063F438(32.f, 32.f);
GSvec2 lbl_8063F440(60.f, 60.f);
GSvec2 lbl_8063F448(32.f, 32.f);
GSvec2 lbl_8063F450(26.666666f, 26.666666f);
GSvec2 lbl_8063F458(65.f, 65.f);
