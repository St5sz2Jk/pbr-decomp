#include ".unsorted/800513B8.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/801E07E8.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/8023B9F4.hpp"
#include "main.hpp"

#include <revolution.h>

Unk800513B8::Unk800513B8() {
    _010 = 20;
    for (int i = 0; i < 2; i++) {
        mPositions[i].x = 0.0f;
        mPositions[i].y = 0.0f;
    }
}

Unk800513B8::~Unk800513B8() {}

// TODO Name: draws the pointers and their trails.
void Unk800513B8::fn_800514A8() {
    if (fn_801E07E8()) {
        return;
    }
    if (fn_80007084()) {
        return;
    }
    if (GSrender::sInstance->getHomeMenuActive()) {
        return;
    }
    u8 count = GSinput::getMaxDevices();
    if (count == 0) {
        return;
    }
    for (u8 i = 0; i < count; i++) {
        u8 channel = count - 1 - i;
        GStexture *texture;
        if (channel == 0) {
            texture = fn_8005A9F8(0x24);
        } else {
            texture = fn_8005A9F8(0x25);
        }
        fn_80051954(channel);
        fn_80051FD4(&mPositions[channel], channel);
        KPADSetPosParam(channel, 0.1f, 0.1f);
        GSrender::sInstance->fn_802380BC(
            fn_8023CF30(GX_POS_XY, GX_F32, false, GX_NRM_XYZ, 1, GX_RGBA8, 1, GX_TEX_ST, GX_F32));
        GSrender::sInstance->setCullMode(GX_CULL_BACK);
        GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
        GSrender::sInstance->setEfbUpdate(true, true, false);
        GSrender::sInstance->setAlphaCompare(true, GX_ALWAYS, 0);
        GSrender::sInstance->setZCompare(false, GX_LEQUAL);
        GSrender::sInstance->setTexture(0, texture);
        for (s8 j = 7; j > 0; j--) {
            if (mTrails[channel][j].x != 0.0f || mTrails[channel][j].y != 0.0f) {
                fn_8005183C(&mTrails[channel][j], 255.0f * ((7.0f - j) / 7.0f));
            }
        }
        if (mPositions[channel].x != 0.0f || mPositions[channel].y != 0.0f) {
            fn_8005183C(&mPositions[channel], 255);
        }
    }
}

// TODO Name: draws a pointer at a position.
void Unk800513B8::fn_8005183C(GSvec2 *position, u8 alpha) {
    GScolor<u8> color(255, 255, 255, alpha);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(position->x - 12.0f, position->y - 12.0f);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(position->x + 12.0f, position->y - 12.0f);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(position->x + 12.0f, position->y + 12.0f);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(position->x - 12.0f, position->y + 12.0f);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(0.0f, 1.0f);
    GSrender::sInstance->fn_80233580();
}

// TODO Name: gives the position of the pointer in a data set of a Wii Remote, if it is valid.
static inline BOOL getPosition(const GSinputDevice *device, int index, GSvec2 *position) {
    if (device->mDataSetsRead <= 0 || device->mDataSetsRead <= index) {
        return FALSE;
    }
    if (device->mSamplingBufs[index].dpd_valid_fg <= 0 || device->mSamplingBufs[index].dpd_valid_fg > 2) {
        return FALSE;
    }
    position->x = device->mSamplingBufs[index].pos.x;
    position->y = device->mSamplingBufs[index].pos.y;
    return TRUE;
}

// TODO Name: updates and returns the position of the pointer of a Wii Remote on the screen.
GSvec2 Unk800513B8::fn_80051954(u8 channel) {
    GSinputDevice *device = GSinput::getDevice(channel);
    if (device != NULL) {
        mPositions[channel].x = 0.0f;
        mPositions[channel].y = 0.0f;
        if (device->mDataSetsRead != 0) {
            for (int i = 0; i < device->mDataSetsRead; i++) {
                if (getPosition(device, i, &mPositions[channel])) {
                    mPositions[channel].x = 320.0f + 10.0f * (640.0f * mPositions[channel].x) / _010;
                    mPositions[channel].y = 240.0f + 10.0f * (480.0f * mPositions[channel].y) / _010;
                    break;
                }
            }
        }
    }
    return mPositions[channel];
}

// TODO Name: sets the corners of a button.
void Unk800513B8::fn_80051AC0(u32 id, Unk80058FD4 *quad) {
    if (id < 100) {
        for (int i = 0; i < 4; i++) {
            mButtons[id].mCorners[i].x = quad->_00[i];
            mButtons[id].mCorners[i].y = quad->_10[i];
        }
    }
}

// TODO Name: gives the corners of a button.
void Unk800513B8::fn_80051B14(u32 id, Unk80058FD4 *quad) {
    if (id < 100) {
        for (int i = 0; i < 4; i++) {
            quad->_00[i] = mButtons[id].mCorners[i].x;
            quad->_10[i] = mButtons[id].mCorners[i].y;
        }
    }
}

// TODO Name: returns the id of the button under the pointer of a Wii Remote, or 0.
int Unk800513B8::fn_80051B68(int channel) {
    GSvec2 *position = &mPositions[static_cast<u8>(channel)];
    for (int i = 0; i < 100; i++) {
        if (fn_80051BEC(position, mButtons[i].mCorners)) {
            return i;
        }
    }
    return 0;
}

// TODO Name: returns whether a point is in the quadrilateral of 4 corners.
BOOL Unk800513B8::fn_80051BEC(GSvec2 *point, GSvec2 *corners) {
    int count;
    int i;
    int x;
    int y;
    int x0;
    int y0;
    int x1;
    int y1;
    GSvec2 *first;

    count = 0;
    x = point->x;
    y = point->y;
    first = corners;
    for (i = 0; i < 4; i++) {
        x0 = corners->x;
        y0 = corners->y;
        corners++;
        if (i >= 3) {
            x1 = first->x;
            y1 = first->y;
        } else {
            x1 = corners->x;
            y1 = corners->y;
        }
        if ((y0 <= y && y < y1) || (y1 <= y && y < y0)) {
            if (x < x0 + (y - y0) * (x0 - x1) / (y0 - y1)) {
                count++;
            }
        }
    }
    return count & 1;
}

// TODO Name: reads the first Wii Remote and returns the distance to the sensor bar.
f32 Unk800513B8::fn_80051CEC() {
    _094 = GSinput::getDevice(0)->mSamplingBufs[0];
    return _094.dist;
}

// TODO Name: reads the first Wii Remote and returns the acceleration along x.
f32 Unk800513B8::fn_80051E3C() {
    _094 = GSinput::getDevice(0)->mSamplingBufs[0];
    return _094.acc.x;
}

// TODO Name: sets the links of a button.
void Unk800513B8::fn_80051F90(u32 id, int up, int left, int right, int down) {
    if (id < 100) {
        mButtons[id].mLinks.mUp = up;
        mButtons[id].mLinks.mLeft = left;
        mButtons[id].mLinks.mRight = right;
        mButtons[id].mLinks.mDown = down;
    }
}

// TODO Name: returns the links of a button.
Unk80051FB4 *Unk800513B8::fn_80051FB4(u32 id) {
    if (id >= 100) {
        return NULL;
    }
    return &mButtons[id].mLinks;
}

// TODO Name: adds a position to the trail of a pointer.
void Unk800513B8::fn_80051FD4(GSvec2 *position, u8 channel) {
    for (int i = 7; i > 0; i--) {
        mTrails[channel][i].x = mTrails[channel][i - 1].x;
        mTrails[channel][i].y = mTrails[channel][i - 1].y;
    }
    mTrails[channel][0].x = position->x;
    mTrails[channel][0].y = position->y;
}
