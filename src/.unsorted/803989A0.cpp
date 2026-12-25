#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk803989A0::Unk803989A0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80398A40(data);
    }
}

Unk803989A0::~Unk803989A0() {
    if (mData != NULL) {
        fn_80398BA4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803989A0::fn_80398A40(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80398BD8)) {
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
u16 Unk803989A0::fn_80398BA4() {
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
Unk80398BD8 *Unk803989A0::fn_80398BD8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80398BD8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8013CDD4.
u32 Unk803989A0::fn_80398C0C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8013CDD4.
u16 Unk803989A0::fn_80398C28(s32 rowIndex) {
    Unk80398BD8 *row = fn_80398BD8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8013CDD4.
u16 Unk803989A0::fn_80398C5C(s32 rowIndex) {
    Unk80398BD8 *row = fn_80398BD8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8013BF84.
u16 Unk803989A0::fn_80398C90(s32 rowIndex) {
    Unk80398BD8 *row = fn_80398BD8(rowIndex);
    if (row != NULL) {
        return row->_06;
    }
    return 0;
}

// TODO Called by fn_8013CDD4.
u16 Unk803989A0::fn_80398CC4(s32 rowIndex) {
    Unk80398BD8 *row = fn_80398BD8(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}
