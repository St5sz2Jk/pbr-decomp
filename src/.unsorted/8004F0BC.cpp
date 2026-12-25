#include ".unsorted/8004E9F0.hpp"
#include ".unsorted/8021FB44.hpp"
#include "decomp.h"
#include "gs/GScache.hpp"

#include <string.h>

#include "common.hpp"

Unk8004F0BC::Unk8004F0BC() {
    memset(_100, 0, sizeof(_100));
    memset(_000, 0, sizeof(_000));
    _180 = 60.f;
}

// TODO Name: resets the table and registers its first texture.
void Unk8004F0BC::fn_8004F12C() {
    memset(_100, 0, sizeof(_100));
    memset(_000, 0, sizeof(_000));
    _180 = 60.f;
    fn_8004F190(0xC, 0x119C0C00);
}

// TODO Name: registers a texture; returns its number from 1, or 0 when the table is full.
u32 Unk8004F0BC::fn_8004F190(u32 fsysId, u32 fileId) {
    for (u32 i = 0; i < ARRAY_LENGTH(_100); i++) {
        if (_100[i]._0 == 0) {
            _100[i]._0 = fsysId;
            _100[i]._4 = fileId;
            return i + 1;
        }
    }
    return 0;
}

// TODO Name: shows a decal in the first free slot; returns the number of the slot from 1, or 0.
u32 Unk8004F0BC::fn_8004F1D8(u32 texture, const GSvec &position, const GSvec2 &size) {
    // The check lets 0 through and rejects the last two textures, 15 and 16.
    if (texture != 0 && texture >= ARRAY_LENGTH(_100) - 1) {
        return 0;
    }
    Unk_100 *entry = &_100[texture - 1];
    if (GScache::getCachedFile(entry->_0, entry->_4) == NULL) {
        return 0;
    }
    for (u32 i = 0; i < ARRAY_LENGTH(_000); i++) {
        if (!_000[i].fn_8004EE68()) {
            _000[i].fn_8004EE70(entry->_0, entry->_4, position, size, _180);
            return i + 1;
        }
    }
    return 0;
}

// TODO Name: per-frame update.
void Unk8004F0BC::fn_8004F2A4(f32 deltaTime) {
    for (u32 i = 0; i < ARRAY_LENGTH(_000); i++) {
        _000[i].fn_8004EFE4(deltaTime);
    }
}

// TODO Name: deletes every decal.
void Unk8004F0BC::fn_8004F300() {
    for (u32 i = 0; i < ARRAY_LENGTH(_000); i++) {
        if (_000[i].fn_8004EE68()) {
            _000[i].fn_8004EDB0();
        }
    }
}
