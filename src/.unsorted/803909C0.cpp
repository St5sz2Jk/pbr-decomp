#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk803909C0::Unk803909C0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80390A60(data);
    }
}

Unk803909C0::~Unk803909C0() {
    if (mData != NULL) {
        fn_80390BC4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803909C0::fn_80390A60(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80390BF8)) {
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
u16 Unk803909C0::fn_80390BC4() {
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
Unk80390BF8 *Unk803909C0::fn_80390BF8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80390BF8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800AAE4C and fn_800B9BC8.
u32 Unk803909C0::fn_80390C2C() {
    if (mData != NULL) {
        return mData->rowCount;
    }
    return 0;
}

// TODO Called by fn_800B6ED4, fn_800B7A24 and fn_800E5674.
u16 Unk803909C0::fn_80390C48(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390C7C(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6a;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390CB0(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6b;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390CE4(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6c;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390D18(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6d;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390D4C(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6e;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390D80(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_6f;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390DB4(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_70;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390DE8(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_71;
    }
    return 0;
}

// TODO Called by fn_800B9C4C.
u8 Unk803909C0::fn_80390E1C(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_72;
    }
    return 0;
}

// TODO Called by fn_800B9D24.
u8 Unk803909C0::fn_80390E50(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_73;
    }
    return 0;
}

// TODO Called by fn_800B6ED4, fn_800B7A24 and fn_800E5674.
u16 Unk803909C0::fn_80390E84(s32 rowIndex, u32 index) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_02)) {
        return 0;
    }
    return row->_02[index];
}

// TODO Called by fn_800AAE4C and fn_800ABAFC.
u8 Unk803909C0::fn_80390EDC(s32 rowIndex) {
    Unk80390BF8 *row = fn_80390BF8(rowIndex);
    if (row != NULL) {
        return row->_74;
    }
    return 0;
}
