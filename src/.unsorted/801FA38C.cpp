#include ".unsorted/801FA38C.hpp"

#include "gs/GSobject.hpp"
#include "gs/scene/GSvolume.hpp"

#include <cstring>

#include "common.hpp"

extern GSvec lbl_8049362C; // zero

#define NO_INDEX 0xffff
#define ALL_AXES ((1 << 0) | (1 << 1) | (1 << 2))

_UnkClass801FA38C *_UnkClass801FA38C::sInstance;

_UnkClass801FA38C::_UnkClass801FA38C(u16 capacity)
    : mVolumes(),
      mJointCallback(),
      mBoneCallback(),
      mParticleCallback(),
      mEntries(),
      mCapacity(capacity),
      mPairList(),
      mPairs(),
      mCorners() {
    mEntries = new Entry[capacity];
    if (mEntries) {
        memset(mEntries, 0, capacity * sizeof(Entry));
    }

    int last = mCapacity - 1;
    u32 pairsSize = (last + ((last * (last - 1)) >> 1)) * sizeof(Pair);
    mPairs = (Pair *)new u8[pairsSize];
    if (mPairs) {
        memset(mPairs, 0, pairsSize);
        fn_801FA7F8();
    }

    memset(mCorners, 0, sizeof(mCorners));
    sInstance = this;
}

// TODO Name; the volume in a slot
GSvolume *_UnkClass801FA38C::fn_801FA46C(u16 index) {
    if (index == NO_INDEX) {
        return NULL;
    }
    if (index >= mCapacity) {
        return NULL;
    }
    return mEntries[index].mVolume;
}

void _UnkClass801FA38C::fn_801FA4A0(GSvolume *volume) {
    sInstance->mVolumes.append(volume);

    Entry *entry = sInstance->mEntries;
    if (entry && volume->get_104() == NO_INDEX) {
        u16 capacity = sInstance->mCapacity;
        for (u16 i = 0; i < capacity; i++, entry++) {
            if (!entry->mVolume) {
                memset(entry, 0, sizeof(*entry));
                entry->mVolume = volume;
                entry->mMin.mVolume = volume;
                entry->mMin.mPosition = volume->get_108();
                entry->mMax.mVolume = volume;
                entry->mMax.mPosition = volume->get_114();
                sInstance->fn_801FA87C(&entry->mMax);
                sInstance->fn_801FA87C(&entry->mMin);
                volume->set_104(i);
                break;
            }
        }
    }
}

void _UnkClass801FA38C::fn_801FA5DC(GSvolume *volume) {
    sInstance->mVolumes.remove(volume);

    Entry *entry = sInstance->mEntries;
    if (entry && volume->get_104() != NO_INDEX) {
        entry += volume->get_104();
        sInstance->fn_801FA8E4(&entry->mMin);
        sInstance->fn_801FA8E4(&entry->mMax);
        entry->mVolume = NULL;
        volume->set_104(NO_INDEX);
    }
}

// TODO Name; the record of two volumes
_UnkClass801FA38C::Pair *_UnkClass801FA38C::fn_801FA6BC(GSvolume *volume0, GSvolume *volume1) {
    u16 first = volume0->get_104();
    u16 second = volume1->get_104();
    if (first == NO_INDEX || second == NO_INDEX) {
        return NULL;
    }

    int index;
    if (second > first) {
        index = first * (mCapacity - 2) - (first - 1) * first / 2 + second - 1;
    } else {
        index = second * (mCapacity - 2) - (second - 1) * second / 2 + first - 1;
    }
    return &mPairs[index];
}

// TODO Name; notes that two volumes overlap on an axis
void _UnkClass801FA38C::fn_801FA750(GSvolume *volume0, GSvolume *volume1, int axis) {
    Pair *pair = fn_801FA6BC(volume0, volume1);
    if (pair) {
        if (!pair->mInList) {
            pair->mNext = mPairList;
            mPairList = pair;
            pair->mInList = true;
        }
        pair->mAxes |= 1 << axis;
    }
}

// TODO Name; empties the list of pairs
void _UnkClass801FA38C::fn_801FA7C4() {
    Pair *pair = mPairList;
    while (pair) {
        Pair *next = pair->mNext;
        pair->mInList = false;
        pair->mNext = NULL;
        pair->mAxes = 0;
        pair = next;
    }
    mPairList = NULL;
}

// TODO Name; sets up the records of all pairs
void _UnkClass801FA38C::fn_801FA7F8() {
    for (int i = 0; i < mCapacity - 1; i++) {
        int index = i * (mCapacity - 1) - (i - 1) * i / 2;
        for (int j = i + 1; j < mCapacity; j++, index++) {
            Pair *pair = &mPairs[index];
            pair->mFirst = i;
            pair->mSecond = j;
            pair->mInList = false;
            pair->mNext = NULL;
            pair->mAxes = 0;
        }
    }
    mPairList = NULL;
}

// TODO Name; puts a corner at the start of the lists
void _UnkClass801FA38C::fn_801FA87C(Corner *corner) {
    for (int i = 0; i < 3; i++) {
        corner->mNext[i] = mCorners[i];
        if (mCorners[i]) {
            mCorners[i]->mPrev[i] = corner;
        }
        mCorners[i] = corner;
        corner->mPrev[i] = NULL;
    }
}

// TODO Name; takes a corner out of the lists
void _UnkClass801FA38C::fn_801FA8E4(Corner *corner) {
    for (int i = 0; i < 3; i++) {
        Corner *prev = corner->mPrev[i];
        Corner *next = corner->mNext[i];
        if (prev) {
            prev->mNext[i] = next;
        } else {
            mCorners[i] = next;
        }
        if (next) {
            next->mPrev[i] = prev;
        }
    }
}

// TODO Name; swaps two corners that follow each other
void _UnkClass801FA38C::fn_801FA960(Corner *&first, Corner *&second, int axis) {
    Corner *prev = first->mPrev[axis];
    Corner *next = second->mNext[axis];

    if (prev) {
        prev->mNext[axis] = second;
    } else {
        mCorners[axis] = second;
    }
    if (next) {
        next->mPrev[axis] = first;
    }

    first->mPrev[axis] = second;
    first->mNext[axis] = next;
    second->mPrev[axis] = prev;
    second->mNext[axis] = first;

    Corner *temp = first;
    first = second;
    second = temp;
}

// TODO Name; sorts the lists
void _UnkClass801FA38C::fn_801FA9F8() {
    for (int i = 0; i < 3; i++) {
        Corner *corner = mCorners[i];
        while (corner) {
            Corner *next = corner->mNext[i];
            if (!next) {
                break;
            }

            if ((&corner->mPosition->x)[i] > (&next->mPosition->x)[i]) {
                fn_801FA960(corner, next, i);
                Corner *last = next;
                while (corner) {
                    Corner *prev = corner->mPrev[i];
                    if (!prev) {
                        break;
                    }
                    if (!((&prev->mPosition->x)[i] > (&corner->mPosition->x)[i])) {
                        break;
                    }
                    fn_801FA960(prev, corner, i);
                    corner = prev;
                }
                corner = last;
            } else {
                corner = next;
            }
        }
    }
}

// TODO Name; finds the volumes that overlap on any axis
void _UnkClass801FA38C::fn_801FAB0C() {
    Entry *entry = mEntries;
    for (u16 i = 0; i < mCapacity; i++, entry++) {
        if (entry->mVolume) {
            Corner *min = &entry->mMin;
            Corner *max = &entry->mMax;
            for (int axis = 0; axis < 3; axis++) {
                Corner *corner = min;
                while (true) {
                    corner = corner->mNext[axis];
                    if (corner == max) {
                        break;
                    }
                    fn_801FA750(min->mVolume, corner->mVolume, axis);
                }
            }
        }
    }
}

// TODO Name; reports the joints of an object that are inside a volume
void _UnkClass801FA38C::fn_801FABB8(GSobject *object, GSvolume *volume) {
    u16 jointCount = object->getJointCount();
    for (u16 i = 1; i < jointCount; i++) {
        GSnull *joint = object->getJoint(i);
        if (joint) {
            GSvec position = joint->getTransform()->getTrans();
            if (GSmath::fn_80220B88(volume->get_120(), &position)) {
                if (!mJointCallback(joint, volume)) {
                    break;
                }
                if (!mJointCallback) {
                    break;
                }
                switch (volume->getFlags(3)) {
                    case 1: continue;
                }
                break;
            }
        }
    }
}

// TODO Name; the joint that a node hangs on
static inline GSnull *getParentJoint(GSnull *node) {
    GSnull *joint = NULL;
    for (GSnull *parent = node->getParent(); parent; parent = parent->getParent()) {
        joint = parent->getNodeType() == GS_NODE_JOINT ? parent : NULL;
        if (joint) {
            break;
        }
    }
    return joint;
}

// TODO Name; reports the lines between the joints of an object that hit a volume
void _UnkClass801FA38C::fn_801FACE0(GSobject *object, GSvolume *volume) {
    GSvec normal = lbl_8049362C;
    GSvec hit = lbl_8049362C;
    f32 ratio = 1.f;

    u16 jointCount = object->getJointCount();
    for (u16 i = 1; i < jointCount; i++) {
        GSnull *joint = object->getJoint(i);
        if (joint) {
            GSvec position = joint->getTransform()->getTrans();
            GSnull *parent = getParentJoint(joint);
            if (parent) {
                GSvec parentPosition = parent->getTransform()->getTrans();
                if (volume->fn_801E0404(&parentPosition, &position, &normal, &hit, &ratio, true)) {
                    if (!mBoneCallback(parent, joint, volume, &normal, &hit, ratio)) {
                        break;
                    }
                    if (!mBoneCallback) {
                        break;
                    }
                    switch (volume->getFlags(2)) {
                        case 2: continue;
                    }
                    break;
                }
            }
        }
    }
}

// TODO Name; tests the joints of the objects of two overlapping volumes
void _UnkClass801FA38C::fn_801FAEB8(Pair *pair) {
    GSvolume *volume0 = fn_801FA46C(pair->mFirst);
    if (!volume0 || !volume0->fn_801F3CE0()) {
        return;
    }
    GSvolume *volume1 = fn_801FA46C(pair->mSecond);
    if (!volume1 || !volume1->fn_801F3CE0()) {
        return;
    }

    GSobject *object0 = volume0->getParentObject();
    GSobject *object1 = volume1->getParentObject();
    if (object0 == object1) {
        return;
    }

    if (mBoneCallback) {
        if (volume1->getFlags(2) == 2) {
            fn_801FACE0(object0, volume1);
        }
        if (volume0->getFlags(2) == 2) {
            fn_801FACE0(object1, volume0);
        }
    }
    if (mJointCallback) {
        if (volume1->getFlags(3) == 1) {
            fn_801FABB8(object0, volume1);
        }
        if (volume0->getFlags(3) == 1) {
            fn_801FABB8(object1, volume0);
        }
    }
}

void _UnkClass801FA38C::fn_801FAFE0(f32 deltaTime) {
    fn_801FA9F8();
    if (mBoneCallback || mJointCallback) {
        fn_801FAB0C();
        for (Pair *pair = mPairList; pair; pair = pair->mNext) {
            if (pair->mAxes == ALL_AXES) {
                fn_801FAEB8(pair);
            }
        }
        fn_801FA7C4();
    }
}

BOOL _UnkClass801FA38C::fn_801FB068(const GSvec *pos, const GSvec *eye) {
    GSvolume *volume;
    GSlistNode *node = sInstance->mVolumes.getHead();
    while (node) {
        volume = (GSvolume *)node->mData;
        if (volume->getFlags(4) == 4 && volume->fn_801F3CE0()) {
            GSvec normal;
            GSvec hit;
            f32 ratio;
            if (volume->fn_801E0404(pos, eye, &normal, &hit, &ratio, false)) {
                return TRUE;
            }
        }
        node = GSsinglyLinkedList::getNext(node);
    }
    return FALSE;
}

BOOL _UnkClass801FA38C::fn_801FB11C(u8 *results, const GSvec *eye, const GSvec *points, u16 count) {
    BOOL result = FALSE;
    GSlistNode *node = sInstance->mVolumes.getHead();

    u8 *out = results;
    for (u16 i = 0; i < count; i++) {
        *out++ = FALSE;
    }

    while (node) {
        GSvolume *volume = (GSvolume *)node->mData;
        if (volume->getFlags(4) == 4 && volume->fn_801F3CE0()) {
            u8 *hidden = results;
            for (u16 i = 0; i < count; i++, hidden++) {
                if (!*hidden) {
                    GSvec normal;
                    GSvec hit;
                    f32 ratio;
                    *hidden = volume->fn_801E0404(eye, &points[i], &normal, &hit, &ratio, false);
                    if (*hidden) {
                        result = TRUE;
                    }
                }
            }
        }
        node = GSsinglyLinkedList::getNext(node);
    }
    return result;
}

BOOL _UnkClass801FA38C::fn_801FB290(const GSvec *from,
                                    const GSvec *to,
                                    GSvec *normal,
                                    GSvec *position,
                                    f32 *ratio,
                                    GSparticle *particle,
                                    bool nearest) {
    GSvolume *volume;
    BOOL result = FALSE;
    GSlistNode *node;
    GSvolume *hitVolume = NULL;

    normal->set(0.f, 0.f, 0.f);
    *position = *to;
    *ratio = 1.f;

    node = sInstance->mVolumes.getHead();
    while (node) {
        volume = (GSvolume *)node->mData;
        if (volume->getFlags(4) == 4 && volume->fn_801F3CE0()) {
            GSvec hitNormal;
            GSvec hit;
            f32 hitRatio;
            if (volume->fn_801E0404(from, to, &hitNormal, &hit, &hitRatio, nearest)) {
                if (*ratio > hitRatio) {
                    result = TRUE;
                    hitVolume = volume;
                    *normal = hitNormal;
                    *position = hit;
                    *ratio = hitRatio;
                    if (!nearest) {
                        break;
                    }
                }
            }
        }
        node = GSsinglyLinkedList::getNext(node);
    }

    if (result && particle && sInstance->mParticleCallback) {
        sInstance->mParticleCallback(particle, hitVolume, normal, position, *ratio);
    }
    return result;
}
