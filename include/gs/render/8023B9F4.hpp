#pragma once

#include "gs/GSrender.hpp"

#include <revolution.h>

// TODO Name. The vertex arrays of one user of a shared vertex format
// size: 0x148
class _UnkClass8023C09C {
private:
    /* 0x000 */ GSvertexFormat *mFormat;
    /* 0x004 */ GSvtxAttrArray mArrays[GX_VA_MAX_ATTR + 1];

public:
    _UnkClass8023C09C(GSvertexFormat *format);
    ~_UnkClass8023C09C();

    // TODO Sets the array of a vertex attribute
    void fn_8023C290(GXAttr attr, void *data);
    void fn_8023C2E8();
};

bool fn_8023CAA8(GSvertexFormat *vtxFmt, GXAttr attr);
// TODO Name: sets the format that is shared by the immediate draws, and returns it
GSvertexFormat *fn_8023CF30(GXCompCnt posCount,
                            GXCompType posType,
                            bool hasNormal,
                            GXCompCnt normalCount,
                            s32 colorCount,
                            GXCompType colorType,
                            s32 texCoordCount,
                            GXCompCnt texCoordCompCount,
                            GXCompType texCoordType);
