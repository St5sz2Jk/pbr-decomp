#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80390F10::Unk80390F10(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80390FB0(data);
    }
}

Unk80390F10::~Unk80390F10() {
    if (mData != NULL) {
        fn_80391114();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80390F10::fn_80390FB0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80391148)) {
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
u16 Unk80390F10::fn_80391114() {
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
Unk80391148 *Unk80390F10::fn_80391148(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80391148 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8003E434 and fn_8003E544.
u32 Unk80390F10::fn_8039117C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_8003E544.
u16 Unk80390F10::fn_80391198(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_8003E544.
u8 Unk80390F10::fn_803911CC(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_800137EC and fn_8003E610.
u32 Unk80390F10::fn_80391200(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_00_0;
    }
    return 0;
}

// TODO Called by fn_8003E544.
u8 Unk80390F10::fn_80391238(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_00_5;
    }
    return 0;
}

// TODO Called by fn_8003E750.
u8 Unk80390F10::fn_80391270(s32 rowIndex, u32 index) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_19)) {
        return 0;
    }
    return row->_19[index];
}

// TODO Called by fn_8003E434 and fn_8003E7C4.
u8 Unk80390F10::fn_803912C4(s32 rowIndex, u32 index) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_32)) {
        return 0;
    }
    return row->_32[index];
}

// TODO Called by fn_8003E698.
u32 Unk80390F10::fn_80391318(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8003E6E0.
u32 Unk80390F10::fn_8039134C(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8003E6E0.
u32 Unk80390F10::fn_80391380(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_8003D2A0.
f32 Unk80390F10::fn_803913B4(s32 rowIndex) {
    Unk80391148 *row = fn_80391148(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0.0f;
}
