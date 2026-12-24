#include ".unsorted/80205954.hpp"

#include ".unsorted/801FA38C.hpp"
#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020B4F8.hpp"
#include ".unsorted/8020CA38.hpp"
#include ".unsorted/8020D250.hpp"
#include ".unsorted/8020EB1C.hpp"
#include ".unsorted/8020F998.hpp"
#include ".unsorted/8021C220.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSmenuModule.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/GSvideo.hpp"
#include "gs/render/GSrenderLight.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSmaterial.hpp"
#include "gs/scene/GSmesh.hpp"
#include "gs/scene/GSmodel.hpp"
#include "gs/scene/GSparticle.hpp"

#include <revolution/mtx.h>
#include <string.h>

#include "common.hpp"

#define EFFECT_FILE_MAGIC 0x1F056DA
#define EFFECT_FILE_VERSION 0x30009

// TODO Name; how an effect starts
// size: 0x48
struct Unk80492288 {
    /* 0x00 */ f32 _00;
    /* 0x04 */ u8 _unk04[0x44];

    ~Unk80492288() {}
};

extern GSvec lbl_8049362C;                 // zero
extern _UnkParticleStruct_1 *lbl_8063F488; // the list of the effects
extern u32 lbl_8063F494;
extern _UnkParticleStruct_1 *lbl_8063F4B0; // the particle effect that is updated
extern bool lbl_8063F4B4;                  // something was drawn
extern Unk8020CA38Spawn *lbl_8063F4B8;     // the values for the new particles
extern u16 lbl_8063F4BC;                   // how many there are
extern _UnkParticleStruct_1 *lbl_8063F4C0; // the effect that needs the most

void fn_802043B0(GScamera *camera);
void fn_802044C4();
void fn_802093CC(Unk802078B8Owner *owner);
void fn_8020941C(Unk802078B8Owner *owner, Unk802078B8Owner *parent, Unk802078B8FC *data, Unk80492288 *start);
u32 fn_802099CC(Unk802078B8Owner *owner, Unk802078B8Owner *parent, Unk802078B8FC *data, f32 deltaTime);
void fn_8020A4E0(Unk802078B8Owner *owner, GScamera *camera, Unk802078B8FC *data);
void fn_8020A640(Unk802078B8Owner *owner, Unk802078B8FC *data);
void fn_8020A6B4(Unk802078B8Owner *owner, Unk802078B8FC *data);
void fn_8020A994(Unk802078B8Owner *owner);

static inline f32 randomFloat() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (f32)(*seed >> 16) / 65536.f;
}

// TODO Name
static inline f32 getNonzero(const f32 &x) {
    if (x < EPSILON && x > -EPSILON) {
        return x < 0.0f ? -EPSILON : EPSILON;
    }
    return x;
}

// TODO Name
static inline void rotateBack(GSvec &vec, const GSquat &rotation) {
    GSquat inverse;
    QUATInverse(&rotation, &inverse);
    GSmath::rotateVecByQuat(&vec, &inverse);
}

// TODO Name
static inline void divideByScale(GSvec &vec, const GSvec &scale) {
    GSvec divisor(getNonzero(scale.x), getNonzero(scale.y), getNonzero(scale.z));
    vec.x /= divisor.x;
    vec.y /= divisor.y;
    vec.z /= divisor.z;
}

static inline Unk802068D0Node *getNode(Unk80206DF4File *file) {
    Unk80206DF4Entry *entry = (Unk80206DF4Entry *)(file + 1);
    entry += file->mCount;
    return (Unk802068D0Node *)entry;
}

// TODO Name; an offset in the file and not yet a pointer
static inline bool isOffset(const void *ptr) {
    return ptr != NULL && (u32)ptr < 0x80000000;
}

// TODO Name
template <typename T>
static inline void relocate(T *&ptr, void *const &base) {
    T *result = ptr;
    if (isOffset(result)) {
        result = (T *)((u32)result + (u32)base);
    }
    ptr = result;
}

// Creates the resources of a file and turns its offsets into pointers.
BOOL fn_80205954(Unk80206DF4File *file, Unk80206DF4Entry *entries, Unk802068D0Node *node, Unk80206DF4File *base) {
    if (file->mMagic != EFFECT_FILE_MAGIC || file->mVersion != EFFECT_FILE_VERSION) {
        return FALSE;
    }
    if (file->mUsers != 0) {
        return TRUE;
    }

    void *nodeData;
    Unk80206DF4Entry *resource = entries;
    s32 entryCount = file->mCount;
    s32 nodeCount = file->_08;
    while (entryCount != 0) {
        relocate(resource->mData, base);
        resource->mFlags &= ~0x40;
        switch (resource->mType) {
            case 0: {
                GStexture *texture = fn_8023D6CC(resource->mData);
                if (texture != NULL) {
                    resource->mFlags |= 0x40;
                }
                resource->mData = texture;
                break;
            }
            case 2: {
                Unk8020D250Textures *textures = (Unk8020D250Textures *)resource->mData;
                if (textures != NULL) {
                    GStexture **texture = textures->mTextures;
                    u32 textureCount = textures->mCount;
                    u32 i = 0;
                    while (i < textureCount) {
                        relocate(*texture, resource->mData);
                        *texture = fn_8023D6CC(*texture);
                        i++;
                        texture++;
                    }
                    resource->mFlags |= 0x40;
                }
                break;
            }
            case 1:
                if (resource->mData != NULL) {
                    fn_801E3F48((Unk801E3F48 *)resource->mData, (u32)resource->mData);
                    resource->mFlags |= 0x40;
                }
                break;
            case 3: {
                u16 effect = fn_8021C4D8() + 1;
                if (effect != 0) {
                    if (fn_8021C2EC(effect - 1, (Unk80219E48File *)resource->mData)) {
                        resource->mFlags |= 0x40;
                    } else {
                        effect = 0;
                    }
                }
                resource->mEffect = effect;
                break;
            }
        }
        resource++;
        entryCount--;
    }

    while (nodeCount != 0) {
        relocate(node->mData, base);
        relocate(node->mNext, base);
        nodeData = node->mData;
        if (nodeData == NULL) {
            node++;
            nodeCount--;
            continue;
        }
        switch (node->mType) {
            case UNK_80206DF4_EMITTER: {
                Unk802078B8FC *data = (Unk802078B8FC *)nodeData;
                relocate(data->mChildren, base);
                relocate(data->mContainer, base);
                relocate(data->_14, base);
                relocate(data->_134[0], base);
                relocate(data->_134[1], base);
                relocate(data->_BC[0], base);
                relocate(data->_BC[1], base);
                relocate(data->_BC[2], base);
                relocate(data->_D4[0], base);
                relocate(data->_D4[1], base);
                relocate(data->_D4[2], base);
                relocate(data->_EC[0], base);
                relocate(data->_EC[1], base);
                relocate(data->_EC[2], base);
                relocate(data->_110[0], base);
                relocate(data->_110[1], base);
                relocate(data->_110[2], base);
                relocate(data->_128[0], base);
                relocate(data->_128[1], base);
                relocate(data->_128[2], base);
                relocate(data->_144[0], base);
                relocate(data->_144[1], base);
                relocate(data->_144[2], base);
                relocate(data->_150[0], base);
                relocate(data->_150[1], base);
                break;
            }
            case UNK_80206DF4_PARTICLE: {
                Unk8020D250Data *data = (Unk8020D250Data *)nodeData;
                u32 count = file->mCount;
                Unk80206DF4Entry *entry = entries;
                while (count != 0) {
                    if (data->mEntryId == entry->_0) {
                        if (entry->mType == 2) {
                            data->mFlags |= 0x100000;
                            data->mTextures = (Unk8020D250Textures *)entry->getData();
                        } else {
                            data->mFlags &= ~0x100000;
                            data->mTexture = (GStexture *)entry->getData();
                        }
                        break;
                    }
                    entry++;
                    count--;
                }
                if (count == 0) {
                    data->mTexture = NULL;
                }
                relocate(data->mAngleCurve, base);
                relocate(data->mWidthCurve, base);
                relocate(data->mHeightCurve, base);
                relocate(data->mColorCurve, base);
                relocate(data->mColor2Curve, base);
                if (data->mColor2Curve == NULL) {
                    data->mFlags &= ~0x2000000;
                }
                relocate(data->mAlphaCurve, base);
                break;
            }
            case UNK_80206DF4_STRIP: {
                Unk8020EB1CData *data = (Unk8020EB1CData *)nodeData;
                u32 count = file->mCount;
                Unk80206DF4Entry *entry = entries;
                while (count != 0) {
                    if (data->mEntryId == entry->_0) {
                        if (entry->mType == 2) {
                            data->mFlags |= 0x400;
                            data->mTextures = (Unk8020D250Textures *)entry->getData();
                        } else {
                            data->mFlags &= ~0x400;
                            data->mTexture = (GStexture *)entry->getData();
                        }
                        break;
                    }
                    entry++;
                    count--;
                }
                if (count == 0) {
                    data->mTexture = NULL;
                }
                relocate(data->mColorCurve, base);
                relocate(data->mColor2Curve, base);
                if (data->mColor2Curve == NULL) {
                    data->mFlags &= ~0x40000;
                }
                relocate(data->mAlphaCurve, base);
                break;
            }
            case UNK_80206DF4_MODEL: {
                Unk8020B4F8Data *data = (Unk8020B4F8Data *)nodeData;
                u32 count = file->mCount;
                Unk80206DF4Entry *entry = entries;
                while (count != 0) {
                    if (data->mEntryId == entry->_0) {
                        if (entry->mType == 3) {
                            data->mFlags |= 1;
                            data->mEffect = (u32)entry->getData();
                        } else {
                            data->mFlags &= ~1;
                            Unk801F0098 *modelData = (Unk801F0098 *)entry->getData();
                            if (modelData != NULL) {
                                data->mModel = new GSmodel(modelData);
                                if (data->mModel != NULL) {
                                    u16 meshCount = data->mModel->countMeshes();
                                    for (u16 i = 0; i < meshCount; i++) {
                                        GSmesh *mesh = data->mModel->getMesh(i);
                                        if (mesh != NULL && mesh->getMaterial() != NULL) {
                                            mesh->getMaterial()->startAnimation(0, 1, 0.0f, 1.0f);
                                        }
                                    }
                                    data->mModel->startAnimation(0, 1, 0.0f, 1.0f);
                                }
                            }
                        }
                        break;
                    }
                    entry++;
                    count--;
                }
                if (count == 0) {
                    data->mModel = NULL;
                }
                relocate(data->mRotationCurves[0], base);
                relocate(data->mRotationCurves[1], base);
                relocate(data->mRotationCurves[2], base);
                relocate(data->mScaleCurves[0], base);
                relocate(data->mScaleCurves[1], base);
                relocate(data->mScaleCurves[2], base);
                relocate(data->mColorCurve, base);
                relocate(data->mAlphaCurve, base);
                relocate(data->mBaseAlphaCurve, base);
                break;
            }
            case UNK_80206DF4_SHAPE: {
                Unk8020F998Data *data = (Unk8020F998Data *)nodeData;
                u32 count = file->mCount;
                Unk80206DF4Entry *entry = entries;
                while (count != 0) {
                    if (data->mEntryId == entry->_0) {
                        data->mTexture = (GStexture *)entry->getData();
                        break;
                    }
                    entry++;
                    count--;
                }
                if (count == 0) {
                    data->mTexture = NULL;
                }
                relocate(data->mColorCurve, base);
                relocate(data->mAlphaCurve, base);
                relocate(data->mRotationCurves[0], base);
                relocate(data->mRotationCurves[1], base);
                relocate(data->mRotationCurves[2], base);
                relocate(data->mScaleCurves[0], base);
                relocate(data->mScaleCurves[1], base);
                relocate(data->mScaleCurves[2], base);
                if (data->mFlags & 0x200) {
                    GSrenderLight *light = new GSrenderLight();
                    if (light != NULL) {
                        light->initPointLight(data->mLightColor, lbl_8049362C, GX_DA_OFF, 10.0f, 0.5f);
                        data->mLight = light;
                        if (data->mFlags & 0x400) {
                            GSrenderLight *specLight = new GSrenderLight();
                            if (specLight != NULL) {
                                specLight->initSpecLight(data->mLightColor, GSmath::sZAxis, data->mShininess);
                                data->mSpecLight = specLight;
                            } else {
                                data->mFlags &= ~0x400;
                            }
                        }
                    } else {
                        data->mFlags &= ~0x600;
                    }
                }
                break;
            }
        }
        node++;
        nodeCount--;
    }
    return TRUE;
}

// Frees the objects that a node and its children have created.
void fn_802068D0(Unk802068D0Node *node) {
    void *nodeData = node->mData;
    if (nodeData == NULL) {
        return;
    }
    switch (node->mType) {
        case UNK_80206DF4_EMITTER: {
            Unk802078B8FC *data = (Unk802078B8FC *)nodeData;
            if (data != NULL) {
                for (Unk802068D0Node *child = data->mChildren; child != NULL; child = child->mNext) {
                    fn_802068D0(child);
                }
                if (data->mContainer != NULL) {
                    fn_802068D0(data->mContainer);
                }
            }
            break;
        }
        case UNK_80206DF4_MODEL: {
            Unk8020B4F8Data *data = (Unk8020B4F8Data *)nodeData;
            if (!(data->mFlags & 1) && data->mModel != NULL) {
                delete data->mModel;
                data->mModel = NULL;
            }
            break;
        }
        case UNK_80206DF4_SHAPE: {
            Unk8020F998Data *data = (Unk8020F998Data *)nodeData;
            if (data->mLight != NULL) {
                delete data->mLight;
                data->mLight = NULL;
            }
            if (data->mSpecLight != NULL) {
                delete data->mSpecLight;
                data->mSpecLight = NULL;
            }
            break;
        }
    }
}

// Frees the resources of a file.
void fn_802069E8(Unk80206DF4File *file) {
    s32 count = file->mCount;
    Unk80206DF4Entry *entry = (Unk80206DF4Entry *)(file + 1);
    while (count != 0) {
        if ((entry->mFlags & 0x40) == 0x40) {
            switch (entry->mType) {
                case 0: ((GStexture *)entry->mData)->fn_8023E2D0(); break;
                case 3: fn_8021C478(entry->mEffect - 1); break;
                case 2: {
                    Unk8020D250Textures *textures = (Unk8020D250Textures *)entry->mData;
                    u32 textureCount = textures->mCount;
                    u32 i = 0;
                    GStexture **texture = textures->mTextures;
                    while (i < textureCount) {
                        if (*texture != NULL) {
                            (*texture)->fn_8023E2D0();
                        }
                        i++;
                        texture++;
                    }
                    break;
                }
                case 1:
                    if (entry->mData != NULL) {
                        fn_801E41C4((Unk801E3F48 *)entry->mData);
                        entry->mFlags |= 0x40;
                    }
                    break;
            }
        }
        entry++;
        count--;
    }
}

// Returns the most particles that a node or one of its children can create at once.
u16 fn_80206AE0(Unk802068D0Node *node, f32 deltaTime) {
    if (node->mType != UNK_80206DF4_EMITTER) {
        return 0;
    }
    u16 max;
    Unk802078B8FC *data = (Unk802078B8FC *)node->mData;
    f32 count = data->mCount + data->mCountRange * randomFloat();
    if (data->_1C + data->_20 <= EPSILON) {
        max = f32tou16(0.5f + count);
    } else {
        max = f32tou16(0.5f + count * deltaTime);
    }
    if (max == 0) {
        max = 1;
    }
    for (Unk802068D0Node *child = data->mChildren; child != NULL; child = child->mNext) {
        u16 childMax = fn_80206AE0(child, deltaTime);
        if (childMax > max) {
            max = childMax;
        }
    }
    if (max > 1000) {
        max = 1000;
    }
    return max;
}

// Makes room for the new particles of an effect.
void fn_80206C24(_UnkParticleStruct_1 *effect) {
    if (effect != NULL && effect->mMaxSpawnCount > lbl_8063F4BC) {
        if (lbl_8063F4B8 != NULL) {
            GSmem::freeToHeap(gUnkHeap2, lbl_8063F4B8);
        }
        lbl_8063F4BC = (effect->mMaxSpawnCount + 9) / 10 * 10;
        lbl_8063F4C0 = effect;
        lbl_8063F4B8 = (Unk8020CA38Spawn *)GSmem::allocFromHeap(gUnkHeap2, lbl_8063F4BC * sizeof(Unk8020CA38Spawn));
    }
}

// Gives back the room if the effect was the one that needed the most.
void fn_80206CB8(_UnkParticleStruct_1 *effect) {
    if (effect != NULL && lbl_8063F4BC != 0 && effect == lbl_8063F4C0) {
        GSmem::freeToHeap(gUnkHeap2, lbl_8063F4B8);
        lbl_8063F4B8 = NULL;
        lbl_8063F4C0 = NULL;
        lbl_8063F4BC = 0;
        for (_UnkParticleStruct_1 *other = lbl_8063F488; other != NULL; other = other->mNext) {
            if (other != effect && other->mMaxSpawnCount > lbl_8063F4BC) {
                lbl_8063F4BC = (other->mMaxSpawnCount + 9) / 10 * 10;
                lbl_8063F4C0 = other;
            }
        }
        if (lbl_8063F4BC != 0) {
            lbl_8063F4B8 = (Unk8020CA38Spawn *)GSmem::allocFromHeap(gUnkHeap2, lbl_8063F4BC * sizeof(Unk8020CA38Spawn));
        }
    }
}

// Prepares a file that was loaded.
void *fn_80206D8C(void *arg0) {
    if (arg0 == NULL) {
        return NULL;
    }
    Unk80206DF4File *file = (Unk80206DF4File *)arg0;
    Unk80206DF4Entry *entries = (Unk80206DF4Entry *)(file + 1);
    if (fn_80205954(file, entries, (Unk802068D0Node *)(entries + file->mCount), file)) {
        return file;
    }
    return NULL;
}

void fn_80206DF4(void *arg0) {
    Unk80206DF4File *file = (Unk80206DF4File *)arg0;
    if (file == NULL) {
        return;
    }
    if (file->mMagic != EFFECT_FILE_MAGIC || file->mVersion != EFFECT_FILE_VERSION) {
        return;
    }
    if (file->mUsers == 0) {
        fn_802068D0((Unk802068D0Node *)((Unk80206DF4Entry *)(file + 1) + file->mCount));
        fn_802069E8(file);
    }
}

// Creates an effect.
_UnkParticleStruct_1 *fn_80206E70(void *arg0, GSparticle *particle) {
    Unk80206DF4File *file = (Unk80206DF4File *)arg0;
    if (file == NULL) {
        return NULL;
    }
    _UnkParticleStruct_1 *effect = new _UnkParticleStruct_1();
    if (effect == NULL) {
        return NULL;
    }
    Unk802068D0Node *node = getNode(file);
    effect->mParticle = particle;
    effect->mFile = file;
    file->mUsers++;
    memset(&effect->mOwner, 0, sizeof(effect->mOwner));
    effect->mNode = node;
    effect->_114.set(0.0f, 0.0f, 0.0f);
    effect->_120.set(0.0f, 0.0f, 0.0f, 1.0f);
    effect->_130.set(1.0f, 1.0f, 1.0f);
    effect->_148 = 8;
    effect->_14C = 0;
    if (lbl_8063F488 != NULL) {
        _UnkParticleStruct_1 *last = lbl_8063F488;
        while (last->mNext != NULL) {
            last = last->mNext;
        }
        last->mNext = effect;
    } else {
        lbl_8063F488 = effect;
    }
    effect->mNext = NULL;
    lbl_8063F4B0 = effect;
    effect->mOwner.mTransform = &effect->_114;
    fn_8020A6B4(&effect->mOwner, (Unk802078B8FC *)node->mData);
    effect->mMaxSpawnCount = fn_80206AE0(node, 4.0f / GSvideo::getInstance()->getRefreshRate());
    fn_80206C24(effect);
    return effect;
}

// Deletes an effect.
void fn_80207018(_UnkParticleStruct_1 *effect) {
    if (effect == NULL) {
        return;
    }
    fn_8020764C(effect);
    if (effect->_14C != 0) {
        GSrender::sInstance->fn_8023B88C(effect->_14C);
        effect->_14C = 0;
    }
    fn_8020A994(&effect->mOwner);
    effect->mFile->mUsers--;
    fn_80206CB8(effect);

    _UnkParticleStruct_1 *other = lbl_8063F488;
    _UnkParticleStruct_1 *prev = NULL;
    while (other != NULL) {
        if (other == effect) {
            break;
        }
        prev = other;
        other = other->mNext;
    }
    if (prev != NULL) {
        prev->mNext = other->mNext;
    } else {
        lbl_8063F488 = other->mNext;
    }
    other->mNext = NULL;
    delete effect;
}

// Starts an effect.
BOOL fn_802070E4(_UnkParticleStruct_1 *effect) {
    static Unk80492288 sStart;

    if (effect == NULL) {
        return FALSE;
    }
    sStart._00 = 1.0f;
    fn_8020764C(effect);
    lbl_8063F4B0 = effect;
    effect->_13c.set(0.0f, 0.0f, 0.0f);
    effect->_148 = (effect->_148 & 0x38) | 5;
    Unk802078B8FC *data = (Unk802078B8FC *)effect->mNode->mData;
    if (data->mFlags & 0x2000) {
        GSrenderTarget::_unkFunc_1(GShierarchyModule::getInstance()->get_138());
        GSrenderTarget::_unkFunc_1(GSmenuModule::getInstance()->get_100());
    }
    if (data->mFlags & 0x800000) {
        GSrenderTarget::_unkFunc_1(GShierarchyModule::getInstance()->get_13c());
    }
    if (data->mFlags & 0x4000) {
        GSrenderTarget::_unkFunc_1(GShierarchyModule::getInstance()->get_144());
        GSrenderTarget::_unkFunc_1(GSmenuModule::getInstance()->get_110());
    }
    if (data->mFlags & 0x1000000) {
        GSrenderTarget::_unkFunc_1(GShierarchyModule::getInstance()->get_148());
    }
    if (data->mFlags & 0x8000) {
        GSrenderTarget::_unkFunc_1(GShierarchyModule::getInstance()->get_14c());
    }
    fn_8020941C(&effect->mOwner, NULL, data, &sStart);
    effect->_14C = 0;
    return TRUE;
}

// Updates an effect.
void fn_8020731C(_UnkParticleStruct_1 *effect, f32 deltaTime) {
    if (effect == NULL) {
        return;
    }
    if (!(effect->_148 & 1)) {
        return;
    }
    if (effect->_148 & 2) {
        return;
    }
    lbl_8063F4B0 = effect;
    u32 old;
    if (effect->_148 & 0x20) {
        old = _UnkClass801FA38C::getInstance()->get_C();
        _UnkClass801FA38C::getInstance()->set_C(lbl_8063F494);
    } else {
        old = _UnkClass801FA38C::getInstance()->get_C();
        _UnkClass801FA38C::getInstance()->set_C(0);
    }
    GSvec velocity = effect->_13c;
    rotateBack(velocity, effect->_120);
    divideByScale(velocity, effect->_130);
    effect->mOwner.mVelocity = velocity;
    f32 count = fn_802099CC(&effect->mOwner, NULL, (Unk802078B8FC *)effect->mNode->mData, deltaTime);
    if (count <= 0.0f) {
        fn_8020764C(effect);
        return;
    }
    _UnkClass801FA38C::getInstance()->set_C(old);
}

// Draws an effect.
void fn_8020752C(GScamera *camera, _UnkParticleStruct_1 *effect) {
    if (effect == NULL) {
        return;
    }
    if (!(effect->_148 & 1)) {
        return;
    }
    if (!(effect->_148 & 4)) {
        return;
    }
    if (!(effect->_148 & 0x18)) {
        return;
    }
    if (effect->mParticle != NULL) {
        GScamera *particleCamera = effect->mParticle->fn_801FA044();
        if (particleCamera != NULL && particleCamera != camera) {
            return;
        }
    }
    s32 target;
    GSrenderTarget *active = GSrenderTarget::getActiveTarget();
    if (active != NULL) {
        target = active->getId();
    } else {
        target = 0;
    }
    if ((effect->_148 & 8) && target != 2) {
        return;
    }
    if ((effect->_148 & 0x10) && target != 4) {
        return;
    }
    lbl_8063F4B0 = effect;
    bool distorts = (((Unk802078B8FC *)effect->mNode->mData)->mFlags & 0x40000000) != 0;
    if (distorts) {
        fn_802044C4();
    }
    lbl_8063F4B4 = false;
    fn_8020A4E0(&effect->mOwner, camera, (Unk802078B8FC *)effect->mNode->mData);
    if (lbl_8063F4B4) {
        effect->_14C = GSrender::sInstance->fn_8023B948(effect);
    }
    if (distorts) {
        fn_802043B0(camera);
    }
}

// Stops an effect.
void fn_8020764C(_UnkParticleStruct_1 *effect) {
    if (effect == NULL) {
        return;
    }
    if (!(effect->_148 & 1)) {
        return;
    }
    lbl_8063F4B0 = effect;
    Unk802078B8FC *data = (Unk802078B8FC *)effect->mNode->mData;
    if (data->mFlags & 0x2000) {
        GSrenderTarget::_unkFunc_2(GShierarchyModule::getInstance()->get_138());
        GSrenderTarget::_unkFunc_2(GSmenuModule::getInstance()->get_100());
    }
    if (data->mFlags & 0x800000) {
        GSrenderTarget::_unkFunc_2(GShierarchyModule::getInstance()->get_13c());
    }
    if (data->mFlags & 0x4000) {
        GSrenderTarget::_unkFunc_2(GShierarchyModule::getInstance()->get_144());
        GSrenderTarget::_unkFunc_2(GSmenuModule::getInstance()->get_110());
    }
    if (data->mFlags & 0x1000000) {
        GSrenderTarget::_unkFunc_2(GShierarchyModule::getInstance()->get_148());
    }
    if (data->mFlags & 0x8000) {
        GSrenderTarget::_unkFunc_2(GShierarchyModule::getInstance()->get_14c());
    }
    fn_8020A640(&effect->mOwner, data);
    effect->_148 &= 0x38;
}

void fn_802077D8(_UnkParticleStruct_1 *effect) {
    if (fn_80207864(effect)) {
        fn_802093CC(&effect->mOwner);
    }
}

f32 fn_80207814(_UnkParticleStruct_1 *effect) {
    if (effect == NULL) {
        return 0.0f;
    }
    if (effect->_148 & 1) {
        return effect->mOwner.mTime;
    }
    return 0.0f;
}

f32 fn_80207840(_UnkParticleStruct_1 *effect) {
    if (effect == NULL || effect->mOwner._FC == NULL) {
        return 0.0f;
    }
    return effect->mOwner._FC->mLifetime;
}

BOOL fn_80207864(_UnkParticleStruct_1 *effect) {
    if (effect == NULL) {
        return FALSE;
    }
    if (effect->_148 & 1) {
        return effect->mOwner._FC->mFlags & 1;
    }
    return FALSE;
}
