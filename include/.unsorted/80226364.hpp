#pragma once

#include ".unsorted/8022773C.hpp"
#include ".unsorted/80228B0C.hpp"
#include "gs/GSthread.hpp"

#include <revolution/types.h>

namespace gsapi {

// Name known from RTTI. Every virtual function is pure; the names are those of the PBRFloor overrides.
// size: 0x4
class GSfloor {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual s32 fn_8000AACC() = 0;
    /* 0x0C */ virtual u32 fn_8000AAD8() = 0;
    /* 0x10 */ virtual u32 fn_8000AAE4() = 0;
    /* 0x14 */ virtual u32 fn_8000AB0C() = 0;
    /* 0x18 */ virtual u32 fn_8000AAF0() = 0;
    /* 0x1C */ virtual BOOL fn_8000AAFC() = 0;
    /* 0x20 */ virtual u32 fn_8000AB18() = 0;
};

// Name known from RTTI.
// size: 0x4
class GSfloorData {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual GSfloor *fn_8000AC44(u32 id) = 0;
};

// TODO Name; the header of a saved state of a script
// size: 0x20
struct Unk802274A8 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04; // 0 when there is no state
    /* 0x08 */ u32 _08; // size of the state of the script; that of the modules follows it
    /* 0x0C */ u8 _unk0C[0x8];
    /* 0x14 */ u32 _14;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u8 _unk1A[0x6];
};

// TODO Name; the parts of a saved state
// size: 0xC
struct Unk80226DD8 {
    /* 0x0 */ Unk802274A8 *_00;
    /* 0x4 */ u8 *_04; // of the script
    /* 0x8 */ u8 *_08; // of the modules
};

// TODO Name; loads the saved state of a floor. The game has no class that implements it.
class Unk80226364_38 {
public:
    /* 0x08 */ virtual Unk802274A8 *vfunc_08() = 0;
};

// The states of FloorManager. The names are descriptions.
enum {
    FLOOR_STATE_NONE    = 0,
    FLOOR_STATE_START   = 1, // loads the files of the floor
    FLOOR_STATE_RUN     = 2, // runs its script and modules
    FLOOR_STATE_CHANGE  = 3, // ends the floor and starts another one
    FLOOR_STATE_ENTER   = 4, // keeps the floor and starts another one above it
    FLOOR_STATE_LEAVE   = 5, // goes back to the floor below
    FLOOR_STATE_REPLACE = 6, // ends the floor below, too
};

// Name known from RTTI. Runs the floors: a stack of them, each with a script and modules.
// size: 0x40
class FloorManager {
public:
    /* 0x00 */ FloorModuleList *_00;
    /* 0x04 */ Unk80228D38 *_04;
    /* 0x08 */ s32 mState;
    /* 0x0C */ s32 mNextState; // after FLOOR_STATE_RUN
    /* 0x10 */ u32 mNextFloor; // -1 for none
    /* 0x14 */ u8 _14;         // set while the floor changes
    /* 0x18 */ OSThread *mThread;
    /* 0x1C */ u32 _1C;
    /* 0x20 */ AppScript *_20; // the script shared by all floors
    /* 0x24 */ u8 _24;         // set when the floor starts from a saved state
    /* 0x28 */ u32 _28;
    /* 0x2C */ u16 _2C;
    /* 0x30 */ u32 _30;
    /* 0x34 */ u32 _34;
    /* 0x38 */ Unk80226364_38 *_38;

    FloorManager();
    // vtable pointer: 0x3C
    /* 0x8 */ virtual ~FloorManager();

    // TODO Names
    void fn_80226494(u32 floorCount, u32 moduleCount);
    void fn_802265D4(GSfloorData *floorData);
    // Starts the first floor
    BOOL fn_802265DC(u32 floorId);
    BOOL fn_80226690();
    // Enters a floor above the current one
    BOOL fn_80226700(u32 floorId);
    // Goes back to the floor below
    BOOL fn_8022673C();
    // Changes to a floor
    BOOL fn_802267A8(u32 floorId);
    // Returns the id of the floor
    u32 fn_8022683C();
    // Returns the id of its thread
    u32 fn_80226868();
    // Returns the id of its FSYS
    u32 fn_80226880();
    BOOL fn_802268D8();
    BOOL fn_802268F4();
    AppScript *fn_80226910();
    // Sets and removes the script file of the floor
    void fn_80226928(void *script);
    void fn_802269B8(void *script);
    s32 fn_80226A18();
    // Waits until the floor has changed
    void fn_80226A68();
    void fn_80226ABC(u32 floorId, s32 arg1);
    void fn_80226B88(u32 floorId, BOOL stopThread, s32 arg2);
    u32 fn_80226CD8(Unk80228B0C *floor);
    void fn_80226DD8(Unk80228B0C *floor, s32 kind);
    void fn_80226FA8(Unk80228B0C *floor, s32 kind);
    // The function of the thread
    void *fn_8022704C();
    Unk802274A8 *fn_802274A8(Unk80226DD8 *state);
    void fn_80227558();
    void fn_8022756C();
    void fn_80227570();
    GSfloor *fn_802275FC(u32 id);
    void fn_80227620();
    void fn_80227640();
};

} // namespace gsapi

/* lbl_8063F640 */ extern gsapi::FloorManager *lbl_8063F640;
/* lbl_8063F644 */ extern gsapi::GSfloorData *lbl_8063F644;

GSthreadHandle *fn_802275F8(void *(*func)(void *), void *userParam, u32 stackSize, OSPriority priority, u16 attributes);
// TODO Name; creates a thread for the current floor
GSthreadHandle *fn_80227574(void *(*func)(void *), void *userParam, u32 stackSize, OSPriority priority, u16 attributes);
// TODO Name; makes the floor manager
void fn_802276A4(u32 floorCount, u32 moduleCount, gsapi::GSfloorData *floorData);
