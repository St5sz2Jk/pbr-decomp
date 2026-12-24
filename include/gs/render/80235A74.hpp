#pragma once

#include "gs/GSlinkedList.hpp"
#include "gs/render/GStexture.hpp"

#include <revolution.h>

class GScamera;
class GSrenderModule;
class GSrenderPass;

// A texture that several users can share.
// Size: 0x8
struct _UnkSharedTexture {
    /* 0x0 */ GStexture *mTexture;
    /* 0x4 */ u16 mRefCount;
    /* 0x6 */ bool mShared; // whether other users can get it
};

// The shared textures and the cameras of the render targets.
// Size: 0xC
class Unk80496754 {
public:
    /* 0x0 */ GSsinglyLinkedList mTextures; // of _UnkSharedTexture
    /* 0x4 */ GScamera *_4;                 // used by all the targets but the first
    /* 0x8 */ GScamera *_8;                 // used by the first target

    Unk80496754();
    ~Unk80496754();

    // TODO Name; creates the render modules, targets and passes, and connects them
    static void fn_80235A88();
};

extern Unk80496754 lbl_80496754;

// TODO Names
// The size of the screen if width and height are 0
GStexture *fn_8023623C(GStextureFormat format, u16 width, u16 height, bool half, bool shared, bool arg5);
void fn_8023645C(GStexture *texture);
// Adds a module to a pass of a target; returns the key of the entry, or 0
u32 fn_80236530(s32 targetId, s32 passId, u8 moduleId);
void fn_802365CC(GSrenderPass *pass);
void fn_80236618(GSrenderModule *module);
void fn_80236664();
