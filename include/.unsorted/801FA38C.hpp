#pragma once

#include "gs/GSlinkedList.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

class GSnull;
class GSobject;
class GSparticle;
class GSvolume;

// TODO Names
// Called when a joint is inside a volume of another object. Returns whether to go on.
typedef BOOL (*Unk801FA38CJointCallback)(GSnull *joint, GSvolume *volume);
// Called when the line between two joints hits a volume of another object. Returns whether to go on.
typedef BOOL (*Unk801FA38CBoneCallback)(
    GSnull *parent, GSnull *joint, GSvolume *volume, GSvec *normal, GSvec *position, f32 ratio);
// Called when a particle hits a volume.
typedef BOOL (*Unk801FA38CParticleCallback)(
    GSparticle *particle, GSvolume *volume, GSvec *normal, GSvec *position, f32 ratio);

// The volumes of all objects. Finds the volumes whose boxes overlap by keeping the ends of the
// boxes sorted on every axis.
// Size: 0x2C
class _UnkClass801FA38C {
private:
    // One corner of the box of a volume, a node in a sorted list per axis
    // Size: 0x20
    struct Corner {
        /* 0x00 */ GSvolume *mVolume;
        /* 0x04 */ const GSvec *mPosition;
        /* 0x08 */ Corner *mPrev[3];
        /* 0x14 */ Corner *mNext[3];
    };

    // Size: 0x44
    struct Entry {
        /* 0x00 */ GSvolume *mVolume; // NULL when the entry is free
        /* 0x04 */ Corner mMin;
        /* 0x24 */ Corner mMax;
    };

    // Size: 0xC
    struct Pair {
        /* 0x0 */ u16 mFirst;
        /* 0x2 */ u16 mSecond;
        /* 0x4 */ Pair *mNext;
        /* 0x8 */ bool mInList;
        /* 0x9 */ u8 mAxes; // a bit per axis on which the two volumes overlap
    };

    /* 0x00 */ GSsinglyLinkedList mVolumes;
    /* 0x04 */ Unk801FA38CJointCallback mJointCallback;
    /* 0x08 */ Unk801FA38CBoneCallback mBoneCallback;
    /* 0x0C */ Unk801FA38CParticleCallback mParticleCallback;
    /* 0x10 */ Entry *mEntries;
    /* 0x14 */ u16 mCapacity;
    /* 0x18 */ Pair *mPairList; // the pairs that overlap on at least one axis
    /* 0x1C */ Pair *mPairs;    // every possible pair
    /* 0x20 */ Corner *mCorners[3];

    static _UnkClass801FA38C *sInstance;

    // TODO Names
    GSvolume *fn_801FA46C(u16 index);
    Pair *fn_801FA6BC(GSvolume *volume0, GSvolume *volume1);
    void fn_801FA750(GSvolume *volume0, GSvolume *volume1, int axis);
    void fn_801FA7C4();
    void fn_801FA7F8();
    void fn_801FA87C(Corner *corner);
    void fn_801FA8E4(Corner *corner);
    void fn_801FA960(Corner *&first, Corner *&second, int axis);
    void fn_801FA9F8();
    void fn_801FAB0C();
    void fn_801FABB8(GSobject *object, GSvolume *volume);
    void fn_801FACE0(GSobject *object, GSvolume *volume);
    void fn_801FAEB8(Pair *pair);
    void fn_801FAFE0(f32 deltaTime);

public:
    _UnkClass801FA38C(u16 capacity);

    // TODO Name; adds the node to the instance's list
    static void fn_801FA4A0(GSvolume *node);
    // TODO Name; removes the node from the instance's list
    static void fn_801FA5DC(GSvolume *node);
    // TODO Name; whether any volume lies between pos and eye
    static BOOL fn_801FB068(const GSvec *pos, const GSvec *eye);
    // TODO Name; for each point, whether a volume lies between eye and it.
    // Returns whether any does
    static BOOL fn_801FB11C(u8 *results, const GSvec *eye, const GSvec *points, u16 count);
    // TODO Name; finds a volume that a line hits, the nearest or the last one in the list.
    static BOOL fn_801FB290(const GSvec *from,
                            const GSvec *to,
                            GSvec *normal,
                            GSvec *position,
                            f32 *ratio,
                            GSparticle *particle,
                            bool nearest);

    static void update(f32 deltaTime) {
        if (sInstance) {
            sInstance->fn_801FAFE0(deltaTime);
        }
    }

    Unk801FA38CParticleCallback getParticleCallback() const {
        return mParticleCallback;
    }

    void setParticleCallback(Unk801FA38CParticleCallback callback) {
        mParticleCallback = callback;
    }

    static _UnkClass801FA38C *getInstance() {
        return sInstance;
    }
};
