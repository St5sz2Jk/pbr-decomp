#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80394ADC::Unk80394ADC(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80394B1C(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80394ADC::fn_80394B1C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80394C80)) {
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

// TODO Only called by the getters below.
Unk80394C80 *Unk80394ADC::fn_80394C80(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80394C80 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80016EE0, fn_8001A56C and fn_800213D0.
s16 Unk80394ADC::fn_80394CB4(s32 rowIndex, u32 index) {
    Unk80394C80 *row = fn_80394C80(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_800213D0.
s16 Unk80394ADC::fn_80394D08(s32 rowIndex, u32 index) {
    Unk80394C80 *row = fn_80394C80(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}
