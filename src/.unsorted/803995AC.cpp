#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk803995AC::Unk803995AC(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039964C(data);
    }
}

Unk803995AC::~Unk803995AC() {
    if (mData != NULL) {
        fn_803997B0();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803995AC::fn_8039964C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk803997E4)) {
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
u16 Unk803995AC::fn_803997B0() {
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
Unk803997E4 *Unk803995AC::fn_803997E4(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk803997E4 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_80399818(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_8039984C(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_80399880(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_803998B4(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_803998E8(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_800475DC.
u32 Unk803995AC::fn_8039991C(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_80047504.
u8 Unk803995AC::fn_80399950(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0;
}

// TODO Called by fn_80047504.
u8 Unk803995AC::fn_80399984(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_1d;
    }
    return 0;
}

// TODO Called by fn_80047504.
f32 Unk803995AC::fn_803999B8(s32 rowIndex) {
    Unk803997E4 *row = fn_803997E4(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0.0f;
}
