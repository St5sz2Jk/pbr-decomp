#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80397670::Unk80397670(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80397710(data);
    }
}

Unk80397670::~Unk80397670() {
    if (mData != NULL) {
        fn_80397874();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80397670::fn_80397710(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803978A8)) {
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
u16 Unk80397670::fn_80397874() {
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
Unk803978A8 *Unk80397670::fn_803978A8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803978A8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800A04EC, fn_8011DDA8 and fn_8016205C.
u16 Unk80397670::fn_803978DC(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_800A04EC and 2 other functions.
u16 Unk80397670::fn_80397910(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_800A04EC and 2 other functions.
u16 Unk80397670::fn_80397944(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u16 Unk80397670::fn_80397978(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_06;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u16 Unk80397670::fn_803979AC(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u16 Unk80397670::fn_803979E0(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0a;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397A14(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_0;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397A4C(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_1;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397A84(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_2;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397ABC(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_3;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397AF4(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_4;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397B2C(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_5;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397B64(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_6;
    }
    return 0;
}

// TODO Called by fn_80089F50, fn_8011DDA8 and fn_8016205C.
u32 Unk80397670::fn_80397B9C(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_7;
    }
    return 0;
}

// TODO Called by fn_80089F50.
u32 Unk80397670::fn_80397BD4(s32 rowIndex) {
    Unk803978A8 *row = fn_803978A8(rowIndex);
    if (row != NULL) {
        return row->_0c_9;
    }
    return 0;
}
