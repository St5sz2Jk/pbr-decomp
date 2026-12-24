#pragma once

#include <revolution/types.h>

class AppScript;

namespace gsapi {

// Name known from RTTI. Called when a floor starts and ends; a module can also keep data in the save data.
// size: 0x4
class FloorModuleInterface {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual ~FloorModuleInterface() {}
    /* 0x0C */ virtual void fn_8000A810(u32 floorId, u32) = 0;
    /* 0x10 */ virtual void fn_8000A814(u32 floorId, u32) = 0;
    /* 0x14 */ virtual void fn_8000A91C(u32 floorId, u32) = 0;
    /* 0x18 */ virtual void fn_8000A95C(u32 floorId, u32) = 0;
    /* 0x1C */ virtual void fn_8000A9B4(u32 floorId, u32) = 0;

    // Writes the data to the buffer.
    /* 0x20 */ virtual void fn_8000AA94(u32, void *buffer, u32 size) {}

    // Reads the data from the buffer.
    /* 0x24 */ virtual void fn_8000AA90(u32, const void *buffer, u32 size) {}

    // Size of the data.
    /* 0x28 */ virtual u32 fn_8000AA88(u32) {
        return 0;
    }

    // Id of the module, stored before its data.
    /* 0x2C */ virtual u32 fn_8000AA80() {
        return 0;
    }

    // Name of the module. Returns NULL unless a module overrides it; 80050324 has the definition.
    /* 0x30 */ virtual const char *fn_8000AA98();
};

// Commands of FloorModuleList::fn_80228760. The names are those of the functions of FloorModuleInterface.
#define FLOOR_COMMAND_A810 1
#define FLOOR_COMMAND_A814 2
#define FLOOR_COMMAND_A91C 4
#define FLOOR_COMMAND_A95C 6
#define FLOOR_COMMAND_A9B4 8

// Kinds of FloorModule
#define FLOOR_MODULE_INTERFACE 1
#define FLOOR_MODULE_SCRIPTS 3
#define FLOOR_MODULE_4 4
#define FLOOR_MODULE_SCRIPT 5
#define FLOOR_MODULE_ALL 255

// TODO Name; a function of a script
// size: 0x8
struct Unk80227804 {
    /* 0x0 */ u32 mFunction;
    /* 0x4 */ s32 mThread; // 0 when the function does not run

    // Returns the script that has the function
    AppScript *fn_80227804();
    // These pause, continue and stop the function
    void fn_80227830();
    void fn_8022786C();
    void fn_802278A8();
    void fn_802278E4(s32 arg0, u32 threadId, s32 arg2);
    // Returns whether the function runs
    BOOL fn_80227964();
};

// TODO Name; the functions of a script for three of the commands
// size: 0x18
struct Unk802279C4 {
    /* 0x00 */ Unk80227804 mCalls[3];

    Unk80227804 *fn_802279C4(s32 command);
    void fn_80227A04(s32 command, s32 arg1, u32 threadId, s32 arg3);
    void fn_80227A60();
    void fn_80227A9C();
    void fn_80227AD8();
    void fn_80227B14();
    BOOL fn_80227B50(s32 command);
};

// TODO Name; an entry of FloorModuleList
// size: 0x34
struct FloorModule {
    /* 0x00 */ FloorModule *mPrev;
    /* 0x04 */ FloorModule *mNext;
    /* 0x08 */ u32 mId;      // 0 when the entry is free
    /* 0x0C */ s32 mCommand; // of a FLOOR_MODULE_SCRIPT
    /* 0x10 */ s32 mKind;
    /* 0x14 */ u32 mOwner; // the thread id of the floor that has the module
    /* 0x18 */ u8 mPriority;
    /* 0x19 */ u8 mIsPaused;
    /* 0x1A */ u8 mIsStarted;
    /* 0x1C */ union {
        FloorModuleInterface *asInterface;
        u32 asWords[6];
    } mModule;

    FloorModule();

    void fn_80227BB4();
    void fn_80227BD8(u8 priority, u32 owner, FloorModuleInterface *module);
    void fn_80227C3C();
    void fn_80227C80();
    void fn_80227CC4();
    void fn_80227CDC();
    void fn_80227D18(s32 command, u32 arg1, s32 arg2);
    BOOL fn_80227E04(s32 command);

    FloorModule *getNext() const {
        return mNext;
    }

    Unk802279C4 *getScripts() {
        return (Unk802279C4 *)&mModule;
    }

    Unk80227804 *getScript() {
        return (Unk80227804 *)&mModule;
    }

    FloorModuleInterface *getInterface() {
        return mKind == FLOOR_MODULE_INTERFACE ? mModule.asInterface : NULL;
    }
};

// Name known from RTTI. The modules of the floors, in the order of their priority.
// size: 0x18
class FloorModuleList {
public:
    /* 0x00 */ FloorModule *mModules;
    /* 0x04 */ u32 mCount;
    /* 0x08 */ u32 mLastId;
    /* 0x0C */ FloorModule *mFirst;
    /* 0x10 */ u32 mSaveSize; // size of the data of fn_802284AC

    FloorModuleList(u32 count);
    // vtable pointer: 0x14
    /* 0x08 */ virtual ~FloorModuleList();

    // TODO Names
    FloorModule *fn_80227F58();
    FloorModule *fn_80227F78();
    FloorModule *fn_80227FC4(u32 id);
    void fn_80228000(FloorModule *module);
    void fn_8022809C(FloorModule *module);
    // Adds a module and returns its id. owner is 0 for a module that all floors have.
    u32 fn_802280E8(u8 priority, u32 owner, FloorModuleInterface *module);
    // Removes a module
    void fn_80228190(u32 id);
    void fn_802281E8(u32 id);
    void fn_80228214(u32 id);
    void fn_80228240(u32 id);
    // The same for the modules and functions of a floor
    void fn_8022826C(u32 owner);
    void fn_802282E4(u32 owner);
    void fn_8022837C(u32 owner);
    void fn_80228414(u32 owner);
    // Saves the data of the modules in a new buffer
    u32 *fn_802284AC(s32 arg0);
    // Loads the data of the modules
    void fn_80228654(const void *data, u32 arg1, BOOL freeData);
    // Sends a command to the modules
    void fn_80228760(u32 arg0, s32 command, s32 kind, s32 arg3, u32 owner);
    // Returns whether the functions for a command have ended
    BOOL fn_80228888(s32 command);
    // Waits until they have
    void fn_802288F8(s32 command);
    void fn_8022894C();
};

} // namespace gsapi
