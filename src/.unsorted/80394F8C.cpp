#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80394F8C::Unk80394F8C(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039502C(data);
    }
}

Unk80394F8C::~Unk80394F8C() {
    if (mData != NULL) {
        fn_80395190();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80394F8C::fn_8039502C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803951C4)) {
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
u16 Unk80394F8C::fn_80395190() {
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
Unk803951C4 *Unk80394F8C::fn_803951C4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803951C4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800BE000.
u8 Unk80394F8C::fn_803951F8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2e_0;
    }
    return 0;
}

// TODO Called by fn_800BD708, fn_800BE000 and 2 other functions.
u8 Unk80394F8C::fn_80395230(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2f_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395268(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2f_3;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_803952A0(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_30_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_803952D8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_30_3;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395310(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_31_0;
    }
    return 0;
}

// TODO Called by fn_800E5E48.
u8 Unk80394F8C::fn_80395348(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_31_3;
    }
    return 0;
}

// TODO Called by fn_800E8AA0, fn_800E8B74 and 6 other functions.
u8 Unk80394F8C::fn_80395380(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_31_4;
    }
    return 0;
}

// TODO Called by fn_800E9330.
u8 Unk80394F8C::fn_803953B8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_32_0;
    }
    return 0;
}

// TODO Called by fn_800E8AA0, fn_800E8B74 and 6 other functions.
u8 Unk80394F8C::fn_803953F0(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_32_5;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_80395428(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_8039545C(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395490(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_33_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_803954C8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_803954FC(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395530(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_34_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_80395568(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_8039559C(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_803955D0(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_35_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_80395608(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_8039563C(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395670(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_36_0;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_803956A8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_20;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u32 Unk80394F8C::fn_803956DC(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_24;
    }
    return 0;
}

// TODO Called by fn_8003EDEC.
u8 Unk80394F8C::fn_80395710(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_37_0;
    }
    return 0;
}

// TODO Called by fn_800E2950 and fn_800E43D0.
u8 Unk80394F8C::fn_80395748(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_38_0;
    }
    return 0;
}

// TODO Called by fn_800BE000, fn_800C2A18 and 2 other functions.
u16 Unk80394F8C::fn_80395780(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_28;
    }
    return 0;
}

// TODO Called by fn_800BE000 and fn_800E8DAC.
u16 Unk80394F8C::fn_803957B4(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2a;
    }
    return 0;
}

// TODO Called by fn_800E8B74.
u16 Unk80394F8C::fn_803957E8(s32 rowIndex) {
    Unk803951C4 *row = fn_803951C4(rowIndex);
    if (row != NULL) {
        return row->_2c;
    }
    return 0;
}
