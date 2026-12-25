#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk803992B8::Unk803992B8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80399358(data);
    }
}

Unk803992B8::~Unk803992B8() {
    if (mData != NULL) {
        fn_803994BC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803992B8::fn_80399358(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803994F0)) {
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
u16 Unk803992B8::fn_803994BC() {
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
Unk803994F0 *Unk803992B8::fn_803994F0(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803994F0 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8017EF38.
u16 Unk803992B8::fn_80399524(s32 rowIndex, u32 index) {
    Unk803994F0 *row = fn_803994F0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_8017F9F0, fn_80180618 and fn_80182848.
u8 Unk803992B8::fn_80399578(s32 rowIndex) {
    Unk803994F0 *row = fn_803994F0(rowIndex);
    if (row != NULL) {
        return row->_2a;
    }
    return 0;
}
