#include ".unsorted/8022910C.hpp"

#include ".unsorted/80025390.hpp"
#include ".unsorted/8022494C.hpp"
#include ".unsorted/80224B10.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/8022D72C.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSthread.hpp"
#include "gs/GSvideo.hpp"
#include "main.hpp"

#include <math.h>
#include <revolution.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.hpp"

// TODO math.h replaces abs with the intrinsic, but this file calls the function.
#undef abs
extern "C" int abs(int n);

#define RAD_TO_DEG (180.0f / PI)

#define SCRIPT_STACK_SIZE 256
#define SCRIPT_CALL_STACK_SIZE 128
#define SCRIPT_THREAD_STACK_SIZE 0x2000
#define SCRIPT_STRING_SIZE 255

/* lbl_8063F670 */ GSscript::Tiga *lbl_8063F670;

// TODO Name; receives the messages of the conversion errors and does nothing with them
void fn_8022910C(const char *message) {}

// The thread of a function of a script.
// TODO GSthreadManager passes a thread only its GSthreadHandle, which has these in mParams.
void fn_80229110(GSscript::Tiga *script, s32 id) {
    OSInitFastCast();
    script->fn_8022AD28(id, fn_8000739C());
    while (script->fn_8022A900(id)) {
        GSthreadManager::sInstance->sleepCurrentThread();
        if (!script->fn_8022A900(id)) {
            break;
        }
        script->fn_8022AD28(id, fn_8000739C());
    }
}

// TODO Name
static inline GSthreadHandle *createScriptThread() {
    GSthreadHandle *thread = fn_802275F8((void *(*)(void *))fn_80229110, NULL, SCRIPT_THREAD_STACK_SIZE, 9, 1);
    thread->setName("GSscript thread");
    return thread;
}

Unk802291C8::Unk802291C8() {
    fn_80229238();
}

Unk802291C8::~Unk802291C8() {}

void Unk802291C8::fn_80229238() {
    memset(mCounts, 0, sizeof(mCounts));
    memset(_80, 0, sizeof(_80));
}

// TODO Returns a free vector, set to 0, or NULL. The loop also looks at the byte after mCounts.
GSvec *Unk802291C8::fn_8022927C() {
    s8 *count = mCounts;
    for (s32 i = 0; count <= mCounts + 128; count++, i++) {
        if (*count == 0) {
            *count = 1;
            mVecs[i].set(0.0f, 0.0f, 0.0f);
            return &mVecs[i];
        }
    }
    return NULL;
}

void Unk802291C8::fn_802292E4(GSvec *vec) {
    s32 index = fn_8022932C(vec);
    if (index >= 0 && mCounts[index] > 0) {
        mCounts[index]--;
    }
}

// TODO Returns the index of a vector, or -1 when it is not one of the pool.
s32 Unk802291C8::fn_8022932C(const GSvec *vec) const {
    if (vec < mVecs || vec >= mVecs + 128) {
        return -1;
    }
    s32 index = vec - mVecs;
    if (index < 0 || index >= 128) {
        return -1;
    }
    return index;
}

void Unk802291C8::fn_8022937C(GSvec *vec) {
    s32 index = fn_8022932C(vec);
    if (index >= 0) {
        mCounts[index]++;
    }
}

Unk802293BC::Unk802293BC() {
    mFlags = 0;
    mStack = NULL;
    mCallStack = NULL;
    memset(&mState, 0, sizeof(mState));
    mThread = NULL;
    fn_80229514(SCRIPT_STACK_SIZE, SCRIPT_CALL_STACK_SIZE);
}

Unk802293BC::~Unk802293BC() {
    fn_80229478();
}

void Unk802293BC::fn_80229478() {
    mState._10[0].clear();
    if (mStack != NULL) {
        delete[] mStack;
        mStack = NULL;
    }
    if (mCallStack != NULL) {
        delete[] mCallStack;
        mCallStack = NULL;
    }
    mFlags = 0;
}

void Unk802293BC::fn_80229514(s32 stackSize, s32 callStackSize) {
    fn_80229478();
    mStack = new Unk8022DD34[stackSize];
    if (mStack != NULL) {
        for (Unk8022DD34 *value = mStack; value != mStack + stackSize; value++) {
            value->_0 = 0;
        }
    }
    mCallStack = new Unk8022DD34 *[callStackSize];
    if (mCallStack != NULL) {
        memset(mCallStack, 0, callStackSize * sizeof(*mCallStack));
    }
    mStackSize = stackSize;
    mCallStackSize = callStackSize;
}

void Unk802293BC::fn_802295C4() {
    memset(&mState, 0, sizeof(mState));
    mState.mSP = mStack + mStackSize;
    mState.mStack = mStack;
    mState.mCallSP = mCallStack + mCallStackSize;
    mState.mCallStack = mCallStack;
    mState.mSP--;
    mState.mSP->_0 = 8;
    mState.mSP->_4.asInt = 0;
    _150 = 0;
    mState.mFrame = mState.mSP;
    mFlags = 0;
    mFloorId = 0;
    mThread = NULL;
}

// TODO Returns whether the function does not wait for a timer or a flag.
bool Unk802293BC::fn_8022965C() {
    if (mFlags & SCRIPT_THREAD_WAITS_FOR_TIMER) {
        if (mScript->mTimers[mTimer] >= mTimerEnd) {
            mFlags &= ~SCRIPT_THREAD_WAITS_FOR_TIMER;
        } else {
            return false;
        }
    }
    if (mFlagCondition != 0) {
        if (mFlagCondition == 2) {
            GSscript::Tiga *script = mScript;
            if (mFlagValue != script->getFlag(mFlag)) {
                return false;
            }
        } else if (mFlagCondition == 1) {
            GSscript::Tiga *script = mScript;
            if (script->getFlag(mFlag) >= mFlagValue) {
                return false;
            }
        }
        mFlagCondition = 0;
    }
    return true;
}

// TODO Reads the state from a saved state.
BOOL Unk802293BC::fn_8022976C(Unk8023076CStream *stream) {
    const Unk8022B4BCCode *code = mScript->mCode;
    mFlags = stream->readU32();
    mWaitTime = stream->readF32();
    mWaitCount = stream->readU32();
    u32 pc = stream->readU32();
    u32 frame = stream->readU32();
    u32 sp = stream->readU32();
    u32 callSP = stream->readU32();
    mState.mPC = code + pc;
    mState.mFrame = mState.mStack + frame;
    mState.mSP = mState.mStack + sp;
    mState.mCallSP = mState.mCallStack + callSP;
    for (s32 i = 0; i < 4; i++) {
        mState._10[i].fn_8023076C(stream);
    }
    _150 = stream->readU32();
    mStackSize = stream->readU32();
    for (s32 i = 0; i < mStackSize; i++) {
        mStack[i].fn_8023076C(stream);
    }
    mCallStackSize = stream->readU32();
    for (s32 i = 0; i < mCallStackSize; i++) {
        mCallStack[i] = mState.mStack + stream->readU32();
    }
    mTimer = stream->readU8();
    mTimerEnd = stream->readF32();
    mFlagCondition = stream->readU8();
    mFlag = stream->readU8();
    mFlagValue = stream->readU32();
    return TRUE;
}

// TODO Ends the function.
void Unk802293BC::fn_80229B08() {
    if (mFlags != 0) {
        mState._10[0].clear();
        for (Unk8022DD34 *value = mState.mSP; value != mStack + mStackSize; value++) {
            value->clear();
        }
    }
    if (mThread != NULL) {
        mThread->stopThread(false);
        mThread = NULL;
    }
    mFlags = 0;
}

// TODO Name; a block of the file
struct Unk8022A028Block {
    /* 0x00 */ u8 _unk00[0x10];
    /* 0x10 */ s32 mCount;
    /* 0x14 */ u8 _unk14[0x4];
    /* 0x18 */ u32 _8;
    /* 0x1C */ u8 _unk1C[0x4];
    /* 0x20 */ u8 mData[];
};

static inline Unk8022A028Block *getBlock(CChank *file, const char *tag) {
    return (Unk8022A028Block *)file->fn_80224964(tag, 0);
}

// TODO Names
static inline void checkTimer(s32 timer) {
    if (timer >= 4) {
        fn_8022910C("timer error");
    }
}

static inline f32 safeAcos(f32 x) {
    if (x >= 1.0f) {
        return 0.0f;
    }
    if (x <= -1.0f) {
        return PI;
    }
    return acosf(x);
}

static inline u32 scriptRand() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed;
}

namespace GSscript {

Tiga::Tiga() {
    if (lbl_8063F670 == NULL) {
        lbl_8063F670 = this;
    }
    _93C = 0;
    _940 = 0;
    mGlobalCount = 0;
    _930 = 0;
    _96C = 0;
    mCurrent = NULL;
    _97C = 512;
    _980 = 0;
    mNextId = 1;
    mStrings = new tigaCellMemory();
    for (s32 i = 0; i < 8; i++) {
        mThreads[i] = new Unk802293BC();
        mThreads[i]->mScript = this;
    }
    for (f32 *timer = mTimers; timer < mTimers + 4; timer++) {
        *timer = 0.0f;
    }
    memset(mFlags, 0, sizeof(mFlags));
    _934 = 0;
    mResult = NULL;
}

Tiga::~Tiga() {
    fn_80229DD4();
    delete mStrings;
}

void Tiga::fn_80229DD4() {
    s32 i;
    lbl_8063F670 = this;
    for (i = 0; i < mGlobalCount; i++) {
        mGlobals[i].clear();
    }
    for (i = 0; i < 8; i++) {
        delete mThreads[i];
    }
    mResult = NULL;
}

s32 Tiga::fn_80229E94(s32 type, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    return 1;
}

s32 Tiga::fn_80229E9C(s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    return 1;
}

s32 Tiga::fn_80229EA4(Unk8022DD34 *result, s32 id, s32 component) {
    return 0;
}

s32 Tiga::fn_80229EAC(Unk8022DD34 *value, s32 id, s32 component) {
    return 0;
}

void Tiga::fn_80229EB4(void *file) {
    fn_80229F44();
    _934 = 0;
    for (f32 *timer = mTimers; timer < mTimers + 4; timer++) {
        *timer = 0.0f;
    }
    mFile.fn_80224A00((const Unk8022494CHeader *)file, NULL);
    fn_8022A028(&mFile);
}

void Tiga::fn_80229F44() {
    fn_8022A940();
    _940 = 0;
    _944 = NULL;
    mCode = NULL;
    mGlobalCount = 0;
    mGlobals = NULL;
    _954 = 0;
    _958 = NULL;
    _95C = 0;
    _960 = NULL;
    _964 = 0;
    _968 = NULL;
    mFunctionCount = 0;
    mFunctions = NULL;
    mFile.fn_80224A00(NULL, NULL);
    mResult = NULL;
    fn_8022D704();
    mVecs.fn_80229238();
    for (s32 i = 0; i < _96C; i++) {
        if (_970[i]->_8 == 0) {
            _970[i]->fn_8022DB40();
        }
    }
    _96C = 0;
}

// TODO Finds the blocks of the file, and makes pointers of the offsets in it.
bool Tiga::fn_8022A028(CChank *file) {
    if (file == NULL) {
        fn_80229F44();
        return false;
    }
    mCurrent = NULL;
    mThreadCount = 0;
    _10 = file->getFileSize();
    _14 = 0;

    Unk8022A028Block *block = getBlock(file, "HEAD");
    if (block == NULL) {
        return false;
    }
    _940 = block->mCount;
    block->_8 = 1;
    _944 = block->mData;

    block = getBlock(file, "CODE");
    if (block == NULL) {
        return false;
    }
    mCode = (const Unk8022B4BCCode *)block->mData;

    block = getBlock(file, "GVAR");
    if (block == NULL) {
        return false;
    }
    mGlobalCount = block->mCount;
    mGlobals = (Unk8022DD34 *)block->mData;

    block = getBlock(file, "STRG");
    if (block == NULL) {
        return false;
    }
    _954 = block->mCount;
    _958 = (char *)block->mData;

    block = getBlock(file, "VECT");
    if (block == NULL) {
        return false;
    }
    _95C = block->mCount;
    _960 = (GSvec *)block->mData;

    block = getBlock(file, "GIRI");
    if (block != NULL) {
        _964 = block->mCount;
        _968 = (Unk8023020CPair *)block->mData;
    }

    block = getBlock(file, "FTBL");
    if (block != NULL) {
        mFunctionCount = block->mCount;
        _14 = block->_8;
        mFunctions = (Unk8022D02C *)block->mData;
        for (Unk8022D02C *function = mFunctions; function != mFunctions + mFunctionCount; function++) {
            function->mCode = mCode + (u32)function->mCode;
            function->mName = (const char *)block + (u32)function->mName;
        }
    } else {
        mFunctions = NULL;
    }

    block = getBlock(file, "ARRY");
    if (block != NULL) {
        s32 *arrays = &block->mCount;
        _96C = arrays[0];
        _970 = (Unk8022DB40 **)(arrays + 4);
        for (s32 i = 0; i < _96C; i++) {
            _970[i] = (Unk8022DB40 *)((u8 *)arrays + (u32)_970[i]);
            _970[i]->mIndex = i;
        }
    } else {
        _96C = 0;
        _970 = NULL;
    }

    fn_8022D708(file);
    return true;
}

s32 Tiga::fn_8022A2B4(s32 function, Unk8022DD34 *args, s32 argCount, s32 arg3) {
    if (_940 == 0) {
        return 0;
    }
    if ((function >> 16) == 0) {
        return 0;
    }
    function &= 0xFFFF;
    if (function >= _940 || function < 0) {
        return 0;
    }
    return fn_8022A35C(fn_8022CF90(function), args, argCount, arg3);
}

s32 Tiga::fn_8022A35C(const Unk8022B4BCCode *code, Unk8022DD34 *args, s32 argCount, s32 arg3) {
    Unk802293BC *previous = mCurrent;
    s32 index;
    s32 id;
    if (fn_8022A768(code, &index, &id)) {
        mCurrent = mThreads[index];
        Unk802293BC *thread = mThreads[index];
        Unk8022DD34 *sp = thread->mState.mSP;
        for (s32 i = 0; i < argCount; i++) {
            sp--;
            *sp = args[argCount - i - 1];
            sp->_2 = 0;
        }
        sp--;
        sp->_0 = 8;
        sp->_2 = 0;
        sp->_4.asInt = 0;
        thread->mState.mSP = sp;
        thread->mState.mCallSP--;
        *thread->mState.mCallSP = thread->mState.mFrame;
        thread->mState.mFrame = sp;
        if (arg3) {
            if (_93C != 1) {
                GSthreadHandle *handle = createScriptThread();
                GSthreadParam param;
                param.asPointer = this;
                handle->mParams[0] = param;
                param.asInt = id;
                handle->mParams[1] = param;
                thread->mThread = handle;
            }
        } else {
            fn_8022B4BC(thread);
        }
        mCurrent = previous;
        return thread->mId;
    }
    mCurrent = previous;
    return 0;
}

s32 Tiga::fn_8022A6A4(s32 function, Unk8022DD34 *args, s32 argCount, Unk8022DD34 *result) {
    s32 id = fn_8022A2B4(function, args, argCount, 0);
    if (id == 0) {
        return 0;
    }
    while (fn_8022A900(id)) {
        fn_8022AD28(id, fn_8000739C());
        if (!fn_8022A900(id)) {
            break;
        }
        GSthreadManager::sInstance->sleepCurrentThread();
    }
    if (result != NULL) {
        *result = *mResult;
    }
    return 1;
}

// TODO Prepares a free thread for a function.
bool Tiga::fn_8022A768(const Unk8022B4BCCode *code, s32 *index, s32 *id) {
    s32 i = 0;
    Unk802293BC **thread = mThreads;
    for (; thread < mThreads + 8; thread++, i++) {
        if ((*thread)->mFlags == 0) {
            (*thread)->fn_802295C4();
            *id = mNextId;
            (*thread)->mId = mNextId;
            (*thread)->mFloorId = fn_80226868(lbl_8063F640);
            (*thread)->start(code);
            mThreadCount++;
            *index = i;
            mNextId++;
            if (mNextId == 0) {
                mNextId = 1;
            }
            return true;
        }
    }
    return false;
}

Unk802293BC *Tiga::fn_8022A85C(s32 id) {
    for (Unk802293BC **thread = mThreads; thread < mThreads + 8; thread++) {
        if ((*thread)->mFlags != 0 && id == (*thread)->mId) {
            return *thread;
        }
    }
    return NULL;
}

// TODO Ends a function.
void Tiga::fn_8022A8A8(s32 id) {
    Tiga *previous = lbl_8063F670;
    lbl_8063F670 = this;
    Unk802293BC *thread = fn_8022A85C(id);
    if (thread != NULL) {
        thread->fn_80229B08();
        mThreadCount--;
    }
    lbl_8063F670 = previous;
}

// TODO Returns whether a function has not ended.
s32 Tiga::fn_8022A900(s32 id) {
    Unk802293BC *thread = fn_8022A85C(id);
    if (thread != NULL) {
        return thread->mFlags != 0;
    }
    return 0;
}

void Tiga::fn_8022A940() {
    for (Unk802293BC **thread = mThreads; thread < mThreads + 8; thread++) {
        if ((*thread)->mFlags != 0) {
            fn_8022A8A8((*thread)->mId);
        }
    }
}

// TODO These end, pause and continue the functions that were started on a floor.
void Tiga::fn_8022A9AC(u32 floorId) {
    for (Unk802293BC **thread = mThreads; thread < mThreads + 8; thread++) {
        if ((*thread)->mFlags != 0 && floorId == (*thread)->mFloorId) {
            fn_8022A8A8((*thread)->mId);
        }
    }
}

void Tiga::fn_8022AA30(u32 floorId) {
    for (Unk802293BC **thread = mThreads; thread < mThreads + 8; thread++) {
        if ((*thread)->mFlags != 0 && floorId == (*thread)->mFloorId) {
            fn_8022AB38((*thread)->mId);
        }
    }
}

void Tiga::fn_8022AAB4(u32 floorId) {
    for (Unk802293BC **thread = mThreads; thread < mThreads + 8; thread++) {
        if ((*thread)->mFlags != 0 && floorId == (*thread)->mFloorId) {
            fn_8022AB74((*thread)->mId);
        }
    }
}

void Tiga::fn_8022AB38(s32 id) {
    Unk802293BC *thread = fn_8022A85C(id);
    if (thread != NULL && thread->mFlags != 0) {
        thread->mFlags |= SCRIPT_THREAD_PAUSED;
    }
}

void Tiga::fn_8022AB74(s32 id) {
    Unk802293BC *thread = fn_8022A85C(id);
    if (thread != NULL) {
        thread->mFlags &= ~SCRIPT_THREAD_PAUSED;
    }
}

// TODO Updates all functions; returns how many ran.
s32 Tiga::fn_8022ABA8(f32 deltaTime) {
    s32 count = 0;
    Tiga *previous = lbl_8063F670;
    lbl_8063F670 = this;
    _92C = false;
    if (_93C) {
        for (Unk802293BC **entry = mThreads; entry < mThreads + 8; entry++) {
            Unk802293BC *thread = *entry;
            mCurrent = thread;
            if (!mCurrent->mFlags || (thread->mFlags & SCRIPT_THREAD_PAUSED)) {
                continue;
            }
            if (thread->isRunning()) {
                continue;
            }
            if (thread->mWaitTime > 0.0f) {
                thread->mWaitTime -= deltaTime;
            }
            if (thread->fn_8022965C() && thread->mWaitTime <= 1e-7f && thread->mWaitCount == 0) {
                fn_8022B4BC(thread);
            }
            if (thread->mWaitCount != 0) {
                thread->mWaitCount--;
            }
            count++;
        }
    }
    for (f32 *timer = mTimers; timer < mTimers + 4; timer++) {
        *timer += deltaTime;
    }
    if (_93C) {
        mCurrent = NULL;
    }
    lbl_8063F670 = previous;
    return count;
}

// TODO Updates one function; returns whether it has not ended.
BOOL Tiga::fn_8022AD28(s32 id, f32 deltaTime) {
    Unk802293BC *previousThread;
    Unk802293BC *thread = fn_8022A85C(id);
    if (thread == NULL) {
        return FALSE;
    }
    Tiga *previous = lbl_8063F670;
    lbl_8063F670 = this;
    _92C = false;
    if (thread->mFlags == 0) {
        return FALSE;
    }
    if (thread->mFlags & SCRIPT_THREAD_PAUSED) {
        return TRUE;
    }
    previousThread = mCurrent;
    mCurrent = thread;
    if (thread->mWaitTime > 0.0f) {
        thread->mWaitTime -= deltaTime;
    }
    if (thread->fn_8022965C() && thread->mWaitTime <= 1e-7f && thread->mWaitCount == 0) {
        fn_8022B4BC(thread);
    }
    if (thread->mWaitCount != 0) {
        thread->mWaitCount--;
    }
    mCurrent = previousThread;
    lbl_8063F670 = previous;
    return TRUE;
}

// TODO The operators with one operand
void Tiga::fn_8022AE44(u32 op, Unk8022DD34 *result, Unk8022DD34 *value) {
    char buffer[256];
    *result = *value;
    switch (op) {
        case 16:
            if (value->_0 == 1) {
                result->_4.asInt = ~value->_4.asInt;
            } else if (value->_0 == 2) {
                result->_4.asFloat = ~(s32)value->_4.asFloat;
            }
            break;
        case 17:
            if (value->_0 == 1) {
                result->_4.asInt = -value->_4.asInt;
            } else if (value->_0 == 2) {
                result->_4.asFloat = -value->_4.asFloat;
            } else if (value->_0 == 4) {
                result->_4.asVec->x = -result->_4.asVec->x;
                result->_4.asVec->y = -result->_4.asVec->y;
                result->_4.asVec->z = -result->_4.asVec->z;
            }
            break;
        case 18:
            buffer[0] = '\0';
            if (value->_0 == 1) {
                sprintf(buffer, "%08x", value->_4.asInt);
            } else if (value->_0 == 2) {
                sprintf(buffer, "%08x", (s32)value->_4.asFloat);
            }
            result->setString(buffer);
            result->retain();
            break;
        case 19:
            buffer[0] = '\0';
            if (value->_0 == 1) {
                sprintf(buffer, "%d", value->_4.asInt);
            } else if (value->_0 == 2) {
                sprintf(buffer, "%.3f", value->_4.asFloat);
            } else if (value->_0 == 2) {
                break;
            } else if (value->_0 == 4) {
                GSvec *vec = value->_4.asVec;
                sprintf(buffer, "<%.3f, %.3f, %.3f>", vec->x, vec->y, vec->z);
            }
            result->setString(buffer);
            result->retain();
            break;
        case 20:
            if (value->_0 == 2) {
                result->_0 = 1;
                result->_4.asInt = value->_4.asFloat;
            } else if (value->_0 == 3) {
                result->_0 = 1;
                result->_4.asInt = atoi(value->_4.asString);
            }
            break;
        case 21:
            if (value->_0 == 1) {
                result->_0 = 2;
                result->_4.asFloat = value->_4.asInt;
            } else if (value->_0 == 3) {
                result->_0 = 2;
                result->_4.asFloat = atof(value->_4.asString);
            }
            break;
        case 22: result->setFloat(value->getX()); break;
        case 23: result->setFloat(value->getY()); break;
        case 24: result->setFloat(value->getZ()); break;
        case 25: result->setFloat(0.0f); break;
    }
}

// TODO The operators with two operands
void Tiga::fn_8022B1EC(u32 op, Unk8022DD34 *result, Unk8022DD34 *left, Unk8022DD34 *right) {
    switch (op) {
        case 32: result->setInt(left->toInt() ^ right->toInt()); break;
        case 33: result->setInt(left->toInt() | right->toInt()); break;
        case 34: result->setInt(left->toInt() & right->toInt()); break;
        case 35: fn_8022DDC0(left, result, right); break;
        case 36: fn_8022E25C(left, result, right); break;
        case 37: fn_8022E688(left, result, right); break;
        case 38: fn_8022EBBC(left, result, right); break;
        case 39: fn_8022F050(left, result, right); break;
        case 48: fn_8022F260(left, result, right); break;
        case 49: fn_8022F870(left, result, right); break;
        case 50: fn_8022FA88(left, result, right); break;
        case 51: fn_8022FCA4(left, result, right); break;
        case 52: fn_8022FEBC(left, result, right); break;
        case 53: fn_8022F568(left, result, right); break;
    }
}

s32 Tiga::fn_8022B4BC(Unk802293BC *thread) {
    BOOL running = TRUE;
    Unk8002A3F4 *previousState;
    Tiga *previous;
    Unk8002A3F4 *state;
    if (thread->isRunning()) {
        return 1;
    }
    if (thread->mFlags != 0) {
        thread->mFlags |= SCRIPT_THREAD_RUNNING;
    }
    previous = lbl_8063F670;
    lbl_8063F670 = this;
    state = &thread->mState;
    previousState = _914;
    _914 = state;
    while (running) {
        if (thread->mState.mSP <= thread->mStack) {
            break;
        }
        switch (state->mPC->mOp) {
            case 0: state->mPC++; break;
            case 1: {
                Unk8022DD34 result;
                u8 op = state->mPC->_1;
                if (op < 32) {
                    fn_8022AE44(op, &result, thread->mState.mSP);
                    thread->mState.mSP->clear();
                } else {
                    fn_8022B1EC(op, &result, thread->mState.mSP + 1, thread->mState.mSP);
                    thread->mState.mSP->clear();
                    thread->mState.mSP++;
                    thread->mState.mSP->clear();
                }
                *thread->mState.mSP = result;
                state->mPC++;
                break;
            }
            case 2: {
                u8 type = state->mPC->_1;
                u16 index = state->mPC->_2.asU16;
                thread->mState.mSP--;
                thread->mState.mSP->_0 = type;
                thread->mState.mSP->_2 = 0;
                if (type <= 2) {
                    state->mPC++;
                    thread->mState.mSP->_4.asInt = *(const s32 *)state->mPC;
                } else if (type == 8) {
                    thread->mState.mSP->_0 = 1;
                    state->mPC++;
                    thread->mState.mSP->_4.asInt = *(const s32 *)state->mPC;
                } else if (type == 3) {
                    thread->mState.mSP->_4.asString = _958 + index;
                } else if (type == 4) {
                    thread->mState.mSP->_4.asVec = _960 + index;
                } else if (type == 44) {
                    thread->mState.mSP->_4.asPair = _968 + index;
                }
                thread->mState.mSP->retain();
                state->mPC++;
                break;
            }
            case 18:
                thread->mState.mSP--;
                thread->mState.mSP->_2 = 0;
                thread->mState.mSP->_0 = state->mPC->_1;
                thread->mState.mSP->_4.asInt = state->mPC->_2.asU16;
                state->mPC++;
                break;
            case 19:
                thread->mState.mSP--;
                thread->mState.mSP->_2 = 0;
                thread->mState.mSP->_0 = state->mPC->_1;
                thread->mState.mSP->_4.asInt = state->mPC->_2.asS16;
                state->mPC++;
                break;
            case 3: {
                u32 kind = state->mPC->_1;
                s16 index = state->mPC->_2.asS16;
                thread->mState.mSP--;
                if ((kind & 0xF) == 0) {
                    *thread->mState.mSP = mGlobals[index];
                } else if ((kind & 0xF) == 1) {
                    *thread->mState.mSP = thread->mState.mFrame[index];
                } else if ((kind & 0xF) == 2) {
                    *thread->mState.mSP = thread->mState._10[index];
                } else if ((kind & 0xF) == 3) {
                    fn_8022CF38(thread->mState.mSP, index, 0);
                }
                thread->mState.mSP->retain();
                state->mPC++;
                break;
            }
            case 17: {
                u32 kind = state->mPC->_1;
                s16 index = state->mPC->_2.asS16;
                thread->mState.mSP--;
                if ((kind & 0xF) == 0) {
                    makeVec(&mGlobals[index], state->mPC[1]._1);
                    *thread->mState.mSP = mGlobals[index];
                } else if ((kind & 0xF) == 1) {
                    makeVec(&thread->mState.mFrame[index], state->mPC[1]._1);
                    *thread->mState.mSP = thread->mState.mFrame[index];
                } else if ((kind & 0xF) == 2) {
                    makeVec(&thread->mState._10[index], state->mPC[1]._1);
                    *thread->mState.mSP = thread->mState._10[index];
                } else if ((kind & 0xF) == 3) {
                    fn_8022CF38(thread->mState.mSP, index, 0);
                }
                if (thread->mState.mSP->_0 == 4) {
                    mVecs.fn_8022937C(toVec(thread->mState.mSP));
                }
                state->mPC++;
                break;
            }
            case 4: {
                u32 kind = state->mPC->_1;
                s16 index = state->mPC->_2.asS16;
                if ((kind & 0xF) == 0) {
                    mGlobals[index].clear();
                    mGlobals[index] = *thread->mState.mSP;
                } else if ((kind & 0xF) == 1) {
                    thread->mState.mFrame[index].clear();
                    thread->mState.mFrame[index] = *thread->mState.mSP;
                } else if ((kind & 0xF) == 2) {
                    thread->mState._10[index].clear();
                    thread->mState._10[index] = *thread->mState.mSP;
                } else if ((kind & 0xF) == 3) {
                    fn_8022CF80(thread->mState.mSP, index, 0);
                }
                thread->mState.mSP->setNull();
                thread->mState.mSP++;
                state->mPC++;
                break;
            }
            case 5: {
                u32 operand = state->mPC->_1;
                u32 kind = operand & 0xF;
                u32 component = (operand >> 4) & 0xF;
                s16 index = state->mPC->_2.asS16;
                if (kind == 0) {
                    fn_802300D8(&mGlobals[index], component, thread->mState.mSP);
                } else if (kind == 1) {
                    fn_802300D8(&thread->mState.mFrame[index], component, thread->mState.mSP);
                } else if (kind == 2) {
                    fn_802300D8(&thread->mState._10[index], component, thread->mState.mSP);
                } else if (kind == 3) {
                    fn_8022CF80(thread->mState.mSP, index, component);
                }
                thread->mState.mSP->setNull();
                thread->mState.mSP++;
                state->mPC++;
                break;
            }
            case 6: {
                s32 i;
                s32 count = state->mPC->_1;
                for (i = 0; i < count; i++) {
                    thread->mState.mSP->clear();
                    thread->mState.mSP++;
                }
                state->mPC++;
                break;
            }
            case 7:
                thread->mState.mSP--;
                thread->mState.mSP->_0 = 8;
                thread->mState.mSP->_4.asCode = state->mPC + 1;
                state->mPC = mCode + state->mPC->getTarget();
                *--thread->mState.mCallSP = thread->mState.mFrame;
                thread->mState.mFrame = thread->mState.mSP;
                break;
            case 8:
                thread->mState.mFrame = *thread->mState.mCallSP;
                thread->mState.mCallSP++;
                if (thread->mState.mSP->_4.asCode != NULL) {
                    state->mPC = thread->mState.mSP->_4.asCode;
                    thread->mState.mSP->setNull();
                    thread->mState.mSP++;
                } else {
                    mResult = &thread->mState._10[0];
                    thread->mState.mSP++;
                    thread->fn_80229B08();
                    mThreadCount--;
                    running = FALSE;
                }
                break;
            case 9: {
                s32 status =
                    fn_8022C1B0(state->mPC->_1, state->mPC->_2.asS16, thread->mState.mSP, &thread->mState._10[0]);
                lbl_8063F670 = this;
                _914 = &thread->mState;
                if (status == 1) {
                    state->mPC++;
                } else if (status == 0) {
                    state->mPC++;
                    running = FALSE;
                } else if (status == 2) {
                    running = FALSE;
                }
                break;
            }
            case 10:
                if (thread->mState.mSP->_4.asInt != 0) {
                    state->mPC = mCode + state->mPC->getTarget();
                } else {
                    state->mPC++;
                }
                thread->mState.mSP->setNull();
                thread->mState.mSP++;
                break;
            case 11:
                if (thread->mState.mSP->_4.asInt == 0) {
                    state->mPC = mCode + state->mPC->getTarget();
                } else {
                    state->mPC++;
                }
                thread->mState.mSP->setNull();
                thread->mState.mSP++;
                break;
            case 12: state->mPC = mCode + state->mPC->getTarget(); break;
            case 13: {
                s32 count = state->mPC->_1;
                for (s32 i = 0; i < count; i++) {
                    thread->mState.mSP--;
                    thread->mState.mSP->setNull();
                }
                state->mPC++;
                break;
            }
            case 14: {
                s32 i;
                s32 count = state->mPC->_1;
                for (i = 0; i < count; i++) {
                    thread->mState.mSP->clear();
                    thread->mState.mSP++;
                }
                state->mPC++;
                break;
            }
            case 15:
                running = FALSE;
                thread->fn_80229B08();
                mThreadCount--;
                state->mPC++;
                break;
            case 16:
                thread->_150 = state->mPC->_2.asS16;
                state->mPC++;
                break;
        }
    }
    _914 = previousState;
    lbl_8063F670 = previous;
    thread->mFlags &= ~SCRIPT_THREAD_RUNNING;
    return 1;
}

// TODO Runs a command; returns 0 when the function has to wait, 1 when it goes on, and 2 to run the command again.
s32 Tiga::fn_8022C1B0(s32 type, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    char buffer[256];
    result->setInt(0);
    if (type == 0) {
        switch (command) {
            case 17: mCurrent->mWaitTime = args[0].toFloat(); return 0;
            case 18:
                if (_93C) {
                    mCurrent->mWaitTime = (f32)args[0].toInt() / GSvideo::getInstance()->getRefreshRate();
                    return 0;
                }
                for (s32 i = 0; i < args[0].toInt(); i++) {
                    GSthreadManager::sInstance->sleepCurrentThread();
                }
                break;
            case 21: {
                checkTimer(args[0].toInt());
                s32 timer = args[0].toInt();
                f32 end = args[1].toFloat();
                mCurrent->waitForTimer(timer, end);
                return 0;
            }
            case 20:
                checkTimer(args[0].toInt());
                result->setFloat(mTimers[args[0].toInt()]);
                break;
            case 19:
                checkTimer(args[0].toInt());
                mTimers[args[0].toInt()] = args[1].toFloat();
                break;
            case 22:  printf(toString(&args[0], buffer)); break;
            case 28:  result->setInt(args[0]._0); break;
            case 29:  setResultString(fn_80230B58(args[0]._0)); break;
            case 137: result->setFloat((f32)(scriptRand() >> 16)); break;
            case 48:  result->setFloat(sinf(DEG_TO_RAD * args[0].toFloat())); break;
            case 49:  result->setFloat(cosf(DEG_TO_RAD * args[0].toFloat())); break;
            case 50:  result->setFloat(tanf(DEG_TO_RAD * args[0].toFloat())); break;
            case 51:  result->setFloat(RAD_TO_DEG * atan2f(args[0].toFloat(), args[1].toFloat())); break;
            case 52:  result->setFloat(RAD_TO_DEG * safeAcos(args[0].toFloat())); break;
            case 53:  result->setFloat(safe_sqrt(args[0].toFloat())); break;
            case 166: result->setInt(abs(args[0].toInt())); break;
            case 165: result->setFloat(fabsf(args[0].toFloat())); break;
            case 33:  result->setInt(args[0].toInt() | (1 << args[1].toInt())); break;
            case 34:  result->setInt(args[0].toInt() & ~(1 << args[1].toInt())); break;
            case 35:  {
                s32 value = args[0].toInt();
                value |= args[1].toInt();
                result->setInt(value);
                break;
            }
            case 36: {
                s32 value = args[0].toInt();
                value &= ~args[1].toInt();
                result->setInt(value);
                break;
            }
            case 30: {
                const char *string = toString(&args[0], buffer);
                s32 index = args[1].toInt();
                if (string != NULL && index >= 0 && strlen(string) > index) {
                    result->setInt((u8)string[index]);
                } else {
                    result->setInt(0);
                }
                break;
            }
            case 31:
                buffer[0] = args[0].toInt();
                buffer[1] = '\0';
                setResultString(buffer);
                break;
            case 32: {
                // TODO Looks for the string in itself, and the index is lost: -1 is always the result.
                char buffer2[256];
                s32 i;
                const char *string = toString(&args[0], buffer);
                const char *part = toString(&args[0], buffer2);
                u32 length = strlen(part);
                for (i = 0; *string != '\0'; string++, i++) {
                    if (strncmp(string, part, length) == 0) {
                        result->setInt(i);
                        break;
                    }
                }
                result->setInt(-1);
                break;
            }
            case 16:
            case 23:
            case 25:
            case 26: break;
            default: return fn_80229E9C(command, args, result);
        }
    } else if (type == 54) {
        return fn_80224B10(this, command, args, result);
    } else if (type == 4) {
        return fn_80224FEC(this, command, args, result);
    } else if (type == 7) {
        return fn_80225A48(this, command, args, result);
    } else {
        return fn_80229E94(type, command, args, result);
    }
    return 1;
}

// TODO Reads a variable of the game.
void Tiga::fn_8022CF38(Unk8022DD34 *result, s32 id, s32 component) {
    s32 threadId = 0;
    result->_0 = 0;
    switch (id) {
        case 5:
            result->_0 = 1;
            if (mCurrent != NULL) {
                threadId = mCurrent->mId;
            }
            result->_4.asInt = threadId;
            break;
        default: fn_80229EA4(result, id, component); break;
    }
}

void Tiga::fn_8022CF7C() {}

// TODO Writes a variable of the game.
void Tiga::fn_8022CF80(Unk8022DD34 *value, s32 id, s32 component) {
    fn_80229EAC(value, id, component);
}

const Unk8022B4BCCode *Tiga::fn_8022CF90(s32 function) {
    function &= 0xFFFF;
    if (function > mFunctionCount) {
        return NULL;
    }
    return mFunctions[function].mCode;
}

// TODO Returns the result of the last function that ended as an integer.
s32 Tiga::fn_8022CFB8(s32 id) {
    if (mResult != NULL && (mResult->_0 == 1 || mResult->_0 == 2)) {
        return mResult->toInt();
    }
    return 0;
}

s32 Tiga::fn_8022D02C(const char *name) {
    s32 i = 0;
    if (_940 == 0) {
        return 0;
    }
    for (Unk8022D02C *function = mFunctions; function != mFunctions + mFunctionCount; function++, i++) {
        if (strcasecmp(function->mName, name) == 0) {
            return i | (1 << 24);
        }
    }
    return 0;
}

// TODO Continues from a saved state; returns FALSE if it belongs to another file.
BOOL Tiga::fn_8022D0D0(const u8 *data, u32 size) {
    Tiga *previous = lbl_8063F670;
    Unk8023076CStream stream;
    stream.mData = data;
    stream.mPos = data;
    stream.mSize = size;
    lbl_8063F670 = this;
    if (size == 0) {
        lbl_8063F670 = previous;
        return FALSE;
    }
    if (stream.readU32() != 0) {
        lbl_8063F670 = previous;
        return FALSE;
    }
    _8D8 = stream.readU32();
    u32 value = stream.readU32();
    if (value != _14 && (value != 0 || _14 != 0)) {
        lbl_8063F670 = previous;
        return FALSE;
    }
    value = stream.readU32();
    if (value != _10) {
        lbl_8063F670 = previous;
        return FALSE;
    }
    mThreadCount = stream.readU32();
    for (s32 i = 0; i < 4; i++) {
        mTimers[i] = stream.readF32();
    }
    for (s32 i = 0; i < 16; i++) {
        mFlags[i] = stream.readU8();
    }
    mNextId = stream.readU32();
    _92C = stream.readU8() != 0;
    _930 = stream.readU32();
    mGlobalCount = stream.readU32();
    for (s32 i = 0; i < mGlobalCount; i++) {
        mGlobals[i].fn_8023076C(&stream);
    }
    _96C = stream.readU32();
    for (s32 i = 0; i < _96C; i++) {
        stream.readU8();
        if (_970[i]->_8 == 0) {
            stream.readU32();
            for (s32 j = 0; j < _970[i]->mCount; j++) {
                _970[i]->fn_8022DBE0(j)->fn_8023076C(&stream);
            }
        }
    }
    s32 count = 8;
    s32 savedCount = stream.readU32();
    if (savedCount < 8) {
        count = savedCount;
    }
    for (s32 i = 0; i < count; i++) {
        mThreads[i]->fn_802295C4();
        mThreads[i]->fn_8022976C(&stream);
        if (mThreads[i]->mFlags != 0) {
            s32 id = mNextId++;
            mThreads[i]->mId = id;
            mThreads[i]->mFloorId = fn_80226868(lbl_8063F640);
            if (mNextId == 0) {
                mNextId = 1;
            }
        }
    }
    for (s32 i = 0; i < count; i++) {
        if (mThreads[i]->mFlags != 0) {
            s32 id = mThreads[i]->mId;
            GSthreadHandle *handle = createScriptThread();
            GSthreadParam param;
            param.asPointer = this;
            handle->mParams[0] = param;
            param.asInt = id;
            handle->mParams[1] = param;
            mThreads[i]->mThread = handle;
        }
    }
    lbl_8063F670 = previous;
    return TRUE;
}

// TODO Name: called by fn_80025024
void Tiga::fn_8022D6C0() {}

} // namespace GSscript
