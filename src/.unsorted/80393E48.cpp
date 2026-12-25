#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80393E48::Unk80393E48(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80393E88(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80393E48::fn_80393E88(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80393FEC)) {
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
Unk80393FEC *Unk80393E48::fn_80393FEC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80393FEC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80024C88.
s16 Unk80393E48::fn_80394020(s32 rowIndex, u32 index) {
    Unk80393FEC *row = fn_80393FEC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_00)) {
        return 0;
    }
    return row->_00[index];
}

// TODO Called by fn_80024D04.
s16 Unk80393E48::fn_80394074(s32 rowIndex, u32 index) {
    Unk80393FEC *row = fn_80393FEC(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}
