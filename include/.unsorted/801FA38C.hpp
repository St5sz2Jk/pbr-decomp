#pragma once

#include <revolution.h>

struct GSvec;
class GSvolume;

class _UnkClass801FA38C {
private:
    /* 0x00 */ u8 _0[0xC];
    /* 0x0C */ u32 _C;
    /* 0x10 */ u8 _10[0x1C];

    static _UnkClass801FA38C *sInstance;

private:
    void fn_801FAFE0(f32 deltaTime);

public:
    _UnkClass801FA38C(u16 capacity);

    // TODO Name; adds the node to the instance's list
    static void fn_801FA4A0(GSvolume *node);
    // TODO Name; removes the node from the instance's list
    static void fn_801FA5DC(GSvolume *node);
    // TODO Name; whether any volume lies between pos and eye
    static BOOL fn_801FB068(const GSvec *pos, const GSvec *eye);
    // TODO Name; for each point, whether a volume lies between eye and it.
    // Returns whether any does
    static BOOL fn_801FB11C(u8 *results, const GSvec *eye, const GSvec *points, u16 count);

    static void update(f32 deltaTime) {
        if (sInstance) {
            sInstance->fn_801FAFE0(deltaTime);
        }
    }

    // TODO Names
    u32 get_C() const {
        return _C;
    }

    void set_C(u32 value) {
        _C = value;
    }

    static _UnkClass801FA38C *getInstance() {
        return sInstance;
    }
};
