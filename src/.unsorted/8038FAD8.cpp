#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "decomp.h"

Unk8038FAD8::Unk8038FAD8(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8038FB78(data);
    }
}

Unk8038FAD8::~Unk8038FAD8() {
    if (mData != NULL) {
        fn_8038FCDC();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk8038FAD8::fn_8038FB78(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8038FD10)) {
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
u16 Unk8038FAD8::fn_8038FCDC() {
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
Unk8038FD10 *Unk8038FAD8::fn_8038FD10(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk8038FD10 *>(mData->rows) + rowIndex;
}

// TODO Called by ItemTable_Load.
u16 Unk8038FAD8::fn_8038FD44(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->price;
    }
    return 0;
}

// TODO Called by fn_801B8074, fn_801C5F40 and ItemTable_Load.
u8 Unk8038FAD8::fn_8038FD78(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->holdEffect;
    }
    return 0;
}

// TODO Called by fn_801C5F84 and ItemTable_Load.
u8 Unk8038FAD8::fn_8038FDAC(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->effectParam;
    }
    return 0;
}

// TODO Called by fn_801BDB48 and ItemTable_Load.
u8 Unk8038FAD8::fn_8038FDE0(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->pluckEffect;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_8038FE14(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->flingEffect;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_8038FE48(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->flingPower;
    }
    return 0;
}

// TODO Called by fn_8017F5C8, fn_801A5328 and ItemTable_Load.
u8 Unk8038FAD8::fn_8038FE7C(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->naturalGiftPower;
    }
    return 0;
}

// TODO Called by fn_8017F464 and ItemTable_Load.
u32 Unk8038FAD8::fn_8038FEB0(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->naturalGiftType;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u32 Unk8038FAD8::fn_8038FEE8(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->preventToss;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u32 Unk8038FAD8::fn_8038FF20(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->canRegister;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u32 Unk8038FAD8::fn_8038FF58(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->fieldPocket;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u32 Unk8038FAD8::fn_8038FF90(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->battlePocket;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_8038FFC8(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->fieldUseFunc;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_8038FFFC(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->battleUseCategory;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_80390030(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->partyUse;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_80390064(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->_13;
    }
    return 0;
}

// TODO Called by ItemTable_Load.
u8 Unk8038FAD8::fn_80390098(s32 rowIndex, u32 index) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row == NULL) {
        return 0;
    }
    if (index >= ARRAY_LENGTH(row->partyUseParamBytes)) {
        return 0;
    }
    return row->partyUseParamBytes[index];
}

// TODO Called by fn_80063B20, fn_800654FC and 6 other functions.
u16 Unk8038FAD8::fn_803900EC(s32 rowIndex) {
    Unk8038FD10 *row = fn_8038FD10(rowIndex);
    if (row != NULL) {
        return row->_02;
    }
    return 0;
}
