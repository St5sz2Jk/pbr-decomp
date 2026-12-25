#include <private/cx.h>
#include <revolution/cx.h>

#define CX_LZ_WINDOW_SIZE 4096
#define CX_LZ_BYTE_VALUES 256
#define CX_LZ_MIN_LENGTH 3
#define CX_LZ_MAX_LENGTH 18
#define CX_LZ_MIN_DISTANCE 2

// The last bytes of the source that CXCompressLZ has read, which it can refer to. The positions of each byte value form
// a list, from the oldest to the newest.
// size: 0x10
typedef struct {
    /* 0x00 */ u16 start; // position of the oldest byte
    /* 0x02 */ u16 length;
    /* 0x04 */ s16 *next;  // for each position, the next one with the same byte value, or -1
    /* 0x08 */ s16 *first; // for each byte value, its oldest position, or -1
    /* 0x0C */ s16 *last;  // for each byte value, its newest position, or -1
} CXLZWindow;

static u8 SearchLZ(const CXLZWindow* window, const u8* src, u32 remaining, u16* distance);
static void SlideByte(CXLZWindow* window, const u8* src);

// The code of this function is only inline in the game.
static inline void initWindow(CXLZWindow *window, void *work) {
    u16 i;

    window->next = (s16 *)work;
    window->first = (s16 *)work + CX_LZ_WINDOW_SIZE;
    window->last = (s16 *)work + CX_LZ_WINDOW_SIZE + CX_LZ_BYTE_VALUES;

    for (i = 0; i < CX_LZ_BYTE_VALUES; i++) {
        window->first[i] = -1;
        window->last[i] = -1;
    }

    window->start = 0;
    window->length = 0;
}

// Returns the size of the compressed data, without the zeros that align its end, or 0 if it would not be smaller than
// the source.
u32 CXCompressLZ(const u8 *srcp, u32 size, void *dstp, void *work) {
    CXLZWindow window;
    u16 distance;
    u8 length;
    u32 written;
    u8 flags;
    u8 *flagsDst;
    u8 i;
    u32 sourceSize;
    u8 *dst = (u8 *)dstp;
    const u8 *slide;
    u32 j;

    if (size < 0x1000000) {
        *(u32 *)dst = CXiConvertEndian32_(size << 8 | CX_COMPRESSION_TYPE_LZ);
        dst += sizeof(u32);
        written = sizeof(u32);
    } else {
        // The size does not fit in the first word and follows it.
        *(u32 *)dst = CXiConvertEndian32_(CX_COMPRESSION_TYPE_LZ);
        dst += sizeof(u32);
        *(u32 *)dst = CXiConvertEndian32_(size);
        dst += sizeof(u32);
        written = 2 * sizeof(u32);
    }

    sourceSize = size;
    initWindow(&window, work);

    while (size != 0) {
        flags = 0;
        flagsDst = dst++;
        written++;

        for (i = 0; i < 8; i++) {
            flags <<= 1;
            if (size == 0) {
                continue;
            }

            length = SearchLZ(&window, srcp, size, &distance);
            if (length != 0) {
                flags |= 1;
                if (written + 2 >= sourceSize) {
                    return 0;
                }

                *dst++ = (length - CX_LZ_MIN_LENGTH) << 4 | (distance - 1) >> 8;
                *dst++ = distance - 1;
                written += 2;

                slide = srcp;
                for (j = 0; j < length; j++) {
                    SlideByte(&window, slide++);
                }
                srcp += length;
                size -= length;
            } else {
                if (written + 1 >= sourceSize) {
                    return 0;
                }

                SlideByte(&window, srcp);
                *dst++ = *srcp++;
                size--;
                written++;
            }
        }
        *flagsDst = flags;
    }

    for (i = 0; ((written + i) & 3) != 0; i++) {
        *dst++ = 0;
    }
    return written;
}

// Looks for the longest copy in the window of the bytes at src, from the oldest to the newest. Returns its length, and
// how far it is before src in distance, or returns 0 if there is none of at least CX_LZ_MIN_LENGTH bytes.
u8 SearchLZ(const CXLZWindow *window, const u8 *src, u32 remaining, u16 *distance) {
    s32 matchDistance;
    const u8 *match;
    const u8 *srcEnd;
    const u8 *matchEnd;
    const s16 *const next = window->next;
    u16 longestDistance;
    u8 length;
    u16 start = window->start;
    u8 longest = CX_LZ_MIN_LENGTH - 1;
    s32 position;
    u16 windowLength = window->length;

    if (remaining < CX_LZ_MIN_LENGTH) {
        return 0;
    }

    position = window->first[*src];
    while (position != -1) {
        if (position < start) {
            match = src - start + position;
        } else {
            match = src - windowLength - start + position;
        }

        if (match[1] != src[1] || match[2] != src[2]) {
            position = next[position];
            continue;
        }

        matchDistance = src - match;
        if (matchDistance < CX_LZ_MIN_DISTANCE) {
            break;
        }

        matchEnd = match + CX_LZ_MIN_LENGTH;
        srcEnd = src + CX_LZ_MIN_LENGTH;
        length = CX_LZ_MIN_LENGTH;
        while ((u32)(srcEnd - src) < remaining && *srcEnd == *matchEnd) {
            length++;
            srcEnd++;
            matchEnd++;
            if (length == CX_LZ_MAX_LENGTH) {
                break;
            }
        }

        if (length > longest) {
            longest = length;
            longestDistance = matchDistance;
            if (length == CX_LZ_MAX_LENGTH) {
                break;
            }
        }
        position = next[position];
    }

    if (longest < CX_LZ_MIN_LENGTH) {
        return 0;
    }
    *distance = longestDistance;
    return longest;
}

// Adds the byte at src to the window. If the window is full, the byte takes the position of the oldest one.
void SlideByte(CXLZWindow *window, const u8 *src) {
    u16 length;
    u16 start;
    const u8 value = *src;
    u16 position;
    s16 *first = window->first;
    s16 *next = window->next;
    s16 *last = window->last;

    start = window->start;
    length = window->length;

    if (length == CX_LZ_WINDOW_SIZE) {
        u8 oldest = src[-CX_LZ_WINDOW_SIZE];
        if ((first[oldest] = next[first[oldest]]) == -1) {
            last[oldest] = -1;
        }
        position = start;
    } else {
        position = length;
    }

    if (last[value] == -1) {
        first[value] = position;
    } else {
        next[last[value]] = position;
    }
    last[value] = position;
    next[position] = -1;

    if (length == CX_LZ_WINDOW_SIZE) {
        window->start = (start + 1) % CX_LZ_WINDOW_SIZE;
    } else {
        window->length++;
    }
}
