#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80398CF8::Unk80398CF8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80398D98(data);
    }
}

Unk80398CF8::~Unk80398CF8() {
    if (mData != NULL) {
        fn_80398EFC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80398CF8::fn_80398D98(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80398F30)) {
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
u16 Unk80398CF8::fn_80398EFC() {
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
Unk80398F30 *Unk80398CF8::fn_80398F30(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80398F30 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8013314C.
u32 Unk80398CF8::fn_80398F64() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8009E324, fn_8009E734 and 3 other functions.
u16 Unk80398CF8::fn_80398F80(s32 rowIndex) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8013314C.
u8 Unk80398CF8::fn_80398FB4(s32 rowIndex) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row != NULL) {
        return row->_b8;
    }
    return 0;
}

// TODO Called by fn_8009E324, fn_8009EBAC and 3 other functions.
u8 Unk80398CF8::fn_80398FE8(s32 rowIndex) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row != NULL) {
        return row->_b9;
    }
    return 0;
}

// TODO Called by fn_8009E734 and fn_8009F0E0.
u16 Unk80398CF8::fn_8039901C(s32 rowIndex) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399050(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_08)) {
        return 0;
    }
    return row->_08[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_803990A8(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_28)) {
        return 0;
    }
    return row->_28[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399100(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_48)) {
        return 0;
    }
    return row->_48[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399158(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_68)) {
        return 0;
    }
    return row->_68[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_803991B0(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_88)) {
        return 0;
    }
    return row->_88[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399208(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_a8)) {
        return 0;
    }
    return row->_a8[index];
}

// TODO Called by fn_80106128.
u16 Unk80398CF8::fn_80399260(s32 rowIndex, u32 index) {
    Unk80398F30 *row = fn_80398F30(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_b0)) {
        return 0;
    }
    return row->_b0[index];
}
