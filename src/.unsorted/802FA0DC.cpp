#include ".unsorted/8025E348.hpp"
#include ".unsorted/802ED204.hpp"
#include "decomp.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <private/ios.h>
#include <private/ipc.h>
#include <private/nwc24/NWC24Schedule.h>
#include <private/os.h>
#include <revolution/ncd.h>
#include <revolution/os.h>
#include <revolution/os/OSCond.h>
#include <revolution/soex.h>
#include <revolution/wpad.h>

extern "C" {

void NHTTPi_memcpy(void *dest, const void *source, s32 size) {
    memcpy(dest, source, size);
}

s32 NHTTPi_strlen(const char *text) {
    return strlen(text);
}

int NHTTPi_strcmp(const char *arg0, const char *arg1) {
    return strcmp(arg0, arg1);
}

void NHTTPi_memclr(void *dest, s32 size) {
    memset(dest, 0, size);
}

// Returns the number of characters from the first difference on, 0 when the texts are the same.
s32 NHTTPi_strnicmp(const char *arg0, const char *arg1, s32 size) {
    while (size > 0) {
        int left = *arg0++;
        int right = *arg1++;

        if ((left == '\0' || right == '\0') && left == '\0' && right == '\0') {
            size = 0;
            break;
        }
        if ((right >= 'A') & (right <= 'Z')) {
            right += 'a' - 'A';
        }
        if ((left >= 'A') & (left <= 'Z')) {
            left += 'a' - 'A';
        }
        if (left != right) {
            break;
        }
        size--;
    }
    return size;
}

// Size of the text once NHTTPi_encodeUrlChar has encoded each character.
s32 NHTTPi_getUrlEncodedSize(const char *text) {
    s32 size = 0;
    for (char c = *text++; c != '\0'; c = *text++) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ') {
            size++;
        } else {
            size += 3;
        }
    }
    return size;
}

s32 NHTTPi_getUrlEncodedSize2(const char *text, s32 textSize) {
    s32 size = 0;
    char c = *text++;
    for (s32 i = 0; i < textSize; i++) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ') {
            size++;
        } else {
            size += 3;
        }
        c = *text++;
    }
    return size;
}

s32 NHTTPi_encodeUrlChar(char *dest, char c) {
    if (c == ' ') {
        dest[0] = '+';
        return 1;
    }
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
        dest[0] = c;
        return 1;
    }
    s32 high = (c >> 4) & 0xF;
    s32 low = c & 0xF;
    dest[0] = '%';
    dest[1] = high < 10 ? high + '0' : high + 'A' - 10;
    dest[2] = low < 10 ? low + '0' : low + 'A' - 10;
    return 3;
}

// Reads a hexadecimal number of at most 31 bits. -1 when it is not valid.
s32 NHTTPi_strToHex(const char *text, s32 size) {
    if (size > 8) {
        return -1;
    }
    if (size == 8 & *text > '7') {
        return -1;
    }
    s32 value = 0;
    BOOL hasDigit = FALSE;
    for (s32 i = 0; i < size; i++) {
        char c = toLower(text[i]);
        if (c >= '0' && c <= '9') {
            value = (value << 4) + c - '0';
            hasDigit = TRUE;
        } else if (c >= 'a' && c <= 'f') {
            value = (value << 4) + c - 'a' + 10;
            hasDigit = TRUE;
        } else if (hasDigit && (c == ' ' || c == '\0')) {
            break;
        } else if (hasDigit || c != ' ') {
            return -1;
        }
    }
    return value;
}

s32 NHTTPi_strToInt(const char *text, s32 size) {
    if (size > 10) {
        return -1;
    }
    s32 value = 0;
    BOOL hasDigit = FALSE;
    for (s32 i = 0; i < size; i++) {
        char c = text[i];
        if (hasDigit && (c == ' ' || c == '\0')) {
            break;
        }
        if (hasDigit || c != ' ') {
            if (c < '0' || c > '9') {
                return -1;
            }
            s32 previous = value;
            hasDigit = TRUE;
            value = value * 10 + c - '0';
            if (previous > value) {
                return -1;
            }
        }
    }
    return value;
}

// Writes the value in decimal, without a terminator, and returns the number of digits.
s32 NHTTPi_intToStr(char *dest, u32 value) {
    u32 divisors[] = {1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10};
    s32 i;
    BOOL hasDigit;
    s32 size;
    size = 0;
    hasDigit = FALSE;
    for (i = 0; i < ARRAY_LENGTH(divisors); i++) {
        if (value >= divisors[i]) {
            u32 digit = value / divisors[i];
            value %= divisors[i];
            dest[size++] = digit + '0';
            hasDigit = TRUE;
        } else if (hasDigit) {
            dest[size++] = '0';
        }
    }
    dest[size] = value + '0';
    return size + 1;
}

// Compares two tokens that end with a zero or a space. Case is ignored.
s32 NHTTPi_compareToken(const char *arg0, const char *arg1) {
    while (toLower(*arg0) == toLower(*arg1)) {
        if (*arg0 == '\0' || *arg0 == ' ') {
            return 0;
        }
        arg0++;
        arg1++;
    }
    return -1;
}

// Reads a decimal number and skips the other characters. -1 without a digit or with more than 9 of them.
s32 NHTTPi_strtonum(const char *text, u32 size) {
    char c;
    s32 value;
    s32 count;
    count = 0;
    value = 0;
    for (; size != 0; size--, text++) {
        c = *text;
        if (c != ' ' && (c >= '0') & (c <= '9')) {
            value = value * 10 + c - '0';
            count++;
            if (count > 9) {
                return -1;
            }
        }
    }
    return count != 0 ? value : -1;
}

// TODO: 0 when the pattern is in the text, -1 when it is not.
s32 fn_802FA7C8(const char *text, s32 size, const char *pattern, s32 patternSize) {
    if (size < patternSize) {
        return -1;
    }
    for (s32 i = 0; i < size - patternSize + 1; i++) {
        if (pattern[0] == text[i]) {
            const char *candidate = &text[i];
            s32 j;
            for (j = 1; j < patternSize; j++) {
                if (candidate[j] != pattern[j]) {
                    break;
                }
            }
            if (j == patternSize) {
                return 0;
            }
        }
    }
    return -1;
}

s32 NHTTPi_Base64Encode(char *dest, const char *source) {
    static char characters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    char *out = dest;
    s32 size = strlen(source);
    s32 i;

    for (i = 0; i < size; i += 3) {
        out[0] = characters[source[0] >> 2];
        out[1] = characters[((source[0] & 0x3) << 4) + (source[1] >> 4)];
        out[2] = characters[((source[1] & 0xF) << 2) + (source[2] >> 6)];
        out[3] = characters[source[2] & 0x3F];
        source += 3;
        out += 4;
    }
    if (i == size + 1) {
        out[-1] = '=';
    } else if (i == size + 2) {
        out[-2] = '=';
        out[-1] = '=';
    }
    *out = '\0';
    return strlen(dest);
}
}
