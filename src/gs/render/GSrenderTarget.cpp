#include "gs/render/GSrenderTarget.hpp"

#include "gs/GSrender.hpp"

#include "common.hpp"

GSrenderTarget *GSrenderTarget::sHead;
GSrenderTarget *GSrenderTarget::sTail;
GSrenderTarget *GSrenderTarget::sActiveTarget;
GScamera *GSrenderTarget::sActiveCamera;

GSrenderTarget::GSrenderTarget(s32 id, bool arg1, bool arg2, u32 arg3)
    : mId(id),
      _4(arg1),
      _5(arg2),
      _6(),
      _8(arg3),
      _c(),
      _10(),
      _14(),
      mNext() {
    registerTarget(this);
}

GSrenderTarget::~GSrenderTarget() {
    fn_8023B2F0();
    unregisterTarget(this);
}

GSrenderTarget *GSrenderTarget::findTarget(s32 id) {
    GSrenderTarget *module = sHead;
    while (module) {
        if (module->mId == id) {
            return module;
        }
        module = module->mNext;
    }
    return NULL;
}

void GSrenderTarget::registerTarget(GSrenderTarget *target) {
    if (!sHead) {
        sHead = target;
    }

    if (sTail) {
        sTail->mNext = target;
    }

    sTail = target;
}

void GSrenderTarget::unregisterTarget(GSrenderTarget *target) {
    if (target == sHead) {
        sHead = target->mNext;

        if (sTail == target) {
            sTail = NULL;
        }
    } else {
        GSrenderTarget *prev = sHead;
        while (prev) {
            if (prev->mNext == target) {
                break;
            }
            prev = prev->mNext;
        }

        prev->mNext = target->mNext;

        if (sTail == target) {
            sTail = target->mNext;
        }
    }

    target->mNext = NULL;
}

u32 GSrenderTarget::fn_8023B120(GSrenderPass *pass, GSrenderModule *module, BOOL sorted) {
    _UnkRenderTargetStruct_1 *curr = _10;
    _UnkRenderTargetStruct_1 *prev = NULL;
    while (curr) {
        if (pass == curr->_0 && module == curr->_4) {
            return (mId << 16) | (pass->get_0() << 8) | module->getId();
        }
        if (sorted && pass < curr->_0 && module < curr->_4) {
            break;
        }
        prev = curr;
        curr = curr->mNext;
    }

    _UnkRenderTargetStruct_1 *entry = new _UnkRenderTargetStruct_1;
    if (!entry) {
        return 0;
    }

    entry->_0 = pass;
    entry->_4 = module;
    entry->_8 = 0;
    entry->mEnabled = true;
    entry->_b = 0;
    entry->_c = 0;
    entry->mNext = NULL;

    if (prev) {
        entry->mNext = curr;
        prev->mNext = entry;
    } else {
        entry->mNext = _10;
        _10 = entry;
    }
    return (mId << 16) | (pass->get_0() << 8) | module->getId();
}

// TODO This does not take the entry out of the list; the next loop over the list reads freed memory.
void GSrenderTarget::fn_8023B240(GSrenderPass *pass) {
    _UnkRenderTargetStruct_1 *entry = _10;
    while (entry) {
        _UnkRenderTargetStruct_1 *next = entry->mNext;
        if (entry->_0 == pass) {
            delete entry;
        }
        entry = next;
    }
}

// TODO This does not take the entry out of the list either.
void GSrenderTarget::fn_8023B298(GSrenderModule *module) {
    _UnkRenderTargetStruct_1 *entry = _10;
    while (entry) {
        _UnkRenderTargetStruct_1 *next = entry->mNext;
        if (entry->_4 == module) {
            delete entry;
        }
        entry = next;
    }
}

void GSrenderTarget::fn_8023B2F0() {
    _UnkRenderTargetStruct_1 *entry = _10;
    while (entry) {
        _UnkRenderTargetStruct_1 *next = entry->mNext;
        delete entry;
        entry = next;
    }
}

BOOL GSrenderTarget::fn_8023B330(u32 key) {
    u8 targetId = (key >> 16) & 0xff;
    if (targetId != mId) {
        return FALSE;
    }

    s32 passId = (key >> 8) & 0xff;
    if (!passId) {
        return FALSE;
    }

    u8 moduleId = key & 0xff;
    if (!moduleId) {
        return FALSE;
    }

    _UnkRenderTargetStruct_1 *entry = _10;
    while (entry) {
        if (passId == entry->_0->get_0() && moduleId == entry->_4->getId()) {
            return entry->_8 != 0;
        }
        entry = entry->mNext;
    }
    return FALSE;
}

void GSrenderTarget::fn_8023B3B8(u32 arg0) {
    u8 targetId = (arg0 >> 16) & 0xff;
    if (targetId != mId) {
        return;
    }

    s32 _unk1 = (arg0 >> 8) & 0xff;
    if (!_unk1) {
        return;
    }

    u8 _unk2 = arg0 & 0xff;
    if (!_unk2) {
        return;
    }

    _UnkRenderTargetStruct_1 *_unk3 = _10;
    while (_unk3) {
        if (_unk1 == _unk3->_0->get_0() && _unk2 == _unk3->_4->getId()) {
            _unk3->_8++;
            return;
        }
        _unk3 = _unk3->mNext;
    }
}

void GSrenderTarget::fn_8023B420(u32 arg0) {
    u8 targetId = (arg0 >> 16) & 0xff;
    if (targetId != mId) {
        return;
    }

    s32 _unk1 = (arg0 >> 8) & 0xff;
    if (!_unk1) {
        return;
    }

    u8 _unk2 = arg0 & 0xff;
    if (!_unk2) {
        return;
    }

    _UnkRenderTargetStruct_1 *_unk3 = _10;
    while (_unk3) {
        if (_unk1 == _unk3->_0->get_0() && _unk2 == _unk3->_4->getId()) {
            if (_unk3->_8) {
                _unk3->_8--;
            }
            return;
        }
        _unk3 = _unk3->mNext;
    }
}

void GSrenderTarget::fn_8023B490(bool flipped) {
    if (!sActiveCamera) {
        return;
    }

    GSdistortionPass::setFlipped(flipped);
    GSrender::sInstance->fn_802332DC(sActiveCamera);

    _UnkRenderTargetStruct_1 *next = _10;
    GSrenderPass *activePass = NULL;
    GSrenderPass *pass;
    GSrenderModule *module;
    bool started = false;
    while (next) {
        _14 = next;
        next = next->mNext;
        _UnkRenderTargetStruct_1 *entry = _14;
        if (entry->_8 && entry->mEnabled) {
            pass = entry->_0;
            module = entry->_4;
            started = true;
            if (pass != activePass) {
                if (activePass) {
                    activePass->fn_80236C90();
                }
                pass->fn_80236C88();
                activePass = pass;
            }
            module->fn_80236AE4(sActiveCamera);
        }
    }
    _14 = NULL;

    if (started) {
        activePass->fn_80236C90();
    }
}

void GSrenderTarget::fn_8023B59C() {}

void GSrenderTarget::fn_8023B5A0() {
    if (!_c || _6) {
        return;
    }

    sActiveTarget = this;
    sActiveCamera = _c;
    fn_8023B490(false);
    if (_4 || _5) {
        GSrender::sInstance->fn_8023481C(_4, _4, _5);
    }
    sActiveTarget = NULL;
    sActiveCamera = NULL;
}
