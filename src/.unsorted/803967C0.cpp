#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk803967C0::Unk803967C0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80396860(data);
    }
}

Unk803967C0::~Unk803967C0() {
    if (mData != NULL) {
        fn_803969C4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803967C0::fn_80396860(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803969F8)) {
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
u16 Unk803967C0::fn_803969C4() {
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
Unk803969F8 *Unk803967C0::fn_803969F8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803969F8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8005C06C, fn_8005C2F4 and fn_8005C5DC.
u16 Unk803967C0::fn_80396A2C(s32 rowIndex) {
    Unk803969F8 *row = fn_803969F8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8005CCD4.
u16 Unk803967C0::fn_80396A60(s32 rowIndex) {
    Unk803969F8 *row = fn_803969F8(rowIndex);
    if (row != NULL) {
        return row->_06;
    }
    return 0;
}
