#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80396EA0::Unk80396EA0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80396F40(data);
    }
}

Unk80396EA0::~Unk80396EA0() {
    if (mData != NULL) {
        fn_803970A4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80396EA0::fn_80396F40(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803970D8)) {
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
u16 Unk80396EA0::fn_803970A4() {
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
Unk803970D8 *Unk80396EA0::fn_803970D8(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803970D8 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_8039710C(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397140(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397174(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_803971A8(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_803971DC(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397210(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397244(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u8 Unk80396EA0::fn_80397278(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_28;
    }
    return 0;
}

// TODO Called by fn_800257F0.
f32 Unk80396EA0::fn_803972AC(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0.0f;
}

// TODO Called by fn_800257F0.
f32 Unk80396EA0::fn_803972E0(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_20;
    }
    return 0.0f;
}

// TODO Called by fn_800257F0.
u32 Unk80396EA0::fn_80397314(s32 rowIndex) {
    Unk803970D8 *row = fn_803970D8(rowIndex);
    if (row != NULL) {
        return row->_24;
    }
    return 0;
}
