#pragma once

#include "gs/render/GSrenderModule.hpp"
#include "gs/render/GSrenderPass.hpp"

#include <revolution.h>

class GScamera;

// A pass entry of a render target: which module runs in which pass
struct _UnkRenderTargetStruct_1 {
    /* 0x00 */ GSrenderPass *_0;
    /* 0x04 */ GSrenderModule *_4;
    /* 0x08 */ u16 _8; // number of users; the module does not run without any
    /* 0x0A */ bool mEnabled;
    /* 0x0B */ u8 _b;
    /* 0x0C */ u32 _c;
    /* 0x10 */ _UnkRenderTargetStruct_1 *mNext;
};

// NOTE(samm) Name known from RTTI
// Size: 0x20
class GSrenderTarget {
protected:
    /* 0x00 */ s32 mId;
    /* 0x04 */ bool _4; // whether to clear the color and alpha after drawing
    /* 0x05 */ bool _5; // whether to clear the depth after drawing
    /* 0x06 */ u16 _6;  // the target is not drawn unless this is 0
    /* 0x08 */ u32 _8;
    /* 0x0C */ GScamera *_c;
    /* 0x10 */ _UnkRenderTargetStruct_1 *_10;
    /* 0x14 */ _UnkRenderTargetStruct_1 *_14; // the entry that runs
    /* 0x18 */ GSrenderTarget *mNext;

    static GSrenderTarget *sHead;
    static GSrenderTarget *sTail;
    // Set while a target draws
    static GSrenderTarget *sActiveTarget;
    static GScamera *sActiveCamera;

public:
    GSrenderTarget(s32 id, bool arg1, bool arg2, u32 arg3);

    /* 0x08 */ virtual void fn_8023B59C();
    /* 0x0C */ virtual void fn_8023B5A0();
    /* 0x10 */ virtual ~GSrenderTarget();

    void set_c(GScamera *camera) {
        _c = camera;
    }

    // TODO Names
    // Adds an entry, sorted if asked, unless the target has one; returns its key
    u32 fn_8023B120(GSrenderPass *pass, GSrenderModule *module, BOOL sorted);
    void fn_8023B240(GSrenderPass *pass);
    void fn_8023B298(GSrenderModule *module);
    void fn_8023B2F0();
    BOOL fn_8023B330(u32 key);
    void fn_8023B3B8(u32 arg0);
    void fn_8023B420(u32 arg0);
    void fn_8023B490(bool flipped);

    // TODO Name
    u32 getKey(const _UnkRenderTargetStruct_1 *entry) const {
        return (mId << 16) | (entry->_0->get_0() << 8) | entry->_4->getId();
    }

    s32 getId() const {
        return mId;
    }

    // TODO Name; the key format read back by fn_8023B3B8
    u32 fn_getCurrentKey() const {
        if (_14) {
            u32 key = _14->_0->get_0();
            key = (mId << 16) | (key << 8) | _14->_4->getId();
            return key;
        }
        return 0;
    }

    static s32 getActiveTargetId() {
        GSrenderTarget *target = sActiveTarget;
        if (target) {
            return target->mId;
        }
        return 0;
    }

    // TODO Name; the key of the entry that runs, or 0
    static u32 getActiveKey() {
        GSrenderTarget *target = sActiveTarget;
        if (!target) {
            return 0;
        }
        return target->fn_getCurrentKey();
    }

    GSrenderTarget *getNext() const {
        return mNext;
    }

    static GSrenderTarget *findTarget(s32 id);
    static void registerTarget(GSrenderTarget *target);
    static void unregisterTarget(GSrenderTarget *target);

    static GSrenderTarget *getTargetList() {
        return sHead;
    }

    static GSrenderTarget *getActiveTarget() {
        return sActiveTarget;
    }

    static GScamera *getActiveCamera() {
        return sActiveCamera;
    }

    static void _unkFunc_1(u32 arg0) {
        GSrenderTarget *target = findTarget((arg0 >> 16) & 0xff);
        if (target) {
            target->fn_8023B3B8(arg0);
        }
    }

    static void _unkFunc_2(u32 arg0) {
        GSrenderTarget *target = findTarget((arg0 >> 16) & 0xff);
        if (target) {
            target->fn_8023B420(arg0);
        }
    }

    static u32 _unkFunc_3(u32 arg0) {
        GSrenderTarget *target = findTarget((arg0 >> 16) & 0xff);
        if (target) {
            return target->fn_8023B330(arg0);
        }
        return FALSE;
    }
};
