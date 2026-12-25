#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80397C0C::Unk80397C0C(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80397CAC(data);
    }
}

Unk80397C0C::~Unk80397C0C() {
    if (mData != NULL) {
        fn_80397E10();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80397C0C::fn_80397CAC(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80397E44)) {
        return -3;
    }
    if (!data->relocated) {
        u32 base = (u32)data;
        AddBase(data->names, base);
        AddBase(data->rows, base);
        AddBase(data->relocations, base);
        u32 count = data->relocationCount;
        if (data->keys != NULL) {
            AddBase(data->keys, base);
        }
        u32 *relocation = data->relocations;
        while (count-- != 0) {
            u32 offset = *relocation++;
            *(u32 *)(offset + base) += base;
        }
        data->relocated = TRUE;
    }
    mData = data;
    data->refCount++;
    return 0;
}

// TODO Drops the reference; also called by fn_80008260.
u16 Unk80397C0C::fn_80397E10() {
    u32 refCount = 0;
    if (mData != NULL) {
        refCount = mData->refCount;
        if (refCount != 0) {
            mData->refCount = --refCount;
        }
        mData = NULL;
    }
    return refCount;
}

// TODO Only called by the getters below.
Unk80397E44 *Unk80397C0C::fn_80397E44(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80397E44 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80178494.
u16 Unk80397C0C::fn_80397E78(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_30;
    }
    return 0;
}

// TODO Called by fn_80178494.
u8 Unk80397C0C::fn_80397EAC(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_4a;
    }
    return 0;
}

// TODO Called by fn_80089F50.
u8 Unk80397C0C::fn_80397EE0(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_4b)) {
        return 0;
    }
    return row->_4b[index];
}

// TODO Called by fn_8008AF50 and fn_8017AC3C.
u16 Unk80397C0C::fn_80397F34(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_36)) {
        return 0;
    }
    return row->_36[index];
}

// TODO Called by fn_8017AC3C.
u8 Unk80397C0C::fn_80397F8C(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_4d)) {
        return 0;
    }
    return row->_4d[index];
}

// TODO Called by fn_8008AEC0, fn_8017AB4C and fn_8017AC3C.
u8 Unk80397C0C::fn_80397FE0(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_4f;
    }
    return 0;
}

// TODO Called by fn_8017A330.
u8 Unk80397C0C::fn_80398014(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_51)) {
        return 0;
    }
    return row->_51[index];
}

// TODO Called by fn_8008B344 and fn_8008B3A8.
u16 Unk80397C0C::fn_80398068(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_3a;
    }
    return 0;
}

// TODO Called by fn_80177C24 and fn_8017A330.
u8 Unk80397C0C::fn_8039809C(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_54;
    }
    return 0;
}

// TODO Called by fn_8017AC3C.
u8 Unk80397C0C::fn_803980D0(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._0c;
}

// TODO Called by fn_80178494.
u32 Unk80397C0C::fn_80398128(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._00;
}

// TODO Called by fn_80178494.
u32 Unk80397C0C::fn_8039817C(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._04;
}

// TODO Called by fn_8016A25C.
u32 Unk80397C0C::fn_803981D4(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._08;
}

// TODO Called by fn_8008A2D4, fn_8008A390 and 3 other functions.
u32 Unk80397C0C::fn_8039822C(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_20)) {
        return 0;
    }
    return row->_20[index];
}

// TODO Called by fn_8016A25C and fn_8017AC3C.
u8 Unk80397C0C::fn_80398284(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_55;
    }
    return 0;
}

// TODO Called by fn_801787A8.
u8 Unk80397C0C::fn_803982B8(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_56;
    }
    return 0;
}

// TODO Called by fn_801787A8.
u8 Unk80397C0C::fn_803982EC(s32 rowIndex, u32 index) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_57)) {
        return 0;
    }
    return row->_57[index];
}

// TODO Called by fn_800834E0.
u16 Unk80397C0C::fn_80398340(s32 rowIndex) {
    Unk80397E44 *row = fn_80397E44(rowIndex);
    if (row != NULL) {
        return row->_48;
    }
    return 0;
}
