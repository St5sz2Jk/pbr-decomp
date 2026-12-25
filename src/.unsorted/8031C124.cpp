#include ".unsorted/8031C124.hpp"

#include <cstring>

extern "C" {

const char *lbl_8063DFE8 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.-";

// TODO Encodes data in base64 with the alphabet of lbl_8063DFE8 and '*' as padding; returns the length.
s32 fn_8031C124(const u8 *src, u32 srcSize, char *dst, u32 dstSize) {
    u8 block[3];
    int length;
    u32 count;
    const u8 *in;
    const u8 *end;
    char *out;
    u32 size = srcSize / 3 * 4 + (srcSize % 3 != 0 ? 4 : 0);

    if (dst == NULL) {
        return size;
    }
    if (dstSize < size) {
        return -1;
    }

    in = src;
    out = dst;
    end = src + srcSize;
    while (in != end) {
        int left = end - in;
        count = left * 8u / 6 + (left * 8u % 6 != 0 ? 1 : 0);
        length = left < 3 ? left : 3;
        memset(block, 0, sizeof(block));
        memcpy(block, in, length);
        out[0] = lbl_8063DFE8[block[0] >> 2];
        if (count >= 2) {
            out[1] = lbl_8063DFE8[(block[0] & 0x3) << 4 | block[1] >> 4];
        } else {
            out[1] = '*';
        }
        if (count >= 3) {
            out[2] = lbl_8063DFE8[(block[1] & 0xF) << 2 | block[2] >> 6];
        } else {
            out[2] = '*';
        }
        if (count >= 4) {
            out[3] = lbl_8063DFE8[block[2] & 0x3F];
        } else {
            out[3] = '*';
        }
        in += length;
        out += 4;
    }
    return out - dst;
}

// TODO Decodes the text of fn_8031C124; returns the length, which is all it does when dst is NULL.
s32 fn_8031C2B4(const char *src, u32 srcSize, void *dst, u32 dstSize) {
    char *start = static_cast<char *>(dst);
    int written;
    int size;
    int i;
    int j;
    char *out;
    char values[4];

    if (srcSize % 4 != 0) {
        return -1;
    }
    size = 0;
    for (i = 0; i < static_cast<int>(srcSize); i++) {
        if (src[i] != '*') {
            size += 6;
        }
    }
    size /= 8;
    if (start == NULL) {
        return size;
    }
    if (dstSize < size) {
        return -1;
    }
    if (srcSize == 0) {
        *start = 0;
        return 0;
    }

    out = start;
    while (true) {
        for (j = 0; j < 4; j++) {
            if (src[j] >= 'A' && src[j] <= 'Z') {
                values[j] = src[j] - 'A';
            } else if (src[j] >= 'a' && src[j] <= 'z') {
                values[j] = src[j] - 'a' + 26;
            } else if (src[j] >= '0' && src[j] <= '9') {
                values[j] = src[j] - '0' + 52;
            } else if (src[j] == '.') {
                values[j] = 62;
            } else if (src[j] == '-') {
                values[j] = 63;
            } else {
                values[j] = 0;
            }
        }
        src += 4;
        out[0] = values[0] << 2 | values[1] >> 4;
        written = out + 1 - start;
        if (written >= size) {
            break;
        }
        out[1] = values[1] << 4 | values[2] >> 2;
        written = out + 2 - start;
        if (written >= size) {
            break;
        }
        out[2] = values[2] << 6 | values[3];
        out += 3;
        written = out - start;
        if (written >= size) {
            break;
        }
    }
    return written;
}

} // extern "C"
