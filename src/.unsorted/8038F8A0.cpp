#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk8038F8A0::Unk8038F8A0(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_8038F940(data);
    }
}

Unk8038F8A0::~Unk8038F8A0() {
    if (mData != NULL) {
        fn_8038FAA4();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk8038F8A0::fn_8038F940(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk8038F940)) {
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
u16 Unk8038F8A0::fn_8038FAA4() {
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
