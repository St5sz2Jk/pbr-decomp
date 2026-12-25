#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80396A94::Unk80396A94(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_80396B34(data);
    }
}

Unk80396A94::~Unk80396A94() {
    if (mData != NULL) {
        fn_80396C98();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80396A94::fn_80396B34(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80396CCC)) {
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
u16 Unk80396A94::fn_80396C98() {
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
Unk80396CCC *Unk80396A94::fn_80396CCC(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80396CCC *>(mData->rows) + rowIndex;
}

// TODO Called by fn_800257F0 and fn_801698C0.
u32 Unk80396A94::fn_80396D00(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396D34(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396D68(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0;
}

// TODO Called by fn_800257F0 and fn_801698C0.
u32 Unk80396A94::fn_80396D9C(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396DD0(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396E04(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396E38(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_800257F0.
u32 Unk80396A94::fn_80396E6C(s32 rowIndex) {
    Unk80396CCC *row = fn_80396CCC(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0;
}
