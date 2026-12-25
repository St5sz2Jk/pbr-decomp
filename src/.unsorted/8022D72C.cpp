#include ".unsorted/8022D72C.hpp"

#include ".unsorted/80025390.hpp"
#include ".unsorted/8022910C.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"

#include <math.h>
#include <revolution.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.hpp"

#define SCRIPT_STRING_COUNT 256
#define SCRIPT_STRING_SIZE 256
#define SCRIPT_EPSILON 1e-5f

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

// TODO Names
/* 0x80493648 */ static GSvec lbl_80493648;
/* 0x80493658 */ static char *lbl_80493658[SCRIPT_STRING_COUNT]; // the strings that the values own
/* 0x80493A58 */ static u32 lbl_80493A58[256];
/* 0x80493E58 */ static char lbl_80493E58[272];   // the string that fn_8023076C reads
/* 0x80493F68 */ static char lbl_80493F68[256];   // the result of the addition of strings
/* 0x80494068 */ static char lbl_80494068[1024];  // the result of the multiplication of strings
/* 0x8063F680 */ static Unk8022DD34 lbl_8063F680; // for an index that is not in the array

// TODO Returns the first free entry, or NULL.
char **fn_8022D72C(char **strings) {
    for (s32 i = 0; i < SCRIPT_STRING_COUNT; i++) {
        if (strings[i] == NULL) {
            return &strings[i];
        }
    }
    return NULL;
}

// TODO Returns the entry of a string, or NULL.
char **fn_8022D768(char **strings, const char *string) {
    for (s32 i = 0; i < SCRIPT_STRING_COUNT; i++) {
        if (strings[i] == string) {
            return &strings[i];
        }
    }
    return NULL;
}

GSscript::tigaCellMemory::tigaCellMemory() {
    lbl_80493648.set(0.0f, 0.0f, 0.0f);
    mCount = 0;
    _4 = 0;
    memset(lbl_80493658, 0, sizeof(lbl_80493658));
    memset(lbl_80493A58, 0, sizeof(lbl_80493A58));
}

// Frees a string and clears its slot
static inline void freeString(char *&string) {
    if (string != NULL) {
        GSmem::free(string);
        string = NULL;
    }
}

GSscript::tigaCellMemory::~tigaCellMemory() {
    if (mCount != 0 || _4 != 0) {
        if (mCount != 0) {
            for (s32 i = 0; i < SCRIPT_STRING_COUNT; i++) {
                if (lbl_80493658[i] != NULL) {
                    freeString(lbl_80493658[i]);
                }
            }
        }
    }
}

// TODO Gives a value its own copy of its string or vector.
void GSscript::tigaCellMemory::fn_8022D8E0(Unk8022DD34 *value) {
    if (value->_0 == 3) {
        mCount++;
        char *string = (char *)GSmem::alloc(SCRIPT_STRING_SIZE);
        strncpy(string, value->_4.asString, SCRIPT_STRING_SIZE - 1);
        value->_4.asString = string;
        value->_2 |= 1;
        *fn_8022D72C(lbl_80493658) = string;
        return;
    }
    if (value->_0 == 7) {
        // TODO The game does something here that has no effect.
        Unk8022DB40 *array = value->_4.asEntries;
        if (array != NULL) {
            array = NULL;
        }
    } else if (value->_0 == 4) {
        GSvec *vec = lbl_8063F670->mVecs.fn_8022927C();
        if (vec != NULL) {
            *vec = *value->_4.asVec;
            value->_4.asVec = vec;
        }
    }
}

// TODO Frees the string or the vector of a value.
void GSscript::tigaCellMemory::fn_8022D9AC(Unk8022DD34 *value) {
    if (value->_0 == 3) {
        char **entry = fn_8022D768(lbl_80493658, value->_4.asString);
        if (entry != NULL) {
            *entry = NULL;
        } else {
            value->_4.asInt = 0;
            value->_0 = 0;
            return;
        }
        if (value->_4.asString != NULL) {
            mCount--;
            GSmem::free(value->_4.asString);
        }
        value->_4.asInt = 0;
        value->_0 = 0;
    } else if (value->_0 == 7) {
    } else if (value->_0 == 4) {
        lbl_8063F670->mVecs.fn_802292E4(value->_4.asVec);
        value->_4.asInt = 0;
        value->_0 = 0;
    }
}

namespace GSscript {

tigaArrayDynamic::~tigaArrayDynamic() {
    for (s32 i = 0; i < mCount; i++) {
        mEntries[i].clear();
    }
    GSmem::free(mEntries);
}

// TODO Names; the linker stripped these two, only their messages are in the game. Like those of Unk8022DB40.
Unk8022DD34 *tigaArrayDynamic::get(s32 index) {
    if (index < 0 || index >= mCount) {
        char message[64];
        sprintf(message, "over index (%d)", index);
        fn_8022910C(message);
        lbl_8063F680.setInt(0);
        return &lbl_8063F680;
    }
    return &mEntries[index];
}

Unk8022DD34 *tigaArrayDynamic::next() {
    if (_4 >= (u32)mCount) {
        char message[64];
        sprintf(message, "foreach over index (%d)", _4);
        fn_8022910C(message);
        lbl_8063F680.setInt(0);
        return &lbl_8063F680;
    }
    _4++;
    return mEntries + _4 - 1;
}

} // namespace GSscript

void Unk8022DB40::fn_8022DB40() {
    Unk8022DD34 *entry = mEntries;
    for (s32 i = 0; i < mCount; entry++, i++) {
        entry->clear();
    }
    mCount = 0;
}

Unk8022DD34 *Unk8022DB40::fn_8022DBE0(s32 index) {
    if (index < 0 || index >= mCount) {
        lbl_8063F680.setInt(0);
        return &lbl_8063F680;
    }
    return &mEntries[index];
}

void Unk8022DB40::fn_8022DC20(s32 index, const Unk8022DD34 *value) {
    if (index < 0 || index >= mCount) {
        return;
    }
    Unk8022DD34 *entry = &mEntries[index];
    entry->clear();
    *entry = *value;
    entry->retain();
}

// TODO Returns the next entry of a loop over the array.
Unk8022DD34 *Unk8022DB40::fn_8022DCE8() {
    if (_4 >= (u32)mCount) {
        lbl_8063F680.setInt(0);
        return &lbl_8063F680;
    }
    _4++;
    return mEntries + _4 - 1;
}

// These two do nothing, since the size of these arrays is fixed: the first sets the size, the second appends a value.
void Unk8022DB40::fn_8022DD2C(s32 index) {}

void Unk8022DB40::fn_8022DD30(const Unk8022DD34 *value) {}

s32 fn_8022DD34(Unk8022DD34 *value) {
    if (value->_0 == 3) {
        return atoi(value->_4.asString);
    }
    fn_8022910C("integer convert error");
    return 0;
}

f32 fn_8022DD78(Unk8022DD34 *value) {
    if (value->_0 == 3) {
        return atof(value->_4.asString);
    }
    fn_8022910C("single convert error");
    return 0.0f;
}

// TODO Name; the linker stripped it, only its messages are in the game. Like fn_800283B0.
char *toStringStripped(Unk8022DD34 *value, char *buffer) {
    if (value->_0 == 4) {
        GSvec *vec = value->_4.asVec;
        sprintf(buffer, "<%.3f,%.3f,%.3f>", vec->x, vec->y, vec->z);
        return buffer;
    }
    fn_8022910C("string convert error");
    buffer[0] = '\0';
    return buffer;
}

// TODO Returns the type of the result of an operator, 3 for a string that is multiplied. high and low are the operands
// with the higher and the lower type.
static inline s32 getResultType(Unk8022DD34 *left, Unk8022DD34 *right, Unk8022DD34 **high, Unk8022DD34 **low) {
    s16 rightType = right->_0;
    s16 leftType = left->_0;
    if (leftType == rightType) {
        *high = left;
        *low = right;
        return leftType;
    }
    s32 a = leftType < 64 ? leftType : 3;
    s32 b = rightType < 64 ? rightType : 3;
    if (a == 3) {
        a = 32;
    }
    if (b == 3) {
        b = 32;
    }
    if (a > b) {
        *high = left;
        *low = right;
        if (a == 32) {
            return 3;
        }
        return a;
    } else {
        *low = left;
        *high = right;
        if (b == 32) {
            return 3;
        }
        return b;
    }
}

static inline f32 absolute(f32 x) {
    return x >= 0.0f ? x : -x;
}

static inline bool isNearZero(const GSvec &vec) {
    if (vec.x < SCRIPT_EPSILON && vec.x > -SCRIPT_EPSILON && vec.y < SCRIPT_EPSILON && vec.y > -SCRIPT_EPSILON &&
        vec.z < SCRIPT_EPSILON && vec.z > -SCRIPT_EPSILON) {
        return true;
    }
    return false;
}

static inline void multiply(const GSvec &a, const GSvec &b, GSvec *result) {
    result->x = a.x * b.x;
    result->y = a.y * b.y;
    result->z = a.z * b.z;
}

// left + right
void fn_8022DDC0(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    Unk8022DD34 *high;
    Unk8022DD34 *low;
    switch (getResultType(left, right, &high, &low)) {
        case 1:
            result->_0 = 1;
            result->_4.asInt = left->toInt() + right->toInt();
            break;
        case 2:
            result->_0 = 2;
            result->_4.asFloat = left->toFloat() + right->toFloat();
            break;
        case 3: {
            char buffer[256];
            strcpy(lbl_80493F68, toString(left, buffer));
            strcat(lbl_80493F68, toString(right, buffer));
            result->setString(lbl_80493F68);
            result->retain();
            break;
        }
        case 4: {
            GSvec vec;
            result->_0 = 4;
            if (isSame) {
                VECAdd(left->_4.asVec, right->_4.asVec, &vec);
                result->_4.asVec = &vec;
                result->retain();
            } else {
                vec.x = left->getX() + low->toFloat();
                vec.y = left->getY() + low->toFloat();
                vec.z = left->getZ() + low->toFloat();
                result->_4.asVec = &vec;
                result->retain();
            }
            break;
        }
        default: fn_8022910C("add convert error"); break;
    }
}

// left - right
void fn_8022E25C(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    Unk8022DD34 *high;
    Unk8022DD34 *low;
    switch (getResultType(left, right, &high, &low)) {
        case 1:
            result->_0 = 1;
            result->_4.asInt = left->toInt() - right->toInt();
            break;
        case 2:
            result->_0 = 2;
            result->_4.asFloat = left->toFloat() - right->toFloat();
            break;
        case 4: {
            GSvec vec;
            result->_0 = 4;
            if (isSame) {
                VECSubtract(left->_4.asVec, right->_4.asVec, &vec);
                result->_4.asVec = &vec;
                result->retain();
            } else {
                vec.x = left->getX() - low->toFloat();
                vec.y = left->getY() - low->toFloat();
                vec.z = left->getZ() - low->toFloat();
                result->_4.asVec = &vec;
                result->retain();
            }
            break;
        }
        default:
            fn_8022910C("sub convert error");
            result->setInt(0);
            break;
    }
}

// left * right; a string is repeated
void fn_8022E688(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    Unk8022DD34 *high;
    Unk8022DD34 *low;
    switch (getResultType(left, right, &high, &low)) {
        case 1:
            result->_0 = 1;
            result->_4.asInt = left->toInt() * right->toInt();
            break;
        case 2:
            result->_0 = 2;
            result->_4.asFloat = left->toFloat() * right->toFloat();
            break;
        case 3: {
            char buffer[256];
            lbl_80494068[0] = '\0';
            const char *string = toString(high, buffer);
            s32 count = low->toInt();
            if (count * strlen(string) > 250) {
                result->setString("null");
                result->retain();
                break;
            }
            for (s32 i = 0; i < count; i++) {
                strcat(lbl_80494068, string);
            }
            result->setString(lbl_80494068);
            result->retain();
            break;
        }
        case 4: {
            GSvec vec;
            result->_0 = 4;
            if (isSame) {
                multiply(*left->_4.asVec, *right->_4.asVec, &vec);
                result->_4.asVec = &vec;
                result->retain();
            } else {
                vec.x = left->getX() * low->toFloat();
                vec.y = left->getY() * low->toFloat();
                vec.z = left->getZ() * low->toFloat();
                result->_4.asVec = &vec;
                result->retain();
            }
            break;
        }
        default: fn_8022910C("mul convert error"); break;
    }
}

// left / right
void fn_8022EBBC(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    Unk8022DD34 *high;
    Unk8022DD34 *low;
    switch (getResultType(left, right, &high, &low)) {
        case 1: {
            result->_0 = 1;
            s32 divisor = right->toInt();
            if (divisor == 0) {
                fn_8022910C("integer div 0");
                result->_4.asInt = 0;
                break;
            }
            result->_4.asInt = left->toInt() / divisor;
            break;
        }
        case 2: {
            result->_0 = 2;
            f32 divisor = right->toFloat();
            if (0.0f == divisor) {
                fn_8022910C("single div 0");
                result->_4.asFloat = 0.0f;
                break;
            }
            result->_4.asFloat = left->toFloat() / divisor;
            break;
        }
        case 4: {
            GSvec vec;
            result->_0 = 4;
            if (isSame) {
                vec.x = left->getX() / right->getX();
                vec.y = left->getY() / right->getY();
                vec.z = left->getZ() / right->getZ();
                result->_4.asVec = &vec;
                result->retain();
            } else {
                f32 divisor = low->toFloat();
                const GSvec *dividend = left->_4.asVec;
                if (divisor < SCRIPT_EPSILON && divisor > -SCRIPT_EPSILON) {
                    divisor = divisor < 0.0f ? -SCRIPT_EPSILON : SCRIPT_EPSILON;
                }
                VECScale(dividend, &vec, 1.0f / divisor);
                result->_4.asVec = &vec;
                result->retain();
            }
            break;
        }
        default: fn_8022910C("div convert error"); break;
    }
}

// left % right
void fn_8022F050(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    Unk8022DD34 *high;
    Unk8022DD34 *low;
    switch (getResultType(left, right, &high, &low)) {
        case 1:
        case 2: {
            s32 divisor = right->toInt();
            if (divisor == 0) {
                fn_8022910C("integer mod 0");
            }
            result->setInt(left->toInt() % divisor);
            break;
        }
        default: fn_8022910C("mod convert error"); break;
    }
}

// TODO Compares strings like strcmp, with ? for any character. A * makes the rest equal.
s32 fn_8022F1C8(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (*a != *b && *a != '?' && *b != '?') {
            if (*a == '*' || *b == '*') {
                return 0;
            }
            return 1;
        }
        a++;
        b++;
    }
    if (*a == '\0' && *b == '\0') {
        return 0;
    }
    if (*a != '\0') {
        return 1;
    }
    return -1;
}

static inline s32 getCompareType(Unk8022DD34 *left, Unk8022DD34 *right) {
    return MAX((s32)left->_0, (s32)right->_0);
}

// left == right
void fn_8022F260(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    result->setInt(0);
    switch (getCompareType(left, right)) {
        case 1:
            if (left->toInt() == right->toInt()) {
                result->_4.asInt = 1;
            }
            break;
        case 2:
            if (left->toFloat() == right->toFloat()) {
                result->_4.asInt = 1;
            }
            break;
        case 3:
            if (isSame && fn_8022F1C8(left->_4.asString, right->_4.asString) == 0) {
                result->_4.asInt = 1;
            }
            break;
        case 4: {
            GSvec *a = toVec(left);
            GSvec *b = toVec(right);
            GSvec difference;
            VECSubtract(a, b, &difference);
            difference.x = absolute(difference.x);
            difference.y = absolute(difference.y);
            difference.z = absolute(difference.z);
            if (isNearZero(difference)) {
                result->_4.asInt = 1;
            }
            break;
        }
        default: fn_8022910C("equ convert error"); break;
    }
}

// left != right
void fn_8022F568(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    result->setInt(0);
    switch (getCompareType(left, right)) {
        case 1:
            if (left->toInt() != right->toInt()) {
                result->_4.asInt = 1;
            }
            break;
        case 2:
            if (left->toFloat() != right->toFloat()) {
                result->_4.asInt = 1;
            }
            break;
        case 3:
            if (isSame && strcmp(left->_4.asString, right->_4.asString) != 0) {
                result->_4.asInt = 1;
            }
            break;
        case 4: {
            GSvec *a = toVec(left);
            GSvec *b = toVec(right);
            GSvec difference;
            VECSubtract(a, b, &difference);
            difference.x = absolute(difference.x);
            difference.y = absolute(difference.y);
            difference.z = absolute(difference.z);
            if (!isNearZero(difference)) {
                result->_4.asInt = 1;
            }
            break;
        }
        default: fn_8022910C("not convert error"); break;
    }
}

// left > right; strings are compared by their length
void fn_8022F870(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    result->setInt(0);
    switch (getCompareType(left, right)) {
        case 1:
            if (left->toInt() > right->toInt()) {
                result->_4.asInt = 1;
            }
            break;
        case 2:
            if (left->toFloat() > right->toFloat()) {
                result->_4.asInt = 1;
            }
            break;
        case 3:
            if (isSame && strlen(left->_4.asString) > strlen(right->_4.asString)) {
                result->_4.asInt = 1;
            }
            break;
        default: fn_8022910C("gt convert error"); break;
    }
}

// left >= right; strings are compared by their length
void fn_8022FA88(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    result->setInt(0);
    switch (getCompareType(left, right)) {
        case 1:
            if (left->toInt() >= right->toInt()) {
                result->_4.asInt = 1;
            }
            break;
        case 2:
            if (left->toFloat() >= right->toFloat()) {
                result->_4.asInt = 1;
            }
            break;
        case 3:
            if (isSame && strlen(left->_4.asString) >= strlen(right->_4.asString)) {
                result->_4.asInt = 1;
            }
            break;
        default: fn_8022910C("Ge convert error"); break;
    }
}

// left < right; strings are compared by their length
void fn_8022FCA4(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    result->setInt(0);
    switch (getCompareType(left, right)) {
        case 1:
            if (left->toInt() < right->toInt()) {
                result->_4.asInt = 1;
            }
            break;
        case 2:
            if (left->toFloat() < right->toFloat()) {
                result->_4.asInt = 1;
            }
            break;
        case 3:
            if (isSame && strlen(left->_4.asString) < strlen(right->_4.asString)) {
                result->_4.asInt = 1;
            }
            break;
        default: fn_8022910C("ls convert error"); break;
    }
}

// left <= right; strings are compared by their length
void fn_8022FEBC(Unk8022DD34 *left, Unk8022DD34 *result, Unk8022DD34 *right) {
    bool isSame = right->_0 == left->_0;
    result->setInt(0);
    switch (getCompareType(left, right)) {
        case 1:
            if (left->toInt() <= right->toInt()) {
                result->_4.asInt = 1;
            }
            break;
        case 2:
            if (left->toFloat() <= right->toFloat()) {
                result->_4.asInt = 1;
            }
            break;
        case 3:
            if (isSame && strlen(left->_4.asString) <= strlen(right->_4.asString)) {
                result->_4.asInt = 1;
            }
            break;
        default: fn_8022910C("le convert error"); break;
    }
}

// TODO Writes a component of a vector: 0 x, 1 y, 2 z. A value without a type becomes a vector.
void fn_802300D8(Unk8022DD34 *vector, s32 component, Unk8022DD34 *value) {
    if (vector->_0 == 0 || vector->_0 == 1 || vector->_0 == 2) {
        GSvec zero(0.0f, 0.0f, 0.0f);
        vector->_0 = 4;
        vector->_2 = 0;
        vector->_4.asVec = &zero;
        vector->retain();
    }
    if (vector->_0 != 4) {
        fn_8022910C("vector set error");
        return;
    }
    GSvec *vec = vector->_4.asVec;
    if (vec == NULL) {
        fn_8022910C("vector error");
        return;
    }
    if (component < 0 || component >= 4) {
        fn_8022910C("vector index error");
        return;
    }
    (&vec->x)[component] = value->toFloat();
}

// TODO Writes a value to a saved state.
void Unk8022DD34::fn_8023020C(Unk8023020CStream *stream) {
    stream->writeU16(_0);
    switch (_0) {
        case 8:
            if (_4.asCode != NULL) {
                stream->writeU32(((u32)_4.asCode - (u32)lbl_8063F670->mCode) >> 2);
            } else {
                stream->writeU32(0);
            }
            break;
        case 1: stream->writeU32(_4.asInt); break;
        case 2: stream->writeF32(_4.asFloat); break;
        case 7: stream->writeU32((u16)_4.asEntries->mIndex); break;
        case 4:
            stream->writeF32(_4.asVec->x);
            stream->writeF32(_4.asVec->y);
            stream->writeF32(_4.asVec->z);
            break;
        case 5: stream->write(_4.asArray, 48); break;
        case 35:
            stream->writeU32(_4.asPair->_0);
            stream->writeU32(_4.asPair->_4);
            break;
        case 3: {
            u32 size = strlen(_4.asString) + 1;
            stream->writeU16(size);
            stream->write(_4.asString, size);
            break;
        }
    }
}

// TODO Reads a value from a saved state.
void Unk8022DD34::fn_8023076C(Unk8023076CStream *stream) {
    setInt(0);
    _0 = stream->readU16();
    switch (_0) {
        case 8: {
            u32 offset = stream->readU32();
            if (offset != 0) {
                _4.asCode = lbl_8063F670->mCode + offset;
            } else {
                _4.asInt = offset;
            }
            break;
        }
        case 1: _4.asInt = stream->readU32(); break;
        case 2: _4.asFloat = stream->readF32(); break;
        case 7:
            _4.asEntries = lbl_8063F670->getArray(stream->readU32());
            if (_4.asEntries == NULL) {
                setInt(0);
            }
            break;
        case 4: {
            GSvec *vec = lbl_8063F670->mVecs.fn_8022927C();
            if (vec != NULL) {
                vec->x = stream->readF32();
                vec->y = stream->readF32();
                vec->z = stream->readF32();
                _4.asVec = vec;
            } else {
                stream->mPos += 12;
            }
            break;
        }
        case 5:
            memcpy(_4.asArray, stream->mPos, 48);
            stream->mPos += 48;
            break;
        case 35: {
            u32 a = stream->readU32();
            u32 b = stream->readU32();
            _4.asPair = lbl_8063F670->findPair(a, b);
            if (_4.asPair == NULL) {
                setInt(0);
            }
            break;
        }
        case 3: {
            u32 size = stream->readU16();
            memcpy(lbl_80493E58, stream->mPos, size);
            stream->mPos += size;
            _4.asString = lbl_80493E58;
            retain();
            break;
        }
    }
}

/* 0x80424384 */ static const char *lbl_80424384[9] = {
    "type_nodef",
    "type_integer",
    "type_single",
    "type_string",
    "type_vector",
    "type_matrix",
    "type_object",
    "type_tarray",
    "type_funcptr",
};

/* 0x804244A0 */ static const char *lbl_804244A0[23] = {
    "cmp_task",   "cmp_frame",  "cmp_model", "cmp_light",  "cmp_texture", "cmp_switch", "cmp_frame_motion", "cmp_pad",
    "cmp_player", "cmp_map",    "cmp_enemy", "cmp_camera", "cmp_chara",   "cmp_adpcm",  "cmp_text",         "cmp_fog",
    "cmp_menu",   "cmp_blight", "cmp_radio", "cmp_item",   "cmp_effect",  "cmp_sound",  "cmp_last",
};

// TODO Returns the name of a type. The objects start at 64, but the game tests for 55, which reads before the table.
const char *fn_80230B58(s32 type) {
    if (type < 0) {
        return "type_unknown";
    }
    if (type <= 8) {
        return lbl_80424384[type];
    }
    if (type >= 55 && type < 56) {
        s32 index = type - 64;
        return lbl_804244A0[index];
    }
    return "type_unknown";
}
