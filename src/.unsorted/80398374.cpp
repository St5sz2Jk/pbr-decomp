#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80398374::Unk80398374(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80398414(data);
    }
}

Unk80398374::~Unk80398374() {
    if (mData != NULL) {
        fn_80398578();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80398374::fn_80398414(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803985AC)) {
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
u16 Unk80398374::fn_80398578() {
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
Unk803985AC *Unk80398374::fn_803985AC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803985AC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8005B6D4, fn_8005B95C and fn_8005BCA0.
u32 Unk80398374::fn_803985E0(s32 rowIndex) {
    Unk803985AC *row = fn_803985AC(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8005C06C, fn_8005C2F4 and fn_8005C5DC.
u32 Unk80398374::fn_80398614(s32 rowIndex) {
    Unk803985AC *row = fn_803985AC(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8005B6D4, fn_8005B95C and fn_8005BCA0.
u32 Unk80398374::fn_80398648(s32 rowIndex) {
    Unk803985AC *row = fn_803985AC(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8005C06C, fn_8005C2F4 and fn_8005C5DC.
u32 Unk80398374::fn_8039867C(s32 rowIndex) {
    Unk803985AC *row = fn_803985AC(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}
