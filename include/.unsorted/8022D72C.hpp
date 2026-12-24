#pragma once

#include "gs/GSmath.hpp"

#include <revolution/types.h>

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

// TODO Name; a saved state of a script that is read
// size: 0xC
struct Unk8023076CStream {
    /* 0x0 */ const u8 *mData;
    /* 0x4 */ const u8 *mPos;
    /* 0x8 */ u32 mSize;

    u8 readU8() {
        return *mPos++;
    }

    u32 readU32() {
        u32 value = (mPos[0] << 24) | (mPos[1] << 16) | (mPos[2] << 8) | mPos[3];
        mPos += 4;
        return value;
    }

    f32 readF32() {
        u32 value = readU32();
        return *(f32 *)&value;
    }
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
    void fn_8023076C(Unk8023076CStream *stream);

    bool isNumber() const {
        return _0 >= 1 && _0 <= 2;
    }

    void setNull() {
        _0 = 0;
        _4.asInt = 0;
    }

    f32 getX() const {
        if (_0 == 4) {
            return _4.asVec->x;
        }
        fn_8022910C("vec.vx not access");
        return 0.0f;
    }

    f32 getY() const {
        if (_0 == 4) {
            return _4.asVec->y;
        }
        fn_8022910C("vec.vy not access");
        return 0.0f;
    }

    f32 getZ() const {
        if (_0 == 4) {
            return _4.asVec->z;
        }
        fn_8022910C("vec.vz not access");
        return 0.0f;
    }

    void setString(char *value) {
        _0 = 3;
        _4.asString = value;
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
    /* 0x4 */ s32 _4; // the entry that fn_8022DCE8 returned last
    /* 0x8 */ u8 _8;
    /* 0xA */ s16 mIndex;
    /* 0xC */ u8 _unkC[0x4];
    /* 0x10 */ Unk8022DD34 mEntries[];

    void fn_8022DB40();
    Unk8022DD34 *fn_8022DBE0(s32 index);
};

// TODO Name; owns the strings of the scripts
// size: 0xC
class Unk8022D7A4 {
private:
    /* 0x0 */ s32 mCount; // number of strings
    /* 0x4 */ s32 _4;

public:
    // vtable pointer: 0x8
    Unk8022D7A4();
    /* 0x08 */ virtual ~Unk8022D7A4();

    void fn_8022D8E0(Unk8022DD34 *value);
    void fn_8022D9AC(Unk8022DD34 *value);
};
