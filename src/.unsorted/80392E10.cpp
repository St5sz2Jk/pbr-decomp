#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80392E10::Unk80392E10(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80392E50(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80392E10::fn_80392E50(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80392FB4)) {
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
Unk80392FB4 *Unk80392E10::fn_80392FB4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80392FB4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8000B170, fn_8000B210 and 7 other functions.
s16 Unk80392E10::fn_80392FE8(s32 rowIndex) {
    Unk80392FB4 *row = fn_80392FB4(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8000BCA4.
s16 Unk80392E10::fn_8039301C(s32 rowIndex) {
    Unk80392FB4 *row = fn_80392FB4(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

// TODO Called by fn_8000B030 and fn_8000B210.
u8 Unk80392E10::fn_80393050(s32 rowIndex) {
    Unk80392FB4 *row = fn_80392FB4(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8000AFE0 and fn_8000B210.
u8 Unk80392E10::fn_80393084(s32 rowIndex) {
    Unk80392FB4 *row = fn_80392FB4(rowIndex);
    if (row != NULL) {
        return row->_06;
    }
    return 0;
}
