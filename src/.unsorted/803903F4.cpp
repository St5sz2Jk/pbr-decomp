#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk803903F4::Unk803903F4(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80390494(data);
    }
}

Unk803903F4::~Unk803903F4() {
    if (mData != NULL) {
        fn_803905F8();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803903F4::fn_80390494(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8039062C)) {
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
u16 Unk803903F4::fn_803905F8() {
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
Unk8039062C *Unk803903F4::fn_8039062C(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk8039062C *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80100218 and fn_801C6A48.
u8 Unk803903F4::fn_80390660(s32 rowIndex, u32 index) {
    Unk8039062C *row = fn_8039062C(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}
