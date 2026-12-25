#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80394350::Unk80394350(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80394390(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80394350::fn_80394390(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803944F4)) {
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
Unk803944F4 *Unk80394350::fn_803944F4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803944F4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80024C88.
s16 Unk80394350::fn_80394528(s32 rowIndex, u32 index) {
    Unk803944F4 *row = fn_803944F4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_80024D04.
s16 Unk80394350::fn_8039457C(s32 rowIndex, u32 index) {
    Unk803944F4 *row = fn_803944F4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}
