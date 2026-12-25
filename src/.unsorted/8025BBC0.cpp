#include ".unsorted/8025B6E8.hpp"

#include <cstdio>

// Percentages, in descending order.
/* 0x803FD928 */ static const u8 lbl_803FD928[101] = {
    100, 99, 99, 99, 99, 99, 99, 99, 98, 98, 98, 98, 97, 97, 97, 96, 96, 95, 95, 94, 94, 93, 92, 92, 91, 90,
    89,  88, 87, 86, 85, 84, 82, 81, 80, 78, 77, 75, 73, 72, 70, 68, 67, 65, 63, 61, 59, 57, 55, 53, 51, 49,
    47,  45, 43, 41, 39, 37, 35, 34, 32, 30, 28, 27, 25, 23, 22, 21, 19, 18, 17, 15, 14, 13, 12, 11, 10, 9,
    9,   8,  7,  6,  6,  5,  5,  4,  4,  3,  3,  3,  2,  2,  2,  2,  2,  1,  1,  1,  1,  1,  0,
};

// TODO Name; inverse of lbl_803FD928
u8 fn_8025BBC0(s32 arg0) {
    u8 i;
    for (i = 0; i <= 100; i++) {
        if (arg0 >= lbl_803FD928[i]) {
            return i;
        }
    }
    return 100;
}

// TODO Name; writes the "win" part of the matchmaking filter, wider by 10 per unit of arg2
s32 fn_8025BBFC(char *dst, s32 arg1, s32 arg2) {
    s32 low;
    s32 high;

    if (arg1 < 0) {
        arg1 = 0;
    }
    if (arg1 > 100) {
        arg1 = 100;
    }

    s32 center = lbl_803FD928[arg1];
    if (center <= 15) {
        low = 0;
        high = 30;
    } else if (center <= 85) {
        low = center - 15;
        high = center + 15;
    } else {
        low = 70;
        high = 100;
    }

    low -= arg2 * 10;
    high += arg2 * 10;
    if (low < 0) {
        low = 0;
    }
    if (high > 100) {
        high = 100;
    }

    s32 min = fn_8025BBC0(high);
    s32 max = fn_8025BBC0(low);
    sprintf(dst, "win >= %d and win <= %d", min, max);
    return 0;
}
