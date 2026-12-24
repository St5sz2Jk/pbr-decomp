#pragma once

#include ".unsorted/8021D0E0.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

class GSobject;

// Name known from RTTI.
// Breaks a model into the faces of its volumes, which fly away.
// size: 0x70
class ModelBreak : public GSeffect {
public:
    // TODO Name; a face of a volume
    // size: 0x3C
    struct Piece {
        /* 0x00 */ GSvec mNormal;
        /* 0x0C */ GSvec *mVertices;
        /* 0x10 */ u16 mVertexCount;
        /* 0x14 */ GSvec mCenter;
        /* 0x20 */ GSvec mVelocity;
        /* 0x2C */ GSvec mSpin;
        /* 0x38 */ f32 mStartTime;

        Piece();
    };

    // TODO Names
    /* 0x10 */ GSobject *_10;
    /* 0x14 */ Piece *_14;
    /* 0x18 */ GSvec *_18; // the vertices of all pieces
    /* 0x1C */ u16 _1c;    // piece count
    /* 0x1E */ bool _1e;   // whether the pieces bounce off the ground
    /* 0x1F */ bool _1f;   // whether the pieces fade out
    /* 0x20 */ bool _20;   // whether the pieces start one after the other, along _4c
    /* 0x21 */ bool _21;   // whether the speeds are relative to the size of the object
    /* 0x24 */ f32 _24;    // scale of the speeds
    /* 0x28 */ GScolor<u8> _28;
    /* 0x2C */ GSvec _2c; // range of the random velocity
    /* 0x38 */ GSvec _38; // range of the random spin
    /* 0x44 */ f32 _44;   // height of the ground
    /* 0x48 */ f32 _48;   // speed along the normal of a piece
    /* 0x4C */ GSvec _4c; // velocity that the pieces are drawn to
    /* 0x58 */ f32 _58;   // how much _4c pulls
    /* 0x5C */ GSvec _5c; // acceleration
    /* 0x68 */ f32 _68;   // time
                          // Duration
    /* 0x6C */ f32 _6c;

    ModelBreak(GSobject *object);

    // TODO Names
    /* 0x08 */ virtual bool _unkVirtual_1();
    /* 0x10 */ virtual bool _unkVirtual_3(f32 deltaTime);
    /* 0x14 */ virtual void _unkVirtual_4(GScamera *camera);
    /* 0x18 */ virtual ~ModelBreak();

    void set_28(const GScolor<u8> &value) {
        _28 = value;
    }

    void set_2c(const GSvec &value) {
        _2c = value;
    }

    void set_38(const GSvec &value) {
        _38 = value;
    }

    void set_4c(const GSvec &value) {
        _4c = value;
    }

    void set_5c(const GSvec &value) {
        _5c = value;
    }
};
