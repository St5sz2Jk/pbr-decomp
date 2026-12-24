#include "gs/render/80235A74.hpp"

#include ".unsorted/801FB42C.hpp"
#include ".unsorted/8024052C.hpp"
#include ".unsorted/8025716C.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmenuModule.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/8023EA44.hpp"
#include "gs/render/GSrenderPass.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/scene/GScamera.hpp"
#include "gs/scene/GSlensFlare.hpp"

#include "common.hpp"

Unk80496754 lbl_80496754;

Unk80496754::Unk80496754() : _4(), _8() {}

void Unk80496754::fn_80235A88() {
    new GSprocessModule();
    GSmovieModule *movie = new GSmovieModule(1);
    GShierarchyModule *hierarchy = new GShierarchyModule();
    GSfilterModule *filter = new GSfilterModule(4);
    GSlensFlare *lensFlare = new GSlensFlare();
    GSmenuModule *menu = new GSmenuModule();

    lbl_80496754._4 = new GScamera();
    lbl_80496754._8 = new GScamera();

    GSrenderTarget *target1 = new GSrenderTarget(1, true, true, 0x303060);
    target1->set_c(lbl_80496754._8);
    GSrenderTarget *target2 = new Unk80242A00(2, false, false, 0x006060);
    target2->set_c(lbl_80496754._4);
    GSrenderTarget *target3 = new GSrenderTarget(3, false, true, 0x600060);
    target3->set_c(lbl_80496754._4);
    GSrenderTarget *target4 = new GSrenderTarget(4, false, false, 0x006000);
    target4->set_c(lbl_80496754._4);

    GSrenderPass *moviePass = new GSrenderPass(1, "Movie", 0x8080C0);
    GSrenderPass *capturePass = new GSrenderPass(2, "Capture", 0x80C080);
    GSrenderPass *shadowPass = new GSrenderPass(3, "Shadow", 0x606060);
    GSrenderPass *backgroundPass = new GSrenderPass(5, "Background", 0x804000);
    GSrenderPass *bgDistortionPass = new GSdistortionPass(6, "BG Distortion", 0x0000A0);
    GSrenderPass *opaquePass = new GSrenderPass(7, "Opaque", 0x00C0C0);
    GSrenderPass *translucentPass = new GSrenderPass(8, "Translucent", 0xC08000);
    GSrenderPass *distortionPass = new GSdistortionPass(9, "Distortion", 0xC00000);
    GSrenderPass *translucentPass2 = new GSrenderPass(10, "2nd Translucent", 0xC000C0);
    GSrenderPass *effectPass = new GSrenderPass(12, "2D Effects", 0);
    GSrenderPass *bgMenuPass = new GSrenderPass(4, "BG Menu", 0);
    GSrenderPass *menuPass = new GSrenderPass(11, "Menu", 0);

    movie->set_10(target1->fn_8023B120(moviePass, movie, FALSE));
    hierarchy->set_130(target1->fn_8023B120(capturePass, hierarchy, FALSE));
    menu->set_fc(target1->fn_8023B120(capturePass, menu, FALSE));
    hierarchy->set_134(target1->fn_8023B120(shadowPass, hierarchy, FALSE));

    hierarchy->set_138(target2->fn_8023B120(backgroundPass, hierarchy, FALSE));
    hierarchy->set_13c(target2->fn_8023B120(bgDistortionPass, hierarchy, FALSE));
    hierarchy->set_140(target2->fn_8023B120(opaquePass, hierarchy, FALSE));
    hierarchy->set_144(target2->fn_8023B120(translucentPass, hierarchy, FALSE));
    hierarchy->set_148(target2->fn_8023B120(distortionPass, hierarchy, FALSE));
    hierarchy->set_14c(target2->fn_8023B120(translucentPass2, hierarchy, FALSE));
    lensFlare->set_10(target2->fn_8023B120(distortionPass, lensFlare, FALSE));
    lensFlare->set_14(target2->fn_8023B120(translucentPass2, lensFlare, FALSE));

    u32 filterKey = target3->fn_8023B120(effectPass, filter, FALSE);
    filter->set_14(filterKey);
    GSrenderTarget::_unkFunc_1(filterKey);
    movie->set_14(target3->fn_8023B120(moviePass, movie, FALSE));

    menu->set_104(target4->fn_8023B120(bgMenuPass, menu, FALSE));
    menu->set_100(target4->fn_8023B120(backgroundPass, menu, FALSE));
    menu->set_10c(target4->fn_8023B120(opaquePass, menu, FALSE));
    menu->set_110(target4->fn_8023B120(translucentPass, menu, FALSE));
    u32 menuKey = target4->fn_8023B120(menuPass, menu, FALSE);
    menu->set_108(menuKey);
    GSrenderTarget::_unkFunc_1(menuKey);
    filter->set_10(target4->fn_8023B120(effectPass, filter, FALSE));
}

Unk80496754::~Unk80496754() {
    _UnkSharedTexture *entry;
    GSlistNode *node = mTextures.mHead;
    while (node) {
        entry = (_UnkSharedTexture *)node->mData;
        node = node->sll.mNext;
        entry->mTexture->fn_8023E2D0();
        mTextures.remove(entry);
        delete entry;
    }

    fn_80236664();

    if (_4) {
        delete _4;
    }
    if (_8) {
        delete _8;
    }
}

GStexture *fn_8023623C(u32 format, u16 width, u16 height, bool half, bool shared, u32 arg5) {
    _UnkSharedTexture *found;
    GSlistNode *node = lbl_80496754.mTextures.mHead;
    if (!width && !height) {
        if (!GSrender::sInstance) {
            width = 640;
            height = 480;
        } else {
            GSrender::sInstance->getRenderDimensions(&width, &height);
        }
    }

    if (half) {
        width /= 2;
        height /= 2;
    }

    if (shared) {
        while (node) {
            found = (_UnkSharedTexture *)node->mData;
            if (found->mShared) {
                GStexture *texture = found->mTexture;
                if (width == texture->getWidth() && height == texture->getHeight() &&
                    texture->isCompatibleFormat((GStextureFormat)format)) {
                    found->mRefCount++;
                    return texture;
                }
            }
            node = node->sll.mNext;
        }
    }

    _UnkSharedTexture *entry = new _UnkSharedTexture;
    if (!entry) {
        return NULL;
    }

    GStexture *texture = fn_8023D974(width, height, format, 0, 0, arg5);
    if (!texture) {
        delete entry;
        return NULL;
    }

    fn_8023E3C8(texture, GX_NEAR_MIP_NEAR, GX_NEAR_MIP_NEAR, 2);
    entry->mTexture = texture;
    entry->mShared = shared;
    entry->mRefCount = 1;
    lbl_80496754.mTextures.append(entry);
    return texture;
}

void fn_8023645C(GStexture *texture) {
    GSlistNode *node = lbl_80496754.mTextures.mHead;
    while (node) {
        _UnkSharedTexture *entry = (_UnkSharedTexture *)node->mData;
        if (entry->mTexture == texture) {
            if (--entry->mRefCount == 0) {
                texture->fn_8023E2D0();
                lbl_80496754.mTextures.remove(entry);
                delete entry;
            }
            return;
        }
        node = node->sll.mNext;
    }
}

u32 fn_80236530(s32 targetId, s32 passId, u8 moduleId) {
    GSrenderTarget *target = GSrenderTarget::findTarget(targetId);
    if (!target) {
        return 0;
    }

    GSrenderPass *pass = GSrenderPass::findPass(passId);
    if (!pass) {
        return 0;
    }

    GSrenderModule *module = GSrenderModule::findModule(moduleId);
    if (module) {
        return target->fn_8023B120(pass, module, TRUE);
    }
    return 0;
}

// TODO This and the two functions below never go to the next target: they do not return if there is one.
void fn_802365CC(GSrenderPass *pass) {
    GSrenderTarget *target = GSrenderTarget::getTargetList();
    while (target) {
        target->fn_8023B240(pass);
    }
}

void fn_80236618(GSrenderModule *module) {
    GSrenderTarget *target = GSrenderTarget::getTargetList();
    while (target) {
        target->fn_8023B298(module);
    }
}

void fn_80236664() {
    GSrenderTarget *target = GSrenderTarget::getTargetList();
    while (target) {
        target->fn_8023B2F0();
    }
}
