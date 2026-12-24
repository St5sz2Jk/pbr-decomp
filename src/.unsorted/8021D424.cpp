#include ".unsorted/8021D424.hpp"

#include "gs/GShierarchyModule.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/scene/GSvolume.hpp"

#include "common.hpp"

// A random number from -1 to 1
static inline f32 randomSigned() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return 2.f * ((f32)(*seed >> 16) / 65536.f) - 1.f;
}

ModelBreak::ModelBreak(GSobject *object) {
    _10 = object;
    _14 = NULL;
    _18 = NULL;
    _1c = 0;
    _1e = false;
    _1f = true;
    _20 = true;
    _21 = true;
    _24 = 1.f;
    _28 = GScolor<u8>(0, 0, 0, 255);
    _2c.set(0.f, 0.f, 0.f);
    _38.set(0.f, 0.f, 0.f);
    _44 = 0.f;
    _48 = 0.f;
    _4c.set(0.f, 0.f, 0.f);
    _58 = 1.f;
    _5c.set(0.f, 0.f, 0.f);
    _68 = 0.f;
    _6c = 1.f;

    u32 vertexCount = 0;
    u16 volumeCount = object->getVolumeCount();
    // TODO: the registers of faceCount and j are swapped in the second loop.
    GSvolume *volume;
    GSvec *vertices;
    u16 faceCount;
    Piece *piece;
    GSvolumeData *data;
    _UnkVolumeData_1 *face;
    u16 j;
    u16 i;

    for (i = 0; i < volumeCount; i++) {
        volume = object->getVolume(i);
        if (volume) {
            data = volume->getData();
            face = data->_40;
            faceCount = data->_34;
            for (j = 0; j < faceCount; j++, face++) {
                vertexCount += face->_3;
            }
            _1c += faceCount;
        }
    }

    if (_1c != 0 && vertexCount != 0) {
        _14 = new Piece[_1c];
        if (_14) {
            _18 = new GSvec[vertexCount];
            if (_18) {
                vertices = _18;
                piece = _14;
                for (i = 0; i < volumeCount; i++) {
                    volume = object->getVolume(i);
                    if (volume) {
                        data = volume->getData();
                        faceCount = data->_34;
                        face = data->_40;
                        for (j = 0; j < faceCount; j++, face++, piece++) {
                            piece->mVertexCount = face->_3;
                            piece->mVertices = vertices;
                            vertices += piece->mVertexCount;
                        }
                    }
                }
            }
        }
    }

    _4 = (2 << 16) | (8 << 8) | GShierarchyModule::getInstance()->getId();
}

ModelBreak::~ModelBreak() {
    stop();
    if (_18) {
        delete[] _18;
    }
    if (_14) {
        delete[] _14;
    }
    _18 = NULL;
    _14 = NULL;
    _1c = 0;
}

// Sets up the pieces.
bool ModelBreak::_unkVirtual_1() {
    if (_14 == NULL || _18 == NULL) {
        return false;
    }

    _68 = 0.f;
    const GSboundingBox *box = _10->getBoundingBox();
    GSvec origin;
    GSvec direction;
    GSvec size = GSmath::fn_80220988(box);
    if (_21) {
        _24 = 0.1f * VECMag(&size);
    } else {
        _24 = 1.f;
    }

    f32 delay;
    f32 speed = _24 * VECMag(&_4c);
    if (!_20 || FLOAT_EQUAL(speed, 0.f)) {
        direction.set(0.f, 0.f, 0.f);
        origin.set(0.f, 0.f, 0.f);
        delay = 0.f;
    } else {
        direction = _4c * _24 / speed;
        // The pieces start from the corner that is the furthest back.
        const GSvec *corner = GSmath::fn_80220AF0(box);
        f32 nearest = 1e38f;
        for (s32 i = 0; i < 8; i++, corner++) {
            f32 distance = direction.dot(*corner);
            if (nearest > distance) {
                origin = direction * distance;
                nearest = distance;
            }
        }
        direction /= speed;
        delay = abs(2.f * size.dot(direction));
    }

    Piece *piece = _14;
    u16 volumeCount = _10->getVolumeCount();
    for (u16 i = 0; i < volumeCount; i++) {
        GSvolume *volume = _10->getVolume(i);
        if (volume) {
            const GSmtx &transform = *volume->getTransform();
            GSvolumeData *data = volume->getData();
            u16 faceCount = data->_34;
            _UnkVolumeData_1 *face = data->_40;
            GSvec *vertices = volume->getVertices();
            GSvec *normals = volume->getFaceNormals();
            for (u16 j = 0; j < faceCount; piece++, face++, j++) {
                if (piece->mVertices) {
                    piece->mNormal = transform.multVecSR(normals[face->_0]);
                    piece->mCenter.set(0.f, 0.f, 0.f);
                    u16 vertexCount = face->_3;
                    for (u16 k = 0; k < vertexCount; k++) {
                        piece->mVertices[k] = transform * vertices[face->_4[k]];
                        piece->mVertices[k] += piece->mNormal * 0.01f;
                        piece->mCenter += piece->mVertices[k];
                    }
                    piece->mCenter /= u16tof32(vertexCount);
                    piece->mStartTime = delay * direction.dot(piece->mCenter - origin);
                    piece->mVelocity.set(_2c.x * _24 * randomSigned(),
                                         _2c.y * _24 * randomSigned(),
                                         _2c.z * _24 * randomSigned());
                    piece->mSpin.set(_38.x * randomSigned(), _38.y * randomSigned(), _38.z * randomSigned());
                } else {
                    piece->mStartTime = 0.f;
                }
            }
        }
    }
    return true;
}

// Moves the pieces.
bool ModelBreak::_unkVirtual_3(f32 deltaTime) {
    _68 += deltaTime;
    if (_68 >= _6c) {
        return false;
    }

    Piece *piece = _14;
    for (u16 i = 0; i < _1c; i++, piece++) {
        if (piece->mVertices && !(piece->mStartTime > _68)) {
            GSvec acceleration = _4c * _24 - piece->mVelocity;
            if (acceleration.x * _4c.x < 0.f) {
                acceleration.x = 0.f;
            }
            if (acceleration.y * _4c.y < 0.f) {
                acceleration.y = 0.f;
            }
            if (acceleration.z * _4c.z < 0.f) {
                acceleration.z = 0.f;
            }
            acceleration *= _58;
            acceleration += _5c * _24;
            piece->mVelocity += acceleration * deltaTime;

            GSvec velocity = piece->mVelocity + piece->mNormal * (_48 * _24);
            GSvec center = piece->mCenter;
            piece->mCenter += velocity * deltaTime;
            if (_1e && piece->mCenter.y <= _44) {
                piece->mCenter.y = _44 - piece->mCenter.y;
                piece->mVelocity.y = -piece->mVelocity.y;
                piece->mNormal.y = -piece->mNormal.y;
            }

            GSquat rotation(piece->mSpin * deltaTime);
            u16 vertexCount = piece->mVertexCount;
            GSvec *vertex = piece->mVertices;
            for (u16 j = 0; j < vertexCount; j++, vertex++) {
                *vertex -= center;
                GSmath::rotateVecByQuat(vertex, &rotation);
                *vertex += piece->mCenter;
            }
        }
    }
    return true;
}

// TODO: two instructions are in another order.
// Draws the pieces, without fog.
void ModelBreak::_unkVirtual_4(GScamera *camera) {
    bool fog = GSrender::sInstance->isFogEnabled();
    if (fog) {
        GSrender::sInstance->setFogEnabled(false);
    }

    GScolor<u8> color = _28;
    if (_1f) {
        f32 alpha = u8tof32(color.a);
        alpha *= 1.f - _68 / _6c;
        color.a = f32tou8(0.5f + alpha);
    }

    GSrender::sInstance->setCullMode(GX_CULL_NONE);
    GSrender::sInstance->setClipMode(GX_CLIP_ENABLE);
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setZCompare(true, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setDstAlpha(false, 255);
    GSrender::sInstance->setDrawVertexFormat(fn_8023CF1C(0));
    GSrender::sInstance->setChannelColors(0, color, color);
    GSrender::sInstance->configureColorChannel(0, 3, GX_SRC_REG, GX_SRC_REG, 0, NULL, GX_AF_NONE, GX_DF_NONE);
    GSrender::sInstance->setNumChannels(1);
    GSrender::sInstance->setNumTexGens(0);
    GSrender::sInstance->setNumTevStages(1);
    GSrender::sInstance->setNumIndStages(0);
    GSrender::sInstance->setTevSwapMode(0, 0, 0);
    GSrender::sInstance->setTevStage(0, 0xff, 0xff, 0);
    GSrender::sInstance->setIndTexStageDirect(0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GSrender::sInstance->setPrimitiveType(GX_TRIANGLEFAN);

    Piece *piece = _14;
    for (u16 i = 0; i < _1c; i++, piece++) {
        if (piece->mVertices) {
            u16 vertexCount = piece->mVertexCount;
            GSrender::sInstance->fn_8023352C(vertexCount);
            GSvec *vertex = piece->mVertices;
            for (u16 j = 0; j < vertexCount; j++, vertex++) {
                drawPosition(*vertex);
                GXColor1u32(0xFFFFFFFF);
            }
            GSrender::sInstance->fn_80233580();
        }
    }

    if (fog) {
        GSrender::sInstance->setFogEnabled(true);
    }
}

ModelBreak::Piece::Piece() {}
