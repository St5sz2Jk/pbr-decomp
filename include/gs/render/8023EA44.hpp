#pragma once

#include "gs/GSlinkedList.hpp"
#include "gs/render/GSrenderModule.hpp"

typedef void (*GSprocessUpdateFunc)(f32 deltaTime);
typedef void (*GSprocessDrawFunc)(GScamera *camera);

// Runs functions of the game as a part of the render passes.
// Name known from RTTI
// Size: 0x14
class GSprocessModule : public GSrenderModule {
private:
    // Size: 0x10
    struct Process {
        /* 0x0 */ GSprocessUpdateFunc mUpdate;
        /* 0x4 */ GSprocessDrawFunc mDraw;
        /* 0x8 */ u32 mKey; // the entry of the render target that draws it
        /* 0xC */ u32 mId;
    };

    /* 0x10 */ GSsinglyLinkedList mProcesses;

    static u32 sNextId;
    static GSprocessModule *sInstance;

public:
    GSprocessModule();

    /* 0x08 */ virtual void update(f32 deltaTime);
    /* 0x10 */ virtual void fn_80236AE4(GScamera *camera);
    /* 0x14 */ virtual ~GSprocessModule();

    // TODO Name; returns the id of the process, or 0
    u32 fn_8023EB58(GSprocessUpdateFunc update, GSprocessDrawFunc draw, s32 targetId, s32 passId);

    static GSprocessModule *getInstance() {
        return sInstance;
    }
};
