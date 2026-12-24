#include ".unsorted/8025716C.hpp"

#include ".unsorted/80259AA4.hpp"
#include ".unsorted/80297890.hpp"
#include ".unsorted/8029B918.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"

#include <revolution/vi.h>
#include <string.h>

#include "common.hpp"

// number of samples in a voice buffer, which holds 40 ms of sound
#define VOICE_BUFFER_LENGTH(frequency) OSRoundUp32B((u32)((frequency) * 40 / 1000.0f + 0.5f))

static Unk8025716C *sPlayers;
static u16 sNumPlayers;
static bool sInitialized;
static VIRetraceCallback sOldRetraceCallback;
static AXOutCallback sOldAXCallback;
static GSmovieModule *sMovieModule;

// offsets read from the movie, and samples that move within a voice buffer
static s16 sWorkBuffer[0x3C0] ATTRIBUTE_ALIGN(32);

// TODO Name: queues a picture that is not shown any more
bool Unk8025716C::fn_8025716C(Unk8025B5DC *picture) {
    return OSSendMessage(&_2E4, picture, 0);
}

// TODO Name: next picture that is not shown any more, or NULL when there is none
Unk8025B5DC *Unk8025716C::fn_802571A0() {
    OSMessage message;
    if (OSReceiveMessage(&_2E4, &message, 0)) {
        return static_cast<Unk8025B5DC *>(message);
    }
    return NULL;
}

// TODO Name: retrace callback, picks the picture to show
void Unk8025716C::fn_802571E0(u32 retraceCount) {
    if (sOldRetraceCallback != NULL) {
        sOldRetraceCallback(retraceCount);
    }
    Unk8025B5DC *picture;
    Unk8025716C *player = sPlayers;
    for (int i = 0; i < sNumPlayers; i++, player++) {
        picture = NULL;
        if (player->_6C && player->_69 == 8) {
            if (player->_75 != 0 || player->_76 != 0) {
                player->_69 = player->_6A = 11;
                continue;
            }
            player->_A8++;
            if (player->_A8 == 0) {
                if (player->fn_80257464()) {
                    if (player->_6B) {
                        if (player->_C0 - player->_C4 <= 1) {
                            picture = player->fn_8025B640();
                            player->_C0++;
                        } else {
                            player->fn_80259000();
                            player->_6A = 8;
                        }
                    } else {
                        picture = player->fn_8025B640();
                    }
                } else {
                    player->_A8 = -1;
                }
            } else {
                if (player->_6B && player->_A8 == 1 && player->_6A != 8) {
                    player->fn_80259000();
                    player->_6A = 8;
                }
                if (player->fn_802574C8()) {
                    if (player->_6B) {
                        if (player->_C0 - player->_C4 <= 1) {
                            picture = player->fn_8025B640();
                            player->_C0++;
                        }
                    } else {
                        picture = player->fn_8025B640();
                    }
                }
            }
            if (picture != NULL) {
                if (player->_C8 != NULL) {
                    player->fn_8025716C(player->_C8);
                }
                player->_C8 = picture;
            }
            if (!player->_6E) {
                u32 frame;
                if (player->_6B) {
                    frame = player->_C4 + player->_90;
                    if (frame == player->mNumFrames && player->_CC == NULL) {
                        player->_69 = player->_6A = 9;
                    }
                } else {
                    if (player->_C8 != NULL) {
                        frame = player->_C8->_C + player->_90;
                    } else {
                        frame = player->_90 - 1;
                    }
                    if (frame == player->mNumFrames - 1 && picture == NULL) {
                        player->_69 = player->_6A = 9;
                    }
                }
            }
        }
    }
}

// TODO Name: whether playback can start at this field, ProperTimingForStart of the SDK sample
bool Unk8025716C::fn_80257464() {
    if (mVideoInfo.mType & 1) {
        if (VIGetNextField() == 0) {
            return true;
        }
    } else if (mVideoInfo.mType & 2) {
        if (VIGetNextField() == 1) {
            return true;
        }
    } else {
        return true;
    }
    return false;
}

// TODO Name: whether to show the next picture, ProperTimingForGettingNextFrame of the SDK sample
bool Unk8025716C::fn_802574C8() {
    if (mVideoInfo.mType & 1) {
        if (VIGetNextField() == 0) {
            return true;
        }
    } else if (mVideoInfo.mType & 2) {
        if (VIGetNextField() == 1) {
            return true;
        }
    } else {
        s32 rate = (s32)(mFrameRate * 100.0f);
        if (VIGetTvFormat() == VI_PAL) {
            _B4 = (s32)(_A8 * rate / 5000);
        } else {
            _B4 = (s32)(_A8 * rate / 5994);
        }
        if (_B0 != _B4) {
            _B0 = _B4;
            return true;
        }
    }
    return false;
}

// TODO Name: opens a movie
bool Unk8025716C::fn_802575E4(u32 fsysId, bool param2, bool inMemory, bool loop, GStexture *texture) {
    memset(&mVideoInfo, 0, sizeof(mVideoInfo));
    memset(&mAudioInfo, 0, sizeof(mAudioInfo));
    if (!GSfsys::streamFsys(fsysId)) {
        return false;
    }
    _0 = fsysId;
    _68 = _69 = _6A = 1;
    _6D = inMemory;
    _6E = loop;
    _74 = param2;
    _1FC = texture;
    _6C = true;
    _70 = false;
    _6F = true;
    _1F8 = 0;
    if (texture != NULL) {
        GSrenderTarget::_unkFunc_1(sMovieModule->_10);
    } else {
        GSrenderTarget::_unkFunc_1(sMovieModule->_14);
    }
    return true;
}

// TODO Name: closes the movie
void Unk8025716C::fn_802576E8() {
    if (_6C) {
        if (_1FC != NULL) {
            GSrenderTarget::_unkFunc_2(sMovieModule->_10);
        } else {
            GSrenderTarget::_unkFunc_2(sMovieModule->_14);
        }
        fn_802580C0();
        GSfsys::fn_80249890(_0);
        _6C = false;
        _6F = false;
        if (_19C != NULL) {
            GSmem::free(_19C);
            _19C = NULL;
        }
    }
}

// TODO Name: size of the memory for all buffers
u32 Unk8025716C::fn_802577A4() {
    u32 size;
    if (_6C) {
        if (_6D) {
            _7C = mMovieDataSize;
            size = OSRoundUp32B(mMovieDataSize);
        } else {
            _7C = GSfsys::fn_80249AA8();
            if (mBufSize > _7C) {
                _7C *= mBufSize / _7C + 1;
            }
            size = OSRoundUp32B(mBufSize) * 10;
            size += OSRoundUp32B(_7C);
        }
        size += OSRoundUp32B(mVideoInfo.mWidth * mVideoInfo.mHeight) * 3;
        size += OSRoundUp32B(mVideoInfo.mWidth * mVideoInfo.mHeight / 4) * 3;
        size += OSRoundUp32B(mVideoInfo.mWidth * mVideoInfo.mHeight / 4) * 3;
        if (_6B) {
            size += OSRoundUp32B(mAudioMaxSamples * 4) * 6;
            size += mAudioInfo.mNumChannels * (VOICE_BUFFER_LENGTH(mAudioInfo.mFrequency) * sizeof(s16));
        }
        return size + 0x1000;
    }
    return 0;
}

// TODO Name: allocates the memory for all buffers and hands it out
bool Unk8025716C::fn_802578F8() {
    if (!_6C || _69 != 2) {
        return false;
    }
    u32 size = fn_802577A4();
    if (size == 0) {
        return false;
    }
    u8 *memory = (u8 *)GSmem::allocAligned(OSRoundUp32B(size), 32);
    if (memory == NULL) {
        return false;
    }
    _19C = memory;
    _78 = memory;
    memory += _7C;
    u32 i;
    if (!_6D) {
        for (i = 0; i < 10; i++) {
            _D0[i]._0 = memory;
            memory += OSRoundUp32B(mBufSize);
        }
    }
    u32 ySize = OSRoundUp32B(mVideoInfo.mWidth * mVideoInfo.mHeight);
    u32 uvSize = OSRoundUp32B(mVideoInfo.mWidth * mVideoInfo.mHeight / 4);
    for (i = 0; i < 3; i++) {
        _120[i]._0 = memory;
        DCInvalidateRange(memory, ySize);
        memory += ySize;
        _120[i]._4 = memory;
        DCInvalidateRange(memory, uvSize);
        memory += uvSize;
        _120[i]._8 = memory;
        DCInvalidateRange(memory, uvSize);
        memory += uvSize;
    }
    if (_6B) {
        for (i = 0; i < 6; i++) {
            _150[i]._0 = (s16 *)memory;
            _150[i]._4 = (s16 *)memory;
            _150[i]._8 = 0;
            memory += OSRoundUp32B(mAudioMaxSamples * 4);
        }
        _1A8 = (s16 *)memory;
        memory += VOICE_BUFFER_LENGTH(mAudioInfo.mFrequency) * sizeof(s16);
        if (mAudioInfo.mNumChannels == 2) {
            _1AC = (s16 *)memory;
            memory += VOICE_BUFFER_LENGTH(mAudioInfo.mFrequency) * sizeof(s16);
        }
    }
    _64 = memory;
    return true;
}

// TODO Name: marks all buffers as free
void Unk8025716C::fn_80257BEC() {
    int i;
    Unk8025ACEC *frame;
    Unk8025B094 *buffer;
    Unk8025B5DC *picture;
    if (!_6D) {
        for (i = 0, frame = _D0; i < 10; i++, frame++) {
            fn_8025ACE0(frame);
        }
    }
    if (_6B) {
        for (i = 0, buffer = _150; i < 6; i++, buffer++) {
            fn_8025B0C4(buffer);
        }
    }
    for (i = 0, picture = _120; i < 3; i++, picture++) {
        fn_8025B60C(picture);
    }
}

// TODO Name: called when the offsets of the first frame are read
void Unk8025716C::fn_80257CA8(u32 fsysId, Unk8025716C *player, u32 param2) {
    player->_84 = player->mMovieDataOffset + sWorkBuffer[0];
    player->_90 = param2;
    player->_8C = sWorkBuffer[1] - sWorkBuffer[0];
    player->_68 = player->_69 = 4;
    player->_A0 = 15;
}

// TODO Name: prepares playback from the given frame, with the given sound track
bool Unk8025716C::fn_80257CEC(s32 frame, s32 track) {
    if (!_6C || _69 != 2) {
        return false;
    }
    if (!fn_802578F8()) {
        fn_802576E8();
        return false;
    }
    _69 = 3;
    if (frame > 0) {
        if (mOffsetDataOffset == 0) {
            return false;
        }
        if (mNumFrames > frame) {
            if (!GSfsys::readFsysStream(_0,
                                        0,
                                        sWorkBuffer,
                                        32,
                                        mOffsetDataOffset + (frame - 1) * 4,
                                        (GSfsysCallback)fn_80257CA8,
                                        (u32)this,
                                        frame)) {
                return false;
            }
        } else {
            return false;
        }
    } else {
        sWorkBuffer[0] = 0;
        sWorkBuffer[1] = mFirstFrameSize;
        fn_80257CA8(0, this, 0);
    }
    if (_6B) {
        if (track < 0 || track >= mAudioInfo.mNumTracks) {
            return false;
        }
        _BC = track;
    }
    _A0 = 0;
    _B8 = 0;
    _9C = 0;
    return true;
}

// TODO Name: starts the threads, called when a movie in memory is read
void Unk8025716C::fn_80257E4C(u32 fsysId, Unk8025716C *player, u32 param2) {
    player->_198 = (u8 *)param2;
    if (!player->_6D) {
        player->fn_8025A710();
    }
    if (player->_6B) {
        player->fn_8025AD84();
    }
    player->fn_8025B164();
    player->_C0 = -1;
    player->_C4 = 0;
    player->_C8 = NULL;
    player->_CC = NULL;
    player->fn_80257BEC();
    player->fn_8025B200();
    if (player->_6B) {
        player->fn_8025AE20();
    }
    if (!player->_6D) {
        player->fn_8025A7A8();
    }
    player->_68 = player->_69 = 7;
    player->_6A = 0;
    if (player->_6B) {
        player->fn_80258280();
    }
}

// TODO Name: starts to read the movie
bool Unk8025716C::fn_80257F20() {
    if (!_6C || _69 != 5) {
        return false;
    }
    _69 = 6;
    if (_6D) {
        if (!GSfsys::readFsysStream(_0,
                                    0,
                                    _78,
                                    _7C,
                                    mMovieDataOffset,
                                    (GSfsysCallback)fn_80257E4C,
                                    (u32)this,
                                    (u32)(_78 + _84 - mMovieDataOffset))) {
            return false;
        }
    } else {
        fn_80257E4C(0, this, 0);
    }
    return true;
}

// TODO Name: starts or continues playback
bool Unk8025716C::fn_80257FC4() {
    if (!_6C) {
        return false;
    }
    if (_69 != 7 && _69 != 10) {
        return _69 == 8;
    }
    if (_69 == 10 && _6B) {
        fn_802585C4();
    }
    AXVPB *left;
    AXVPB *right;
    _A0 = 0;
    _B8 = 0;
    _9C = 0;
    _69 = 8;
    _B0 = 0;
    _B4 = 0;
    _A8 = -1;
    fn_802590C0(&left, &right);
    if (left != NULL) {
        MIXSetInput(left, 0);
        MIXSetFader(left, 0);
    }
    if (right != NULL) {
        MIXSetInput(right, 0);
        MIXSetFader(right, 0);
    }
    return true;
}

// TODO Name: stops playback
void Unk8025716C::fn_802580C0() {
    if (!_6C || _69 == 0) {
        return;
    }
    _69 = _6A = 0;
    if (!_6D) {
        fn_8025A7BC();
        _70 = true;
        GSfsys::cancelFsysLoad(_0);
    }
    fn_8025B214();
    if (_6B) {
        fn_80259054();
        fn_8025AE34();
    }
    fn_80258224();
    _75 = 0;
    _76 = 0;
}

// TODO Name: draws the current picture, and returns the number of its frame or -1
s32 Unk8025716C::fn_80258168() {
    if (!_6C || _69 == 0 || _C8 == NULL) {
        return -1;
    }
    fn_8025A434(_C8->_0, _C8->_4, _C8->_8, mVideoInfo.mWidth, mVideoInfo.mHeight, _74);
    s32 frame = (_C8->_C + _90) % mNumFrames;
    _1F8 = GSrender::sInstance->fn_8023B948(this);
    return frame;
}

// TODO Name: state of the player
u32 Unk8025716C::fn_8025821C() {
    return _69;
}

// TODO Name: waits until the pictures are drawn, and frees the ones that are not shown any more
void Unk8025716C::fn_80258224() {
    GSrender::sInstance->fn_8023B88C(_1F8);
    _1F8 = 0;
    while (true) {
        Unk8025B5DC *picture = fn_802571A0();
        if (picture == NULL) {
            break;
        }
        fn_8025B60C(picture);
    }
}

// TODO Name: sets up the voices
bool Unk8025716C::fn_80258280() {
    AXPBADDR addr;
    u32 start;
    u32 end;
    u32 size = VOICE_BUFFER_LENGTH(mAudioInfo.mFrequency) * sizeof(s16);
    _1A0 = AXAcquireVoice(31, NULL, 0);
    if (_1A0 == NULL) {
        return false;
    }
    if (mAudioInfo.mNumChannels == 2) {
        MIXInitChannel(_1A0, 0, 0, -904, -904, -904, 0, 127, 0);
    } else {
        MIXInitChannel(_1A0, 0, 0, -904, -904, -904, 64, 127, 0);
    }
    start = OSCachedToPhysical(_1A8) / 2;
    end = (OSCachedToPhysical(_1A8) + size) / 2 - 1;
    addr.loopFlag = TRUE;
    addr.format = AX_SAMPLE_FORMAT_PCM_S16;
    addr.loopAddressHi = start >> 16;
    addr.loopAddressLo = start & 0xFFFF;
    addr.endAddressHi = end >> 16;
    addr.endAddressLo = end & 0xFFFF;
    addr.currentAddressHi = start >> 16;
    addr.currentAddressLo = start & 0xFFFF;
    AXSetVoiceAddr(_1A0, &addr);
    if (mAudioInfo.mFrequency == AX_SAMPLE_RATE) {
        AXSetVoiceSrcType(_1A0, 0);
    } else {
        AXSetVoiceSrcType(_1A0, 3);
        AXSetVoiceSrcRatio(_1A0, mAudioInfo.mFrequency / 32000.0);
    }
    if (mAudioInfo.mNumChannels == 2) {
        _1A4 = AXAcquireVoice(31, NULL, 0);
        if (_1A4 == NULL) {
            MIXReleaseChannel(_1A0);
            AXFreeVoice(_1A0);
            _1A0 = NULL;
            return false;
        }
        MIXInitChannel(_1A4, 0, 0, -904, -904, -904, 127, 127, 0);
        start = OSCachedToPhysical(_1AC) / 2;
        end = (OSCachedToPhysical(_1AC) + size) / 2 - 1;
        addr.loopFlag = TRUE;
        addr.format = AX_SAMPLE_FORMAT_PCM_S16;
        addr.loopAddressHi = start >> 16;
        addr.loopAddressLo = start & 0xFFFF;
        addr.endAddressHi = end >> 16;
        addr.endAddressLo = end & 0xFFFF;
        addr.currentAddressHi = start >> 16;
        addr.currentAddressLo = start & 0xFFFF;
        AXSetVoiceAddr(_1A4, &addr);
        if (mAudioInfo.mFrequency == AX_SAMPLE_RATE) {
            AXSetVoiceSrcType(_1A4, 0);
        } else {
            AXSetVoiceSrcType(_1A4, 3);
            AXSetVoiceSrcRatio(_1A4, mAudioInfo.mFrequency / 32000.0);
        }
    }
    _1D8 = 0;
    _1DC = 0;
    _1E8 = 0;
    _1F0 = 0;
    if (mAudioInfo.mNumChannels == 2) {
        fn_80258CC8(_1A8, _1AC, size / 2);
        DCFlushRange(_1A8, size);
        DCFlushRange(_1AC, size);
    } else {
        fn_80258CC8(_1A8, NULL, size / 2);
        DCFlushRange(_1A8, size);
    }
    _1E0 = OSCachedToPhysical(_1A8) / 2;
    return true;
}

// TODO Name: moves the samples that are not played yet to the start of the voice buffers, and fills the rest
void Unk8025716C::fn_802585C4() {
    s16 *source;
    s16 *left;
    u32 count;
    u32 size;
    u32 played;
    u32 written;
    u32 length;
    int i;
    length = VOICE_BUFFER_LENGTH(mAudioInfo.mFrequency);
    if (_1E8 == _1F0) {
        _1F0 = 0;
        if (mAudioInfo.mNumChannels == 2) {
            fn_80258CC8(_1A8, _1AC, length);
        } else {
            fn_80258CC8(_1A8, NULL, length);
        }
    } else {
        played = _1E8 % length;
        written = _1F0 % length;
        if (written == 0) {
            written = length;
        }
        if (played < written) {
            source = _1A8 + played;
            size = (written - played) * sizeof(s16);
            memcpy(_1A8, source, size);
            if (mAudioInfo.mNumChannels == 2) {
                memcpy(_1AC, _1AC + played, size);
            }
            i = _1D8;
            while (i != _1DC) {
                _1B0[i] = _1B0[i] % length - played;
                i++;
                if (i >= 5) {
                    i = 0;
                }
            }
            count = length - size / 2;
            _1F0 = length - count;
            left = _1A8 + size / 2;
            if (mAudioInfo.mNumChannels == 2) {
                fn_80258CC8(left, _1AC + size / 2, count);
            } else {
                fn_80258CC8(left, NULL, count);
            }
        } else {
            memcpy(sWorkBuffer, _1A8, length / 4);
            source = _1A8 + played;
            size = (length - played) * sizeof(s16);
            memcpy(_1A8, source, size);
            memcpy(_1A8 + size / 2, sWorkBuffer, length / 4);
            if (mAudioInfo.mNumChannels == 2) {
                memcpy(sWorkBuffer, _1AC, length / 4);
                memcpy(_1AC, _1AC + played, size);
                memcpy(_1AC + size / 2, sWorkBuffer, length / 4);
            }
            i = _1D8;
            while (i != _1DC) {
                u64 end = _1B0[i] % length;
                if (end > length / 2) {
                    _1B0[i] = end - played;
                } else {
                    _1B0[i] = end + (length - played);
                }
                i++;
                if (i >= 5) {
                    i = 0;
                }
            }
            count = played - written;
            left = _1A8 + length - played + written;
            _1F0 = length - count;
            if (mAudioInfo.mNumChannels == 2) {
                fn_80258CC8(left, _1AC + length - played + written, count);
            } else {
                fn_80258CC8(left, NULL, count);
            }
        }
    }
    _1E8 = 0;
    if (mAudioInfo.mNumChannels == 2) {
        DCFlushRange(_1AC, length * sizeof(s16));
        AXSetVoiceCurrentAddr(_1A4, OSCachedToPhysical(_1AC) / 2);
    }
    DCFlushRange(_1A8, length * sizeof(s16));
    AXSetVoiceCurrentAddr(_1A0, OSCachedToPhysical(_1A8) / 2);
    _1E0 = OSCachedToPhysical(_1A8) / 2;
}

// TODO Name: queues the sample at which a sound buffer ends
void Unk8025716C::fn_802589B4(u64 end) {
    _1B0[_1DC] = end;
    if (++_1DC >= 5) {
        _1DC = 0;
    }
}

// TODO Name: counts the sound buffers that end before the given sample
void Unk8025716C::fn_802589E8(u64 played) {
    while (_1D8 != _1DC) {
        if (played < _1B0[_1D8]) {
            return;
        }
        if (++_1D8 >= 5) {
            _1D8 = 0;
        }
        _C4++;
    }
}

// TODO Name: copies decoded sound, and returns how many samples; the status is 1 when the sound buffer is used up,
// and 2 when there is none
u32 Unk8025716C::fn_80258A4C(s16 *left, s16 *right, u32 count, s32 *status) {
    u32 result;
    if (_CC == NULL) {
        if ((_CC = fn_8025B0F8()) == NULL) {
            *status = 2;
            return 0;
        }
    }
    if (_CC->_8 != 0) {
        u32 n = _CC->_8;
        if (n >= count) {
            n = count;
        }
        u32 i;
        s16 *source = _CC->_4;
        result = n;
        if (right == NULL) {
            for (i = 0; i < n; i++) {
                *left++ = source[1];
                source += 2;
            }
        } else {
            for (i = 0; i < n; i++) {
                *right++ = source[0];
                *left++ = source[1];
                source += 2;
            }
        }
        _CC->_8 -= n;
        _CC->_4 = source;
        if (_CC->_8 == 0) {
            fn_8025B0C4(_CC);
            _CC = NULL;
            *status = 1;
        } else {
            *status = 0;
        }
    }
    return result;
}

// TODO Name: fills a part of the voice buffers, with silence when no sound is decoded
void Unk8025716C::fn_80258CC8(s16 *left, s16 *right, u32 count) {
    s32 status;
    u64 written = _1F0;
    u32 remaining = count;
    s16 *l = left;
    s16 *r = right;
    while (true) {
        u32 copied = fn_80258A4C(l, r, remaining, &status);
        written += copied;
        if (status == 0) {
            break;
        }
        if (status == 1) {
            remaining -= copied;
            l += copied;
            if (r != NULL) {
                r += copied;
            }
            fn_802589B4(written);
        } else {
            memset(l, 0, remaining * sizeof(s16));
            if (r != NULL) {
                memset(r, 0, remaining * sizeof(s16));
            }
            break;
        }
    }
    _1F0 += count;
}

// TODO Name: follows the voices, and fills the half of the voice buffers that is played
void Unk8025716C::fn_80258DB4() {
    AXVPB *voice = _1A0;
    if ((voice != NULL || _1A4 != NULL) && _6A == 8) {
        u32 length = VOICE_BUFFER_LENGTH(mAudioInfo.mFrequency);
        u32 current = (voice->pb.addr.currentAddressHi << 16) | voice->pb.addr.currentAddressLo;
        u32 played;
        if (current >= _1E0) {
            played = current - _1E0;
        } else {
            u32 start = OSCachedToPhysical(_1A8) / 2;
            played = start + length - _1E0;
            played += current - start;
        }
        _1E8 += played;
        fn_802589E8(_1E8);
        u32 middle = OSCachedToPhysical(_1A8) / 2 + length / 2;
        if (current < _1E0) {
            fn_80258EF8(true);
        }
        if (current >= middle && _1E0 < middle) {
            fn_80258EF8(false);
        }
        _1E0 = current;
    }
}

// TODO Name: fills a half of the voice buffers
void Unk8025716C::fn_80258EF8(bool secondHalf) {
    u32 count = VOICE_BUFFER_LENGTH(mAudioInfo.mFrequency) / 2;
    s16 *left;
    s16 *right;
    if (secondHalf) {
        left = _1A8 + count;
        right = _1AC + count;
    } else {
        left = _1A8;
        right = _1AC;
    }
    if (mAudioInfo.mNumChannels == 2) {
        fn_80258CC8(left, right, count);
        DCFlushRange(left, count * sizeof(s16));
        DCFlushRange(right, count * sizeof(s16));
    } else {
        fn_80258CC8(left, NULL, count);
        DCFlushRange(left, count * sizeof(s16));
    }
}

// TODO Name: starts the voices
void Unk8025716C::fn_80259000() {
    if (_1A0 != NULL) {
        AXSetVoiceState(_1A0, AX_VOICE_RUN);
    }
    if (_1A4 != NULL) {
        AXSetVoiceState(_1A4, AX_VOICE_RUN);
    }
}

// TODO Name: frees the voices
void Unk8025716C::fn_80259054() {
    if (_1A0 != NULL) {
        MIXReleaseChannel(_1A0);
        AXFreeVoice(_1A0);
        _1A0 = NULL;
    }
    if (_1A4 != NULL) {
        MIXReleaseChannel(_1A4);
        AXFreeVoice(_1A4);
        _1A4 = NULL;
    }
}

// TODO Name: gets the voices
void Unk8025716C::fn_802590C0(AXVPB **left, AXVPB **right) {
    *left = _1A0;
    *right = _1A4;
}

// TODO Name: sound frame callback
void Unk8025716C::fn_802590D4() {
    BOOL enabled = OSEnableInterrupts();
    if (sOldAXCallback != NULL) {
        sOldAXCallback();
    }
    Unk8025716C *player = sPlayers;
    for (int i = 0; i < sNumPlayers; i++, player++) {
        if (player->_6C) {
            player->fn_80258DB4();
        }
    }
    MIXUpdateSettings();
    OSRestoreInterrupts(enabled);
}

GSmovieModule::GSmovieModule(u32 numPlayers) : GSrenderModule("movie"), _10(0), _14(0), _18(NULL) {
    sMovieModule = this;
    if (!THPInit()) {
        return;
    }
    sPlayers = new Unk8025716C[numPlayers];
    memset(sPlayers, 0, numPlayers * sizeof(Unk8025716C));
    sNumPlayers = numPlayers;
    for (u32 i = 0; i < numPlayers; i++) {
        OSInitMessageQueue(&sPlayers[i]._2E4, sPlayers[i]._304, 3);
    }
    sOldRetraceCallback = NULL;
    sOldAXCallback = NULL;
    sInitialized = false;
}

GSmovieModule::~GSmovieModule() {
    if (sPlayers != NULL) {
        delete[] sPlayers;
        sPlayers = NULL;
        sNumPlayers = 0;
    }
    fn_80259390();
    sMovieModule = NULL;
}

// TODO Name: sets up the sound mixer and the callbacks
bool GSmovieModule::fn_802592DC() {
    if (sInitialized) {
        return true;
    }
    MIXInit();
    u32 numVoices = AXGetMaxVoices();
    if (numVoices == 0) {
        numVoices = 2;
    }
    _18 = GSmem::allocFromHeapAndClear(gUnkHeap2, numVoices * MIX_CHANNEL_SIZE);
    if (_18 == NULL) {
        return false;
    }
    MIXInitSpecifyMem(_18);
    MIXSetSoundMode(1);
    GScache::fn_801DB9FC();
    VIRetraceCallback oldCallback = GSrender::sInstance->getRetraceCallback();
    GSrender::sInstance->setRetraceCallback(Unk8025716C::fn_802571E0);
    sOldRetraceCallback = oldCallback;
    sOldAXCallback = AXRegisterCallback(Unk8025716C::fn_802590D4);
    sInitialized = true;
    return true;
}

// TODO Name: undoes fn_802592DC
void GSmovieModule::fn_80259390() {
    if (sInitialized) {
        GScache::fn_801DBA8C();
        GSrender::sInstance->setRetraceCallback(sOldRetraceCallback);
        sOldRetraceCallback = NULL;
        AXRegisterCallback(sOldAXCallback);
        sOldAXCallback = NULL;
        MIXQuit();
        GSmem::freeToHeap(gUnkHeap2, _18);
        _18 = NULL;
        sInitialized = false;
    }
}

// TODO Name: sets the sound mode of the mixer
void fn_80259408(bool stereo) {
    if (!stereo) {
        MIXSetSoundMode(0);
    } else {
        MIXSetSoundMode(1);
    }
}

// TODO Name: finds the player of a movie
Unk8025716C *fn_80259420(u32 fsysId) {
    Unk8025716C *player = sPlayers;
    for (int i = 0; i < sNumPlayers; i++, player++) {
        if (player->_6C && player->_0 == fsysId) {
            return player;
        }
    }
    return NULL;
}

void GSmovieModule::update(f32 deltaTime) {
    Unk8025716C *player = sPlayers;
    for (int i = 0; i < sNumPlayers; i++, player++) {
        if (player->_6C) {
            if (player->_69 == 11) {
                player->fn_802576E8();
            } else {
                bool success = true;
                switch (player->_69) {
                    case 2: success = player->fn_80257CEC(0, 0); break;
                    case 4:
                        if (player->_A0 == 0) {
                            player->_69 = 5;
                        } else {
                            player->_A0--;
                        }
                        break;
                    case 5: success = player->fn_80257F20(); break;
                    case 7: success = player->fn_80257FC4(); break;
                    case 8: player->fn_80258224(); break;
                }
                if (!success) {
                    player->fn_802580C0();
                }
            }
        }
    }
}

void GSmovieModule::fn_80236AE4(GScamera *camera) {
    u32 pass;
    Unk8025716C *player;
    GStexture *texture;
    int i;
    bool first;
    bool viewportChanged;
    bool drawn;
    if (!GSrenderTarget::getActiveTarget()) {
        pass = 0;
    } else {
        pass = GSrenderTarget::getActiveTarget()->fn_getCurrentKey();
    }

    player = sPlayers;
    first = true;
    viewportChanged = false;
    drawn = false;
    for (i = 0; i < sNumPlayers; i++, player++) {
        if (player->_6C && player->_6F && player->_69 == 8) {
            texture = player->_1FC;
            if (texture != NULL) {
                if (pass != _10) {
                    continue;
                }
                u16 width = texture->getWidth();
                u16 height = texture->getHeight();
                GSrender::sInstance->fn_80235204(1, 0.0f, 0.0f, u16tof32(width), u16tof32(height));
                GSrender::sInstance->fn_80235178(1, 0, 0, width, height);
                viewportChanged = true;
            } else if (pass != _14) {
                continue;
            }
            if (first) {
                fn_80259AA4();
                first = false;
            }
            player->fn_80258168();
            if (texture != NULL) {
                GSrender::sInstance->setEfbUpdate(true, true, true);
                GSrender::sInstance->fn_8023F5E8(texture, texture->getTextureFormat(), 0, 1);
                drawn = true;
            }
        }
    }
    if (viewportChanged) {
        GSrender::sInstance->fn_80235204(0, 0.0f, 0.0f, 640.0f, 480.0f);
        GSrender::sInstance->fn_80235178(0, 0, 0, 640, 480);
    }
    if (drawn) {
        GSrender::sInstance->setFlag(GS_RENDER_INVALIDATE_TEXTURE_CACHE | (1 << 2));
    }
}

// TODO Name: opens a movie
void fn_80259798(u32 fsysId, bool param2, bool inMemory, bool loop, GStexture *texture) {
    fn_80259420(fsysId);
    Unk8025716C *player = sPlayers;
    for (int i = 0; i < sNumPlayers; i++, player++) {
        if (!player->_6C) {
            if (player->fn_802575E4(fsysId, param2, inMemory, loop, texture)) {
                if (!sMovieModule->fn_802592DC()) {
                    player->fn_802576E8();
                }
            }
            break;
        }
    }
}

// TODO Name: closes a movie
void fn_80259844(u32 fsysId) {
    Unk8025716C *player = fn_80259420(fsysId);
    if (player != NULL) {
        player->fn_802576E8();
        player = sPlayers;
        for (int i = 0; i < sNumPlayers; i++, player++) {
            if (player->_6C) {
                return;
            }
        }
        sMovieModule->fn_80259390();
    }
}

// TODO Name: plays a movie from the start
void fn_802598A0(u32 fsysId) {
    Unk8025716C *player = fn_80259420(fsysId);
    if (player != NULL) {
        player->_69 = player->_68;
        player->_71 = true;
    }
}

// TODO Name: whether a movie is playing
bool fn_802598D8(u32 fsysId) {
    Unk8025716C *player = fn_80259420(fsysId);
    if (player == NULL) {
        return false;
    }
    u32 state = player->fn_8025821C();
    return state != 0 && state != 9 && state != 11;
}

// TODO Name: does nothing. Called by 800097D8 when the HOME menu opens, and by fn_80007090 of main.cpp when it reports
// a disc error.
void fn_80259930() {}

// TODO Name: does nothing. Called by 800097D8 when the HOME menu closes, and by fn_80007164 of main.cpp when it clears
// the disc error.
void fn_80259934() {}

// TODO Name: 1 when a movie is playing, 0 when it is over, and -1 after an error
s32 fn_80259938(u32 fsysId) {
    Unk8025716C *player = fn_80259420(fsysId);
    if (player == NULL || !player->_6C || player->_69 == 11) {
        return -1;
    }
    if (player->_69 == 0 || player->_69 == 9) {
        return 0;
    }
    return 1;
}

// TODO Name: buffer for the header of a movie
void *fn_8025999C(u32 fsysId, u32 fileId) {
    Unk8025716C *player = fn_80259420(fsysId);
    if (player != NULL) {
        return player->mMagic;
    }
    return NULL;
}

// TODO Name: checks the header of a movie, called when it is read
void fn_802599D0(u32 fsysId, u32 fileId) {
    Unk8025716C *player = fn_80259420(fsysId);
    if (player != NULL) {
        player->_6B = false;
        if (strcmp(player->mMagic, "THP") == 0 && player->mVersion == 0x11000) {
            for (u32 i = 0; i < player->mNumComponents; i++) {
                switch (player->mFrameComp[i]) {
                    case 0:  break;
                    case 1:  player->_6B = true; break;
                    default: return;
                }
            }
            player->_68 = player->_69 = 2;
        }
    }
}
