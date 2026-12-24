#pragma once

#include ".unsorted/802078B8.hpp"
#include ".unsorted/8020CA38.hpp"

#include <revolution/types.h>

class GScamera;

// Creates emitters as its particles. The name is from its RTTI.
// size: 0x24
class peEmitterContainer : public peContainer {
public:
    /* 0x20 */ Unk802078B8FC *mData;

    peEmitterContainer(Unk802078B8Owner *owner, Unk802078B8FC *data, u32 count);

    // TODO Names
    /* 0x08 */ virtual ~peEmitterContainer();
    /* 0x10 */ virtual u16 _unkVirtual_1(u32 count);
    /* 0x14 */ virtual void _unkVirtual_2(f32 deltaTime);
    /* 0x18 */ virtual void _unkVirtual_3(GScamera *camera);
    /* 0x1C */ virtual void fn_80207A3C();

protected:
    BOOL fn_8020ACD8();
    void fn_8020AE80();
};

// Creates an emitter where a particle hits something. The name is from its RTTI.
// size: 0x24
class peRecoilContainer : public peEmitterContainer {
public:
    peRecoilContainer(Unk802078B8Owner *owner, Unk802078B8FC *data, u32 count)
        : peEmitterContainer(owner, data, count) {}

    // TODO Names
    /* 0x10 */ virtual u16 _unkVirtual_1(u32 count);
    /* 0x14 */ virtual void _unkVirtual_2(f32 deltaTime);

    BOOL fn_8020B028(const GSvec *position, const GSvec *normal, const GSvec *velocity);
};

// TODO Names
void fn_802093CC(Unk802078B8Owner *owner);
void fn_8020941C(Unk802078B8Owner *owner, Unk802078B8Owner *parent, Unk802078B8FC *data, Unk8020CA38Spawn *spawn);
// Updates an emitter. Returns 0 once it has ended.
u32 fn_802099CC(Unk802078B8Owner *owner, Unk802078B8Owner *parent, Unk802078B8FC *data, f32 deltaTime);
void fn_8020A4E0(Unk802078B8Owner *owner, GScamera *camera, Unk802078B8FC *data);
void fn_8020A640(Unk802078B8Owner *owner, Unk802078B8FC *data);
void fn_8020A6B4(Unk802078B8Owner *owner, Unk802078B8FC *data);
void fn_8020A994(Unk802078B8Owner *owner);
