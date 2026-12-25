#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80399CA8::Unk80399CA8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80399D48(data);
    }
}

Unk80399CA8::~Unk80399CA8() {
    if (mData != NULL) {
        fn_80399EAC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80399CA8::fn_80399D48(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80399EE0)) {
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
u16 Unk80399CA8::fn_80399EAC() {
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
Unk80399EE0 *Unk80399CA8::fn_80399EE0(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80399EE0 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8003EBCC and fn_8003ECA4.
u32 Unk80399CA8::fn_80399F14() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8003ECA4.
u8 Unk80399CA8::fn_80399F30(s32 rowIndex) {
    Unk80399EE0 *row = fn_80399EE0(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_8003EBCC and fn_8003ECA4.
u32 Unk80399CA8::fn_80399F64(s32 rowIndex, u32 index) {
    Unk80399EE0 *row = fn_80399EE0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._00;
}

// TODO Called by fn_8003EBCC and fn_8003ECA4.
u32 Unk80399CA8::fn_80399FB8(s32 rowIndex, u32 index) {
    Unk80399EE0 *row = fn_80399EE0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._04;
}

// TODO Called by fn_8003EBCC and fn_8003ECA4.
u32 Unk80399CA8::fn_8039A010(s32 rowIndex, u32 index) {
    Unk80399EE0 *row = fn_80399EE0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index]._08;
}
