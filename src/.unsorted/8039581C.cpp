#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk8039581C::Unk8039581C(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803958BC(data);
    }
}

Unk8039581C::~Unk8039581C() {
    if (mData != NULL) {
        fn_80395A20();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk8039581C::fn_803958BC(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80395A54)) {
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
u16 Unk8039581C::fn_80395A20() {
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
Unk80395A54 *Unk8039581C::fn_80395A54(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80395A54 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8038F1CC.
u32 Unk8039581C::fn_80395A88() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8003F29C, fn_8003F528 and 17 other functions.
u16 Unk8039581C::fn_80395AA4(s32 rowIndex) {
    Unk80395A54 *row = fn_80395A54(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800BE000, fn_800E43D0 and 10 other functions.
u16 Unk8039581C::fn_80395AD8(s32 rowIndex) {
    Unk80395A54 *row = fn_80395A54(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

// TODO Called by fn_8003F29C, fn_8003F528 and 8 other functions.
u16 Unk8039581C::fn_80395B0C(s32 rowIndex) {
    Unk80395A54 *row = fn_80395A54(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8038F1CC.
void Unk8039581C::fn_80395B40(s32 rowIndex, u16 value) {
    Unk80395A54 *row = fn_80395A54(rowIndex);
    if (row != NULL) {
        row->_04 = value;
    }
}
