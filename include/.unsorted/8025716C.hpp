#pragma once

#include "gs/render/GSrenderModule.hpp"

#include <revolution/types.h>

class GStexture;

void fn_80259408(BOOL arg0);
void fn_80259930();
void fn_80259934();

// Name known from RTTI
// size: 0x1C
class GSmovieModule : public GSrenderModule {
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u32 _18;

public:
    GSmovieModule(u32 arg0);

    void set_10(u32 key) {
        _10 = key;
    }

    void set_14(u32 key) {
        _14 = key;
    }
};
// TODO Names; these load, start, look at and free the movie of an archive.
void fn_80259798(u32 fsysId, bool param2, bool inMemory, bool loop, GStexture *texture);
void fn_80259844(u32 fsysId);
void fn_802598A0(u32 fsysId);
bool fn_802598D8(u32 fsysId);
