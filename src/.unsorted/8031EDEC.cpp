#include ".unsorted/802ED204.hpp"
#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <revolution/os.h>

extern "C" {

u64 lbl_8060FBF0[3];

// TODO Writes a key and its value between separators; returns the length of the text.
s32 fn_8031EDEC(const char *key, const char *value, char *text, char separator) {
    snprintf(text, 0x1000, "%c%s%c%s", separator, key, separator, value);
    return strlen(text);
}

// TODO fn_8031EDEC at the end of the text; the first strlen has no use.
s32 fn_8031EE44(const char *key, const char *value, char *text, char separator) {
    char *end = strchr(text, '\0');

    snprintf(end, 0x1000, "%c%s%c%s", separator, key, separator, value);
    strlen(end);
    return strlen(text);
}

// TODO Copies the value of a key of the text of fn_8031EDEC; returns its length, or -1 without the key.
s32 fn_8031EED4(const char *key, char *value, const char *text, char separator) {
    const char *begin;
    const char *end;
    s32 length;

    if (value == NULL) {
        return -1;
    }
    begin = strchr(text, separator);
    if (begin == NULL) {
        return -1;
    }
    while (true) {
        if (strncmp(begin + 1, key, strlen(key)) == 0 && separator == begin[strlen(key) + 1]) {
            break;
        }
        begin = strchr(begin + 1, separator);
        if (begin == NULL) {
            return -1;
        }
        begin = strchr(begin + 1, separator);
        if (begin == NULL) {
            return -1;
        }
    }
    begin = strchr(begin + 1, separator);
    if (begin == NULL) {
        return -1;
    }
    end = strchr(begin + 1, separator);
    if (end != NULL) {
        length = end - (begin + 1);
    } else {
        length = strlen(begin + 1);
    }
    strncpy(value, begin + 1, length);
    value[length] = '\0';
    return length;
}

// TODO Returns a random number below max, or any number when max is 0; the first call makes the seed.
u32 fn_8031F02C(u32 max) {
    if (lbl_8060FBF0[0] == 0 && lbl_8060FBF0[1] == 0 && lbl_8060FBF0[2] == 0) {
        u64 seed;
        u64 time;

        NETGetWirelessMacAddress(&seed);
        time = OSGetTime();
        seed = (seed >> 24 & 0xFFFFFF) | time << 24;
        lbl_8060FBF0[0] = seed;
        lbl_8060FBF0[1] = 0x5D588B656C078965;
        lbl_8060FBF0[2] = 0x269EC3;
    }
    lbl_8060FBF0[0] = lbl_8060FBF0[1] * lbl_8060FBF0[0] + lbl_8060FBF0[2];
    if (max == 0) {
        return lbl_8060FBF0[0] >> 32;
    }
    return (lbl_8060FBF0[0] >> 32) * max >> 32;
}

// TODO Returns the length of a text of u16.
s32 fn_8031F174(const u16 *text) {
    s32 length = 0;

    while (*text != 0) {
        text++;
        length++;
    }
    return length;
}

// TODO Returns the status of a friend; in status 6, reads the keys SCM and SCN of the first text.
u8 fn_8031F198(const Unk803331D0 *friendData, u8 *scm, u8 *scn, char *text) {
    Unk8033D5AC status;
    char value[8];

    if (fn_803203F0(friendData, &status)) {
        if (status._004 == 6) {
            if (scm != NULL) {
                if (fn_8031EED4("SCM", value, status._008, '/') > 0) {
                    *scm = strtoul(value, NULL, 10);
                } else {
                    *scm = 0;
                }
            }
            if (scn != NULL) {
                if (fn_8031EED4("SCN", value, status._008, '/') > 0) {
                    *scn = strtoul(value, NULL, 10);
                } else {
                    *scn = 0;
                }
            }
        } else {
            if (scm != NULL) {
                *scm = 0;
            }
            if (scn != NULL) {
                *scn = 0;
            }
        }
        if (text != NULL) {
            strcpy(text, status._108);
        }
        return status._004;
    }

    if (scm != NULL) {
        *scm = 0;
    }
    if (scn != NULL) {
        *scn = 0;
    }
    return 0;
}

} // extern "C"
