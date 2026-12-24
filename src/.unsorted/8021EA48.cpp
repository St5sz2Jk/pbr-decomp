#include ".unsorted/8021EA48.hpp"

#include ".unsorted/802233C8.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GSmodelViewStack.hpp"
#include "gs/scene/GSvolume.hpp"

#include "common.hpp"

Needles::Needles(GSobject *object, GStexture *texture) {
    _10 = object;
    _14 = texture;
    _18 = GScolor<u8>(255, 255, 255, 255);
    _1c.x = 1.f;
    _1c.y = 1.f;
    _24 = 0;
    _4 = (2 << 16) | (8 << 8) | GShierarchyModule::getInstance()->getId();
}

Needles::~Needles() {
    stop();
}

// TODO Name; draws two crossed quads per face.
void Needles::fn_8021EB98() {
    GSrender::sInstance->setCullMode(GX_CULL_NONE);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    u16 volumeCount = _10->getVolumeCount();
    u16 faceCount;
    u16 i;
    for (i = 0; i < volumeCount; i++) {
        GSvolume *volume = _10->getVolume(i);
        if (volume) {
            GSvec *vertices = volume->getVertices();
            GSvec *normals = volume->getFaceNormals();
            GSvolumeData *data = volume->getData();
            faceCount = data->_34;
            _UnkVolumeData_1 *face = data->_40;
            GSrender::sInstance->fn_8023352C(faceCount * 8);
            for (u16 j = 0; j < faceCount; j++, face++) {
                GSvec side = vertices[face->_4[0]];
                GSvec center = side;
                u16 vertexCount = face->_3;
                for (u16 k = 1; k < vertexCount; k++) {
                    center += vertices[face->_4[k]];
                }
                center /= u16tof32(vertexCount);

                side -= center;
                side.normalize();
                side *= 0.5f * _1c.x;
                GSvec up = normals[face->_0] * _1c.y;
                drawPosition(center - side);
                GXTexCoord2f32(0.f, 0.f);
                drawPosition(center - side + up);
                GXTexCoord2f32(1.f, 0.f);
                drawPosition(center + side + up);
                GXTexCoord2f32(1.f, 1.f);
                drawPosition(center + side);
                GXTexCoord2f32(0.f, 1.f);

                side = side.cross(up);
                side.normalize();
                side *= 0.5f * _1c.x;
                drawPosition(center - side);
                GXTexCoord2f32(0.f, 0.f);
                drawPosition(center - side + up);
                GXTexCoord2f32(1.f, 0.f);
                drawPosition(center + side + up);
                GXTexCoord2f32(1.f, 1.f);
                drawPosition(center + side);
                GXTexCoord2f32(0.f, 1.f);
            }
            GSrender::sInstance->fn_80233580();
        }
    }
}

// TODO Name; draws a pyramid per face.
void Needles::fn_8021F094() {
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setPrimitiveType(GX_TRIANGLEFAN);
    u16 volumeCount = _10->getVolumeCount();
    for (u16 i = 0; i < volumeCount; i++) {
        GSvolume *volume = _10->getVolume(i);
        if (volume) {
            GSvec *vertices = volume->getVertices();
            GSvec *normals = volume->getFaceNormals();
            GSvolumeData *data = volume->getData();
            u16 faceCount = data->_34;
            _UnkVolumeData_1 *face = data->_40;
            for (u16 j = 0; j < faceCount; j++, face++) {
                GSrender::sInstance->fn_8023352C(6);
                GSvec side;
                GSvec other;
                GSvec center;
                side = vertices[face->_4[0]];
                center = side;
                u16 vertexCount = face->_3;
                for (u16 k = 1; k < vertexCount; k++) {
                    center += vertices[face->_4[k]];
                }
                center /= u16tof32(vertexCount);

                side -= center;
                side.normalize();
                side *= 0.5f * _1c.x;
                GSvec up = normals[face->_0] * _1c.y;
                other = side.cross(up);
                other.normalize();
                other *= 0.5f * _1c.x;
                drawPosition(center + up);
                GXTexCoord2f32(0.5f, 0.5f);
                drawPosition(center - side);
                GXTexCoord2f32(0.f, 0.f);
                drawPosition(center - other);
                GXTexCoord2f32(1.f, 0.f);
                drawPosition(center + side);
                GXTexCoord2f32(1.f, 1.f);
                drawPosition(center + other);
                GXTexCoord2f32(0.f, 1.f);
                drawPosition(center - side);
                GXTexCoord2f32(0.f, 1.f);
                GSrender::sInstance->fn_80233580();
            }
        }
    }
}

// Draws the needles, without fog.
void Needles::_unkVirtual_4(GScamera *camera) {
    bool fog = GSrender::sInstance->isFogEnabled();
    if (fog) {
        GSrender::sInstance->setFogEnabled(false);
    }

    GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE);
    GSrender::sInstance->setZCompare(true, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setDstAlpha(false, 255);
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(4));
    GSrender::sInstance->setTexture(0, _14);
    GSrender::sInstance->setTevKColor(0, &_18);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->setNumTexGens(1);
    GSrender::sInstance->configureTexCoordGen(0, 1, GX_TG_TEX0, NULL, GX_FALSE, NULL);
    GSrender::sInstance->setNumTevStages(1);
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->setTevKSel(0, GX_TEV_KCSEL_K0, GX_TEV_KASEL_K0_A);
    GSrender::sInstance->setTevSwapMode(0, 0, 0);
    GSrender::sInstance->setTevStage(0, 0, 0, 0xff);
    GSrender::sInstance->setIndTexStageDirect(0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);

    GSmtx *rootMtx = _10->getRootMtx();
    GSrender::sInstance->getModelViewStack()->push(rootMtx);
    switch (_24) {
        case 0: fn_8021EB98(); break;
        case 1: fn_8021F094(); break;
    }
    GSrender::sInstance->getModelViewStack()->pop();

    if (fog) {
        GSrender::sInstance->setFogEnabled(true);
    }
}
