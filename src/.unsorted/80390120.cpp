#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80390120::Unk80390120(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803901C0(data);
    }
}

Unk80390120::~Unk80390120() {
    if (mData != NULL) {
        fn_80390324();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80390120::fn_803901C0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80390358)) {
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
u16 Unk80390120::fn_80390324() {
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
Unk80390358 *Unk80390120::fn_80390358(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80390358 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80063B20, fn_800654FC and 2 other functions.
u16 Unk80390120::fn_8039038C(s32 rowIndex) {
    Unk80390358 *row = fn_80390358(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800FECF8 and fn_80177458.
u16 Unk80390120::fn_803903C0(s32 rowIndex) {
    Unk80390358 *row = fn_80390358(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}
