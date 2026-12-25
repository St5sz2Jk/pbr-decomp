#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80395B78::Unk80395B78(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80395C18(data);
    }
}

Unk80395B78::~Unk80395B78() {
    if (mData != NULL) {
        fn_80395D7C();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80395B78::fn_80395C18(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80395DB0)) {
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
u16 Unk80395B78::fn_80395D7C() {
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
Unk80395DB0 *Unk80395B78::fn_80395DB0(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80395DB0 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395DE4() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8003D0C0, fn_8003D32C and 6 other functions.
u32 Unk80395B78::fn_80395E00(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_00_0;
    }
    return 0;
}

// TODO Called by fn_8003D0C0, fn_8003F29C and 15 other functions.
u32 Unk80395B78::fn_80395E38(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_00_1;
    }
    return 0;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395E70(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395EA4(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395ED8(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_8003D0C0 and fn_8003F29C.
u32 Unk80395B78::fn_80395F0C(s32 rowIndex) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80395B78::fn_80395F40(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_14)) {
        return 0;
    }
    return row->_14[index];
}

// TODO Called by fn_8003EDEC and fn_8003F6F4.
u8 Unk80395B78::fn_80395F94(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_28)) {
        return 0;
    }
    return row->_28[index];
}

// TODO Called by fn_8003EDEC.
u8 Unk80395B78::fn_80395FE8(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_2c)) {
        return 0;
    }
    return row->_2c[index];
}

// TODO Called by fn_8003EDEC.
u8 Unk80395B78::fn_8039603C(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_34)) {
        return 0;
    }
    return row->_34[index];
}

// TODO Called by fn_8003EDEC and fn_8003F6F4.
u8 Unk80395B78::fn_80396090(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_48)) {
        return 0;
    }
    return row->_48[index];
}

// TODO Called by fn_8003EDEC.
u8 Unk80395B78::fn_803960E4(s32 rowIndex, u32 index) {
    Unk80395DB0 *row = fn_80395DB0(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_4c)) {
        return 0;
    }
    return row->_4c[index];
}
