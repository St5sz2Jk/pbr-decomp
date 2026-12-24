#include ".unsorted/8022773C.hpp"

#include ".unsorted/80025390.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/8022910C.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSthread.hpp"

#include "common.hpp"

using namespace gsapi;

#define ALIGN_4(x) (((x) + 3) & ~3)

// Scripts with this id are in the script shared by all floors
#define COMMON_SCRIPT_ID 0x05960000

// "FLOR", the start of the data that the modules save
#define FLOOR_DATA_MAGIC 0x464C4F52

// TODO Name; calls the function of a module for a command
BOOL fn_8022773C(FloorModuleInterface *module, s32 command, u32 arg2, s32 arg3, BOOL isFirst) {
    switch (command) {
        case FLOOR_COMMAND_A810: module->fn_8000A810(arg2, arg3); break;
        case FLOOR_COMMAND_A814: module->fn_8000A814(arg2, arg3); break;
        case FLOOR_COMMAND_A91C: module->fn_8000A91C(arg2, arg3); break;
        case FLOOR_COMMAND_A95C: module->fn_8000A95C(arg2, arg3); break;
        case FLOOR_COMMAND_A9B4: module->fn_8000A9B4(arg2, arg3); break;
    }
    return TRUE;
}

AppScript *Unk80227804::fn_80227804() {
    if ((mFunction & 0xFFFF0000) == COMMON_SCRIPT_ID) {
        return lbl_8063F640->_20;
    }
    return lbl_8063F640->fn_80226910();
}

void Unk80227804::fn_80227830() {
    AppScript *script = fn_80227804();
    if (script != NULL) {
        script->fn_8022AB38(mThread);
    }
}

void Unk80227804::fn_8022786C() {
    AppScript *script = fn_80227804();
    if (script != NULL) {
        script->fn_8022AB74(mThread);
    }
}

void Unk80227804::fn_802278A8() {
    AppScript *script = fn_80227804();
    if (script != NULL) {
        script->fn_8022A8A8(mThread);
    }
}

void Unk80227804::fn_802278E4(s32 arg0, u32 threadId, s32 arg2) {
    AppScript *script = fn_80227804();
    if (script == NULL) { // BUG: should be !=
        Unk8022DD34 args[4];
        args[0].setInt(arg2);
        args[1].setInt(0);
        args[2].setInt(0);
        args[3].setInt(0);
        mThread = script->fn_8022A2B4(mFunction, args, 4, 1);
    }
}

BOOL Unk80227804::fn_80227964() {
    AppScript *script = fn_80227804();
    if (script == NULL) {
        return FALSE;
    }
    if (script->fn_8022A900(mThread) == 0) {
        mThread = 0;
        return FALSE;
    }
    return TRUE;
}

Unk80227804 *Unk802279C4::fn_802279C4(s32 command) {
    switch (command) {
        case FLOOR_COMMAND_A814: return &mCalls[0];
        case FLOOR_COMMAND_A91C: return &mCalls[1];
        case FLOOR_COMMAND_A95C: return &mCalls[2];
    }
    return NULL;
}

void Unk802279C4::fn_80227A04(s32 command, s32 arg1, u32 threadId, s32 arg3) {
    Unk80227804 *call = fn_802279C4(command);
    if (call != NULL) {
        call->fn_802278E4(arg1, threadId, arg3);
    }
}

void Unk802279C4::fn_80227A60() {
    mCalls[0].fn_80227830();
    mCalls[1].fn_80227830();
    mCalls[2].fn_80227830();
}

void Unk802279C4::fn_80227A9C() {
    mCalls[0].fn_8022786C();
    mCalls[1].fn_8022786C();
    mCalls[2].fn_8022786C();
}

void Unk802279C4::fn_80227AD8() {
    mCalls[0].fn_802278A8();
    mCalls[1].fn_802278A8();
    mCalls[2].fn_802278A8();
}

void Unk802279C4::fn_80227B14() {
    mCalls[0].fn_802278A8();
    mCalls[1].fn_802278A8();
    mCalls[2].fn_802278A8();
}

BOOL Unk802279C4::fn_80227B50(s32 command) {
    Unk80227804 *call = fn_802279C4(command);
    if (call != NULL) {
        return call->fn_80227964();
    }
    return FALSE;
}

FloorModule::FloorModule() {
    fn_80227BB4();
}

// Makes the entry free
void FloorModule::fn_80227BB4() {
    mPrev = NULL;
    mNext = NULL;
    mIsPaused = FALSE;
    mIsStarted = FALSE;
    mId = 0;
    mOwner = 0;
    mPriority = 0;
}

void FloorModule::fn_80227BD8(u8 priority, u32 owner, FloorModuleInterface *module) {
    fn_80227BB4();
    mOwner = owner;
    mKind = FLOOR_MODULE_INTERFACE;
    mPriority = priority;
    mModule.asInterface = module;
}

// Pauses the module
void FloorModule::fn_80227C3C() {
    mIsPaused = TRUE;
    switch (mKind) {
        case FLOOR_MODULE_SCRIPTS: getScripts()->fn_80227A60(); break;
        case FLOOR_MODULE_4:       break;
        case FLOOR_MODULE_SCRIPT:  getScript()->fn_80227830(); break;
    }
}

// Continues the module
void FloorModule::fn_80227C80() {
    mIsPaused = FALSE;
    switch (mKind) {
        case FLOOR_MODULE_SCRIPTS: getScripts()->fn_80227A9C(); break;
        case FLOOR_MODULE_4:       break;
        case FLOOR_MODULE_SCRIPT:  getScript()->fn_8022786C(); break;
    }
}

void FloorModule::fn_80227CC4() {
    if (mKind == FLOOR_MODULE_SCRIPTS) {
        getScripts()->fn_80227B14();
    }
}

// Stops the module
void FloorModule::fn_80227CDC() {
    switch (mKind) {
        case FLOOR_MODULE_SCRIPTS: getScripts()->fn_80227AD8(); break;
        case FLOOR_MODULE_4:       break;
        case FLOOR_MODULE_SCRIPT:  getScript()->fn_802278A8(); break;
    }
}

// Runs a command
void FloorModule::fn_80227D18(s32 command, u32 arg1, s32 arg2) {
    u32 threadId = lbl_8063F640->fn_80226868();
    switch (mKind) {
        case FLOOR_MODULE_INTERFACE:
            if (fn_8022773C(mModule.asInterface, command, arg1, arg2, mIsStarted == FALSE)) {
                mIsStarted = TRUE;
            }
            break;
        case FLOOR_MODULE_SCRIPTS: getScripts()->fn_80227A04(command, mPriority, threadId, arg2); break;
        case FLOOR_MODULE_SCRIPT:
            if (command == mCommand) {
                getScript()->fn_802278E4(mPriority, threadId, arg2);
            }
            break;
    }
}

// Returns whether the function for a command still runs
BOOL FloorModule::fn_80227E04(s32 command) {
    switch (mKind) {
        case FLOOR_MODULE_SCRIPTS: return getScripts()->fn_80227B50(command);
        case FLOOR_MODULE_SCRIPT:
            if (command == mCommand) {
                return getScript()->fn_80227964();
            }
            return FALSE;
        case FLOOR_MODULE_4: break;
    }
    return FALSE;
}

FloorModuleList::FloorModuleList(u32 count) {
    mCount = count;
    mFirst = NULL;
    mModules = new FloorModule[count];
    if (mModules == NULL) {
        return;
    }
    mLastId = 1;
}

FloorModuleList::~FloorModuleList() {
    delete[] mModules;
}

// Returns the last module
FloorModule *FloorModuleList::fn_80227F58() {
    FloorModule *last = NULL;
    for (FloorModule *module = mFirst; module != NULL; module = module->mNext) {
        last = module;
    }
    return last;
}

// Returns a free entry
FloorModule *FloorModuleList::fn_80227F78() {
    if (mModules == NULL) {
        return NULL;
    }
    FloorModule *end = &mModules[mCount];
    for (FloorModule *module = mModules; module != end; module++) {
        if (module->mId == 0) {
            return module;
        }
    }
    return NULL;
}

// Returns the module with an id
FloorModule *FloorModuleList::fn_80227FC4(u32 id) {
    for (FloorModule *module = mModules; module != &mModules[mCount]; module++) {
        if (module->mId != 0 && id == module->mId) {
            return module;
        }
    }
    return NULL;
}

// Inserts a module at the place for its priority
void FloorModuleList::fn_80228000(FloorModule *module) {
    if (mFirst == NULL) {
        mFirst = module;
        return;
    }

    FloorModule *other = mFirst;
    while (other->getNext()) {
        if (other->mPriority >= module->mPriority) {
            break;
        }
        other = other->getNext();
    }
    if (other->getNext() == NULL && other->mPriority < module->mPriority) {
        module->mPrev = other;
        module->mNext = NULL;
        other->mNext = module;
        return;
    }
    if (other->mPrev != NULL) {
        other->mPrev->mNext = module;
    }
    module->mPrev = other->mPrev;
    module->mNext = other;
    other->mPrev = module;
    if (mFirst == other) {
        mFirst = module;
    }
}

// Takes a module out of the list
void FloorModuleList::fn_8022809C(FloorModule *module) {
    if (module->mPrev != NULL) {
        module->mPrev->mNext = module->mNext;
    }
    if (module->mNext != NULL) {
        module->mNext->mPrev = module->mPrev;
    }
    if (mFirst == module) {
        mFirst = module->mNext;
    }
    module->mPrev = NULL;
    module->mNext = NULL;
}

u32 FloorModuleList::fn_802280E8(u8 priority, u32 owner, FloorModuleInterface *module) {
    if (module == NULL) {
        return 0;
    }
    FloorModule *entry = fn_80227F78();
    if (entry == NULL) {
        return 0;
    }
    entry->fn_80227BB4();
    entry->fn_80227BD8(priority, owner, module);
    fn_80228000(entry);
    if (++mLastId == 0) {
        mLastId++;
    }
    return entry->mId = mLastId;
}

void FloorModuleList::fn_80228190(u32 id) {
    FloorModule *module = fn_80227FC4(id);
    if (module != NULL) {
        module->fn_80227CDC();
        fn_8022809C(module);
        module->fn_80227BB4();
    }
}

void FloorModuleList::fn_802281E8(u32 id) {
    FloorModule *module = fn_80227FC4(id);
    if (module != NULL) {
        module->fn_80227C3C();
    }
}

void FloorModuleList::fn_80228214(u32 id) {
    FloorModule *module = fn_80227FC4(id);
    if (module != NULL) {
        module->fn_80227C80();
    }
}

void FloorModuleList::fn_80228240(u32 id) {
    FloorModule *module = fn_80227FC4(id);
    if (module != NULL) {
        module->fn_80227CC4();
    }
}

void FloorModuleList::fn_8022826C(u32 owner) {
    for (FloorModule *module = mModules; module != &mModules[mCount]; module++) {
        if (owner == module->mOwner) {
            fn_80228190(module->mId);
        }
    }
}

void FloorModuleList::fn_802282E4(u32 owner) {
    for (FloorModule *module = mFirst; module != NULL; module = module->mNext) {
        if (owner == module->mOwner) {
            fn_802281E8(module->mId);
        }
    }
    if (lbl_8063F640->_20 != NULL) {
        lbl_8063F640->_20->fn_8022AA30(owner);
    }
    AppScript *script = lbl_8063F640->fn_80226910();
    if (script != NULL) {
        script->fn_8022AA30(owner);
    }
}

void FloorModuleList::fn_8022837C(u32 owner) {
    for (FloorModule *module = mFirst; module != NULL; module = module->mNext) {
        if (owner == module->mOwner) {
            fn_80228214(module->mId);
        }
    }
    if (lbl_8063F640->_20 != NULL) {
        lbl_8063F640->_20->fn_8022AAB4(owner);
    }
    AppScript *script = lbl_8063F640->fn_80226910();
    if (script != NULL) {
        script->fn_8022AAB4(owner);
    }
}

void FloorModuleList::fn_80228414(u32 owner) {
    for (FloorModule *module = mFirst; module != NULL; module = module->mNext) {
        if (owner == module->mOwner) {
            fn_80228240(module->mId);
        }
    }
    if (lbl_8063F640->_20 != NULL) {
        lbl_8063F640->_20->fn_8022A9AC(owner);
    }
    AppScript *script = lbl_8063F640->fn_80226910();
    if (script != NULL) {
        script->fn_8022A9AC(owner);
    }
}

u32 *FloorModuleList::fn_802284AC(s32 arg0) {
    FloorModuleInterface *interface;
    FloorModule *module;
    u32 alignedSize;
    u8 *pos;
    u8 *moduleData;
    u32 size;
    u32 *data;

    fn_8022894C();

    size = 0;
    for (FloorModule *module = mFirst; module != NULL; module = module->mNext) {
        FloorModuleInterface *interface = module->getInterface();
        if (interface != NULL) {
            u32 dataSize = interface->fn_8000AA88(arg0);
            if (dataSize != 0) {
                size += ALIGN_4(dataSize) + 8;
            }
        }
    }

    data = (u32 *)GSmem::alloc(size + 8);
    if (data == NULL) {
        return NULL;
    }
    mSaveSize = size + 8;
    data[0] = FLOOR_DATA_MAGIC;
    data[1] = size + 8;

    pos = (u8 *)(data + 2);
    for (module = mFirst; module != NULL; module = module->mNext) {
        interface = module->getInterface();
        if (interface != NULL) {
            u32 dataSize = interface->fn_8000AA88(arg0);
            if (dataSize == 0) {
                if (arg0 == 3) {
                    interface->fn_8000AA94(arg0, NULL, 0);
                }
            } else {
                alignedSize = ALIGN_4(dataSize);
                ((u32 *)pos)[0] = interface->fn_8000AA80();
                ((u32 *)pos)[1] = alignedSize + 8;
                moduleData = pos + 8;
                interface->fn_8000AA94(arg0, moduleData, alignedSize);
                pos = moduleData + alignedSize;
            }
        }
    }
    return data;
}

void FloorModuleList::fn_80228654(const void *data, u32 arg1, BOOL freeData) {
    FloorModuleInterface *interface;
    const u8 *pos;
    const u32 *header;
    FloorModule *module;
    const u8 *end;
    u32 id;
    u32 size;

    header = (const u32 *)data;
    if (header == NULL) {
        return;
    }
    fn_8022894C();

    pos = (const u8 *)header + 8;
    end = (const u8 *)header + header[1];
    if (header[0] != FLOOR_DATA_MAGIC) {
        return;
    }
    while (pos < end) {
        id = ((const u32 *)pos)[0];
        size = ((const u32 *)pos)[1];
        pos += 8;
        for (module = mFirst; module != NULL; module = module->mNext) {
            interface = module->getInterface();
            if (interface != NULL && id == interface->fn_8000AA80()) {
                interface->fn_8000AA90(arg1, pos, size - 8);
                pos += size - 8;
                break;
            }
        }
    }
    if (freeData) {
        GSmem::free((void *)header);
    }
}

void FloorModuleList::fn_80228760(u32 arg0, s32 command, s32 kind, s32 arg3, u32 owner) {
    if (command == FLOOR_COMMAND_A95C || command == FLOOR_COMMAND_A9B4) {
        // From the last module to the first
        FloorModule *prev;
        FloorModule *module = fn_80227F58();
        while (module != NULL) {
            prev = module->mPrev;
            if ((owner == module->mOwner || !module->mIsPaused) &&
                (kind == FLOOR_MODULE_ALL || kind == module->mKind)) {
                module->fn_80227D18(command, arg0, arg3);
            }
            module = module->mPrev ? module->mPrev : prev;
        }
    } else {
        FloorModule *module = mFirst;
        FloorModule *next;
        while (module != NULL) {
            next = module->mNext;
            if ((owner == module->mOwner || !module->mIsPaused) &&
                (kind == FLOOR_MODULE_ALL || kind == module->mKind)) {
                module->fn_80227D18(command, arg0, arg3);
            }
            module = module->mNext ? module->mNext : next;
        }
    }
}

BOOL FloorModuleList::fn_80228888(s32 command) {
    for (FloorModule *module = mFirst; module != NULL; module = module->mNext) {
        if (!module->mIsPaused && module->fn_80227E04(command)) {
            return FALSE;
        }
    }
    return TRUE;
}

void FloorModuleList::fn_802288F8(s32 command) {
    while (!fn_80228888(command)) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

void FloorModuleList::fn_8022894C() {}
