#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"

#include "common.hpp"

static GSvec sActiveBox[8];

namespace GSmath {

static void calcBoundingBoxCorners(const GSboundingBox *aabb) {
    if (aabb->mTransform) {
        sActiveBox[0] = *aabb->mTransform * aabb->mMin;
        sActiveBox[1] = *aabb->mTransform * GSvec(aabb->mMin.x, aabb->mMin.y, aabb->mMax.z);
        sActiveBox[2] = *aabb->mTransform * GSvec(aabb->mMin.x, aabb->mMax.y, aabb->mMin.z);
        sActiveBox[3] = *aabb->mTransform * GSvec(aabb->mMin.x, aabb->mMax.y, aabb->mMax.z);
        sActiveBox[4] = *aabb->mTransform * GSvec(aabb->mMax.x, aabb->mMin.y, aabb->mMin.z);
        sActiveBox[5] = *aabb->mTransform * GSvec(aabb->mMax.x, aabb->mMin.y, aabb->mMax.z);
        sActiveBox[6] = *aabb->mTransform * GSvec(aabb->mMax.x, aabb->mMax.y, aabb->mMin.z);
        sActiveBox[7] = *aabb->mTransform * aabb->mMax;
    } else {
        sActiveBox[0] = aabb->mMin;
        sActiveBox[1] = GSvec(aabb->mMin.x, aabb->mMin.y, aabb->mMax.z);
        sActiveBox[2] = GSvec(aabb->mMin.x, aabb->mMax.y, aabb->mMin.z);
        sActiveBox[3] = GSvec(aabb->mMin.x, aabb->mMax.y, aabb->mMax.z);
        sActiveBox[4] = GSvec(aabb->mMax.x, aabb->mMin.y, aabb->mMin.z);
        sActiveBox[5] = GSvec(aabb->mMax.x, aabb->mMin.y, aabb->mMax.z);
        sActiveBox[6] = GSvec(aabb->mMax.x, aabb->mMax.y, aabb->mMin.z);
        sActiveBox[7] = aabb->mMax;
    }
}

GSvec calcBoundingBoxCenter(const GSboundingBox *aabb) {
    GSvec center = (aabb->mMin + aabb->mMax) * 0.5f;

    if (aabb->mTransform) {
        aabb->mTransform->multVec(center, center);
    }

    return center;
}

// TODO Name; the size of the box along the axes of the world
GSvec fn_80220988(const GSboundingBox *aabb) {
    if (aabb->mTransform == NULL) {
        return aabb->mMax - aabb->mMin;
    }

    calcBoundingBoxCorners(aabb);
    aabb->mTransform->multVecSR(sActiveBox[0], sActiveBox[0]);
    GSvec min = sActiveBox[0];
    GSvec max = sActiveBox[0];

    for (s32 i = 1; i < 8; i++) {
        aabb->mTransform->multVecSR(sActiveBox[i], sActiveBox[i]);
        GSvec corner = sActiveBox[i];

        if (corner.x < min.x) {
            min.x = corner.x;
        }
        if (corner.x > max.x) {
            max.x = corner.x;
        }
        if (corner.y < min.y) {
            min.y = corner.y;
        }
        if (corner.y > max.y) {
            max.y = corner.y;
        }
        if (corner.z < min.z) {
            min.z = corner.z;
        }
        if (corner.z > max.z) {
            max.z = corner.z;
        }
    }

    return max - min;
}

// TODO Name; the corners of the box, valid until the next call
GSvec *fn_80220AF0(const GSboundingBox *aabb) {
    calcBoundingBoxCorners(aabb);
    return sActiveBox;
}

// TODO Name; whether the box can be seen: 0 if not, 1 if only a part of it, 2 if all of it
u32 fn_80220B18(GSboundingBox *aabb) {
    GSvec projected[8];
    calcBoundingBoxCorners(aabb);
    switch (GSrender::sInstance->fn_80232D24(projected, sActiveBox, 8)) {
        case 1:
        case 2:  return GSrender::sInstance->fn_80233220(GSrender::sInstance->getViewport(), projected, 8);
        case 0:  return 0;
        default: return 1;
    }
}

// TODO Name; whether a point is in the box
bool fn_80220B88(const GSboundingBox *aabb, const GSvec *point) {
    GSvec local = *point;
    if (aabb->mTransform) {
        GSmtx inverse = aabb->mTransform->inverse();
        inverse.multVec(local, local);
    }

    if (local.x < aabb->mMin.x) {
        return false;
    }
    if (local.y < aabb->mMin.y) {
        return false;
    }
    if (local.z < aabb->mMin.z) {
        return false;
    }
    if (local.x > aabb->mMax.x) {
        return false;
    }
    if (local.y > aabb->mMax.y) {
        return false;
    }
    if (local.z > aabb->mMax.z) {
        return false;
    }
    return true;
}

void expandBoundingBox(GSboundingBox *dst, const GSboundingBox *src) {
    calcBoundingBoxCorners(src);

    for (s32 i = 0; i < 8; i++) {
        GSvec corner;
        corner = sActiveBox[i];

        if (dst->mTransform) {
            GSmtx inv = dst->mTransform->inverse();
            inv.multVec(corner, corner);
        }

        if (corner.x < dst->mMin.x) {
            dst->mMin.x = corner.x;
        }

        if (corner.x > dst->mMax.x) {
            dst->mMax.x = corner.x;
        }

        if (corner.y < dst->mMin.y) {
            dst->mMin.y = corner.y;
        }

        if (corner.y > dst->mMax.y) {
            dst->mMax.y = corner.y;
        }

        if (corner.z < dst->mMin.z) {
            dst->mMin.z = corner.z;
        }

        if (corner.z > dst->mMax.z) {
            dst->mMax.z = corner.z;
        }
    }
}

} // namespace GSmath
