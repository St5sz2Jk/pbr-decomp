#pragma once

#include "gs/GSmath.hpp"

#include <revolution/kpad.h>
#include <revolution/types.h>

struct Unk80058FD4;

// The buttons to go to from a button of Unk800513B8, by id. 0 is none.
// size: 0x8
struct Unk80051FB4 {
    /* 0x0 */ u16 mUp;
    /* 0x2 */ u16 mLeft;
    /* 0x4 */ u16 mRight;
    /* 0x6 */ u16 mDown;
};

// size: 0x28
struct Unk800513B8_228 {
    Unk800513B8_228() {}

    /* 0x00 */ GSvec2 mCorners[4];
    /* 0x20 */ Unk80051FB4 mLinks;
};

// TODO The buttons of a menu, by id, with the pointers of the Wii Remotes.
// size: 0x11C8
class Unk800513B8 {
public:
    Unk800513B8();
    ~Unk800513B8();

    // TODO Name: draws the pointers and their trails.
    void fn_800514A8();
    // TODO Name: draws a pointer at a position.
    void fn_8005183C(GSvec2 *position, u8 alpha);
    // TODO Name: updates and returns the position of the pointer of a Wii Remote on the screen.
    GSvec2 fn_80051954(u8 channel);
    // TODO Name: sets the corners of a button.
    void fn_80051AC0(u32 id, Unk80058FD4 *quad);
    // TODO Name: gives the corners of a button.
    void fn_80051B14(u32 id, Unk80058FD4 *quad);
    // TODO Name: returns the id of the button under the pointer of a Wii Remote, or 0.
    int fn_80051B68(int channel);
    // TODO Name: returns whether a point is in the quadrilateral of 4 corners.
    BOOL fn_80051BEC(GSvec2 *point, GSvec2 *corners);
    // TODO Name: reads the first Wii Remote and returns the distance to the sensor bar.
    f32 fn_80051CEC();
    // TODO Name: reads the first Wii Remote and returns the acceleration along x.
    f32 fn_80051E3C();
    // TODO Name: sets the links of a button.
    void fn_80051F90(u32 id, int up, int left, int right, int down);
    // TODO Name: returns the links of a button.
    Unk80051FB4 *fn_80051FB4(u32 id);
    // TODO Name: adds a position to the trail of a pointer.
    void fn_80051FD4(GSvec2 *position, u8 channel);

private:
    /* 0x000 */ GSvec2 mPositions[2];
    /* 0x010 */ s32 _010;
    /* 0x014 */ GSvec2 mTrails[2][8];
    /* 0x094 */ KPADStatus _094;
    /* 0x118 */ u8 _unk118[0x110];
    /* 0x228 */ Unk800513B8_228 mButtons[100];
};
