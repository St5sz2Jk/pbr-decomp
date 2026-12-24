#include ".unsorted/80226364.hpp"

#include ".unsorted/80025390.hpp"
#include ".unsorted/80225E44.hpp"
#include ".unsorted/8022773C.hpp"
#include ".unsorted/80228970.hpp"
#include ".unsorted/8022910C.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSthread.hpp"
#include "gs/render/8023EA44.hpp"

#include <revolution/os/OSFastCast.h>
#include <string.h>

#include "common.hpp"

using namespace gsapi;

// The thread of a floor has its id plus this number
#define FLOOR_THREAD_ID 0x5001

#define FLOOR_MANAGER_THREAD_ID 2000
#define FLOOR_THREAD_STACK_SIZE 0x4000

#define NO_FLOOR 0xFFFFFFFF

FloorManager *lbl_8063F640;
GSfloorData *lbl_8063F644;

void fn_80227644(f32 deltaTime);
void fn_80227658(GScamera *camera);
void *fn_8022766C(void *);

FloorManager::FloorManager() {
    _14 = FALSE;
    _00 = NULL;
    _04 = NULL;
    _28 = 0;
    _2C = 0;
    _24 = FALSE;
    mNextFloor = 0;
    mNextState = FLOOR_STATE_NONE;
    mState = FLOOR_STATE_NONE;
    _20 = NULL;
    _1C = 0;
    GSprocessModule::getInstance()->fn_8023EB58(fn_80227644, fn_80227658, 3, 12);
}

FloorManager::~FloorManager() {
    if (_00 != NULL) {
        delete _00;
        _00 = NULL;
    }
    if (_04 != NULL) {
        delete _04;
        _04 = NULL;
    }
}

void FloorManager::fn_80226494(u32 floorCount, u32 moduleCount) {
    if (_00 != NULL) {
        delete _00;
        _00 = NULL;
    }
    if (_04 != NULL) {
        delete _04;
        _04 = NULL;
    }
    _00 = new FloorModuleList(moduleCount);
    _04 = new Unk80228D38(floorCount);
    mState = FLOOR_STATE_NONE;

    FloorModuleLocalFuntion *module = new FloorModuleLocalFuntion();
    if (_00 != NULL) {
        _00->fn_802280E8(0, 0, module);
    }

    GSthreadHandle *thread = GSthreadManager::sInstance->createThread(FLOOR_MANAGER_THREAD_ID,
                                                                      fn_8022766C,
                                                                      NULL,
                                                                      FLOOR_THREAD_STACK_SIZE,
                                                                      8,
                                                                      1);
    thread->setName("floorMainThread");
}

void FloorManager::fn_802265D4(GSfloorData *floorData) {
    lbl_8063F644 = floorData;
}

BOOL FloorManager::fn_802265DC(u32 floorId) {
    if (mState != FLOOR_STATE_NONE) {
        return FALSE;
    }
    if (lbl_8063F644 != NULL && lbl_8063F644->fn_8000AC44(floorId) == NULL) {
        return FALSE;
    }
    _04->getCurrent()->fn_80228C24(floorId);
    _04->fn_80229000(floorId + FLOOR_THREAD_ID);
    _04->fn_80228FD4(2);
    mState = FLOOR_STATE_START;
    return TRUE;
}

// Stops the functions of the script before the floor changes
BOOL FloorManager::fn_80226690() {
    if (mState != FLOOR_STATE_RUN) {
        return FALSE;
    }
    _00->fn_80228414(_04->getCurrent()->_00);
    _04->fn_80228FD4(6);
    mNextFloor = NO_FLOOR;
    return TRUE;
}

BOOL FloorManager::fn_80226700(u32 floorId) {
    if (_04->_04 >= _04->_08 - 1) {
        return FALSE;
    }
    mState = FLOOR_STATE_ENTER;
    mNextFloor = floorId;
    _14 = TRUE;
    return TRUE;
}

BOOL FloorManager::fn_8022673C() {
    if (mState != FLOOR_STATE_RUN) {
        return FALSE;
    }
    if ((s32)_04->_04 <= 0) {
        return FALSE;
    }
    fn_80226690();
    mNextState = FLOOR_STATE_LEAVE;
    _14 = TRUE;
    return TRUE;
}

BOOL FloorManager::fn_802267A8(u32 floorId) {
    if (mState != FLOOR_STATE_RUN) {
        return FALSE;
    }
    if (lbl_8063F644 != NULL && lbl_8063F644->fn_8000AC44(floorId) == NULL) {
        return FALSE;
    }
    fn_80226690();
    mNextState = FLOOR_STATE_CHANGE;
    mNextFloor = floorId;
    _14 = TRUE;
    return TRUE;
}

u32 FloorManager::fn_8022683C() {
    if (_04 != NULL) {
        return _04->getCurrent()->_04;
    }
    return 0;
}

u32 FloorManager::fn_80226868() {
    return _04->getCurrent()->_00;
}

u32 FloorManager::fn_80226880() {
    GSfloor *floor = fn_802275FC(fn_8022683C());
    if (floor != NULL) {
        return floor->fn_8000AAE4();
    }
    return 0;
}

BOOL FloorManager::fn_802268D8() {
    return _04->getCurrent()->_10;
}

BOOL FloorManager::fn_802268F4() {
    return _04->getCurrent()->_11;
}

AppScript *FloorManager::fn_80226910() {
    return _04->getCurrent()->fn_80228B84();
}

void FloorManager::fn_80226928(void *script) {
    Unk80228B0C *floor = _04->getCurrent();
    if (floor != NULL && script != NULL && memcmp(script, "TCOD", 4) == 0) {
        floor->_18 = 3;
        if (floor->fn_80228B84() != NULL) {
            floor->fn_80228B84()->fn_80229EB4(script);
        }
    }
}

void FloorManager::fn_802269B8(void *script) {
    Unk80228B0C *floor = _04->getCurrent();
    if (floor != NULL) {
        if (floor->fn_80228B84() != NULL) {
            floor->fn_80228B84()->fn_80229F44();
        }
        floor->_18 = 2;
    }
}

// Returns how the floor starts: 0 or 1 when it is new, 2 when the player comes back to it, 3 from a saved state
s32 FloorManager::fn_80226A18() {
    Unk80228B0C *floor = _04->getCurrent();
    if (_24) {
        return 3;
    }
    if (floor->_11) {
        return 2;
    }
    return floor->_10 != 0;
}

void FloorManager::fn_80226A68() {
    if (mThread == OSGetCurrentThread()) {
        return;
    }
    while (_14) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// Loads a floor
void FloorManager::fn_80226ABC(u32 floorId, s32 arg1) {
    u32 fsysId;
    GSfloor *floor = fn_802275FC(floorId);
    GSmem::setDefaultGroupID(floor->fn_8000AB18());
    fsysId = floor->fn_8000AAE4();
    _00->fn_80228760(floor->fn_8000AAF0(), FLOOR_COMMAND_A810, FLOOR_MODULE_INTERFACE, arg1, -1);
    if (fsysId != 0) {
        GSfsys::loadFsys(fsysId);
    }
    GSthreadManager::sInstance->sleepCurrentThread();
    GSthreadManager::sInstance->sleepCurrentThread();
}

// Frees a floor
void FloorManager::fn_80226B88(u32 floorId, BOOL stopThread, s32 arg2) {
    GSfloor *floor = fn_802275FC(floorId);
    GSfloor *nextFloor = NULL;
    if (lbl_8063F644 != NULL) {
        nextFloor = lbl_8063F644->fn_8000AC44(mNextFloor);
    }
    if (nextFloor->fn_8000AAFC()) {
        fn_80227570();
    }
    _00->fn_80228760(floor->fn_8000AAF0(), FLOOR_COMMAND_A9B4, FLOOR_MODULE_INTERFACE, arg2, -1);
    if (stopThread) {
        GSthreadManager::sInstance->stopThread(fn_80226868());
    }
    if (floor->fn_8000AAE4() != 0) {
        GSfsys::fn_80249890(floor->fn_8000AAE4());
    }
    GScache::freeFsysCacheEntries(floor->fn_8000AAD8());
    _04->getCurrent()->fn_80228C84();
    _14 = FALSE;
}

// Runs a floor for a frame. Returns 0 when it ends.
u32 FloorManager::fn_80226CD8(Unk80228B0C *floor) {
    switch (floor->_220) {
        case 2:
            fn_80226DD8(floor, fn_80226A18());
            floor->fn_80228BE8();
            break;
        case 4: {
            u32 floorId = floor->_04;
            _00->fn_80228760(floorId, FLOOR_COMMAND_A91C, FLOOR_MODULE_ALL, fn_80226A18(), -1);
            if (floor->_220 == 4) {
                floor->_220 = 5;
            }
            break;
        }
        case 5:
            _24 = FALSE;
            _00->fn_80228760(floor->_04, FLOOR_COMMAND_A91C, FLOOR_MODULE_INTERFACE, 0, -1);
            break;
        case 6: fn_80226FA8(floor, 0); return 0;
    }
    return 1;
}

// Starts a floor, see fn_80226A18 for kind
void FloorManager::fn_80226DD8(Unk80228B0C *floor, s32 kind) {
    BOOL isLoaded = FALSE;
    Unk80226DD8 state;

    if (kind == 3 && fn_802274A8(&state) == NULL) {
        kind = 0;
    }
    if (kind == 2 || kind == 3) {
        _00->fn_80228760(floor->_04, FLOOR_COMMAND_A814, FLOOR_MODULE_INTERFACE, kind, floor->_00);
    } else {
        _00->fn_80228760(floor->_04, FLOOR_COMMAND_A814, FLOOR_MODULE_ALL, kind, -1);
    }
    GSthreadManager::sInstance->sleepCurrentThread();
    _00->fn_802288F8(FLOOR_COMMAND_A814);

    if (kind == 3) {
        _00->fn_80228654(state._08, 3, FALSE);
        AppScript *script = floor->fn_80228B84();
        if (script != NULL) {
            isLoaded = script->fn_8022D0D0(state._04, state._00->_08);
        }
        if (!isLoaded) {
            _00->fn_80228760(floor->_04, FLOOR_COMMAND_A814, FLOOR_MODULE_SCRIPTS, kind, floor->_00);
            GSthreadManager::sInstance->sleepCurrentThread();
            _00->fn_802288F8(FLOOR_COMMAND_A814);
            floor->_220 = 4;
        } else {
            fn_80228A54("anywaysave_restart", fn_80226868(), 0, 0, 0);
            _30 = 1;
            _34 = 2;
            floor->_220 = 5;
        }
    } else if (floor->_11) {
        _00->fn_8022837C(floor->_00);
        _04->fn_80229098();
        GSthreadManager::sInstance->resumeThread(floor->_00);
        floor->_220 = 5;
    } else {
        floor->_220 = 4;
    }
    fn_80227558();
}

// Ends a floor. kind is 1 when another floor starts above it, else 0.
void FloorManager::fn_80226FA8(Unk80228B0C *floor, s32 kind) {
    fn_8022756C();
    if (kind == 1) {
        _00->fn_80228760(floor->_04, FLOOR_COMMAND_A95C, FLOOR_MODULE_INTERFACE, kind, -1);
    } else {
        _00->fn_80228760(floor->_04, FLOOR_COMMAND_A95C, FLOOR_MODULE_ALL, kind, -1);
    }
    GSthreadManager::sInstance->sleepCurrentThread();
    if (kind != 1) {
        _00->fn_802288F8(FLOOR_COMMAND_A95C);
    }
}

void *FloorManager::fn_8022704C() {
    mThread = OSGetCurrentThread();
    while (TRUE) {
        switch (mState) {
            case FLOOR_STATE_NONE:  GSthreadManager::sInstance->sleepCurrentThread(); break;
            case FLOOR_STATE_START: {
                GSthreadManager::sInstance->sleepCurrentThread();
                u32 floorId = _04->getCurrent()->_04;
                fn_80226ABC(floorId, _04->fn_80228FC0());
                _04->fn_80228FD4(2);
                mState = FLOOR_STATE_RUN;
                break;
            }
            case FLOOR_STATE_RUN:
                if (fn_80226CD8(_04->getCurrent()) == 1) {
                    GSthreadManager::sInstance->sleepCurrentThread();
                } else {
                    mState = mNextState;
                }
                break;
            case FLOOR_STATE_CHANGE:
                _00->fn_8022826C(_04->getCurrent()->_00);
                fn_80226B88(_04->getCurrent()->_04, TRUE, 0);
                _04->getCurrent()->fn_80228BE8();
                if (mNextFloor != NO_FLOOR) {
                    _04->getCurrent()->fn_80228C24(mNextFloor);
                    _04->fn_80229000(mNextFloor + FLOOR_THREAD_ID);
                    mState = FLOOR_STATE_START;
                } else {
                    mState = FLOOR_STATE_NONE;
                }
                break;
            case FLOOR_STATE_ENTER: {
                fn_8022756C();
                _04->getCurrent()->fn_80228BC0();
                u32 *data = _00->fn_802284AC(_04->fn_80228EF4());
                _04->fn_80228FEC((u32)data, _00->mSaveSize);
                fn_80226FA8(_04->getCurrent(), 1);
                _04->fn_80228F80()->fn_8000AACC();
                fn_80226B88(_04->getCurrent()->_04, FALSE, 1);
                _00->fn_802282E4(_04->getCurrent()->_00);
                _04->fn_80229044();
                GSthreadManager::sInstance->suspendThread(_04->getCurrent()->_00);
                _04->fn_80228E44(mNextFloor);
                mState = FLOOR_STATE_START;
                break;
            }
            case FLOOR_STATE_LEAVE: {
                _00->fn_8022826C(_04->getCurrent()->_00);
                mNextFloor = _04->getCurrent()->_04;
                fn_80226B88(_04->getCurrent()->_04, TRUE, 2);
                _04->fn_80228EAC();
                fn_80226ABC(_04->getCurrent()->_04, 2);
                u32 data = _04->getCurrent()->_08;
                _00->fn_80228654((void *)data, _04->fn_80228EF4(), TRUE);
                _04->getCurrent()->fn_80228C50(0, 0);
                _04->fn_80228FD4(2);
                mState = FLOOR_STATE_RUN;
                break;
            }
            case FLOOR_STATE_REPLACE: {
                u32 nextFloor = mNextFloor;
                _00->fn_8022826C(_04->getCurrent()->_00);
                fn_80226B88(_04->getCurrent()->_04, TRUE, 2);
                _04->fn_80228EAC();
                _04->freeData();
                _04->getCurrent()->fn_80228BE8();
                _00->fn_80228414(_04->getCurrent()->_00);
                fn_80226FA8(_04->getCurrent(), 0);
                mNextFloor = nextFloor;
                _14 = TRUE;
                mState = FLOOR_STATE_CHANGE;
                break;
            }
        }
    }
}

// Loads the saved state of the floor. Returns NULL when there is none.
Unk802274A8 *FloorManager::fn_802274A8(Unk80226DD8 *state) {
    if (_38 != NULL) { // BUG: should be ==
        return NULL;
    }
    Unk802274A8 *header = _38->vfunc_08();
    if (state != NULL) {
        state->_00 = header;
        if (header->_04 == 0) {
            return NULL;
        }
        state->_04 = (u8 *)header + sizeof(Unk802274A8);
        state->_08 = state->_04 + header->_08;
        if (_28 < header->_14) {
            _28 = header->_14;
            _2C = state->_00->_18;
        }
    }
    return header;
}

void FloorManager::fn_80227558() {
    _30 = 1;
    _34 = 2;
}

void FloorManager::fn_8022756C() {}

void FloorManager::fn_80227570() {}

GSthreadHandle *
fn_80227574(void *(*func)(void *), void *userParam, u32 stackSize, OSPriority priority, u16 attributes) {
    if (func == NULL) {
        return NULL;
    }
    if (stackSize == 0) {
        stackSize = FLOOR_THREAD_STACK_SIZE;
    }
    return GSthreadManager::sInstance->createThread(lbl_8063F640->fn_80226868(),
                                                    func,
                                                    userParam,
                                                    stackSize,
                                                    priority,
                                                    attributes);
}

// TODO Name: only calls fn_80227574
GSthreadHandle *
fn_802275F8(void *(*func)(void *), void *userParam, u32 stackSize, OSPriority priority, u16 attributes) {
    return fn_80227574(func, userParam, stackSize, priority, attributes);
}

GSfloor *FloorManager::fn_802275FC(u32 id) {
    if (lbl_8063F644 != NULL) {
        return lbl_8063F644->fn_8000AC44(id);
    }
    return NULL;
}

void FloorManager::fn_80227620() {
    Unk80228B0C *floor = _04->getCurrent();
    if (floor != NULL) {
        floor->fn_80228CF8();
    }
}

void FloorManager::fn_80227640() {}

void fn_80227644(f32 deltaTime) {
    if (lbl_8063F640 != NULL) {
        lbl_8063F640->fn_80227620();
    }
}

void fn_80227658(GScamera *camera) {
    if (lbl_8063F640 != NULL) {
        lbl_8063F640->fn_80227640();
    }
}

void *fn_8022766C(void *) {
    OSInitFastCast();
    return lbl_8063F640->fn_8022704C();
}

void fn_802276A4(u32 floorCount, u32 moduleCount, GSfloorData *floorData) {
    lbl_8063F640 = new FloorManager();
    lbl_8063F640->fn_80226494(floorCount, moduleCount);
    if (floorData != NULL) {
        lbl_8063F640->fn_802265D4(floorData);
    }
}
