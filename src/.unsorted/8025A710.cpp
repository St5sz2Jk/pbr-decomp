#include ".unsorted/8025716C.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSthread.hpp"

#include <string.h>

#include "common.hpp"

// TODO Name: creates the read thread and its message queues; only called by fn_80257E4C
BOOL Unk8025716C::fn_8025A710() {
    _200 = GSthreadManager::sInstance->createThread(0x1F34C7C, fn_8025A984, this, 0x1000, 12, 1);
    if (_200 == NULL) {
        return FALSE;
    }
    OSInitMessageQueue(&_20C, _22C, 10);
    OSInitMessageQueue(&_254, _274, 10);
    OSInitMessageQueue(&_29C, _2BC, 10);
    return TRUE;
}

// TODO Name: starts the read thread; only called by fn_80257E4C
void Unk8025716C::fn_8025A7A8() {
    if (_200 != NULL) {
        _200->resumeThread();
    }
}

// TODO Name: stops the read thread and empties its queues; called once, by .unsorted/8025716C
void Unk8025716C::fn_8025A7BC() {
    OSMessage message;
    if (_200 != NULL) {
        _200->stopThread(false);
        _200 = NULL;
    }
    if (_6B) {
        while (OSReceiveMessage(&_254, &message, 0)) {}
    }
    while (OSReceiveMessage(&_29C, &message, 0)) {
        fn_8025ACE0(static_cast<Unk8025ACEC *>(message));
    }
}

// TODO Name: called at the end of a read, moves to the next part of the file
void Unk8025716C::fn_8025A850(u32 fsysId, u32 param1, u32 param2) {
    Unk8025716C *player = (Unk8025716C *)param1;
    player->_88 += player->_7C;
    if (player->_88 >= player->mMovieDataSize) {
        player->_88 = player->mMovieDataOffset;
    }
    player->_80 = 1;
}

// TODO Name: gives a frame to the decoding threads, and moves to the next one
void Unk8025716C::fn_8025A880(Unk8025ACEC *frame) {
    frame->_4 = _9C;
    if (_6B) {
        fn_8025AD1C(frame);
    } else {
        fn_8025AD58(frame);
    }
    DCFlushRange(frame->_0, _94);
    _98 += _94;
    _94 = *(u32 *)frame->_0;
    if ((s32)_94 < 0 || _94 > _7C) {
        _6A = 9;
        _69 = 9;
        return;
    }
    u32 number = (_9C + _90) % mNumFrames;
    if (number == mNumFrames - 1 || _98 >= mMovieDataSize - 1) {
        if (_6E) {
            _71 = true;
        } else {
            _200->suspendThread();
        }
    }
    _9C++;
}

// TODO Name: read thread
void *Unk8025716C::fn_8025A984(void *param) {
    u32 size;
    Unk8025716C *player = static_cast<Unk8025716C *>(param);
    Unk8025ACEC *frame;
    bool success;
    bool first = true;
    bool stopped;
    u32 offset;
    u32 copied;
    u32 length;
    player->_71 = true;
    player->_80 = 0;
    stopped = false;
    while (true) {
        if (!GSrender::sInstance->_unkCondition1() && (!player->_70 || player->_75 == 0)) {
            frame = player->fn_8025AC88();
            if (player->_94 > player->_7C) {
                player->_71 = true;
            }
            if (player->_71) {
                if (first) {
                    first = false;
                    player->_88 = player->_84;
                } else {
                    player->_88 = player->mMovieDataOffset;
                }
                player->_98 = 0;
                player->_94 = player->_8C;
                player->_9C = 0;
                player->_71 = false;
            }
            offset = player->_98 % player->_7C;
            bool read;
            if (offset != 0) {
                size = player->_94;
                if (player->_7C < offset + size) {
                    copied = player->_7C - offset;
                    memcpy(frame->_0, player->_78 + offset, copied);
                    DCFlushRangeNoSync(frame->_0, copied);
                    read = true;
                    offset = 0;
                    size = player->_94 - copied;
                } else {
                    read = false;
                    copied = 0;
                    success = true;
                }
            } else {
                size = player->_94;
                read = true;
                copied = 0;
            }
            if (read) {
                length = player->_7C;
                if (player->mMovieDataSize - player->_88 < length) {
                    length = player->mMovieDataSize - player->_88;
                }
                player->_80 = 0;
                f32 timeout = stopped ? 60.0f : 0.5f;
                while (true) {
                    if (!GSrender::sInstance->_unkCondition1()) {
                        success = GSfsys::readFsysStream(player->_0,
                                                         0,
                                                         player->_78,
                                                         length,
                                                         player->_88,
                                                         fn_8025A850,
                                                         (u32)player,
                                                         (u32)frame);
                        if (success) {
                            break;
                        }
                        if (GSfsys::getFsysLoadStatus(player->_0) == 0) {
                            break;
                        }
                        f32 elapsed = GSrender::sInstance->fn_8023FFEC() / GSrender::sInstance->getRefreshRate();
                        timeout -= elapsed > 0.0f ? elapsed : 0.0f;
                        if (timeout <= 0.0f) {
                            break;
                        }
                    } else {
                        timeout = 60.0f;
                    }
                    player->_200->sleepThread();
                }
            }
            if (success) {
                memcpy(frame->_0 + copied, player->_78 + offset, size);
                DCFlushRangeNoSync(frame->_0 + copied, size);
                PPCSync();
                player->fn_8025A880(frame);
            } else {
                player->fn_8025ACE0(frame);
                player->_75 = -1;
                player->_200->suspendThread();
            }
        }
        stopped = GSrender::sInstance->_unkCondition1();
        player->_200->sleepThread();
    }
}

// TODO Name: waits for a free frame, and clears it
Unk8025ACEC *Unk8025716C::fn_8025AC88() {
    OSMessage message;
    OSReceiveMessage(&_20C, &message, OS_MESSAGE_BLOCK);
    Unk8025ACEC *frame = static_cast<Unk8025ACEC *>(message);
    memset(frame->_0, 0, mBufSize);
    return frame;
}

// TODO Name: gives a frame back
void Unk8025716C::fn_8025ACE0(Unk8025ACEC *frame) {
    OSSendMessage(&_20C, frame, OS_MESSAGE_BLOCK);
}

// TODO Name: waits for a frame for the sound decoding thread
Unk8025ACEC *Unk8025716C::fn_8025ACEC() {
    OSMessage message;
    OSReceiveMessage(&_254, &message, OS_MESSAGE_BLOCK);
    return static_cast<Unk8025ACEC *>(message);
}

// TODO Name: queues a frame for the sound decoding thread
void Unk8025716C::fn_8025AD1C(Unk8025ACEC *frame) {
    OSSendMessage(&_254, frame, OS_MESSAGE_BLOCK);
}

// TODO Name: waits for a frame for the picture decoding thread
Unk8025ACEC *Unk8025716C::fn_8025AD28() {
    OSMessage message;
    OSReceiveMessage(&_29C, &message, OS_MESSAGE_BLOCK);
    return static_cast<Unk8025ACEC *>(message);
}

// TODO Name: queues a frame for the picture decoding thread
void Unk8025716C::fn_8025AD58(Unk8025ACEC *frame) {
    OSSendMessage(&_29C, frame, OS_MESSAGE_BLOCK);
}
