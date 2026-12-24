#include "gs/render/8023283C.hpp"

#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"

#include <cstring>
#include <revolution.h>

#include "common.hpp"

// The list that is being recorded
/* lbl_8063F6B8 */ static GSdisplayList *sRecording;

GSdisplayList::GSdisplayList() : mFlags(), _2(), mDisplayList(), mDisplayListSize(), mVertexFormat() {}

GSdisplayList::~GSdisplayList() {
    fn_802328AC();
}

void GSdisplayList::fn_802328AC() {
    if ((mFlags & (1 << 0))) {
        if (mDisplayList && (mFlags & (1 << 3))) {
            GSmem::free(mDisplayList);
        }
        mFlags &= ~(1 << 0);
    }
}

void GSdisplayList::call() {
    flush();
    GXCallDisplayList(mDisplayList, mDisplayListSize);
}

void GSdisplayList::flush() {
    if ((mFlags & (1 << 1))) {
        DCStoreRange(mDisplayList, mDisplayListSize);
        mFlags &= ~(1 << 1);
    }
}

// Uses a list that was loaded from a file, and sets the vertex format of its draw commands
void GSdisplayList::fn_80232988(GSvertexFormat *vertexFormat, void *data, u32 size, u16 count) {
    mDisplayListSize = OSRoundUp32B(size);
    mDisplayList = (void *)OSRoundUp32B(data);
    _2 = vertexFormat->fn_8023CCFC();
    mVertexFormat = vertexFormat;

    u8 *command = (u8 *)mDisplayList;
    for (u16 i = 0; i < count; i++) {
        *command &= ~7;
        GXVtxFmt format = vertexFormat->mVtxFmt;
        *command |= format;
        u16 *counter = (u16 *)(command + 1);
        u16 vertexCount = *counter++;
        command = (u8 *)counter + vertexCount * _2;
    }

    mFlags |= (1 << 0) | (1 << 1);
    if (count == 1) {
        mFlags |= (1 << 2);
    }
}

// Starts recording a list with room for `count` draw commands
void GSdisplayList::fn_80232BF0(GSvertexFormat *vertexFormat, u16 count, u32 vertexCount) {
    _2 = vertexFormat->fn_8023CCFC();
    mDisplayListSize = OSRoundUp32B(count * 32 + vertexCount * _2 + 64);
    mDisplayList = GSmem::allocAligned(mDisplayListSize, 32);
    memset(mDisplayList, 0, mDisplayListSize);
    DCFlushRange(mDisplayList, mDisplayListSize);
    mVertexFormat = vertexFormat;

    GXBeginDisplayList(mDisplayList, mDisplayListSize);
    GXResetWriteGatherPipe();
    mFlags |= (1 << 0) | (1 << 3);
    sRecording = this;
    GSrender::sInstance->set_16fb(1);
}

void GSdisplayList::fn_80232CB8() {
    mDisplayListSize = GXEndDisplayList();
    GSmem::realloc(mDisplayList, mDisplayListSize);
    sRecording = NULL;
    GSrender::sInstance->set_16fb(0);
}
