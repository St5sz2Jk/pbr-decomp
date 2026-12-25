#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk803906B0::Unk803906B0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80390750(data);
    }
}

Unk803906B0::~Unk803906B0() {
    if (mData != NULL) {
        fn_803908B4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803906B0::fn_80390750(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803908E8)) {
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
u16 Unk803906B0::fn_803908B4() {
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
Unk803908E8 *Unk803906B0::fn_803908E8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803908E8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8005B6D4, fn_8005B95C and fn_8005BCA0.
u16 Unk803906B0::fn_8039091C(s32 rowIndex) {
    Unk803908E8 *row = fn_803908E8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8005CA00 and fn_8005CB24.
u16 Unk803906B0::fn_80390950(s32 rowIndex) {
    Unk803908E8 *row = fn_803908E8(rowIndex);
    if (row != NULL) {
        return row->_04_16;
    }
    return 0;
}

// TODO Called by fn_8008D5D8 and fn_800D7704.
u32 Unk803906B0::fn_80390988(s32 rowIndex) {
    Unk803908E8 *row = fn_803908E8(rowIndex);
    if (row != NULL) {
        return row->_04_31;
    }
    return 0;
}
