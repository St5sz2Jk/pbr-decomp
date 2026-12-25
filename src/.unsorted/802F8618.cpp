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

enum {
    UNK802F8AF8_SHIFT = 9, // the data of a block of the header is 1 << 9 bytes
};

static inline Unk802F8AF8 *findHeaderBlock(const NHTTPResponse *response, s32 position, s32 *offset) {
    if (position < (s32)sizeof(response->mHeader)) {
        *offset = position;
        return NULL;
    }
    position -= sizeof(response->mHeader);
    Unk802F8AF8 *block = response->mHeaderBlocks;
    for (s32 count = position >> UNK802F8AF8_SHIFT; count != 0; count--) {
        block = block->mNext;
    }
    *offset = position & (sizeof(block->mData) - 1);
    return block;
}

// Reads one character. *block is NULL while the position is in mHeader.
static inline char readHeaderCharacter(const NHTTPResponse *response, Unk802F8AF8 **block, s32 *offset) {
    if (*block == NULL) {
        if (*offset < (s32)sizeof(response->mHeader)) {
            s32 c = response->mHeader[(*offset)++];
            return c;
        }
        *block = response->mHeaderBlocks;
        *offset = 0;
    } else if (*offset == (s32)sizeof((*block)->mData)) {
        *offset = 0;
        *block = (*block)->mNext;
    }
    return (*block)->mData[(*offset)++];
}

// Position of the line after start, 0 when the header ends there, -1 without a line end.
// *colon receives the position of the first colon of the line, or -1.
s32 NHTTPi_findNextLineHdrRecvBuf(const NHTTPResponse *response, s32 start, s32 end, s32 *colon, s32 *lineEndSize) {
    if (colon != NULL) {
        *colon = -1;
    }
    if (start < end) {
        Unk802F8AF8 *block;
        s32 offset;
        s32 result = -1;
        BOOL isAfterReturn = FALSE;
        block = findHeaderBlock(response, start, &offset);
        for (; start < end; start++) {
            char c = readHeaderCharacter(response, &block, &offset);
            if (c == ':' && colon != NULL && *colon < 0) {
                *colon = start;
            }
            if (isAfterReturn) {
                if (c == '\n') {
                    result = start == end - 1 ? 0 : start + 1;
                    if (lineEndSize != NULL) {
                        *lineEndSize = 2;
                    }
                }
                return result;
            }
            if (c == '\r') {
                isAfterReturn = TRUE;
                result = start == end - 1 ? 0 : start + 1;
                if (lineEndSize != NULL) {
                    *lineEndSize = 1;
                }
            }
            if (c == '\n') {
                result = start == end - 1 ? 0 : start + 1;
                if (lineEndSize != NULL) {
                    *lineEndSize = 1;
                }
                return result;
            }
        }
    }
    return -1;
}

s32 NHTTPi_skipSpaceHdrRecvBuf(const NHTTPResponse *response, s32 start, s32 end) {
    s32 offset;
    if (start < end) {
        Unk802F8AF8 *block = findHeaderBlock(response, start, &offset);
        for (; start < end; start++) {
            if (readHeaderCharacter(response, &block, &offset) != ' ') {
                return start;
            }
        }
    }
    return -1;
}

// TODO: compares a part of the header with a text that ends with a zero, a space or the terminator. Case is ignored.
// Returns 0 when they are the same and -1 otherwise.
s32 fn_802F8908(const NHTTPResponse *response, s32 start, s32 end, const char *text, char terminator) {
    Unk802F8AF8 *block;
    s32 offset;
    char c;
    if (start < end) {
        block = findHeaderBlock(response, start, &offset);
        c = readHeaderCharacter(response, &block, &offset);
        while (toLower(c) == toLower(*text)) {
            if (*text == '\0' || *text == ' ' || *text == terminator || start == end - 1) {
                return 0;
            }
            c = readHeaderCharacter(response, &block, &offset);
            start++;
            text++;
        }
    }
    return -1;
}

// Copies a part of the header, which mHeader and the chain of blocks hold.
BOOL NHTTPi_loadFromHdrRecvBuf(const NHTTPResponse *response, char *dest, s32 position, s32 size) {
    s32 copySize;
    Unk802F8AF8 *block;
    if (position + size <= response->mHeaderSize) {
        if (size != 0) {
            if (position < (s32)sizeof(response->mHeader)) {
                copySize = size;
                if (copySize > (s32)sizeof(response->mHeader) - position) {
                    copySize = (s32)sizeof(response->mHeader) - position;
                }
                NHTTPi_memcpy(dest, &response->mHeader[position], copySize);
                position += copySize;
                size -= copySize;
                dest += copySize;
            }
            if (size != 0) {
                block = response->mHeaderBlocks;
                position -= sizeof(response->mHeader);
                s32 count = position >> UNK802F8AF8_SHIFT;
                position &= sizeof(block->mData) - 1;
                for (; count != 0; count--) {
                    block = block->mNext;
                }
                while (size != 0) {
                    copySize = size;
                    if (copySize > (s32)sizeof(block->mData) - position) {
                        copySize = (s32)sizeof(block->mData) - position;
                    }
                    NHTTPi_memcpy(dest, &block->mData[position], copySize);
                    position += copySize;
                    block = block->mNext;
                    position &= sizeof(block->mData) - 1;
                    size -= copySize;
                    dest += copySize;
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

BOOL NHTTPi_isRecvBufFull(NHTTPResponse *response, u32 position) {
    return position >= response->mBufferSize;
}

s32 NHTTPi_RecvBuf(NHTTPRequest *request, s32 socket, s32 position, s32 flags) {
    return fn_802F9D24(request,
                       socket,
                       request->mResponse->mBuffer + position,
                       request->mResponse->mBufferSize - position,
                       flags);
}

s32 NHTTPi_RecvBufN(NHTTPRequest *request, s32 socket, u32 position, s32 size, s32 flags) {
    if (request->mResponse->mBufferSize <= position) {
        return UNK802F9978_1003;
    }
    s32 available = request->mResponse->mBufferSize - position;
    return fn_802F9D24(request,
                       socket,
                       request->mResponse->mBuffer + position,
                       size > available ? available : size,
                       flags);
}
}
