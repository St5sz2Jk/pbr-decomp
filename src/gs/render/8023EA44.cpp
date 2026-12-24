#include "gs/render/8023EA44.hpp"

#include "gs/GSrender.hpp"
#include "gs/render/80235A74.hpp"
#include "gs/render/GSrenderTarget.hpp"

#include "common.hpp"

u32 GSprocessModule::sNextId = 1;
GSprocessModule *GSprocessModule::sInstance;

GSprocessModule::GSprocessModule() : GSrenderModule("process") {
    sInstance = this;
}

GSprocessModule::~GSprocessModule() {
    GSlistNode *node = mProcesses.mHead;
    while (node) {
        Process *process = (Process *)node->mData;
        if (process) {
            delete process;
        }
        node = node->sll.mNext;
    }
    sInstance = NULL;
}

u32 GSprocessModule::fn_8023EB58(GSprocessUpdateFunc update, GSprocessDrawFunc draw, s32 targetId, s32 passId) {
    Process *process = new Process;
    if (!process) {
        return 0;
    }

    process->mId = sNextId++;
    process->mUpdate = update;
    process->mDraw = draw;
    process->mKey = fn_80236530(targetId, passId, getId());
    GSrenderTarget::_unkFunc_1(process->mKey);
    mProcesses.append(process);
    return process->mId;
}

void GSprocessModule::update(f32 deltaTime) {
    GSlistNode *node = mProcesses.mHead;
    while (node) {
        Process *process = (Process *)node->mData;
        if (process && process->mUpdate) {
            process->mUpdate(deltaTime);
        }
        node = node->sll.mNext;
    }
}

void GSprocessModule::fn_80236AE4(GScamera *camera) {
    bool fogEnabled = GSrender::sInstance->isFogEnabled();
    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(false);
    }

    u32 key;
    GSrenderTarget *target = GSrenderTarget::getActiveTarget();
    if (!target) {
        key = 0;
    } else {
        key = target->fn_getCurrentKey();
    }

    GSlistNode *node = mProcesses.mHead;
    while (node) {
        Process *process = (Process *)node->mData;
        if (process && process->mDraw && process->mKey == key) {
            process->mDraw(camera);
        }
        node = node->sll.mNext;
    }

    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(true);
    }
}
