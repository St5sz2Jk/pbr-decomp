#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk803922F4::Unk803922F4(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80392394(data);
    }
}

Unk803922F4::~Unk803922F4() {
    if (mData != NULL) {
        fn_803924F8();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803922F4::fn_80392394(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8039252C)) {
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
u16 Unk803922F4::fn_803924F8() {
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
Unk8039252C *Unk803922F4::fn_8039252C(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk8039252C *>(mData->rows) + rowIndex;
}

// TODO Called by Pokemon_LoadExperienceTableOf.
u32 Unk803922F4::fn_80392560(s32 rowIndex, u32 index) {
    Unk8039252C *row = fn_8039252C(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->exp)) {
        return 0;
    }
    return row->exp[index];
}
