#pragma once

#include ".unsorted/80226364.hpp"

#include <revolution/types.h>

class GScamera;
class GSobject;
class GSparticle;
class GSscene;
struct GSsceneData;

// TODO The scenes of the title screen: the title, its button prompt and the background.
// size: 0x78
class Unk80475338 {
public:
    /* 0x00 */ f64 mTime;
    /* 0x08 */ u8 _unk08[0x4];
    // Texts of the three buttons.
    /* 0x0C */ u16 _0C[4];
    /* 0x14 */ u16 _14[4];
    /* 0x1C */ u16 _1C[4];
    /* 0x24 */ u8 mIsVisible;
    /* 0x28 */ GSscene *mScene;
    /* 0x2C */ GSscene *mButtonScene;
    /* 0x30 */ GSscene *mBackgroundScene;
    /* 0x34 */ GSscene *mPreviousScene;
    /* 0x38 */ GSobject *mObject;
    /* 0x3C */ GSobject *mBackgroundObject;
    /* 0x40 */ GSobject *mButtonObject;
    /* 0x44 */ u32 _44;
    /* 0x48 */ u32 _48;
    // Cameras to give back to the render targets 4 and 2.
    /* 0x4C */ GScamera *mPreviousCamera;
    /* 0x50 */ GScamera *mPreviousBackgroundCamera;
    /* 0x54 */ GSsceneData *mSceneData;
    /* 0x58 */ GSsceneData *mButtonSceneData;
    /* 0x5C */ GSsceneData *mBackgroundSceneData;
    /* 0x60 */ GSparticle *mBackgroundParticle;
    /* 0x64 */ GSparticle *mParticle;
    /* 0x68 */ s32 mLensFlare;
    /* 0x6C */ u8 _unk6C[0x4];
    // Background: 0 title, 1 and 2 archive 111, 3 archive 1030.
    /* 0x70 */ u16 mBackground : 2;
    // 0 none, 1 loaded, 2 shown
    /* 0x70 */ u16 mBackgroundState : 2;

    // TODO Name: loads the scene of the title.
    void fn_80054498();
    // TODO Name: frees what fn_80054498 loads.
    void fn_80054730();
    // TODO Name: fn_80052350 plays the animations of the title on the object it returns.
    GSobject *fn_800547F4();
    // TODO Name: loads the scene of the button prompt, in the current language.
    void fn_800547FC();
    // TODO Name: frees what fn_800547FC loads.
    void fn_80054914();
    // TODO Name: fn_80052350 plays the animations of the button prompt on the object it returns.
    GSobject *fn_8005498C();
    // TODO Name: shows or hides the objects of the scene of the title.
    void fn_80054994(u32 isVisible);
    // TODO Name: loads a background.
    void fn_80054A34(int background);
    // TODO Name: shows the background loaded by fn_80054A34.
    void fn_80054E58();
    // TODO Name: frees the background.
    void fn_80055064();
    // TODO Name: fn_80052350 and fn_80105298 play the animations of the background on the object it returns.
    GSobject *fn_80055278();
    // TODO Name: fn_800520B4 calls it the first time that the title is loaded.
    void fn_80055280();
    // TODO Name: starts the particles of the title from their first frame.
    void fn_800552D8();
    // TODO Name: returns the archive of the title in the current language.
    u32 fn_800552F8();
    // TODO Name: the next four return the ids of files of that archive: scene of the button prompt, particles,
    // scene of the background, layout.
    u32 fn_80055328();
    u32 fn_80055358();
    u32 fn_8005538C();
    u32 fn_800553C0();
    // TODO Name: loads that archive.
    void fn_800553F4();
    // TODO Name: frees that archive.
    void fn_80055428();
};

// Name known from RTTI. Starts, runs and ends the title.
// size: 0x4
class FloorModule_MenuTitle : public gsapi::FloorModuleInterface {
public:
    FloorModule_MenuTitle();

    /* 0x08 */ virtual ~FloorModule_MenuTitle();
    /* 0x0C */ virtual void fn_8000A810(u32 floorId, u32);
    /* 0x10 */ virtual void fn_8000A814(u32 floorId, u32);
    /* 0x14 */ virtual void fn_8000A91C(u32 floorId, u32);
    /* 0x18 */ virtual void fn_8000A95C(u32 floorId, u32);
    /* 0x1C */ virtual void fn_8000A9B4(u32 floorId, u32);
};

extern Unk80475338 lbl_80475338;
extern Unk80475338 *lbl_8063D488;

// TODO Name: hides the layouts of the title.
void fn_80054158();
// TODO Name: shows the layouts of the title.
void fn_800541AC();
// TODO Name: fn_80052350 calls it with 0 to 3, and fn_80161208 with the index of the save that it clears. The argument
// is probably the index of one of the four saves.
void fn_80054490(int arg0);
// TODO Name: called with the opacity of the states 2 to 7 of the title.
void fn_80054494(u8 alpha);
