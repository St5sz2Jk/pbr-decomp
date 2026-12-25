#include ".unsorted/8025716C.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSthread.hpp"

#include <revolution/thp.h>

#include "common.hpp"

// TODO Name: creates the picture decoding thread and its message queues; only called by fn_80257E4C
BOOL Unk8025716C::fn_8025B164() {
    _204 = GSthreadManager::sInstance->createThread(0x1F34C7C,
                                                    _198 != NULL ? fn_8025B368 : fn_8025B25C,
                                                    this,
                                                    0x1000,
                                                    11,
                                                    1);
    if (_204 == NULL) {
        return FALSE;
    }
    OSInitMessageQueue(&_310, _330, 3);
    OSInitMessageQueue(&_33C, _35C, 3);
    return TRUE;
}

// TODO Name: starts the picture decoding thread; only called by fn_80257E4C
void Unk8025716C::fn_8025B200() {
    if (_204 != NULL) {
        _204->resumeThread();
    }
}

// TODO Name: stops the picture decoding thread; called once, by .unsorted/8025716C
void Unk8025716C::fn_8025B214() {
    if (_204 != NULL) {
        _204->stopThread(false);
        _204 = NULL;
    }
}

// TODO Name: picture decoding thread of a movie read from the disc
void *Unk8025716C::fn_8025B25C(void *param) {
    Unk8025716C *player = static_cast<Unk8025716C *>(param);
    while (true) {
        if (!GSrender::sInstance->_unkCondition1() && !GSrender::sInstance->getHomeMenuActive()) {
            if (player->_6B) {
                while (player->_A0 != 0) {
                    Unk8025ACEC *frame = player->fn_8025AD28();
                    u32 number = (frame->_4 + player->_90) % player->mNumFrames;
                    if (number == player->mNumFrames - 1 && !player->_6E) {
                        player->fn_8025B4E0(frame);
                    }
                    player->fn_8025ACE0(frame);
                    player->_A0--;
                    player->_B8++;
                }
            }
            Unk8025ACEC *frame = player->fn_8025AD28();
            player->_A0 = player->fn_8025B4E0(frame);
            player->fn_8025ACE0(frame);
        }
        player->_204->sleepThread();
    }
}

// TODO Name: picture decoding thread of a movie in memory
void *Unk8025716C::fn_8025B368(void *param) {
    Unk8025716C *player = static_cast<Unk8025716C *>(param);
    Unk8025ACEC frame;
    u32 size = player->_8C;
    u32 count = 0;
    s32 skip = 0;
    frame._0 = player->_198;
    while (true) {
        if (!GSrender::sInstance->_unkCondition1() && !GSrender::sInstance->getHomeMenuActive()) {
            if (player->_6B) {
                while (skip != 0) {
                    skip--;
                    player->_B8++;
                    u32 number = (count + player->_90) % player->mNumFrames;
                    if (number == player->mNumFrames - 1) {
                        if (!player->_6E) {
                            break;
                        }
                        size = *(u32 *)frame._0;
                        frame._0 = player->_78;
                    } else {
                        u32 nextSize = *(u32 *)frame._0;
                        frame._0 += size;
                        size = nextSize;
                    }
                    count++;
                }
            }
            frame._4 = count;
            skip = player->fn_8025B4E0(&frame);
            u32 number = (count + player->_90) % player->mNumFrames;
            if (number == player->mNumFrames - 1) {
                if (player->_6E) {
                    size = *(u32 *)frame._0;
                    frame._0 = player->_78;
                } else {
                    player->_204->suspendThread();
                }
            } else {
                u32 nextSize = *(u32 *)frame._0;
                frame._0 += size;
                size = nextSize;
            }
            count++;
        }
        player->_204->sleepThread();
    }
}

// TODO Name: decodes the picture of a frame, and returns by how many frames it is late
s32 Unk8025716C::fn_8025B4E0(Unk8025ACEC *frame) {
    Unk8025B5DC *picture;
    u32 i;
    u32 *sizes = (u32 *)(frame->_0 + 8);
    u8 *data = (u8 *)(sizes + mNumComponents);
    s32 late = 0;
    picture = fn_8025B5DC();
    for (i = 0; i < mNumComponents; i++) {
        switch (mFrameComp[i]) {
            case 0:
                _76 = THPVideoDecode(data, picture->_0, picture->_4, picture->_8, _64);
                if (_76 != 0) {
                    _204->suspendThread();
                }
                picture->_C = frame->_4;
                fn_8025B680(picture);
                late = _C0 + 1 > _B8 ? _C0 + 1 - _B8 : 0;
                _B8++;
                break;
        }
        data += *sizes;
        sizes++;
    }
    return late;
}

// TODO Name: waits for a free picture
Unk8025B5DC *Unk8025716C::fn_8025B5DC() {
    OSMessage message;
    OSReceiveMessage(&_310, &message, OS_MESSAGE_BLOCK);
    return static_cast<Unk8025B5DC *>(message);
}

// TODO Name: gives a picture back
bool Unk8025716C::fn_8025B60C(Unk8025B5DC *picture) {
    return OSSendMessage(&_310, picture, 0);
}

// TODO Name: next decoded picture, or NULL when there is none
Unk8025B5DC *Unk8025716C::fn_8025B640() {
    OSMessage message;
    if (OSReceiveMessage(&_33C, &message, 0)) {
        return static_cast<Unk8025B5DC *>(message);
    }
    return NULL;
}

// TODO Name: queues a decoded picture
void Unk8025716C::fn_8025B680(Unk8025B5DC *picture) {
    OSSendMessage(&_33C, picture, OS_MESSAGE_BLOCK);
}
