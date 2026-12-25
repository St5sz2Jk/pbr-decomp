#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk803928CC::Unk803928CC(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039296C(data);
    }
}

Unk803928CC::~Unk803928CC() {
    if (mData != NULL) {
        fn_80392AD0();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk803928CC::fn_8039296C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80392B04)) {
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
u16 Unk803928CC::fn_80392AD0() {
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
Unk80392B04 *Unk803928CC::fn_80392B04(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80392B04 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_801C6728, fn_801C67D8 and 3 other functions.
u16 Unk803928CC::fn_80392B38(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->effect;
    }
    return 0;
}

// TODO Called by fn_80100218, fn_8019A214 and 3 other functions.
u8 Unk803928CC::fn_80392B6C(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->moveClass;
    }
    return 0;
}

// TODO Called by fn_80017E00, fn_80068338 and 6 other functions.
u8 Unk803928CC::fn_80392BA0(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->power;
    }
    return 0;
}

// TODO Called by fn_800138FC, fn_8001A56C and 9 other functions.
u8 Unk803928CC::fn_80392BD4(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->type;
    }
    return 0;
}

// TODO Called by fn_80068338, fn_8010086C and 4 other functions.
u8 Unk803928CC::fn_80392C08(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->accuracy;
    }
    return 0;
}

// TODO Called by fn_800195A8, fn_8001A56C and 2 other functions.
u8 Unk803928CC::fn_80392C3C(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->pp;
    }
    return 0;
}

// TODO Called by fn_801C673C and MoveTable_LoadEntry.
u8 Unk803928CC::fn_80392C70(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->effectChance;
    }
    return 0;
}

// TODO Called by fn_80017E00, fn_801A6284 and 2 other functions.
u16 Unk803928CC::fn_80392CA4(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->range;
    }
    return 0;
}

// TODO Called by fn_801B79F0, fn_801C6678 and MoveTable_LoadEntry.
u8 Unk803928CC::fn_80392CD8(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->priority;
    }
    return 0;
}

// TODO Called by MoveTable_LoadEntry.
u8 Unk803928CC::fn_80392D0C(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->flags;
    }
    return 0;
}

// TODO Called by fn_8005F9BC, fn_80063B20 and 7 other functions.
u16 Unk803928CC::fn_80392D40(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_8010086C and fn_80177458.
u16 Unk803928CC::fn_80392D74(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->_0a;
    }
    return 0;
}

// TODO Called by fn_80068338.
u16 Unk803928CC::fn_80392DA8(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_80100218.
u8 Unk803928CC::fn_80392DDC(s32 rowIndex) {
    Unk80392B04 *row = fn_80392B04(rowIndex);
    if (row != NULL) {
        return row->_16;
    }
    return 0;
}
