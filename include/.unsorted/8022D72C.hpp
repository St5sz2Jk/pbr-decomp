#pragma once

#include "gs/GSmath.hpp"

#include <revolution/types.h>
#include <string.h>

struct GSvec;
struct Unk8022B4BCCode;
struct Unk8022DD34;
struct Unk80036F88;
struct Unk800478E4;

void fn_8022910C(const char *message);

// TODO Names; the operators of the interpreter
s32 fn_8022DD34(Unk8022DD34 *arg0);
f32 fn_8022DD78(Unk8022DD34 *arg0);
void fn_8022DDC0(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022E25C(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022E688(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022EBBC(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022F050(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022F260(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022F568(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022F870(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022FA88(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022FCA4(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
void fn_8022FEBC(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right);
// TODO Name; stores a number in a component of a vector
void fn_802300D8(Unk8022DD34 *vector, s32 component, Unk8022DD34 *value);
// TODO Name; returns the name of a type
const char *fn_80230B58(s32 type);

// TODO Name
// size: 0x8
union Unk8023076CNumber {
    u32 asInt;
    f32 asFloat;
    u64 asU64;
};

// TODO Name; a saved state of a script that is read
// size: 0xC
struct Unk8023076CStream {
    /* 0x0 */ const u8 *mData;
    /* 0x4 */ const u8 *mPos;
    /* 0x8 */ u32 mSize;

    u8 readU8() {
        const u8 *pos = mPos;
        mPos = pos + 1;
        return *pos;
    }

    u16 readU16() {
        u16 value = (mPos[0] << 8) | mPos[1];
        mPos += 2;
        return value;
    }

    u32 readU32() {
        u32 value = (mPos[0] << 24) | (mPos[1] << 16) | (mPos[2] << 8) | mPos[3];
        mPos += 4;
        return value;
    }

    f32 readF32() {
        Unk8023076CNumber number;
        number.asInt = readU32();
        return number.asFloat;
    }
};

// TODO Name; writes the saved state of a script. Without mIsEnabled it only counts the size.
struct Unk8023020CStream {
    /* 0x00 */ u8 *mData;
    /* 0x04 */ u8 *mPos;
    /* 0x08 */ u8 _unk8[0x8];
    /* 0x10 */ bool mIsEnabled;

    void writeU16(u32 value) {
        if (!mIsEnabled) {
            mPos += 2;
            return;
        }
        *mPos++ = value >> 8;
        *mPos++ = value;
    }

    void writeU32(u32 value) {
        if (!mIsEnabled) {
            mPos += 4;
            return;
        }
        *mPos++ = value >> 24;
        *mPos++ = value >> 16;
        *mPos++ = value >> 8;
        *mPos++ = value;
    }

    void writeF32(f32 value) {
        Unk8023076CNumber number;
        number.asFloat = value;
        writeU32(number.asInt);
    }

    void write(const void *data, u32 size) {
        if (mIsEnabled) {
            memcpy(mPos, data, size);
        }
        mPos += size;
    }
};

struct Unk8022DB40;

// TODO Name; an entry of the GIRI block of a script
// size: 0x8
struct Unk8023020CPair {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u32 _4;
};

// A value of the script interpreter.
// size: 0x8
struct Unk8022DD34 {
    // Type of the value: 1 integer, 2 float, 3 string, 4 vector, 7 array, 0x21 model (Unk80036F88), 0x2A text
    // (Unk80044B64), 0x2B message (Unk80044A04), 0x2C effect sequence (Unk800478E4), 0x2D particle. 0x2A and 0x2B hold
    // an index, 0x2D an id.
    /* 0x0 */ s16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ union {
        s32 asInt;
        f32 asFloat;
        char *asString;
        GSvec *asVec;
        void *asArray;
        Unk8022DB40 *asEntries;
        const Unk8023020CPair *asPair;
        const Unk8022B4BCCode *asCode;
        Unk80036F88 *asModel;
        Unk800478E4 *asSequence;
    } _4;

    // Out of line in unit 800284B0 as fn_80028554.
    void setInt(s32 value) {
        _0 = 1;
        _4.asInt = value;
    }

    // TODO Names; a script is running when these are called
    void clear();
    void retain();
    void fn_8023020C(Unk8023020CStream *stream);
    void fn_8023076C(Unk8023076CStream *stream);

    bool isNumber() const {
        return _0 >= 1 && _0 <= 2;
    }

    void setNull() {
        _0 = 0;
        _4.asInt = 0;
    }

    f32 getZ() const {
        if (_0 == 4) {
            return _4.asVec->z;
        }
        fn_8022910C("vec.vz not access");
        return 0.0f;
    }

    f32 getY() const {
        if (_0 == 4) {
            return _4.asVec->y;
        }
        fn_8022910C("vec.vy not access");
        return 0.0f;
    }

    f32 getX() const {
        if (_0 == 4) {
            return _4.asVec->x;
        }
        fn_8022910C("vec.vx not access");
        return 0.0f;
    }

    void setString(char *value) {
        _0 = 3;
        _4.asString = value;
    }

    void setVec(GSvec *value) {
        _0 = 4;
        _2 = 0;
        _4.asVec = value;
    }

    void setArray(void *value) {
        _0 = 7;
        _4.asArray = value;
    }

    // Out of line in unit 800284B0 as fn_8002A34C.
    void setFloat(f32 value) {
        _0 = 2;
        _4.asFloat = value;
    }

    // Out of line in unit 800284B0 as fn_8002A29C. fn_8022DD34 converts a string with atoi and reports "integer convert
    // error" for any other type.
    s32 toInt() {
        if (_0 == 1) {
            return _4.asInt;
        }
        if (_0 == 2) {
            return _4.asFloat;
        }
        return fn_8022DD34(this);
    }

    // Out of line in unit 800284B0 as fn_8002A378. fn_8022DD78 converts a string with atof and reports "single convert
    // error" for any other type.
    f32 toFloat() {
        if (_0 == 1) {
            return _4.asInt;
        }
        if (_0 == 2) {
            return _4.asFloat;
        }
        return fn_8022DD78(this);
    }
};

// TODO Name; an array of the scripts
// size: 0x10, and the entries
struct Unk8022DB40 {
    /* 0x0 */ s32 mCount;
    /* 0x4 */ u32 _4; // the entry that fn_8022DCE8 returned last
    /* 0x8 */ u8 _8;
    /* 0xA */ s16 mIndex;
    /* 0xC */ u8 _unkC[0x4];
    /* 0x10 */ Unk8022DD34 mEntries[];

    void fn_8022DB40();
    Unk8022DD34 *fn_8022DBE0(s32 index);
    void fn_8022DC20(s32 index, const Unk8022DD34 *value);
    Unk8022DD34 *fn_8022DCE8();
    void fn_8022DD2C(s32 index);
    void fn_8022DD30(const Unk8022DD34 *value);
};

namespace GSscript {

// Owns the strings of the scripts
// NOTE Name known from RTTI
// size: 0xC
class tigaCellMemory {
private:
    /* 0x0 */ s32 mCount; // number of strings
    /* 0x4 */ s32 _4;

public:
    // vtable pointer: 0x8
    tigaCellMemory();
    /* 0x08 */ virtual ~tigaCellMemory();

    void fn_8022D8E0(Unk8022DD34 *value);
    void fn_8022D9AC(Unk8022DD34 *value);
};

// NOTE Name known from RTTI
// size: 0x18
class tigaArrayDynamic {
private:
    /* 0x00 */ s32 mCount;
    /* 0x04 */ u32 _4;
    /* 0x08 */ u8 _8;
    /* 0x0A */ s16 mIndex;
    /* 0x0C */ u8 _unkC[0x4];
    /* 0x10 */ Unk8022DD34 *mEntries;

public:
    // vtable pointer: 0x14
    /* 0x08 */ virtual ~tigaArrayDynamic();

    Unk8022DD34 *get(s32 index);
    Unk8022DD34 *next();
};

} // namespace GSscript
