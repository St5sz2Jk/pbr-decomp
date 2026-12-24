#pragma once

#include "gs/render/GSrenderModule.hpp"

class GScamera;
class GSobject;
class GSscene;

// NOTE(samm) Name known from RTTI
// Size: 0x120
class GSmenuModule : public GSrenderModule {
protected:
    /* 0x010 */ u8 _pad_10[0xec];
    /* 0x0FC */ u32 _fc;
    /* 0x100 */ u32 _100;
    /* 0x104 */ u32 _104;
    /* 0x108 */ u32 _108;
    /* 0x10C */ u32 _10c;
    /* 0x110 */ u32 _110;
    /* 0x114 */ u32 _114;
    /* 0x118 */ GSscene *_118;
    /* 0x11C */ u32 _11c;

    static GSmenuModule *sInstance;

public:
    GSmenuModule();

    // TODO(samm) Names
    /* 0x08 */ virtual void update(f32 deltaTime);
    /* 0x0C */ virtual void fn_80236AE0();
    /* 0x10 */ virtual void fn_80236AE4(GScamera *camera);
    /* 0x14 */ virtual ~GSmenuModule();

    // TODO(samm) Names

    void set_fc(u32 key) {
        _fc = key;
    }

    void set_100(u32 key) {
        _100 = key;
    }

    void set_104(u32 key) {
        _104 = key;
    }

    void set_108(u32 key) {
        _108 = key;
    }

    void set_10c(u32 key) {
        _10c = key;
    }

    void set_110(u32 key) {
        _110 = key;
    }

    void set_118(GSscene *scene) {
        _118 = scene;
    }

    u32 get_10c() const {
        return _10c;
    }

    u32 get_110() const {
        return _110;
    }

    static GSmenuModule *getInstance() {
        return sInstance;
    }

    static void fn_80203950(GSobject *arg0);
};
