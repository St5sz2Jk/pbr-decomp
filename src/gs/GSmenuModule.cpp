#include "gs/GSmenuModule.hpp"

#include ".unsorted/80204058.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSlight.hpp"

#include <cstring>

#include "common.hpp"

extern GSmeshRenderSettings *sLastMeshRenderSettings;
extern GSmaterialData *lbl_8063F3AC;
extern u8 lbl_8063F3B0;

// The scene of the menu objects that have none: one object with a light
static GSnodeData sRootNodeData;
static GSlightData sLightData;
static GSobjectData sObjectData;
static GSenvData sEnvData;
static GSsceneData sSceneData;
static GSobjectData *sObjectList[1];

GSmenuModule *GSmenuModule::sInstance;

GSmenuModule::GSmenuModule()
    : GSrenderModule("menu"),
      mObjectList(),
      mTextCount(),
      _fc(),
      _100(),
      _104(),
      _108(),
      _10c(),
      _110(),
      mDefaultScene(),
      mScene(),
      mSortCamera() {
    sInstance = this;
    memset(mTexts, 0, sizeof(mTexts));

    sLightData.mName = "Menu World Light";
    sLightData.mIndex = 1;
    sLightData.mLightFlags = 0x1d;

    sRootNodeData.mName = "Menu Root Null";
    sRootNodeData.mIndex = 0;
    sRootNodeData.mFirstChild = &sLightData;

    sObjectData.mName = "Menu";
    sObjectData.mNodeCount = 2;
    sObjectData.mRootNode = &sRootNodeData;
    sObjectList[0] = &sObjectData;

    sEnvData._18 = &sLightData;
    sEnvData._20 = &sLightData;
    sEnvData._1c = &sLightData;
    sEnvData.mFogEnable = false;

    sSceneData.mObjectList = sObjectList;
    sSceneData.mObjectCount = 1;
    sSceneData.mEnvData = &sEnvData;

    mDefaultScene = new GSscene(&sSceneData);
    if (mDefaultScene) {
        GSobject *object = mDefaultScene->getObject(0);
        if (object) {
            GSlight *light = object->getLight(0);
            if (light) {
                light->setLocalTranslation(GSvec(0.f, 100.f, 100.f));
            }
        }
    }

    fn_80253C28(100);
}

GSmenuModule::~GSmenuModule() {
    if (mDefaultScene) {
        delete mDefaultScene;
        mDefaultScene = NULL;
    }
    sInstance = NULL;
}

// TODO Sorts the object list along the camera's view direction, like GShierarchyModule::fn_80200F00
void GSmenuModule::fn_8020313C(GScamera *camera) {
    if (!mObjectList.mHead) {
        return;
    }
    if (mObjectList.mHead == mObjectList.mTail) {
        return;
    }

    GSvec eye = camera->_1ac;
    GSvec forward;
    VECSubtract(&camera->_1c4, &eye, &forward);
    VECNormalize(&forward, &forward);

    if (mObjectList.mHead) {
        GSlistNode *next;
        bool hasEnv;
        for (GSlistNode *node = mObjectList.mHead; node; node = next) {
            static_cast<GSobject *>(node->mData)->fn_801F95D8(camera);
            next = node->dll.mNext;

            f32 depth = static_cast<GSobject *>(node->mData)->fn_801F94C8(&eye, &forward);
            hasEnv = false;
            GSscene *scene = static_cast<GSobject *>(node->mData)->getParentScene();
            if (scene && scene->getEnvData()) {
                hasEnv = true;
            }

            GSlistNode *curr;
            GSlistNode *pos = node;
            for (curr = node->dll.mPrev; curr; curr = curr->dll.mPrev) {
                GSobject *other = static_cast<GSobject *>(curr->mData);
                bool otherHasEnv = false;
                GSscene *otherScene = other->getParentScene();
                if (otherScene && otherScene->getEnvData()) {
                    otherHasEnv = true;
                }
                if (otherHasEnv == hasEnv) {
                    if (other->fn_801F94C8(&eye, &forward) < EPSILON + depth) {
                        break;
                    }
                } else if (!otherHasEnv && hasEnv) {
                    break;
                }
                pos = curr;
            }

            if (pos != node) {
                // TODO "remove" inline
                GSlistNode *nodePrev = node->dll.mPrev;
                GSlistNode *nodeNext = node->dll.mNext;
                if (nodeNext) {
                    nodeNext->dll.mPrev = nodePrev;
                } else {
                    mObjectList.mTail = nodePrev;
                }
                if (nodePrev) {
                    nodePrev->dll.mNext = nodeNext;
                } else {
                    mObjectList.mHead = nodeNext;
                }

                // TODO "insert before" inline
                GSlistNode *posPrev = pos->dll.mPrev;
                pos->dll.mPrev = node;
                node->dll.mNext = pos;
                node->dll.mPrev = posPrev;
                if (posPrev) {
                    posPrev->dll.mNext = node;
                } else {
                    mObjectList.mHead = node;
                }
            }
        }
    }
}

void GSmenuModule::fn_80236AE0() {
    mSortCamera = NULL;
}

void GSmenuModule::update(f32 deltaTime) {
    if (GSrender::sInstance->_unkCondition1()) {
        deltaTime = 0.f;
    }

    u32 active = fn_80253CE0(deltaTime);
    if (active != GSrenderTarget::_unkFunc_3(_104)) {
        if (active) {
            GSrenderTarget::_unkFunc_1(_104);
        } else {
            GSrenderTarget::_unkFunc_2(_104);
        }
    }
}

void GSmenuModule::fn_80236AE4(GScamera *camera) {
    u32 key = GSrenderTarget::getActiveKey();

    if (key == _fc) {
        bool fogEnabled = GSrender::sInstance->isFogEnabled();
        if (fogEnabled) {
            GSrender::sInstance->setFogEnabled(false);
        }
        fn_80203CA4(camera);
        if (fogEnabled) {
            GSrender::sInstance->setFogEnabled(true);
        }
        return;
    }

    GSscene *prevScene = GShierarchyModule::sInstance->getCurrentScene();
    if (mScene) {
        GShierarchyModule::setCurrentScene(mScene);
    } else {
        GShierarchyModule::setCurrentScene(mDefaultScene);
    }

    u32 key104 = _104;
    if (key == key104 || key == _108) {
        GSrender::sInstance->fn_80234BF8(0.f, 0.f, 640.f, 480.f, 0.f, 100000.f);
        fn_80253D2C(key == key104);
    } else if (key == _100 || key == _10c || key == _110) {
        bool opaque = key != _110;
        sLastMeshRenderSettings = NULL;
        lbl_8063F3AC = NULL;
        lbl_8063F3B0 = 0;
        GSrender::sInstance->fn_802332DC(camera);

        if (mSortCamera != camera) {
            fn_8020313C(camera);
            mSortCamera = camera;
        }

        GSlistNode *node;
        if (opaque) {
            for (node = mObjectList.mHead; node; node = node->dll.mNext) {
                static_cast<GSobject *>(node->mData)->fn_801F7DEC(camera, true);
            }
        } else {
            for (node = mObjectList.mTail; node; node = node->dll.mPrev) {
                static_cast<GSobject *>(node->mData)->fn_801F7DEC(camera, false);
            }
        }

        for (node = mObjectList.mHead; node; node = node->dll.mNext) {
            GSrender::sInstance->setEfbUpdate(true, false, false);
            GSrender::sInstance->setDstAlpha(false, 255);
            GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
            GSrender::sInstance->setTevSwapModTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
            GSrender::sInstance->setNumChannels(0);
            static_cast<GSobject *>(node->mData)->fn_801F8BE8(camera);
        }

        if (key != _10c) {
            fn_802046E0(camera);
        }

        sLastMeshRenderSettings = NULL;
        lbl_8063F3AC = NULL;
        lbl_8063F3B0 = 0;
    }

    GShierarchyModule::setCurrentScene(prevScene);
}

void GSmenuModule::fn_80203810(GSobject *object) {
    sInstance->mObjectList.append(object);

    u16 particleCount = object->getParticleCount();
    for (u16 i = 0; i < particleCount; i++) {
        GSparticle *particle = object->getParticle(i);
        if (particle && particle->get_138()) {
            particle->get_138()->_148 |= (1 << 4);
        }
    }
}

void GSmenuModule::fn_80203950(GSobject *object) {
    u16 particleCount = object->getParticleCount();
    for (u16 i = 0; i < particleCount; i++) {
        GSparticle *particle = object->getParticle(i);
        if (particle && particle->get_138()) {
            particle->get_138()->_148 &= ~(1 << 4);
        }
    }

    sInstance->mObjectList.remove(object);
}

GStexture *
GSmenuModule::fn_80203A68(const u16 *text, u32 fontId, const GScolor<u8> *color, const GScolor<u8> *background) {
    GStextureFormat format;
    if (color->r == color->g && color->g == color->b && background->r == background->g &&
        background->g == background->b) {
        format = GS_CTF_R8;
    } else {
        format = GS_TF_RGB565;
    }

    _UnkMenuText *entry = sInstance->mTexts;
    for (s32 i = 0; i < 8; i++, entry++) {
        if (!entry->mText) {
            u32 size = fn_802503B8(text, 1, 1);
            u16 height = size >> 16;
            u16 width = size & 0xffff;
            if (height == 0) {
                height = 20;
            }

            GStexture *texture = fn_8023D974((u16)(width + 2), (u16)(height + 2), format, 0, 0, true);
            if (!texture) {
                return NULL;
            }

            entry->mTexture = texture;
            entry->mType = 1;
            entry->mText = text;
            entry->mFont = fontId;
            entry->mWidth = width;
            entry->mHeight = height;
            entry->mColor = *color;
            entry->mBackground = *(const GXColor *)background;
            GSrenderTarget::_unkFunc_1(sInstance->_fc);
            sInstance->mTextCount++;
            return texture;
        }
    }

    return NULL;
}

void GSmenuModule::fn_80203BFC(GStexture *texture) {
    _UnkMenuText *entry = sInstance->mTexts;
    for (s32 i = 0; i < 8; i++, entry++) {
        if (entry->mText && entry->mTexture == texture) {
            GSrenderTarget::_unkFunc_2(sInstance->_fc);
            entry->mText = NULL;
            sInstance->mTextCount--;
            break;
        }
    }
    texture->fn_8023E2D0();
}

void GSmenuModule::fn_80203CA4(GScamera *camera) {
    if (mTextCount == 0) {
        return;
    }

    bool rendered = false;
    GXColor clearColor;
    clearColor = GSrender::sInstance->getClearColor();

    _UnkMenuText *entry = mTexts;
    for (s32 i = 0; i < 8; i++, entry++) {
        if (entry->mText) {
            u16 width = entry->mTexture->getWidth();
            u16 height = entry->mTexture->getHeight();
            GSrender::sInstance->fn_80235204(1, 1.f, 1.f, u16tof32(width) - 2.f, u16tof32(height) - 2.f);
            GSrender::sInstance->fn_80235178(true, 1, 1, width - 2, height - 2);

            bool colorDiffers = entry->mBackground.r != clearColor.r || entry->mBackground.g != clearColor.g ||
                                entry->mBackground.b != clearColor.b;
            bool alphaDiffers = entry->mBackground.a != clearColor.a;
            if (colorDiffers || alphaDiffers) {
                GSrender::sInstance->setClearColor(entry->mBackground);
                GSrender::sInstance->fn_8023481C(colorDiffers, alphaDiffers, false);
                GSrender::sInstance->setClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
            }

            GSrender::sInstance->fn_80234FE0(0.f,
                                             0.f,
                                             u16tof32(entry->mWidth),
                                             u16tof32(entry->mHeight),
                                             0.f,
                                             100000.f);

            switch (entry->mType) {
                case 0: fn_80250134(entry->mMessage, 0, 0, 0, 0, entry->getColorValue()); break;
                case 1: fn_802501AC(entry->mText, entry->mFont, 0, 0, 0, 0, entry->getColorValue()); break;
                case 2: fn_80250420(entry->mText, 0, 0, entry->mColor, entry->mScale, entry->mFont); break;
            }

            GSrender::sInstance->setEfbUpdate(true, true, true);
            GSrender::sInstance->fn_8023F5E8(entry->mTexture, entry->mTexture->getTextureFormat(), 0, 1);
            GSrenderTarget::_unkFunc_2(_fc);
            entry->mText = NULL;
            rendered = true;
        }
    }

    mTextCount = 0;
    if (rendered) {
        GSrender::sInstance->setFlag(GS_RENDER_INVALIDATE_TEXTURE_CACHE | (1 << 2));
        GSrender::sInstance->fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
        GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);
    }
}
