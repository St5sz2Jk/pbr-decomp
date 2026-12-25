#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk803925B4::Unk803925B4(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80392654(data);
    }
}

Unk803925B4::~Unk803925B4() {
    if (mData != NULL) {
        fn_803927B8();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803925B4::fn_80392654(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803927EC)) {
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
u16 Unk803925B4::fn_803927B8() {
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
Unk803927EC *Unk803925B4::fn_803927EC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803927EC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_803DCD20.
u8 Unk803925B4::fn_80392820(s32 rowIndex, u32 index) {
    Unk803927EC *row = fn_803927EC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->moves)) {
        return 0;
    }
    return row->moves[index].level;
}

// TODO Called by fn_80178E10 and fn_803DCD20.
u16 Unk803925B4::fn_80392878(s32 rowIndex, u32 index) {
    Unk803927EC *row = fn_803927EC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->moves)) {
        return 0;
    }
    return row->moves[index].move;
}
