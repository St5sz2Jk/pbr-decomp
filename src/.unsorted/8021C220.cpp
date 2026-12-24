#include ".unsorted/8021C220.hpp"

#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/8023EA44.hpp"
#include "main.hpp"

#include <revolution/mtx.h>

#include "common.hpp"

s16 lbl_8063D810 = -1; // the user of the effects that are drawn here

// TODO Names
bool lbl_8063F52E; // draw all effects, to check them
bool lbl_8063F52F; // the callbacks are registered
f32 lbl_8063F530;  // the time of the effects that are drawn here
u16 lbl_8063F534;  // 0: runs, 1: one frame forward, 2: stopped
u16 lbl_8063F536;
Unk80219E48 **lbl_8063F538;

static void fn_8021C58C();
static void fn_8021C75C(u32 pass);
u32 fn_8021CA78();

static void fn_8021C220(f32) {
    fn_8021C58C();
}

static void fn_8021C224(GScamera *) {
    if (lbl_8063F52E) {
        fn_8021C75C(fn_8021CA78());
    }
}

static void fn_8021C254() {
    GSprocessModule::getInstance()->fn_8023EB58(fn_8021C220, fn_8021C224, 2, 8);
}

BOOL fn_8021C274(u32 count) {
    lbl_8063F52E = false;
    fn_8021C388();
    if (!lbl_8063F52F) {
        fn_8021C254();
        lbl_8063F52F = true;
    }
    lbl_8063F538 = (Unk80219E48 **)GSmem::allocAndClear((u16)count * sizeof(Unk80219E48 *));
    if (lbl_8063F538 == NULL) {
        lbl_8063F536 = 0;
        return FALSE;
    }
    lbl_8063F536 = count;
    return TRUE;
}

BOOL fn_8021C2EC(u16 index, Unk80219E48File *file) {
    if (index >= lbl_8063F536) {
        return FALSE;
    }
    if (lbl_8063F538[index] != NULL) {
        GSmem::free(lbl_8063F538[index]);
    }
    lbl_8063F538[index] = (Unk80219E48 *)GSmem::alloc(sizeof(Unk80219E48));
    if (lbl_8063F538[index] == NULL) {
        return FALSE;
    }
    lbl_8063F538[index]->fn_80219E48();
    lbl_8063F538[index]->fn_8021A254(file);
    return TRUE;
}

void fn_8021C388() {
    for (u16 i = 0; i < lbl_8063F536; i++) {
        if (lbl_8063F538[i] != NULL) {
            lbl_8063F538[i]->fn_80219FBC();
            GSmem::free(lbl_8063F538[i]);
            lbl_8063F538[i] = NULL;
        }
    }
    if (lbl_8063F538 != NULL) {
        GSmem::free(lbl_8063F538);
        lbl_8063F538 = NULL;
    }
    lbl_8063F536 = 0;
}

void fn_8021C428(u16 index, f32 time, s32 user) {
    if (index < lbl_8063F536 && lbl_8063F538[index] != NULL) {
        lbl_8063F538[index]->fn_8021AA88(time, user);
    }
}

void fn_8021C450(u16 index, s32 user, u32 pass) {
    if (index < lbl_8063F536 && lbl_8063F538[index] != NULL) {
        lbl_8063F538[index]->fn_8021B534(user, pass);
    }
}

void fn_8021C478(u16 index) {
    if (index < lbl_8063F536 && lbl_8063F538[index] != NULL) {
        lbl_8063F538[index]->fn_80219FBC();
        GSmem::free(lbl_8063F538[index]);
        lbl_8063F538[index] = NULL;
    }
}

// Returns the index of the first free entry, or -1.
s32 fn_8021C4D8() {
    for (u16 i = 0; i < lbl_8063F536; i++) {
        if (lbl_8063F538[i] == NULL) {
            return i;
        }
        if (lbl_8063F538[i]->mAnimations == NULL) {
            return i;
        }
    }
    return -1;
}

s32 fn_8021C52C(u16 index) {
    if (index >= lbl_8063F536) {
        return -1;
    }
    if (lbl_8063F538[index] == NULL) {
        return -1;
    }
    return lbl_8063F538[index]->fn_8021BBE4();
}

void fn_8021C564(u16 index, s32 user) {
    if (index < lbl_8063F536 && lbl_8063F538[index] != NULL) {
        lbl_8063F538[index]->fn_8021BE4C(user);
    }
}

static void fn_8021C58C() {
    for (u16 i = 0; i < lbl_8063F536; i++) {
        if (lbl_8063F538[i] != NULL && lbl_8063F538[i]->mAnimations != NULL) {
            lbl_8063F538[i]->fn_8021BF88();
        }
    }
}

static void fn_8021C5F0() {
    lbl_8063F530 += GSvideo::getInstance()->getDeltaTime();
    for (u16 i = 0; i < lbl_8063F536; i++) {
        if (lbl_8063F538[i] != NULL) {
            fn_8021C428(i, lbl_8063F530, lbl_8063D810);
        }
    }
}

static void fn_8021C69C() {
    for (u16 i = 0; i < lbl_8063F536; i++) {
        if (lbl_8063F538[i] != NULL) {
            fn_8021C428(i, lbl_8063F530, lbl_8063D810);
        }
    }
    if (lbl_8063F536 != 0 && lbl_8063F538[0] != NULL && lbl_8063F538[0]->mAnimations != NULL) {
        u32 frameRate = lbl_8063F538[0]->mAnimations->mFrameRate;
        if (frameRate >= 1) {
            lbl_8063F530 += 1.0f / (f32)frameRate;
        }
    }
}

// Draws the axes and all effects.
static void fn_8021C75C(u32 pass) {
    if (!lbl_8063F52E) {
        return;
    }
    if (pass != fn_8021CA78()) {
        return;
    }
    switch (lbl_8063F534) {
        case 0: fn_8021C5F0(); break;
        case 1:
            fn_8021C69C();
            lbl_8063F534 = 2;
            break;
        case 2:
        default: break;
    }

    GSrender *render = GSrender::sInstance;
    GSmtx mtx;
    MTXRotRad(mtx, 'Y', -PI / 2.0f);
    MTXTransApply(mtx, mtx, 0.0f, 0.1f, 0.0f);
    render->getModelViewStack()->push(&mtx);
    render->fn_802380BC(fn_8023CF1C(0));
    render->setCullMode(GX_CULL_NONE);
    render->setPrimitiveType(GX_LINES);
    render->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    render->setLineWidth(6, GX_TO_ZERO);
    render->fn_8023352C(6);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(255, 0, 0, 255);
    GXPosition3f32(10.0f, 0.0f, 0.0f);
    GXColor4u8(255, 0, 0, 255);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(0, 255, 0, 255);
    GXPosition3f32(0.0f, 10.0f, 0.0f);
    GXColor4u8(0, 255, 0, 255);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(0, 0, 255, 255);
    GXPosition3f32(0.0f, 0.0f, 10.0f);
    GXColor4u8(0, 0, 255, 255);
    render->fn_80233580();

    u32 triangleCount = 0;
    u32 size = 0;
    for (u16 i = 0; i < lbl_8063F536; i++) {
        if (lbl_8063F538[i] != NULL) {
            if (lbl_8063F538[i]->mLoaded == true && lbl_8063F538[i]->mAnimations != NULL) {
                lbl_8063F538[i]->mAnimations->mLoopMode = 1;
            }
            fn_8021C450(i, lbl_8063D810, pass);
            triangleCount += lbl_8063F538[i]->fn_8021BF78();
            size += lbl_8063F538[i]->fn_8021BF80();
        }
    }
    render->getModelViewStack()->pop();
}

u32 fn_8021CA78() {
    return 2;
}
