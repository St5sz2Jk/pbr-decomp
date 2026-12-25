#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk8039325C::Unk8039325C(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8039329C(data);
    }
}

// TODO Opens a table and takes a reference to it.
s32 Unk8039325C::fn_8039329C(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80393400)) {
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
Unk80393400 *Unk8039325C::fn_80393400(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80393400 *>(mData->rows) + rowIndex;
}

// TODO Called by fn_8000B030 and fn_8000BBB4.
u8 Unk8039325C::fn_80393434(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_34;
    }
    return 0;
}

// TODO Called by fn_8000B030.
f32 Unk8039325C::fn_80393468(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_00;
    }
    return 0.0f;
}

// TODO Called by fn_8000B030 and fn_8000BC20.
f32 Unk8039325C::fn_8039349C(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_04;
    }
    return 0.0f;
}

// TODO Called by fn_8000B030 and fn_8000B914.
u8 Unk8039325C::fn_803934D0(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_35;
    }
    return 0;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_80393504(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_08;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_80393538(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_0c;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_8039356C(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_10;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_803935A0(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_14;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_803935D4(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_80393608(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_8039363C(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_20;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_80393670(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_24;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_803936A4(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_28;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_803936D8(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_2c;
    }
    return 0.0f;
}

// TODO Called by fn_8000B914.
f32 Unk8039325C::fn_8039370C(s32 rowIndex) {
    Unk80393400 *row = fn_80393400(rowIndex);
    if (row != NULL) {
        return row->_30;
    }
    return 0.0f;
}
