#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80396138::Unk80396138(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803961D8(data);
    }
}

Unk80396138::~Unk80396138() {
    if (mData != NULL) {
        fn_8039633C();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80396138::fn_803961D8(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80396370)) {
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
u16 Unk80396138::fn_8039633C() {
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
Unk80396370 *Unk80396138::fn_80396370(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80396370 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800D94AC, fn_800E1020 and 3 other functions.
u16 Unk80396138::fn_803963A4(s32 rowIndex) {
    Unk80396370 *row = fn_80396370(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800E5674.
u16 Unk80396138::fn_803963D8(s32 rowIndex, u32 index) {
    Unk80396370 *row = fn_80396370(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_02)) {
        return 0;
    }
    return row->_02[index];
}
