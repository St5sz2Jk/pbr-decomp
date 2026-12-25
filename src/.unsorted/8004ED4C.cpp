#include ".unsorted/8004E9F0.hpp"
#include ".unsorted/8021FB44.hpp"
#include "decomp.h"
#include "gs/GScache.hpp"
#include "gs/render/GSrenderTarget.hpp"

static inline void registerDecal(Decal *decal) {
    decal->_8 = decal->_unkVirtual_1();
    if (decal->_8) {
        GSrenderTarget::_unkFunc_1(decal->_4);
    }
}

static inline void unregisterDecal(Decal *decal) {
    if (decal->_8) {
        GSrenderTarget::_unkFunc_2(decal->_4);
        decal->_unkVirtual_2();
        decal->_8 = false;
    }
}

Unk8004ED4C::Unk8004ED4C() {
    _4 = NULL;
    _0 = false;
}

Unk8004ED4C::~Unk8004ED4C() {
    fn_8004EDB0();
}

// TODO Name: deletes the decal.
void Unk8004ED4C::fn_8004EDB0() {
    if (_4 != NULL) {
        unregisterDecal(_4);
        delete _4;
        _4 = NULL;
    }
    _0 = false;
}

// TODO Name: whether the slot is in use.
bool Unk8004ED4C::fn_8004EE68() {
    return _0;
}

// TODO Name: creates the decal, facing up, with a texture of the cache.
bool Unk8004ED4C::fn_8004EE70(u32 fsysId, u32 fileId, const GSvec &position, const GSvec2 &size, f32 duration) {
    GStexture *texture = (GStexture *)GScache::getCachedFile(fsysId, fileId);
    if (texture == NULL) {
        return false;
    }
    fn_8004EDB0();
    _4 = new Decal(texture);
    if (_4 == NULL) {
        return false;
    }
    _4->_14 = position;
    _4->fn_80220504(GSvec(0.f, 1.f, 0.f));
    _4->_44 = 0.f;
    _4->_48 = size;
    _4->_74 = duration;
    registerDecal(_4);
    _0 = true;
    return true;
}

// TODO Name: per-frame update, deletes the decal once its time is over.
void Unk8004ED4C::fn_8004EFE4(f32) {
    if (fn_8004EE68() && _4->_70 <= 0.f) {
        _0 = false;
        if (_4 != NULL) {
            unregisterDecal(_4);
            delete _4;
            _4 = NULL;
        }
    }
}
