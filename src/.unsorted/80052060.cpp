#include ".unsorted/80052060.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80032FE8.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8007CFB0.hpp"
#include ".unsorted/8013F044.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/801E07E8.hpp"
#include ".unsorted/801FB42C.hpp"
#include ".unsorted/80225E44.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/8024052C.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8025716C.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmenuModule.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/render/8023B9F4.hpp"
#include "gs/scene/GSlensFlare.hpp"
#include "gs/scene/GSparticle.hpp"
#include "main.hpp"

#include <math.h>
#include <revolution.h>

#include "common.hpp"

extern f32 lbl_8063D988;

// Values of Unk80475338::mBackgroundState.
enum {
    BACKGROUND_NONE   = 0,
    BACKGROUND_LOADED = 1,
    BACKGROUND_SHOWN  = 2,
};

// TODO State of the title.
/* 0x8063EB28 */ static s32 lbl_8063EB28;
/* 0x8063EB2C */ static u32 lbl_8063EB2C;
/* 0x8063EB30 */ static u32 lbl_8063EB30;
/* 0x8063EB38 */ static f64 lbl_8063EB38;
/* 0x8063EB40 */ static u32 lbl_8063EB40;
/* 0x8063EB44 */ static Unk8015F690 *lbl_8063EB44;
/* 0x8063EB48 */ static u8 lbl_8063EB48;
/* 0x8063EB49 */ static u8 lbl_8063EB49;
/* 0x8063EB4C */ static u32 lbl_8063EB4C;

/* 0x80475338 */ Unk80475338 lbl_80475338;
/* 0x8063D488 */ Unk80475338 *lbl_8063D488 = &lbl_80475338;
/* 0x8063D48C */ static u8 lbl_8063D48C = 1;
/* 0x8063D48D */ static u8 lbl_8063D48D = 1;
/* 0x8063D48E */ static u8 lbl_8063D48E = 1;

// No layout.
#define LAYOUT_NONE -1
/* 0x8040ACB0 */ static s16 lbl_8040ACB0[16] = {
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
};
/* 0x804753B0 */ static void *lbl_804753B0[16];

/* 0x8063EB50 */ static FloorModule_MenuTitle lbl_8063EB50;
/* 0x80475408 */ static Unk80225E44 lbl_80475408(2000, &lbl_8063EB50);

// TODO Name: returns count, a number of frames at 60 frames a second, scaled to the frame rate of the game.
static inline int scaleFrameCount(f32 count) {
    return 0.5f + count * lbl_8063D988;
}

// TODO Name: applies the announcer's voice setting, and turns the pointer off when the Wii Remote is held sideways.
static inline void applySettings() {
    Unk8015F690 *settings = fn_8015F690();
    fn_8000D810(fn_8000C7E8(), settings->_45);
    if (settings->_4c == 2) {
        GSinputManager::sInstance->disableAllChannels();
    } else {
        GSinputManager::sInstance->enableAllChannels();
    }
}

FloorModule_MenuTitle::FloorModule_MenuTitle() {}

FloorModule_MenuTitle::~FloorModule_MenuTitle() {}

void FloorModule_MenuTitle::fn_8000A810(u32 floorId, u32) {}

static void fn_80053770();
static void fn_80053C48(s16 handle, Unk8025402C *element);
static void fn_80053D24(s16 handle, Unk802540F8 *element);
static void fn_80053DF4(s16 handle, Unk8025402C *element);
static void fn_80053FE8(s16 handle, Unk8025402C *element);
static void fn_80054054(s16 handle, Unk802540F8 *element);
static void fn_800540C4(s16 handle, Unk8025402C *element);
static void fn_80054154(s16 handle, Unk802540F8 *element);
static void fn_80054200(s16 handle);
static void fn_80054210(s16 handle, Unk8025402C *element);
static void fn_800543C0(s16 handle, Unk802540F8 *element);

// TODO Loads the title.
void FloorModule_MenuTitle::fn_8000A814(u32 floorId, u32) {
    GSfsys::loadFsys(1000);
    lbl_8063EB4C = 0;
    lbl_8063EB2C = 0;
    if (lbl_8063D48C) {
        lbl_8063EB28 = fn_80253F6C(NULL, fn_80053770, -1);
        lbl_804753B0[0] = fn_80055D98(1000, 0x0B3E1A00);
        lbl_804753B0[1] = fn_80055D98(14, 0x044C1A00);
        lbl_804753B0[2] = fn_80055D98(14, 0x19A51A00);
        lbl_804753B0[3] = fn_80055D98(1000, 0x0B3C1A00);
        lbl_804753B0[4] = fn_80055D98(1000, 0x0B3D1A00);
        lbl_804753B0[5] = fn_80055D98(1000, 0x27611A00);
        lbl_8040ACB0[0] = fn_80253C38(lbl_804753B0[0], NULL, fn_80053C48, fn_80053D24, 0xFFFFFFFF, 0, TRUE, 0);
        lbl_8040ACB0[1] = fn_80253C38(lbl_804753B0[1], NULL, fn_80053FE8, fn_80054054, 0xFFFFFFFF, 0, TRUE, 0);
        lbl_8040ACB0[2] = fn_80253C38(lbl_804753B0[2], NULL, fn_800540C4, fn_80054154, 0xFFFFFFFF, 0, TRUE, 0);
        lbl_8040ACB0[3] = fn_80253C38(lbl_804753B0[3], fn_80054200, fn_80054210, fn_800543C0, 0xFFFFFFFF, 0, TRUE, 0);
        lbl_8040ACB0[4] = fn_80253C38(lbl_804753B0[4], NULL, fn_80053DF4, NULL, 0xFFFFFFC0, 0, TRUE, 0);
        lbl_8040ACB0[5] = fn_80253C38(lbl_804753B0[5], NULL, NULL, NULL, 0xFFFFFFFF, 0, TRUE, 0);
    }
    fn_80057558();
    fn_800576B0();
    if (lbl_8063D48E) {
        lbl_8063EB2C = 13;
        lbl_8063D48E = 0;
        lbl_8063D488->fn_80055280();
        lbl_8063D488->fn_80054A34(0);
        lbl_8063EB48 = 1;
    } else {
        lbl_8063EB2C = 14;
        fn_800562BC();
        if (!lbl_8063D48C) {
            lbl_8063EB2C = 52;
        } else {
            lbl_8063D488->fn_80054A34(0);
        }
    }
    lbl_8063D488->fn_80054498();
    fn_80162FD4();
    fn_80007564(1);
    fn_80162940(609, 1, true);
}

// TODO Runs the states of the title from 14.
void FloorModule_MenuTitle::fn_8000A91C(u32 floorId, u32) {
    if (GSrender::sInstance->getHomeMenuActive() || GSrender::sInstance->_unkCondition1()) {
        return;
    }
    u32 input = fn_80059A6C(0x80000000, 0, 0, 1);
    switch (lbl_8063EB2C) {
        case 14:
            fn_80007564(1);
            fn_800563EC(3, FALSE);
            if (lbl_8063D488->fn_800547F4() != NULL) {
                lbl_8063D488->fn_800547F4()->startAnimation(0, 0, 0.0f, 1.0f, false, false, false);
                lbl_8063D488->fn_800552D8();
                lbl_8063D488->fn_80054994(TRUE);
                lbl_8063EB2C = 15;
                lbl_8063EB38 = GSrender::sInstance->getTime();
            }
            break;
        case 15:
            if (GSrender::sInstance->getTime() - lbl_8063EB38 >= 2.4) {
                if (lbl_8063D48C) {
                    lbl_8063D488->fn_80054E58();
                    lbl_8063D488->fn_80055278()->startAnimation(0, 0, 0.0f, 1.0f, false, false, false);
                }
                lbl_8063EB2C = 16;
            }
            break;
        case 16:
            if (lbl_8063D488->fn_800547F4()->fn_801F5F4C()) {
                lbl_8063D488->fn_800547F4()->startAnimation(1, 1, 0.0f, 1.0f, false, false, false);
                lbl_8063EB2C = 17;
                lbl_8063EB38 = GSrender::sInstance->getTime();
            }
            break;
        case 17:
            if (lbl_8063D488->fn_80055278()->fn_801F5F4C()) {
                lbl_8063D488->fn_80055278()->startAnimation(1, 1, 0.0f, 1.0f, false, false, false);
                lbl_8063EB2C = 18;
                lbl_8063D488->fn_800547FC();
            }
            break;
        case 18:
            if (lbl_8063D488->fn_8005498C()->fn_801F5F4C()) {
                lbl_8063D488->fn_8005498C()->startAnimation(1, 1, 0.0f, 1.0f, false, false, false);
                lbl_8063EB2C = 19;
                fn_8005A440();
            }
            break;
        case 19:
            fn_80007564(1);
            if (input) {
                lbl_8063D488->fn_800547F4()->startAnimation(2, 0, 0.0f, 1.0f, false, false, false);
                lbl_8063D488->fn_8005498C()->startAnimation(2, 0, 0.0f, 1.0f, false, false, false);
                lbl_8063EB2C = 20;
                fn_8005A4CC(1);
                fn_80056458(FALSE);
                fn_80253DF0(lbl_8040ACB0[6], 8, 1);
                fn_80253DB0(lbl_8040ACB0[6], 0, 0);
            } else if (GSrender::sInstance->getTime() - lbl_8063EB38 >= 57.0 && !fn_8005755C()) {
                lbl_8063EB2C = 21;
                fn_80056274();
                fn_80056458(TRUE);
            }
            break;
        case 21:
            if (fn_800562F8()) {
                lbl_8063D488->fn_80054994(FALSE);
                lbl_8063D488->fn_80054914();
                lbl_8063D488->fn_80055064();
                if (lbl_8063EB49) {
                    fn_80259844(500);
                }
                fn_80259798(500, true, false, true, NULL);
                fn_802598A0(500);
                lbl_8063EB49 = 1;
                fn_800562BC();
                lbl_8063EB2C = 22;
            }
            break;
        case 22:
            if (fn_800562F8()) {
                lbl_8063EB2C = 25;
            }
            break;
        case 25:
            if (input) {
                fn_80056274();
                lbl_8063EB2C = 27;
            } else if (fn_80259938(500) != 1) {
                lbl_8063EB2C = 27;
                fn_80056274();
            }
            break;
        case 27:
            lbl_8063EB2C = 23;
            fn_80259844(500);
            lbl_8063EB49 = 0;
            break;
        case 23:
            if (fn_800562F8()) {
                lbl_8063D488->fn_80054A34(0);
                lbl_8063D488->fn_80054E58();
                lbl_8063D488->fn_80055278()->startAnimation(1, 1, 0.0f, 1.0f, false, false, false);
                lbl_8063D488->fn_800547FC();
                lbl_8063D488->fn_8005498C()->startAnimation(1, 1, 0.0f, 1.0f, false, false, false);
                lbl_8063D488->fn_80054994(TRUE);
                fn_800563EC(3, FALSE);
                fn_800562BC();
                lbl_8063EB2C = 24;
            }
            break;
        case 24:
            if (fn_800562F8()) {
                lbl_8063EB2C = 19;
                lbl_8063EB38 = GSrender::sInstance->getTime();
            }
            break;
        case 20:
            if (lbl_8063D488->fn_800547F4()->fn_801F5F4C()) {
                lbl_8063EB2C = 29;
                fn_80055EB4(FALSE);
                fn_800563EC(4, FALSE);
                fn_8015D500(TRUE);
                fn_8013F044();
                fn_80007564(0);
            }
            break;
        case 30:
            if (lbl_8063EB30 == 0) {
                lbl_8063EB2C = 31;
            } else {
                lbl_8063EB30--;
                if (input) {
                    lbl_8063EB2C = 31;
                }
            }
            break;
        case 31:
            if (lbl_8063EB44 == NULL) {
                lbl_8063EB44 = fn_8015F690();
            }
            fn_80253DF0(lbl_8040ACB0[4], 8, 1);
            switch (lbl_8063EB44->_4c) {
                case 0:  fn_80253DB0(lbl_8040ACB0[4], 0, 0); break;
                case 1:  fn_80253DB0(lbl_8040ACB0[4], 2, 0); break;
                default: fn_80253DB0(lbl_8040ACB0[4], 4, 0); break;
            }
            lbl_8063EB4C = 0x50A1;
            lbl_8063EB2C = 32;
            break;
        case 32:
            if (fn_80253DD0(lbl_8040ACB0[4]) == 3) {
                lbl_8063EB2C = 33;
            }
            break;
        case 33:
            if (input) {
                switch (lbl_8063EB44->_4c) {
                    case 0:  fn_80253DB0(lbl_8040ACB0[4], 1, 0); break;
                    case 1:  fn_80253DB0(lbl_8040ACB0[4], 3, 0); break;
                    default: fn_80253DB0(lbl_8040ACB0[4], 5, 0); break;
                }
                lbl_8063EB2C = 34;
            }
            break;
        case 34:
            if (fn_80253DD0(lbl_8040ACB0[4]) == 3) {
                fn_80253DF0(lbl_8040ACB0[4], 8, 0);
                lbl_8063EB2C = 44;
            }
            break;
        case 35:
            if (lbl_8063EB30 == 0) {
                lbl_8063EB2C = 36;
                fn_80253DF0(lbl_8040ACB0[5], 8, 1);
                fn_80253DB0(lbl_8040ACB0[5], 0, 0);
            } else {
                lbl_8063EB30--;
                if (input) {
                    lbl_8063EB2C = 36;
                    fn_80253DF0(lbl_8040ACB0[5], 8, 1);
                    fn_80253DB0(lbl_8040ACB0[5], 0, 0);
                }
            }
            break;
        case 36:
            if (fn_80253DD0(lbl_8040ACB0[5]) == 3) {
                lbl_8063EB2C = 37;
                lbl_8063EB30 = 0;
            }
            break;
        case 37: {
            fn_800598F8(0, 0);
            Unk80058FD4 quad;
            quad._00[0] = quad._00[3] = 32.0f;
            quad._00[1] = quad._00[2] = 608.0f;
            quad._10[0] = quad._10[1] = 32.0f;
            quad._10[2] = quad._10[3] = 448.0f;
            fn_80059A3C(50, &quad);
            if ((u16)fn_80059A6C(0x800038, 1, 0, 1) == 50) {
                lbl_8063EB30++;
            }
            if (lbl_8063EB30 == scaleFrameCount(60.0f)) {
                lbl_8063EB2C = 38;
            }
            break;
        }
        case 38:
            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                fn_80253DB0(lbl_8040ACB0[5], 1, 0);
                lbl_8063EB2C = 39;
            }
            break;
        case 39:
            if (fn_80253DD0(lbl_8040ACB0[5]) == 3) {
                fn_80253DF0(lbl_8040ACB0[5], 8, 0);
                if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                    fn_80253DF0(lbl_8040ACB0[3], 8, 1);
                    fn_80253DB0(lbl_8040ACB0[3], 8, 0);
                    lbl_8063EB2C = 40;
                    lbl_8063EB30 = 0;
                }
            }
            break;
        case 40:
            if (fn_80253DD0(lbl_8040ACB0[3]) == 3) {
                lbl_8063EB2C = 41;
                fn_800598F8(0, 0);
            }
            break;
        case 41: {
            if (lbl_8063EB30 == 1 && fn_80059A6C(0x4000000, 0, 0, 1)) {
                lbl_8063EB30 = 2;
                break;
            }
            u32 button = fn_80059A6C(0x38, 0, 0, 1);
            if (button & 0x80000000) {
                if (lbl_8063EB30 == 2) {
                    switch ((u16)button) {
                        case 1:
                            fn_80253DB0(lbl_8040ACB0[3], 3, 0);
                            lbl_8063EB2C = 42;
                            fn_8005A4CC(1);
                            break;
                        case 2:
                            fn_80253DB0(lbl_8040ACB0[3], 4, 0);
                            lbl_8063EB2C = 42;
                            fn_8005A4CC(1);
                            break;
                        case 3:
                            fn_80253DB0(lbl_8040ACB0[3], 5, 0);
                            lbl_8063EB2C = 42;
                            fn_8005A4CC(1);
                            break;
                    }
                }
            } else {
                switch (button) {
                    case 1:
                        fn_80253DB0(lbl_8040ACB0[3], 0, 0);
                        fn_8005A4CC(3);
                        if (lbl_8063EB30 == 0) {
                            lbl_8063EB30 = 1;
                        }
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040ACB0[3], 1, 0);
                        fn_8005A4CC(3);
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040ACB0[3], 2, 0);
                        fn_8005A4CC(3);
                        break;
                }
            }
            break;
        }
        case 42:
            if (fn_80253DD0(lbl_8040ACB0[3]) == 3) {
                switch (lbl_8063EB30) {
                    case 2: lbl_8063EB30 = 3; break;
                    case 3:
                        if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                            fn_80253DB0(lbl_8040ACB0[3], 7, 0);
                            lbl_8063EB2C = 43;
                        }
                        break;
                }
            }
            break;
        case 43:
            if (fn_80253DD0(lbl_8040ACB0[3]) == 3) {
                fn_80253DF0(lbl_8040ACB0[3], 8, 0);
                lbl_8063EB2C = 44;
            }
            break;
        case 44: {
            u32 isShown;
            fn_80253E4C(lbl_8040ACB0[1], 8, &isShown);
            if (!isShown) {
                fn_80253DF0(lbl_8040ACB0[1], 8, 1);
                fn_80253DF0(lbl_8040ACB0[2], 8, 1);
                fn_80253DB0(lbl_8040ACB0[1], 5, 0);
                fn_80253DB0(lbl_8040ACB0[2], 0, 0);
            }
            fn_80253DF0(lbl_8040ACB0[0], 8, 1);
            fn_80253DB0(lbl_8040ACB0[0], 8, 0);
            lbl_8063EB2C = 45;
            fn_800598F8(0, 0);
            fn_800599C8(1, 0, 0, 2, 3, 0);
            fn_800599C8(2, 0, 1, 0, 99, 0);
            fn_800599C8(3, 1, 0, 99, 0, 0);
            fn_800599C8(99, 2, 3, 0, 0, 0);
            lbl_8063EB4C = 0x2E55;
            break;
        }
        case 45:
            if (fn_80253DD0(lbl_8040ACB0[0]) == 3) {
                lbl_8063EB2C = 46;
                fn_80054490(0);
                fn_80054490(1);
                fn_80054490(2);
                fn_80054490(3);
            }
            break;
        case 46: {
            u32 button = fn_80059A6C(0x29, 1, 0, 1);
            if (button & 0x80000000) {
                switch ((u16)button) {
                    case 1:
                        fn_80253DB0(lbl_8040ACB0[0], 3, 0);
                        fn_80253DB0(lbl_8040ACB0[1], 6, 0);
                        lbl_8063EB2C = 47;
                        lbl_8063EB40 = 1;
                        fn_8005A4CC(1);
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040ACB0[0], 4, 0);
                        fn_80253DB0(lbl_8040ACB0[1], 6, 0);
                        lbl_8063EB2C = 47;
                        lbl_8063EB40 = 2;
                        fn_8005A4CC(1);
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040ACB0[0], 5, 0);
                        fn_80253DB0(lbl_8040ACB0[1], 6, 0);
                        lbl_8063EB2C = 47;
                        lbl_8063EB40 = 3;
                        fn_8005A4CC(1);
                        break;
                    case 99:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8040ACB0[0], 6, 0);
                        fn_80253DB0(lbl_8040ACB0[1], 1, 0);
                        lbl_8063EB2C = 47;
                        lbl_8063EB40 = 99;
                        fn_8005A4CC(2);
                        break;
                }
            } else {
                switch (button) {
                    case 1:
                        fn_80253DB0(lbl_8040ACB0[0], 0, 0);
                        fn_80253DB0(lbl_8040ACB0[1], 6, 0);
                        lbl_8063EB4C = 0x2E55;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040ACB0[0], 1, 0);
                        fn_80253DB0(lbl_8040ACB0[1], 6, 0);
                        lbl_8063EB4C = 0x2E56;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040ACB0[0], 2, 0);
                        fn_80253DB0(lbl_8040ACB0[1], 6, 0);
                        lbl_8063EB4C = 0x2E57;
                        break;
                    case 99:
                        fn_80253DB0(lbl_8040ACB0[0], 6, 0);
                        fn_80253DB0(lbl_8040ACB0[1], 0, 0);
                        lbl_8063EB4C = 0x5256;
                        break;
                }
            }
            break;
        }
        case 47:
            if (lbl_8063EB40 != 99) {
                if (fn_80253DD0(lbl_8040ACB0[0]) == 3) {
                    if (lbl_8063EB40 == 3) {
                        fn_8007CFB8();
                        lbl_8063EB2C = 50;
                        fn_80253DB0(lbl_8040ACB0[0], 7, 0);
                    } else {
                        lbl_8063EB2C = 49;
                        fn_80056274();
                    }
                }
            } else if (fn_80253DD0(lbl_8040ACB0[1]) == 3) {
                lbl_8063EB2C = 48;
                fn_80253DB0(lbl_8040ACB0[0], 7, 0);
                fn_80253DB0(lbl_8040ACB0[1], 4, 0);
                fn_80253DB0(lbl_8040ACB0[2], 2, 0);
                fn_80253DB0(lbl_8040ACB0[6], 2, 0);
                fn_80056458(FALSE);
            }
            break;
        case 48:
            if (fn_80253DD0(lbl_8040ACB0[0]) == 3) {
                fn_80253DF0(lbl_8040ACB0[0], 8, 0);
                fn_80253DF0(lbl_8040ACB0[1], 8, 0);
                fn_80253DF0(lbl_8040ACB0[2], 8, 0);
                fn_80253DF0(lbl_8040ACB0[6], 8, 0);
                fn_80056458(FALSE);
                fn_800563EC(3, TRUE);
                lbl_8063D488->fn_8005498C()->startAnimation(1, 1, 0.0f, 1.0f, false, false, false);
                lbl_8063D488->fn_800547F4()->startAnimation(1, 1, 0.0f, 1.0f, false, false, false);
                lbl_8063EB4C = 0;
                lbl_8063EB2C = 19;
                lbl_8063EB38 = GSrender::sInstance->getTime();
            }
            break;
        case 49:
            if (fn_800562F8()) {
                switch (lbl_8063EB40) {
                    case 1: lbl_8063F640->fn_802267A8(2100); break;
                    case 2: lbl_8063F640->fn_802267A8(2801); break;
                }
            }
            break;
        case 50:
            if (fn_80253DD0(lbl_8040ACB0[0]) == 3) {
                fn_80253DF0(lbl_8040ACB0[0], 8, 0);
                lbl_8063EB2C = 51;
                lbl_8063D48C = 0;
                lbl_8063D48D = 1;
                fn_8007D3CC();
                lbl_8063EB4C = 0x2E55;
            }
            break;
        case 51:
            if (fn_8007D3EC()) {
                fn_8007D2C0();
                lbl_8063EB2C = 52;
            }
            break;
        case 52:
            lbl_8063D48C = 1;
            lbl_8063D48D = 1;
            lbl_8063EB2C = 44;
            applySettings();
            break;
        case 53:
            applySettings();
            lbl_8063F640->fn_802267A8(2801);
            break;
    }
}

// TODO Frees the title.
void FloorModule_MenuTitle::fn_8000A95C(u32 floorId, u32) {
    if (lbl_8063D48C) {
        fn_80253CCC(lbl_8040ACB0[0]);
        fn_80253CCC(lbl_8040ACB0[1]);
        fn_80253CCC(lbl_8040ACB0[2]);
        fn_80253CCC(lbl_8040ACB0[3]);
        fn_80253CCC(lbl_8040ACB0[4]);
        fn_80253CCC(lbl_8040ACB0[5]);
        fn_80055E30(lbl_804753B0[0]);
        fn_80055E30(lbl_804753B0[1]);
        fn_80055E30(lbl_804753B0[2]);
        fn_80055E30(lbl_804753B0[3]);
        fn_80055E30(lbl_804753B0[4]);
        fn_80055E30(lbl_804753B0[5]);
        lbl_8040ACB0[0] = LAYOUT_NONE;
        lbl_804753B0[0] = NULL;
        lbl_8040ACB0[1] = LAYOUT_NONE;
        lbl_804753B0[1] = NULL;
        lbl_8040ACB0[2] = LAYOUT_NONE;
        lbl_804753B0[2] = NULL;
        lbl_8040ACB0[3] = LAYOUT_NONE;
        lbl_804753B0[3] = NULL;
        lbl_8040ACB0[4] = LAYOUT_NONE;
        lbl_804753B0[4] = NULL;
        lbl_8040ACB0[5] = LAYOUT_NONE;
        lbl_804753B0[5] = NULL;
        fn_80253F8C(lbl_8063EB28);
        lbl_8063EB28 = -1;
    }
    lbl_8063D488->fn_80054730();
    lbl_8063D488->fn_80054914();
    lbl_8063EB44 = NULL;
    GSfsys::fn_80249890(1000);
    GScache::freeFsysCacheEntries(1000);
    fn_80007564(1);
}

void FloorModule_MenuTitle::fn_8000A9B4(u32 floorId, u32) {}

// TODO Name: draws the messages of the title and runs its states up to 13, and the state 29.
static void fn_80053770() {
    GSrender::sInstance->fn_80234BF8(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
    switch (lbl_8063EB2C) {
        case 1:
            fn_800562BC();
            lbl_8063EB2C = 2;
            break;
        case 2:
            if (fn_800562F8()) {
                fn_80055EB4(TRUE);
                lbl_8063D488->mTime = fn_8015F7A0();
                lbl_8063EB2C = 3;
                fn_80054494(0);
            }
            break;
        case 3: {
            f32 rate = 2.0 * (fn_8015F7A0() - lbl_8063D488->mTime);
            if (rate >= 1.0f) {
                lbl_8063EB2C = 4;
                rate = 1.0f;
                lbl_8063D488->mTime = fn_8015F7A0();
            }
            fn_80054494(255.0f * rate);
            break;
        }
        case 4: {
            f32 time = fn_8015F7A0() - lbl_8063D488->mTime;
            if (time >= 1.0f) {
                lbl_8063EB2C = 5;
            }
            fn_80054494(255);
            break;
        }
        case 5: {
            f32 time = fn_8015F7A0() - lbl_8063D488->mTime;
            if (time >= 15.0f) {
                lbl_8063EB2C = 6;
                lbl_8063D488->mTime = fn_8015F7A0();
            }
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063EB2C = 6;
                lbl_8063D488->mTime = fn_8015F7A0();
            }
            fn_80054494(255);
            break;
        }
        case 6: {
            f32 rate = 2.0 * (fn_8015F7A0() - lbl_8063D488->mTime);
            if (rate >= 1.0f) {
                lbl_8063EB2C = 7;
                rate = 1.0f;
                lbl_8063D488->mTime = fn_8015F7A0();
            }
            fn_80054494(255.0f * (1.0f - rate));
            break;
        }
        case 7:
            lbl_8063EB2C = 14;
            lbl_8063EB30 = scaleFrameCount(15.0f);
            fn_80054494(0);
            fn_800563EC(3, TRUE);
            break;
        case 13:
            if (fn_8005923C()) {
                lbl_8063EB2C = 14;
                lbl_8063EB30 = scaleFrameCount(15.0f);
                fn_800563EC(3, TRUE);
                fn_80056230();
            }
            break;
        case 29:
            fn_800097F0();
            if (fn_8015D580()) {
                if (fn_8015E62C()) {
                    lbl_8063EB2C = 30;
                    lbl_8063EB30 = scaleFrameCount(120.0f);
                } else {
                    lbl_8063EB2C = 35;
                    lbl_8063EB30 = scaleFrameCount(120.0f);
                    if (fn_8015F660() == 0xFFFFFFFF) {
                        lbl_8063EB30 = 0;
                    }
                }
                applySettings();
                fn_800097D8();
            }
            break;
        case 37:
        case 41:
        case 46: fn_8005A44C(); break;
    }
    switch (lbl_8063EB2C) {
        case 30: fn_8015C4F4(1, fn_8015F660()); break;
        case 35: fn_8015C4F4(1, fn_8015F660()); break;
        case 31:
        case 32:
        case 33:
        case 34: fn_8015C4F4(1, lbl_8063EB4C); break;
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49: fn_8015C4F4(0, lbl_8063EB4C); break;
        case 50:
        case 51:
        case 52:
            if (lbl_8063D48D) {
                fn_8015C4F4(0, lbl_8063EB4C);
            }
            break;
        case 41:
        case 42:
        case 43:
            switch (lbl_8063EB30) {
                case 0:  break;
                case 1:  fn_8015C4F4(1, 0x43FC); break;
                case 2:  fn_8015C4F4(1, 0x43FD); break;
                default: fn_8015C4F4(1, 0x43FE); break;
            }
            break;
        case 37: fn_8015C4F4(1, 0x43F9); break;
        case 38:
            if (lbl_8063EB30 >= scaleFrameCount(30.0f)) {
                fn_8015C4F4(1, 0x43FA);
            }
            break;
        case 39: fn_8015C4F4(1, 0x43FB); break;
    }
}

// TODO Name: sets the text of a white element.
static inline void setText(s16 handle, Unk8025402C *element, u32 message) {
    element->_2 = 255;
    element->_3 = 255;
    element->_4 = 255;
    fn_80253EB4(handle, element, 2, message);
}

// TODO Name: sets the texts of the layout 0, the three buttons.
static void fn_80053C48(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5:  setText(handle, element, 0x2E52); break;
        case 8:  setText(handle, element, 0x2E53); break;
        case 10: setText(handle, element, 0x2E54); break;
    }
}

// TODO Name: gives the corners of the three buttons of the layout 0 to 800598F8.
static void fn_80053D24(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Name: sets the texts of the layout 4, for the setting _4c of fn_8015F690.
static void fn_80053DF4(s16 handle, Unk8025402C *element) {
    u16 messages[3][3] = {
        {0x5096, 0x509A, 0x509B},
        {0x5097, 0x509B, 0x509A},
        {0x5098, 0x509C, 0x509D}
    };
    u32 mode;
    switch (lbl_8063EB44->_4c) {
        case 0:  mode = 0; break;
        case 1:  mode = 1; break;
        default: mode = 2; break;
    }
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 10: fn_80253EB4(handle, element, 2, messages[mode][0]); break;
        case 9:
            if (mode == 2) {
                fn_80253EB4(handle, element, 2, 0x5177);
            } else {
                fn_80253EB4(handle, element, 2, 0x5099);
            }
            break;
        case 8:
            if (mode == 2) {
                fn_80253EB4(handle, element, 2, 0x5178);
            } else {
                fn_80253EB4(handle, element, 2, 0x509E);
            }
            break;
        case 7: fn_80253EB4(handle, element, 2, messages[mode][1]); break;
        case 6: fn_80253EB4(handle, element, 2, 0x509F); break;
        case 5: fn_80253EB4(handle, element, 2, messages[mode][2]); break;
        case 4: fn_80253EB4(handle, element, 2, 0x50A0); break;
    }
}

// TODO Name: sets the texture of the layout 1.
static void fn_80053FE8(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x1A))); break;
    }
}

// TODO Name: gives the corners of the button of the layout 1 to 800598F8.
static void fn_80054054(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(99, &quad);
            break;
    }
}

// TODO Name: sets the text of the layout 2, except in the states 50 to 52.
static void fn_800540C4(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (lbl_8063EB2C != 50 && lbl_8063EB2C != 51 && lbl_8063EB2C != 52) {
                setText(handle, element, 0x2E51);
            }
            break;
    }
}

// TODO Name: other element callback of the layout 2.
static void fn_80054154(s16, Unk802540F8 *) {}

// TODO Name: hides the layouts of the title.
void fn_80054158() {
    fn_80253DF0(lbl_8040ACB0[1], 8, 0);
    fn_80253DF0(lbl_8040ACB0[2], 8, 0);
    lbl_8063D48D = 0;
}

// TODO Name: shows the layouts of the title.
void fn_800541AC() {
    fn_80253DF0(lbl_8040ACB0[1], 8, 1);
    fn_80253DF0(lbl_8040ACB0[2], 8, 1);
    lbl_8063D48D = 1;
}

// TODO Name: moves the layout 3.
static void fn_80054200(s16 handle) {
    fn_80253E10(handle, 4, 60.0f);
}

// TODO Name: shows a text from a buffer of lbl_8063D488.
static void fn_80054210(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    Unk80250F18_88 *value;
    Unk80250F18_88 *text;
    switch (id) {
        case 4:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8063D488->_0C;
            fn_802503D8(0x43FF, lbl_8063D488->_0C);
            text->_4.r = 255;
            text->_4.g = 255;
            text->_4.b = 255;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 6:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8063D488->_14;
            fn_802503D8(0x4400, lbl_8063D488->_14);
            text->_4.r = 255;
            text->_4.g = 255;
            text->_4.b = 255;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 8:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8063D488->_1C;
            fn_802503D8(0x4401, lbl_8063D488->_1C);
            text->_4.r = 255;
            text->_4.g = 255;
            text->_4.b = 255;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Name: gives the corners of the three buttons of the layout 3 to 800598F8.
static void fn_800543C0(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Name: fn_80052350 calls it with 0 to 3, and fn_80161208 with the index of the save that it clears. The argument
// is probably the index of one of the four saves.
void fn_80054490(int) {}

// TODO Name: called with the opacity of the states 2 to 7 of the title.
void fn_80054494(u8) {}

// Archive of the title, for each language.
/* 0x803FB7BC */ static const u32 lbl_803FB7BC[5] = {1036, 1038, 1040, 1037, 1039};

// Files of that archive, for each language: scene of the button prompt, particles, scene of the background, layout.
/* 0x803FB7D0 */ static const u32 lbl_803FB7D0[4][5] = {
    {0x2BA40400, 0x2BA70400, 0x2BA80400, 0x2BA50400, 0x2BA60400},
    {0x273E0A00, 0x273E0A00, 0x273E0A00, 0x273E0A00, 0x273E0A00},
    {0x215C0400, 0x215C0400, 0x215C0400, 0x215C0400, 0x215C0400},
    {0x278A1A00, 0x278A1A00, 0x278A1A00, 0x278A1A00, 0x278A1A00},
};

// TODO Name: starts a particle from its first frame.
static inline void startParticle(GSparticle *particle) {
    particle->_104 |= (1 << 0);
    particle->_104 &= ~((1 << 1) | (1 << 2));
    particle->_108 = 0.0f;
}

// TODO Name: loads the scene of the title.
void Unk80475338::fn_80054498() {
    GSsplitTarget *target = static_cast<GSsplitTarget *>(GSrenderTarget::findTarget(4));
    mSceneData = static_cast<GSsceneData *>(GScache::getCachedFile(1000, 0x21320400));
    if (mSceneData == NULL) {
        return;
    }
    if (mScene != NULL) {
        fn_80054730();
    }
    if (target != NULL) {
        mPreviousCamera = target->_c;
    } else {
        mPreviousCamera = NULL;
    }
    fn_801E34DC(mSceneData, reinterpret_cast<u32>(mSceneData));
    mScene = new GSscene(mSceneData);
    if (mScene == NULL) {
        return;
    }
    mObject = mScene->getObject(0);
    if (mObject != NULL) {
        GSmenuModule::fn_80203810(mObject);
        GShierarchyModule::fn_80200858(mObject);
        GScamera *camera = mObject->getCamera(0);
        if (target != NULL && camera != NULL) {
            target->_c = camera;
        }
        mObject->startAnimation(0, 1, 0.0f, 1.0f, false, false, false);
    }
    mIsVisible = TRUE;
    fn_80054994(FALSE);
    mParticle = new GSparticle(GScache::getCachedFile(1000, 0x2B650A00));
    if (mParticle != NULL) {
        mObject->getNode(1)->attachChild(7, mParticle, NULL, 3);
        if (mParticle->get_138() != NULL) {
            mParticle->get_138()->_148 |= (1 << 4);
        }
        if (mParticle->get_138() != NULL) {
            mParticle->get_138()->_148 &= ~(1 << 3);
        }
    }
}

// TODO Name: frees what fn_80054498 loads.
void Unk80475338::fn_80054730() {
    GSsplitTarget *target = static_cast<GSsplitTarget *>(GSrenderTarget::findTarget(4));
    if (mPreviousCamera) {
        target->_c = mPreviousCamera;
        mPreviousCamera = NULL;
    }
    if (mScene != NULL) {
        if (mParticle != NULL) {
            delete mParticle;
            mParticle = NULL;
        }
        if (mObject != NULL) {
            GSmenuModule::fn_80203950(mObject);
            mObject = NULL;
        }
        delete mScene;
        mScene = NULL;
    }
    if (mSceneData != NULL) {
        fn_801E37F0(mSceneData);
        mSceneData = NULL;
    }
}

// TODO Name: fn_80052350 plays the animations of the title on the object it returns.
GSobject *Unk80475338::fn_800547F4() {
    return mObject;
}

// TODO Name: loads the scene of the button prompt, in the current language.
void Unk80475338::fn_800547FC() {
    if (mButtonScene != NULL) {
        fn_80054914();
    }
    mButtonSceneData = static_cast<GSsceneData *>(GScache::getCachedFile(fn_800552F8(), fn_80055328()));
    if (mButtonSceneData == NULL) {
        return;
    }
    fn_801E34DC(mButtonSceneData, reinterpret_cast<u32>(mButtonSceneData));
    mButtonScene = new GSscene(mButtonSceneData);
    if (mButtonScene == NULL) {
        return;
    }
    mButtonObject = mButtonScene->getObject(0);
    if (mButtonObject != NULL) {
        GSmenuModule::fn_80203810(mButtonObject);
        GShierarchyModule::fn_80200858(mButtonObject);
        mButtonObject->startAnimation(0, 0, 0.0f, 1.0f, false, false, false);
    }
}

// TODO Name: frees what fn_800547FC loads.
void Unk80475338::fn_80054914() {
    if (mButtonScene != NULL) {
        if (mButtonObject != NULL) {
            GSmenuModule::fn_80203950(mButtonObject);
            mButtonObject = NULL;
        }
        delete mButtonScene;
        mButtonScene = NULL;
    }
    if (mButtonSceneData != NULL) {
        fn_801E37F0(mButtonSceneData);
        mButtonSceneData = NULL;
    }
}

// TODO Name: fn_80052350 plays the animations of the button prompt on the object it returns.
GSobject *Unk80475338::fn_8005498C() {
    return mButtonObject;
}

// TODO Name: shows or hides the objects of the scene of the title.
void Unk80475338::fn_80054994(u32 isVisible) {
    if (mIsVisible == isVisible) {
        return;
    }
    if (mScene != NULL) {
        u32 count = mScene->getObjectCount();
        for (u32 i = 0; i < count; i++) {
            mScene->getObject(i)->setFlag0(isVisible);
        }
    }
    mIsVisible = isVisible;
}

// TODO Name: loads a background.
void Unk80475338::fn_80054A34(int background) {
    if (mBackgroundState != BACKGROUND_NONE) {
        fn_80055064();
    }
    switch (background) {
        case 0:
            fn_800553F4();
            mBackgroundSceneData = static_cast<GSsceneData *>(GScache::getCachedFile(fn_800552F8(), fn_8005538C()));
            mBackgroundParticle = new GSparticle(GScache::getCachedFile(fn_800552F8(), fn_80055358()));
            if (mBackgroundParticle != NULL) {
                mBackgroundParticle->setLocalScale(GSvec(1.0f, 1.0f, 1.0f));
                if (mBackgroundParticle->get_138() != NULL) {
                    mBackgroundParticle->get_138()->_148 &= ~(1 << 4);
                }
                if (mBackgroundParticle->get_138() != NULL) {
                    mBackgroundParticle->get_138()->_148 |= (1 << 3);
                }
                mBackgroundParticle->setLocalTranslation(GSvec(0.0f, 0.0f, 0.0f));
            }
            lbl_804753B0[6] = fn_80055D98(fn_800552F8(), fn_800553C0());
            lbl_8040ACB0[6] = fn_80253C38(lbl_804753B0[6], NULL, NULL, NULL, 0xFFFFFFFF, 0, TRUE, 0);
            fn_80253DF0(lbl_8040ACB0[6], 9, 0);
            break;
        case 1:
            GSfsys::loadFsys(111);
            mBackgroundSceneData = static_cast<GSsceneData *>(GScache::getCachedFile(111, 0x0B510400));
            break;
        case 2:
            GSfsys::loadFsys(111);
            mBackgroundSceneData = static_cast<GSsceneData *>(GScache::getCachedFile(111, 0x0B510400));
            break;
        case 3:
            GSfsys::loadFsys(1030);
            mBackgroundSceneData = static_cast<GSsceneData *>(GScache::getCachedFile(1030, 0x239E0400));
            break;
    }
    mBackground = background;
    if (mBackgroundSceneData == NULL) {
        return;
    }
    if (mBackgroundScene != NULL) {
        delete mBackgroundScene;
    }
    fn_801E34DC(mBackgroundSceneData, reinterpret_cast<u32>(mBackgroundSceneData));
    mBackgroundScene = new GSscene(mBackgroundSceneData);
    if (mBackgroundScene == NULL) {
        return;
    }
    mBackgroundObject = mBackgroundScene->getObject(0);
    if (mBackgroundObject != NULL) {
        GShierarchyModule::fn_80200858(mBackgroundObject);
        if (mBackground == 3) {
            mLensFlare =
                GSlensFlare::fn_801E4970(static_cast<_UnkLensFlareData_1 *>(GScache::getCachedFile(1030, 0x27522400)));
            if (mLensFlare != 0) {
                GSlensFlare::fn_801E4B60(mLensFlare, mBackgroundObject->getNode(9));
                GSlensFlare::fn_801E4BCC(mLensFlare, false);
            }
        }
    }
    mBackgroundState = BACKGROUND_LOADED;
}

// TODO Name: shows the background loaded by fn_80054A34.
void Unk80475338::fn_80054E58() {
    GSsplitTarget *target = static_cast<GSsplitTarget *>(GSrenderTarget::findTarget(2));
    if (mBackgroundState != BACKGROUND_LOADED) {
        return;
    }
    if (target != NULL) {
        mPreviousBackgroundCamera = target->_c;
    } else {
        mPreviousBackgroundCamera = NULL;
    }
    if (mBackgroundObject != NULL) {
        GScamera *camera = mBackgroundObject->getCamera(0);
        if (target != NULL && camera != NULL) {
            target->_c = camera;
        }
    }
    if (mBackgroundScene != NULL) {
        mPreviousScene = GShierarchyModule::getInstance()->getCurrentScene();
        GShierarchyModule::setCurrentScene(mBackgroundScene);
        if (mBackground == 0) {
            if (mBackgroundParticle != NULL) {
                startParticle(mBackgroundParticle);
            }
            GSfilterModule::sInstance->_40d = 0;
            GSfilterModule::sInstance->_450 = 0.3f;
            if (GSfilterModule::sInstance->_418 != 0) {
                GSfilterModule::sInstance->_40e = 1;
            } else {
                GSfilterModule::sInstance->_40e = 0;
            }
        } else if (mBackground == 3) {
            GSfilterModule::sInstance->_40d = 1;
            GSfilterModule::sInstance->_431 = 50;
            GSfilterModule::sInstance->_42c = 0.8f;
            GSfilterModule::sInstance->_430 = 1;
            GSfilterModule::sInstance->_434 = 0;
            GSfilterModule::sInstance->_450 = 0.6f;
            GSvec2 offset(0.0f, 0.0f);
            GSfilterModule::sInstance->_424 = offset;
            if (GSfilterModule::sInstance->_418 != 0) {
                GSfilterModule::sInstance->_40e = 1;
            } else {
                GSfilterModule::sInstance->_40e = 0;
            }
            GSlensFlare::fn_801E4BCC(mLensFlare, true);
        }
    }
    if (mBackgroundObject != NULL) {
        GShierarchyModule::fn_80200594(mBackgroundObject);
    }
    mBackgroundState = BACKGROUND_SHOWN;
}

// TODO Name: frees the background.
void Unk80475338::fn_80055064() {
    GSsplitTarget *target = static_cast<GSsplitTarget *>(GSrenderTarget::findTarget(2));
    if (mPreviousScene != NULL) {
        GShierarchyModule::setCurrentScene(mPreviousScene);
        mPreviousScene = NULL;
    }
    if (mPreviousBackgroundCamera) {
        target->_c = mPreviousBackgroundCamera;
        mPreviousBackgroundCamera = NULL;
    }
    if (mBackgroundScene != NULL) {
        if (mBackgroundObject != NULL) {
            GShierarchyModule::fn_80200858(mBackgroundObject);
            if (mBackground == 3) {
                GSlensFlare::fn_801E4A84(mLensFlare);
                mLensFlare = 0;
            }
        }
        delete mBackgroundScene;
        mBackgroundScene = NULL;
        if (mBackground == 3 || mBackground == 0) {
            GSfilterModule::sInstance->_40d = 0;
            GSfilterModule::sInstance->_40e = 0;
        }
    }
    if (mBackgroundSceneData != NULL) {
        fn_801E37F0(mBackgroundSceneData);
        mBackgroundSceneData = NULL;
    }
    switch (mBackground) {
        case 0:
            if (mBackgroundParticle != NULL) {
                delete mBackgroundParticle;
                mBackgroundParticle = NULL;
            }
            fn_80253DB0(lbl_8040ACB0[6], 2, 0);
            if (lbl_8040ACB0[6] != LAYOUT_NONE) {
                fn_80253CCC(lbl_8040ACB0[6]);
            }
            if (lbl_804753B0[6] != NULL) {
                fn_80055E30(lbl_804753B0[6]);
            }
            lbl_8040ACB0[6] = LAYOUT_NONE;
            lbl_804753B0[6] = NULL;
            fn_80055428();
            break;
        case 1:
            GSfsys::fn_80249890(111);
            GScache::freeFsysCacheEntries(111);
            break;
        case 2:
            GSfsys::fn_80249890(111);
            GScache::freeFsysCacheEntries(111);
            break;
        case 3:
            GSfsys::fn_80249890(1030);
            GScache::freeFsysCacheEntries(1030);
            break;
    }
    mBackgroundState = BACKGROUND_NONE;
}

// TODO Name: fn_80052350 and fn_80105298 play the animations of the background on the object it returns.
GSobject *Unk80475338::fn_80055278() {
    return mBackgroundObject;
}

// TODO Name: fn_800520B4 calls it the first time that the title is loaded.
void Unk80475338::fn_80055280() {
    mScene = NULL;
    mButtonScene = NULL;
    mBackgroundScene = NULL;
    mPreviousScene = NULL;
    mObject = NULL;
    mButtonObject = NULL;
    mBackgroundObject = NULL;
    _44 = 0;
    _48 = 0;
    mPreviousCamera = NULL;
    mPreviousBackgroundCamera = NULL;
    mSceneData = NULL;
    mButtonSceneData = NULL;
    mBackgroundSceneData = NULL;
    mBackgroundParticle = NULL;
    mParticle = NULL;
    mLensFlare = 0;
    mBackground = 0;
    mBackgroundState = BACKGROUND_NONE;
}

// TODO Name: starts the particles of the title from their first frame.
void Unk80475338::fn_800552D8() {
    startParticle(mParticle);
}

// TODO Name: returns the archive of the title in the current language.
u32 Unk80475338::fn_800552F8() {
    return lbl_803FB7BC[fn_80058BA4()];
}

// TODO Name: returns the scene of the button prompt, in the current language.
u32 Unk80475338::fn_80055328() {
    return lbl_803FB7D0[0][fn_80058BA4()];
}

// TODO Name: returns the particles of the archive of the title in the current language.
u32 Unk80475338::fn_80055358() {
    return lbl_803FB7D0[1][fn_80058BA4()];
}

// TODO Name: returns the scene of the background of the archive of the title in the current language.
u32 Unk80475338::fn_8005538C() {
    return lbl_803FB7D0[2][fn_80058BA4()];
}

// TODO Name: returns the layout of the archive of the title in the current language.
u32 Unk80475338::fn_800553C0() {
    return lbl_803FB7D0[3][fn_80058BA4()];
}

// TODO Name: loads the archive of the title in the current language.
void Unk80475338::fn_800553F4() {
    GSfsys::loadFsys(lbl_803FB7BC[fn_80058BA4()]);
}

// TODO Name: frees the archive of the title in the current language.
void Unk80475338::fn_80055428() {
    GScache::freeFsysCacheEntries(lbl_803FB7BC[fn_80058BA4()]);
    GSfsys::fn_80249890(lbl_803FB7BC[fn_80058BA4()]);
}

// TODO Name: returns the name of the module. The modules of the game do not override it.
const char *gsapi::FloorModuleInterface::fn_8000AA98() {
    return NULL;
}
