#include ".unsorted/8004E9F0.hpp"

#include ".unsorted/801E0810.hpp"
#include "decomp.h"

Unk8004E9F0::Unk8004E9F0() {
    _00 = NULL;
    _04.r = 0.f;
    _04.g = 0.f;
    _04.b = 0.f;
    _04.a = 0.f;
}

Unk8004E9F0::~Unk8004E9F0() {
    fn_8004EA94();
}

// TODO Name: gives the entry back.
void Unk8004E9F0::fn_8004EA94() {
    if (_00 != NULL) {
        fn_801E0904(_00);
        _00 = NULL;
    }
}

// TODO Name: converts a color to floats.
void Unk8004E9F0::fn_8004EAD8(const GXColor *in, GScolor<f32> *out) {
    out->r = in->r;
    out->g = in->g;
    out->b = in->b;
    out->a = in->a;
}

// TODO Name: converts a color back to bytes.
void Unk8004E9F0::fn_8004EB44(const GScolor<f32> *in, GXColor *out) {
    out->r = in->r;
    out->g = in->g;
    out->b = in->b;
    out->a = in->a;
}

// TODO Name: sets the color.
void Unk8004E9F0::fn_8004EBA0(GXColor *color) {
    fn_8004EAD8(color, &_04);
    if (_00 == NULL) {
        _00 = fn_801E0810(color, NULL, 0, false);
    } else {
        fn_801E09DC(_00, color);
    }
}

// TODO Name: moves the color from the one of the entry to another.
void Unk8004E9F0::fn_8004EC0C(GXColor *color, u32 easing, f32 duration) {
    GXColor current;
    if (_00 == NULL) {
        current.r = 0;
        current.g = 0;
        current.b = 0;
        current.a = 0;
        _00 = fn_801E0810(&current, NULL, 0, false);
    }
    fn_801E0978(_00, &current);
    GScolor<f32> to;
    fn_8004EAD8(color, &to);
    fn_8004EAD8(&current, &_04);
    _14.fn_8005033C(_04, to, &_04, easing, duration);
}

// TODO Name: stops the animation.
void Unk8004E9F0::fn_8004ECD8() {
    _14.fn_80050388();
}

// TODO Name: per-frame update.
void Unk8004E9F0::fn_8004ECE0(f32 deltaTime) {
    if (_00 != NULL && _14.fn_80050394(deltaTime)) {
        GXColor color;
        fn_8004EB44(&_04, &color);
        fn_801E09DC(_00, &color);
    }
}
