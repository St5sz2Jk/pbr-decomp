#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk803986B0::Unk803986B0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80398750(data);
    }
}

Unk803986B0::~Unk803986B0() {
    if (mData != NULL) {
        fn_803988B4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803986B0::fn_80398750(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803988E8)) {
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
u16 Unk803986B0::fn_803988B4() {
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
Unk803988E8 *Unk803986B0::fn_803988E8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803988E8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80178A00.
u32 Unk803986B0::fn_8039891C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_80178A00.
u16 Unk803986B0::fn_80398938(s32 rowIndex) {
    Unk803988E8 *row = fn_803988E8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_80178A00.
u8 Unk803986B0::fn_8039896C(s32 rowIndex) {
    Unk803988E8 *row = fn_803988E8(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}
