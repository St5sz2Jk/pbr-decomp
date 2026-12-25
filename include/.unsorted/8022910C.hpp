#pragma once

#include ".unsorted/8022494C.hpp"
#include ".unsorted/8022D72C.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>
#include <string.h>

struct GSthreadHandle;

// TODO Name; receives the messages of the conversion errors and does nothing with them
void fn_8022910C(const char *message);

namespace GSscript {
class Tiga;
}

// TODO Name; an instruction of a script. The operand of some of them is the next word.
// size: 0x4
struct Unk8022B4BCCode {
    /* 0x0 */ u8 mOp;
    /* 0x1 */ u8 _1;
    /* 0x2 */ union {
        s16 asS16;
        u16 asU16;
    } _2;

    // The number of the instruction that a jump goes to
    u32 getTarget() const {
        return _2.asU16 + (_1 << 16);
    }
};

// TODO Name; a pool of vectors that are counted
// size: 0x6C0
struct Unk802291C8 {
    /* 0x000 */ s8 mCounts[128]; // 0 for a free vector
    /* 0x080 */ s8 _80[64];
    /* 0x0C0 */ GSvec mVecs[128];

    Unk802291C8();
    ~Unk802291C8();

    void fn_80229238();
    GSvec *fn_8022927C();
    void fn_802292E4(GSvec *vec);
    s32 fn_8022932C(const GSvec *vec) const;
    void fn_8022937C(GSvec *vec);
};

// State of the GSscript interpreter that runs a script.
// size: 0x144
struct Unk8002A3F4 {
    /* 0x000 */ const Unk8022B4BCCode *mPC;
    /* 0x004 */ Unk8022DD34 *mFrame; // the arguments and the variables of the current function
    /* 0x008 */ Unk8022DD34 *mSP;    // top of the stack, which grows downwards
    /* 0x00C */ Unk8022DD34 **mCallSP;
    // The first one is the value returned to the script by the current command
    /* 0x010 */ Unk8022DD34 _10[4];
    /* 0x030 */ Unk8022DD34 *mStack;
    /* 0x034 */ Unk8022DD34 **mCallStack;
    // The string of _10[0], when it is one
    /* 0x038 */ char mString[0x100];
    // The vector of _10[0], when it is one
    /* 0x138 */ GSvec _138;
};

// TODO Names
#define SCRIPT_THREAD_ACTIVE (1 << 0)
#define SCRIPT_THREAD_PAUSED (1 << 1)
#define SCRIPT_THREAD_WAITS_FOR_TIMER (1 << 2)
#define SCRIPT_THREAD_RUNNING (1 << 3)

// TODO Name; a function of a script that runs
// size: 0x184
struct Unk802293BC {
    /* 0x000 */ u32 mFlags;
    /* 0x004 */ f32 mWaitTime;
    /* 0x008 */ s32 mWaitCount; // number of updates to wait
    /* 0x00C */ Unk8002A3F4 mState;
    /* 0x150 */ s32 _150;
    /* 0x154 */ Unk8022DD34 *mStack;
    /* 0x158 */ s32 mStackSize;
    /* 0x15C */ Unk8022DD34 **mCallStack;
    /* 0x160 */ s32 mCallStackSize;
    /* 0x164 */ u8 mTimer; // waits until this timer reaches mTimerEnd
    /* 0x168 */ f32 mTimerEnd;
    /* 0x16C */ u8 mFlagCondition; // 0 none, 1 waits until the flag is less than mFlagValue, 2 until it is equal
    /* 0x16D */ u8 mFlag;
    /* 0x170 */ s32 mFlagValue;
    /* 0x174 */ GSscript::Tiga *mScript;
    /* 0x178 */ s32 mId;
    /* 0x17C */ u32 mFloorId;
    /* 0x180 */ GSthreadHandle *mThread;

    Unk802293BC();
    ~Unk802293BC();

    void fn_80229478();
    void fn_80229514(s32 stackSize, s32 callStackSize);
    void fn_802295C4();
    bool fn_8022965C();
    BOOL fn_8022976C(Unk8023076CStream *stream);
    void fn_80229B08();

    s32 getId() {
        return mId;
    }

    // volatile, since the threads of other functions change the flags
    BOOL isRunning() const volatile {
        return mFlags & SCRIPT_THREAD_RUNNING;
    }

    void waitForTimer(u8 timer, f32 end) {
        mTimer = timer;
        mTimerEnd = end;
        mFlags |= SCRIPT_THREAD_WAITS_FOR_TIMER;
    }

    void start(const Unk8022B4BCCode *code) {
        mState.mPC = code;
        mFlags = SCRIPT_THREAD_ACTIVE;
        mWaitTime = 0.0f;
        mWaitCount = 0;
    }
};

// NOTE Name known from RTTI
// size: 0x10
class CChankBlock : public CChank {
public:
    CChankBlock() {}
    virtual ~CChankBlock() {}
};

namespace GSscript {

// TODO Name; a function of a script
// size: 0x8
struct Unk8022D02C {
    /* 0x0 */ const Unk8022B4BCCode *mCode;
    /* 0x4 */ const char *mName;
};

// A script. The name is the RTTI name of the base class of AppScript.
// size: 0x98C
class Tiga {
public:
    /* 0x000 */ CChankBlock mFile;
    /* 0x010 */ u32 _10; // size of the file
    /* 0x014 */ u32 _14;
    /* 0x018 */ Unk802291C8 mVecs;
    /* 0x6D8 */ u8 _unk6D8[0x200];
    /* 0x8D8 */ u32 _8D8;
    /* 0x8DC */ s32 mThreadCount;
    /* 0x8E0 */ f32 mTimers[4];
    /* 0x8F0 */ Unk802293BC *mThreads[8];
    /* 0x910 */ tigaCellMemory *mStrings;
    /* 0x914 */ Unk8002A3F4 *_914;
    /* 0x918 */ u8 mFlags[16];
    /* 0x928 */ s32 mNextId;
    /* 0x92C */ bool _92C;
    /* 0x930 */ s32 _930;
    /* 0x934 */ s32 _934;
    /* 0x938 */ Unk8022DD34 *mResult; // of the last function that ended
                                      // 1 when the owner of the script updates it, 0 when each function has a thread
    /* 0x93C */ u8 _93C;
    /* 0x940 */ s32 _940; // number of functions
    /* 0x944 */ const u8 *_944;
    /* 0x948 */ const Unk8022B4BCCode *mCode;
    /* 0x94C */ s32 mGlobalCount;
    /* 0x950 */ Unk8022DD34 *mGlobals;
    /* 0x954 */ s32 _954;
    // The string table of the script, the data of its STRG block. fn_80027B4C also converts values
    // to strings in it, which overwrites the table. The game does this.
    /* 0x958 */ char *_958;
    /* 0x95C */ s32 _95C;
    /* 0x960 */ GSvec *_960; // the constant vectors
    /* 0x964 */ s32 _964;
    /* 0x968 */ Unk8023020CPair *_968;
    // Number of entries of _970
    /* 0x96C */ s32 _96C;
    /* 0x970 */ Unk8022DB40 **_970;
    /* 0x974 */ s32 mFunctionCount;
    /* 0x978 */ Unk8022D02C *mFunctions;
    /* 0x97C */ s32 _97C;
    /* 0x980 */ u8 _980;
    /* 0x984 */ Unk802293BC *mCurrent;

    // vtable pointer: 0x988
    /* 0x08 */ virtual s32 fn_80229E94(s32 type, s32 command, Unk8022DD34 *args, Unk8022DD34 *result);
    /* 0x0C */ virtual s32 fn_80229E9C(s32 command, Unk8022DD34 *args, Unk8022DD34 *result);
    /* 0x10 */ virtual s32 fn_80229EA4(Unk8022DD34 *result, s32 id, s32 component);
    /* 0x14 */ virtual s32 fn_80229EAC(Unk8022DD34 *value, s32 id, s32 component);
    /* 0x18 */ virtual void fn_8022D708(CChank *blocks) {}
    /* 0x1C */ virtual void fn_8022D704() {}
    /* 0x20 */ virtual ~Tiga();

    // TODO Names
    Tiga();
    void fn_80229DD4();
    void fn_80229EB4(void *file);
    void fn_80229F44();
    bool fn_8022A028(CChank *file);
    // Runs a function of the script, with argCount arguments
    s32 fn_8022A2B4(s32 function, Unk8022DD34 *args, s32 argCount, s32 arg3);
    s32 fn_8022A35C(const Unk8022B4BCCode *code, Unk8022DD34 *args, s32 argCount, s32 arg3);
    // The same, and waits until it ends
    s32 fn_8022A6A4(s32 function, Unk8022DD34 *args, s32 argCount, Unk8022DD34 *result);
    bool fn_8022A768(const Unk8022B4BCCode *code, s32 *index, s32 *id);
    Unk802293BC *fn_8022A85C(s32 id);
    void fn_8022A8A8(s32 id);
    s32 fn_8022A900(s32 id);
    void fn_8022A940();
    void fn_8022A9AC(u32 floorId);
    void fn_8022AA30(u32 floorId);
    void fn_8022AAB4(u32 floorId);
    void fn_8022AB38(s32 id);
    void fn_8022AB74(s32 id);
    s32 fn_8022ABA8(f32 deltaTime);
    BOOL fn_8022AD28(s32 id, f32 deltaTime);
    void fn_8022AE44(u32 op, Unk8022DD34 *result, Unk8022DD34 *value);
    void fn_8022B1EC(u32 op, Unk8022DD34 *result, Unk8022DD34 *left, Unk8022DD34 *right);
    s32 fn_8022B4BC(Unk802293BC *thread);
    s32 fn_8022C1B0(s32 type, s32 command, Unk8022DD34 *args, Unk8022DD34 *result);
    void fn_8022CF38(Unk8022DD34 *result, s32 id, s32 component);
    void fn_8022CF80(Unk8022DD34 *value, s32 id, s32 component);
    const Unk8022B4BCCode *fn_8022CF90(s32 function);
    s32 fn_8022CFB8(s32 id);
    // Returns the id of a function of the script
    s32 fn_8022D02C(const char *name);
    BOOL fn_8022D0D0(const u8 *data, u32 size);
    void fn_8022D6C0();

    u8 getFlag(s32 index) const {
        if (isFlag(index)) {
            return mFlags[index];
        }
        return 0;
    }

    void setFlag(s32 index, s32 value) {
        if (isFlag(index)) {
            mFlags[index] = value;
        }
    }

    // Reads the timers and flags of a saved state
    void readVariables(Unk8023076CStream *stream) {
        for (s32 i = 0; i < 4; i++) {
            mTimers[i] = stream->readF32();
        }
        for (s32 i = 0; i < 16; i++) {
            mFlags[i] = stream->readU8();
        }
    }

    Unk8022DB40 *getArray(s32 index) const {
        if (index < 0 || index >= _96C) {
            return NULL;
        }
        return _970[index];
    }

    const Unk8023020CPair *getPair(s32 index) const {
        return &_968[index];
    }

    const Unk8023020CPair *findPair(u32 a, u32 b) {
        for (s32 i = 0; i < _964; i++) {
            const Unk8023020CPair *pair = getPair(i);
            if (a == pair->_0 && b == pair->_4) {
                return getPair(i);
            }
        }
        return NULL;
    }

    static BOOL isFlag(s32 index) {
        if (index < 16 && index >= 0) {
            return TRUE;
        }
        return FALSE;
    }

    // Makes a value a vector that can be written, for an instruction that writes a component of one
    void makeVec(Unk8022DD34 *value, u8 type) {
        if (type == 4 && value->_0 != 4) {
            value->clear();
            GSvec *vec = mVecs.fn_8022927C();
            value->_0 = 4;
            value->_2 = 0;
            value->_4.asVec = vec;
        }
    }

    // Makes a string the result of the current command
    void setResultString(const char *string) {
        strncpy(_914->mString, string, 255);
        _914->_10[0]._4.asString = _914->mString;
        _914->_10[0]._0 = 3;
    }

    // Makes a vector the result of the current command
    void setResultVec(const GSvec &vec) {
        _914->_138 = vec;
        _914->_10[0]._4.asVec = &_914->_138;
        _914->_10[0]._0 = 4;
    }

    // Makes a value of an array the result of the current command
    void setResultValue(Unk8022DD34 *value, Unk8022DD34 *result) {
        if (value->_0 == 3) {
            setResultString(value->_4.asString);
        } else if (value->_0 == 4) {
            setResultVec(*value->_4.asVec);
        } else {
            *result = *value;
        }
    }
};

} // namespace GSscript

extern GSscript::Tiga *lbl_8063F670; // the script that runs

inline void Unk8022DD34::clear() {
    if (_0 == 1 || _0 == 2) {
        _0 = 0;
    } else {
        lbl_8063F670->mStrings->fn_8022D9AC(this);
        _0 = 0;
        _2 = 0;
    }
}

inline void Unk8022DD34::retain() {
    if (_0 != 1 && _0 != 2) {
        lbl_8063F670->mStrings->fn_8022D8E0(this);
    }
}
