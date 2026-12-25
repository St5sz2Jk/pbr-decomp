#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"

Unk80391620::Unk80391620(DataTableHeader *data) {
    mData = NULL;
    if (data != NULL) {
        fn_803916C0(data);
    }
}

Unk80391620::~Unk80391620() {
    if (mData != NULL) {
        fn_80391824();
    }
}

// TODO Opens a table and takes a reference to it; also called by fn_80008814.
s32 Unk80391620::fn_803916C0(DataTableHeader *data) {
    if (data == NULL) {
        return -1;
    }
    if (mData != NULL) {
        return -2;
    }
    if (data->rowSize != sizeof(Unk80391858)) {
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
u16 Unk80391620::fn_80391824() {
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
Unk80391858 *Unk80391620::fn_80391858(s32 rowIndex) {
    if (mData == NULL) {
        return NULL;
    }
    if (rowIndex < 0) {
        return NULL;
    }
    return static_cast<Unk80391858 *>(mData->rows) + rowIndex;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_8039188C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseHP;
    }
    return 0;
}

// TODO Called by fn_801802D0, fn_801C24B4 and SpeciesData_LoadSpecies.
u8 Unk80391620::fn_803918C0(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseAttack;
    }
    return 0;
}

// TODO Called by fn_801C24B4 and SpeciesData_LoadSpecies.
u8 Unk80391620::fn_803918F4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseDefense;
    }
    return 0;
}

// TODO Called by fn_80180380 and SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391928(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseSpeed;
    }
    return 0;
}

// TODO Called by fn_80180328 and SpeciesData_LoadSpecies.
u8 Unk80391620::fn_8039195C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseSpAttack;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391990(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseSpDefense;
    }
    return 0;
}

// TODO Called by fn_800137EC, fn_80056F68 and 3 other functions.
u8 Unk80391620::fn_803919C4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->types[0];
    }
    return 0;
}

// TODO Called by fn_800137EC, fn_80056F68 and 3 other functions.
u8 Unk80391620::fn_803919F8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->types[1];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391A2C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->catchRate;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391A60(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseExpReward;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391A94(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->hpYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391ACC(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->attackYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391B04(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->defenseYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391B3C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->speedYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391B74(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->spAttackYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391BAC(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->spDefenseYield;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u16 Unk80391620::fn_80391BE4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->wildHeldItems[0];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u16 Unk80391620::fn_80391C18(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->wildHeldItems[1];
    }
    return 0;
}

// TODO Called by fn_80177F88, fn_801C5D88 and 2 other functions.
u8 Unk80391620::fn_80391C4C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->genderRatio;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391C80(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->hatchCycles;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391CB4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->baseFriendship;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391CE8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->expRate;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391D1C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->eggGroups[0];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391D50(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->eggGroups[1];
    }
    return 0;
}

// TODO Called by fn_8017F9F0, fn_80180618 and 4 other functions.
u8 Unk80391620::fn_80391D84(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->abilities[0];
    }
    return 0;
}

// TODO Called by fn_8017F9F0, fn_80180618 and 4 other functions.
u8 Unk80391620::fn_80391DB8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->abilities[1];
    }
    return 0;
}

// TODO Called by fn_8003E660, fn_8019EC90 and 3 other functions.
u16 Unk80391620::fn_80391DEC(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->weight;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u8 Unk80391620::fn_80391E20(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->greatMarshFleeRate;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391E54(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->bodyColor;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391E8C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->flipSprite;
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391EC4(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->tmLearnsetMasks[0];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391EF8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->tmLearnsetMasks[1];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391F2C(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->tmLearnsetMasks[2];
    }
    return 0;
}

// TODO Called by SpeciesData_LoadSpecies.
u32 Unk80391620::fn_80391F60(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->tmLearnsetMasks[3];
    }
    return 0;
}

// TODO Called by fn_80056CC4, fn_80056D78 and 10 other functions.
u16 Unk80391620::fn_80391F94(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->_18;
    }
    return 0;
}

// TODO Called by fn_8017C8FC.
u16 Unk80391620::fn_80391FC8(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->_1a;
    }
    return 0;
}

// TODO Called by fn_800137EC.
u16 Unk80391620::fn_80391FFC(s32 rowIndex) {
    Unk80391858 *row = fn_80391858(rowIndex);
    if (row != NULL) {
        return row->_1c;
    }
    return 0;
}
