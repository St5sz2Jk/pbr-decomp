#pragma once

#include "gs/GScolor.hpp"
#include "gs/GSlinkedList.hpp"
#include "gs/render/GSrenderModule.hpp"

class GScamera;
class GSobject;
class GSscene;
class GStexture;

// A text to draw into a texture
// Size: 0x1C
struct _UnkMenuText {
    /* 0x00 */ GStexture *mTexture;
    /* 0x04 */ u16 mType; // 0: message, 1: text, 2: scaled text
    /* 0x06 */ u16 mFont;
    /* 0x08 */ union {
        const u16 *mText; // NULL if the entry is not used
        u32 mMessage;
    };
    /* 0x0C */ f32 mScale;
    /* 0x10 */ u16 mWidth;
    /* 0x12 */ u16 mHeight;
    /* 0x14 */ GScolor<u8> mColor;
    /* 0x18 */ GXColor mBackground;

    // The color as the text functions take it
    u32 getColorValue() const {
        return *(const u32 *)&mColor;
    }
};

// NOTE(samm) Name known from RTTI
// Size: 0x120
class GSmenuModule : public GSrenderModule {
protected:
    /* 0x010 */ GSdoublyLinkedList mObjectList;
    /* 0x018 */ _UnkMenuText mTexts[8];
    /* 0x0F8 */ u16 mTextCount;
    /* 0x0FC */ u32 _fc;
    /* 0x100 */ u32 _100;
    /* 0x104 */ u32 _104;
    /* 0x108 */ u32 _108;
    /* 0x10C */ u32 _10c;
    /* 0x110 */ u32 _110;
    /* 0x114 */ GSscene *mDefaultScene;
    /* 0x118 */ GSscene *mScene;       // replaces the default scene if set
    /* 0x11C */ GScamera *mSortCamera; // the objects are sorted for this camera

    static GSmenuModule *sInstance;

public:
    GSmenuModule();

    // TODO(samm) Names
    /* 0x08 */ virtual void update(f32 deltaTime);
    /* 0x0C */ virtual void fn_80236AE0();
    /* 0x10 */ virtual void fn_80236AE4(GScamera *camera);
    /* 0x14 */ virtual ~GSmenuModule();

    void fn_8020313C(GScamera *camera);
    void fn_80203CA4(GScamera *camera);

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

    void setScene(GSscene *scene) {
        mScene = scene;
    }

    u32 get_10c() const {
        return _10c;
    }

    u32 get_100() const {
        return _100;
    }

    u32 get_110() const {
        return _110;
    }

    static GSmenuModule *getInstance() {
        return sInstance;
    }

    // Adds and removes an object
    static void fn_80203810(GSobject *object);
    static void fn_80203950(GSobject *object);
    // Makes a texture that gets the text when the module draws
    static GStexture *fn_80203A68(const u16 *text, u32 fontId, const GScolor<u8> *color, const GScolor<u8> *background);
    static void fn_80203BFC(GStexture *texture);
};
