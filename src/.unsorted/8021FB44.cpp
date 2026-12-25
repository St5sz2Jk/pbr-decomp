#include ".unsorted/8021FB44.hpp"

#include "gs/GScolor.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSrender.hpp"

#include "common.hpp"

Decal::Decal(GStexture *texture) {
    _10 = texture;
    _14.set(0.f, 0.f, 0.f);
    _20 = GSmath::sYAxis;
    _2c = GSmath::sXAxis;
    _38 = GSmath::sZAxis;
    _44 = 0.f;
    _48.x = 1.f;
    _48.y = 1.f;
    _70 = 0.f;
    _74 = 10.f;
    _50[0].x = 0.f;
    _50[0].y = 0.f;
    _50[1].x = 1.f;
    _50[1].y = 0.f;
    _50[2].x = 1.f;
    _50[2].y = 1.f;
    _50[3].x = 0.f;
    _50[3].y = 1.f;
    _4 = (2 << 16) | (8 << 8) | GShierarchyModule::getInstance()->getId();
}

Decal::~Decal() {
    stop();
}

bool Decal::_unkVirtual_1() {
    if (!_10) {
        return false;
    }
    _70 = _74;
    return _70 > EPSILON;
}

void Decal::_unkVirtual_2() {
    _70 = 0.f;
}

bool Decal::_unkVirtual_3(f32 deltaTime) {
    _70 -= deltaTime;
    return _70 > EPSILON;
}

// TODO: some registers of the constants differ.
// Draws the decal, without fog. It gets darker with the time.
void Decal::_unkVirtual_4(GScamera *camera) {
    bool fog = GSrender::sInstance->isFogEnabled();
    if (fog) {
        GSrender::sInstance->setFogEnabled(false);
    }

    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE);
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setDstAlpha(false, 255);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(true, GX_LEQUAL);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->setNumTexGens(1);
    GSrender::sInstance->setNumTevStages(1);

    u32 value = f32tou8(0.5f + _70 * (255.f / _74));
    u8 brightness = value;
    GScolor<u8> color(brightness, brightness, brightness, 255);
    GSrender::sInstance->setTevKColor(2, &color);
    GSrender::sInstance->setTevSwapModTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GSrender::sInstance->configureTexCoordGen(0, 1, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(4));
    GSrender::sInstance->setTexture(0, _10);
    GSrender::sInstance->setTevKSel(0, GX_TEV_KCSEL_K2, GX_TEV_KASEL_K2_A);
    GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);

    GSvec position;
    GSvec right = _2c;
    GSvec up = _38;
    if (!FLOAT_EQUAL(_44, 0.f)) {
        GSquat rotation;
        rotation.setRotAxisRad(_20, _44);
        GSmath::rotateVecByQuat(&right, &rotation);
        GSmath::rotateVecByQuat(&up, &rotation);
    }
    right *= _48.x;
    up *= _48.y;

    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    position = _14;
    position -= right;
    position += up;
    drawPosition(position);
    drawTexCoord(_50[0]);
    position += right;
    position += right;
    drawPosition(position);
    drawTexCoord(_50[1]);
    position -= up;
    position -= up;
    drawPosition(position);
    drawTexCoord(_50[2]);
    position -= right;
    position -= right;
    drawPosition(position);
    drawTexCoord(_50[3]);
    GSrender::sInstance->fn_80233580();

    if (fog) {
        GSrender::sInstance->setFogEnabled(true);
    }
}

// The second axis is the cross product with the z axis, also when that is about zero.
void Decal::fn_80220504(const GSvec &normal) {
    _20 = normal;
    _2c = _20.cross(GSmath::sZAxis);
    if (_2c.isZero()) {
        _2c = _20.cross(GSmath::sZAxis);
    }
    _2c.normalize();
    _38 = _20.cross(_2c);
}
