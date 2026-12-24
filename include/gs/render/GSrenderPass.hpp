#pragma once

#include <revolution.h>

class GStexture;

// NOTE(samm) Name known from RTTI
// Size: 0x14
class GSrenderPass {
protected:
    /* 0x00 */ s32 mId;
    /* 0x04 */ const char *mName;
    /* 0x08 */ u32 _8;
    /* 0x0C */ GSrenderPass *mNext;

    static GSrenderPass *sHead;
    static GSrenderPass *sTail;
    // TODO(samm) Verify
    static GSrenderPass *sActiveRenderPass;

public:
    GSrenderPass(s32 id, const char *name, u32 arg2);

    // TODO Names; these run before and after the modules of the pass
    /* 0x08 */ virtual void fn_80236C88();
    /* 0x0C */ virtual void fn_80236C90();
    /* 0x10 */ virtual ~GSrenderPass();

    // TODO(samm) Name
    s32 get_0() const {
        return mId;
    }

    static GSrenderPass *findPass(s32 id);
    static void registerPass(GSrenderPass *pass);
    static void unregisterPass(GSrenderPass *pass);

    static GSrenderPass *getActiveRenderPass() {
        return sActiveRenderPass;
    }
};

// Name known from RTTI. Its modules draw offsets on a black screen; the picture is then drawn again, distorted by them.
// Size: 0x20
class GSdistortionPass : public GSrenderPass {
private:
    /* 0x14 */ GStexture *mScreenTexture; // the picture before the pass
    /* 0x18 */ GStexture *mOffsetTexture; // what the modules of the pass drew
    /* 0x1C */ GXColor mClearColor;       // saved while the pass runs

    static s8 sScaleExp;
    static bool sFlipped;

public:
    GSdistortionPass(s32 id, const char *name, u32 arg2);

    /* 0x08 */ virtual void fn_80236C88();
    /* 0x0C */ virtual void fn_80236C90();
    /* 0x10 */ virtual ~GSdistortionPass();

    // TODO Name; mirrors the offsets
    static void setFlipped(bool flipped) {
        sFlipped = flipped;
    }
};
