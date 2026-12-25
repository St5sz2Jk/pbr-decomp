#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80396430::Unk80396430(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803964D0(data);
    }
}

Unk80396430::~Unk80396430() {
    if (mData != NULL) {
        fn_80396634();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80396430::fn_803964D0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80396668)) {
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
u16 Unk80396430::fn_80396634() {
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
Unk80396668 *Unk80396430::fn_80396668(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80396668 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_80162790, fn_8016281C and fn_8016289C.
u32 Unk80396430::fn_8039669C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_80162790, fn_80162940 and fn_80162A90.
u8 Unk80396430::fn_803966B8(s32 rowIndex) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8016281C and fn_8016289C.
u32 Unk80396430::fn_803966EC(s32 rowIndex) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_80162940 and fn_80162A90.
u32 Unk80396430::fn_80396720(s32 rowIndex) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_80162790.
void Unk80396430::fn_80396754(s32 rowIndex, u32 value) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        row->_04 = value;
    }
}

// TODO Called by fn_8016289C.
u8 Unk80396430::fn_8039678C(s32 rowIndex) {
    Unk80396668 *row = fn_80396668(rowIndex);
    if (row != NULL) {
        return row->_09;
    }
    return 0;
}
