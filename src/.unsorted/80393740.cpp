#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk80393740::Unk80393740(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80393780(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk80393740::fn_80393780(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803938E4)) {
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

// TODO Only called by the getters below.
Unk803938E4 *Unk80393740::fn_803938E4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803938E4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8000CD70, fn_8000D8AC and 4 other functions.
u8 Unk80393740::fn_80393918(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_2a;
    }
    return 0;
}

// TODO Called by fn_8000CD70, fn_8000D8AC and 4 other functions.
s16 Unk80393740::fn_8039394C(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_80023E28.
u8 Unk80393740::fn_80393980(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_2b;
    }
    return 0;
}

// TODO Called by fn_800210FC.
u8 Unk80393740::fn_803939B4(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_2c;
    }
    return 0;
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_803939E8(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_02)) {
        return 0;
    }
    return row->_02[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393A40(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_2d;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393A74(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_2e)) {
        return 0;
    }
    return row->_2e[index];
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_80393AC8(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_0a)) {
        return 0;
    }
    return row->_0a[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393B20(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_32;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393B54(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_33)) {
        return 0;
    }
    return row->_33[index];
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_80393BA8(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_12)) {
        return 0;
    }
    return row->_12[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393C00(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_37;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393C34(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_38)) {
        return 0;
    }
    return row->_38[index];
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_80393C88(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_1a)) {
        return 0;
    }
    return row->_1a[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393CE0(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_3c;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393D14(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_3d)) {
        return 0;
    }
    return row->_3d[index];
}

// TODO Called by fn_80024A70.
s16 Unk80393740::fn_80393D68(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_22)) {
        return 0;
    }
    return row->_22[index];
}

// TODO Called by fn_80024AEC.
u8 Unk80393740::fn_80393DC0(s32 rowIndex) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row != NULL) {
        return row->_41;
    }
    return 0;
}

// TODO Called by fn_80024B50.
u8 Unk80393740::fn_80393DF4(s32 rowIndex, u32 index) {
    Unk803938E4 *row = fn_803938E4(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->_42)) {
        return 0;
    }
    return row->_42[index];
}
