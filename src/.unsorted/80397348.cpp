#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80397348::Unk80397348(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803973E8(data);
    }
}

Unk80397348::~Unk80397348() {
    if (mData != NULL) {
        fn_8039754C();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80397348::fn_803973E8(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80397580)) {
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
u16 Unk80397348::fn_8039754C() {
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
Unk80397580 *Unk80397348::fn_80397580(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80397580 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_801A919C, fn_801A94C8 and 4 other functions.
u16 Unk80397348::fn_803975B4(s32 rowIndex) {
    Unk80397580 *row = fn_80397580(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_801C6780.
u8 Unk80397348::fn_803975E8(s32 rowIndex, u32 index) {
    Unk80397580 *row = fn_80397580(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_02)) {
        return 0;
    }
    return row->_02[index];
}

// TODO Called by fn_8017F6F0.
u8 Unk80397348::fn_8039763C(s32 rowIndex) {
    Unk80397580 *row = fn_80397580(rowIndex);
    if (row != NULL) {
        return row->_05;
    }
    return 0;
}
