#include ".unsorted/80211564.hpp"

#include "gs/GSmath.hpp"

#include "common.hpp"

f32 fn_80211564(Unk80211564Curve *curve, f32 time) {
    f32 *values;
    f32 *lengths;
    u8 type = curve->mFlags & 3;
    if (type == 0) {
        return 1.0f;
    }
    u8 parts = curve->mCount - 1;
    if (parts < 1) {
        return 1.0f;
    }

    values = (f32 *)(curve + 1);
    if (time <= 0.0f) {
        return values[0];
    }
    if (time >= 1.0f) {
        return values[parts];
    }

    curve->mTime = time;
    if (parts == 1) {
        switch (type) {
            case 1:
            case 3: curve->mValue = values[0] + values[4] * time; break;
            case 2: curve->mValue = values[1]; break;
        }
        return curve->mValue;
    }

    u8 i = 0;
    lengths = values + (parts + 1);
    while (*lengths < time) {
        time -= *lengths;
        i++;
        lengths++;
        if (i >= parts) {
            return 1.0f;
        }
    }

    f32 *data = lengths + parts;
    values += i;
    time *= *data;
    data += parts;
    switch (type) {
        case 3: {
            f32 t2 = time * time;
            f32 t3 = t2 * time;
            f32 tangent1 = t3 - t2;
            f32 weight1 = (t2 + t2 - t3) - tangent1;
            f32 weight0 = 1.0f - weight1;
            f32 tangent0 = time + (tangent1 - t2);
            f32 min = (curve->mFlags & 4) ? -1.0f : 0.0f;
            f32 value = weight0 * values[0];
            value += weight1 * values[1];
            value += *lengths * (tangent0 * data[0] + tangent1 * data[parts]);
            if (value < min) {
                value = min;
            } else if (value > 1.0f) {
                value = 1.0f;
            }
            curve->mValue = value;
            break;
        }
        case 1: curve->mValue = values[0] + data[0] * time; break;
        case 2: curve->mValue = values[1]; break;
    }
    return curve->mValue;
}

// TODO Name
static inline void copyColor(GScolor<u8> *color, const GScolor<u8> &from) {
    color->r = from.r;
    color->g = from.g;
    color->b = from.b;
}

void fn_80211760(GScolor<u8> *color, Unk80211760Curve *curve, f32 time) {
    u8 count = curve->mCount;
    u8 i;
    if (count < 2) {
        return;
    }

    GScolor<u8> *colors = (GScolor<u8> *)(curve + 1);
    if (time <= 0.0f) {
        copyColor(color, colors[0]);
        return;
    }
    if (time >= 1.0f) {
        colors += count - 1;
        copyColor(color, *colors);
        return;
    }
    f32 difference = curve->mTime - time;
    if ((difference > 0.0f ? difference : -difference) <= EPSILON) {
        copyColor(color, curve->mValue);
        return;
    }

    curve->mTime = time;
    if (count == 2) {
        f32 r0 = u8tof32(colors[0].r);
        f32 g0 = u8tof32(colors[0].g);
        f32 b0 = u8tof32(colors[0].b);
        f32 r1 = u8tof32(colors[1].r);
        f32 g1 = u8tof32(colors[1].g);
        f32 b1 = u8tof32(colors[1].b);
        curve->mValue.r = f32tou8(r0 + time * (r1 - r0));
        curve->mValue.g = f32tou8(g0 + time * (g1 - g0));
        curve->mValue.b = f32tou8(b0 + time * (b1 - b0));
        copyColor(color, curve->mValue);
        return;
    }

    i = curve->mIndex;
    f32 *times = (f32 *)(colors + count);
    f32 *factors = times + count;
    if (time < times[i]) {
        i = 0;
        curve->mIndex = i;
    }
    while (times[i + 1] < time) {
        i++;
        curve->mIndex = i;
        if (i >= count) {
            return;
        }
    }
    time = (time - times[i]) * factors[i];
    colors += i;
    f32 r0 = u8tof32(colors[0].r);
    f32 g0 = u8tof32(colors[0].g);
    f32 b0 = u8tof32(colors[0].b);
    f32 r1 = u8tof32(colors[1].r);
    f32 g1 = u8tof32(colors[1].g);
    f32 b1 = u8tof32(colors[1].b);
    curve->mValue.r = f32tou8(r0 + time * (r1 - r0));
    curve->mValue.g = f32tou8(g0 + time * (g1 - g0));
    curve->mValue.b = f32tou8(b0 + time * (b1 - b0));
    copyColor(color, curve->mValue);
}
