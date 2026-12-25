#include ".unsorted/80240060.hpp"

#include "gs/GSrender.hpp"

#include <private/db.h>
#include <revolution/gx.h>
#include <revolution/os.h>

#include "common.hpp"

static int sFadeAlpha;

u32 fn_80240060(void *) {
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->fn_80234FE0(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, 0, 0);
    GSrender::sInstance->setCullMode(GX_CULL_NONE);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->fn_802380BC(fn_8023CF1C(0));
    GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
    GSrender::sInstance->fn_8023352C(4);

    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(0, 0, 0, sFadeAlpha);
    GXPosition3f32(640.0f, 0.0f, 0.0f);
    GXColor4u8(0, 0, 0, sFadeAlpha);
    GXPosition3f32(0.0f, 480.0f, 0.0f);
    GXColor4u8(0, 0, 0, sFadeAlpha);
    GXPosition3f32(640.0f, 480.0f, 0.0f);
    GXColor4u8(0, 0, 0, sFadeAlpha);

    GSrender::sInstance->fn_80233580();

    if (sFadeAlpha == 255) {
        sFadeAlpha = 0;
        return 1;
    }
    sFadeAlpha += 256 / GSvideo::getInstance()->getRefreshRate() * GSvideo::getInstance()->get_90();
    if (sFadeAlpha > 255) {
        sFadeAlpha = 255;
    }
    return 0;
}

void GSrender::fn_80240388() {
    if (DBIsDebuggerPresent() == TRUE) {
        mResetState = GS_RESET_NONE;
        return;
    }
    fn_802310C0();
    switch (mResetAction) {
        case GS_RESET_RESTART:        OSRestart(0); break;
        case GS_RESET_REBOOT:         OSRebootSystem(); break;
        case GS_RESET_RETURN_TO_MENU: OSReturnToMenu(); break;
        case GS_RESET_SHUTDOWN:       OSShutdownSystem(); break;
    }
}

void GSrender::fn_8024041C() {
    mResetEnabled = false;
    mResetState = GS_RESET_NONE;
    mResetCallback = fn_80240060;
    mResetCallbackArg = NULL;
    _1728 = NULL;
}

void GSrender::fn_80240440() {
    switch (mResetState) {
        case GS_RESET_NONE:
            if (mResetEnabled && OSGetResetButtonState() == TRUE) {
                mResetState = GS_RESET_PRESSED;
            }
            break;
        case GS_RESET_PRESSED:
            if (mResetEnabled && !OSGetResetButtonState()) {
                mResetState = GS_RESET_CALLBACK;
                mResetAction = GS_RESET_RESTART;
            }
            break;
        case GS_RESET_CALLBACK:
            if (mResetCallback(mResetCallbackArg) == 1) {
                mResetState = GS_RESET_READY;
            }
            break;
        case GS_RESET_READY: fn_80240388(); break;
    }
}
