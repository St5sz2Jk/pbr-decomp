#pragma once

#include "gs/render/GSrenderModule.hpp"

#include <revolution/ax.h>
#include <revolution/os.h>
#include <revolution/types.h>

class GStexture;
struct GSthreadHandle;

// A frame read from the movie.
// size: 0x8
struct Unk8025ACEC {
    /* 0x0 */ u8 *_0; // data of the frame, starting with the size of the next one
    /* 0x4 */ u32 _4; // frame number, counted from the start of playback
};

// A decoded picture.
// size: 0x10
struct Unk8025B5DC {
    /* 0x0 */ void *_0; // Y texture
    /* 0x4 */ void *_4; // U texture
    /* 0x8 */ void *_8; // V texture
    /* 0xC */ u32 _C;   // frame number
};

// A buffer of decoded sound.
// size: 0xC
struct Unk8025B094 {
    /* 0x0 */ s16 *_0; // start of the buffer
    /* 0x4 */ s16 *_4; // next sample to play
    /* 0x8 */ u32 _8;  // samples left
};

// Same layout as THPVideoInfo of the SDK
// size: 0xC
struct Unk8025716C_48 {
    /* 0x0 */ u32 mWidth;
    /* 0x4 */ u32 mHeight;
    /* 0x8 */ u32 mType; // bit 0 to start on the field above, bit 1 on the field below
};

// Same layout as THPAudioInfo of the SDK
// size: 0x10
struct Unk8025716C_54 {
    /* 0x0 */ u32 mNumChannels;
    /* 0x4 */ u32 mFrequency;
    /* 0x8 */ u32 mNumSamples;
    /* 0xC */ u32 mNumTracks;
};

// Player of THP movies, the THPPlayer of the SDK samples turned into a class.
// size: 0x3D8
class Unk8025716C {
public:
    // .unsorted/8025716C
    bool fn_8025716C(Unk8025B5DC *picture);
    Unk8025B5DC *fn_802571A0();
    static void fn_802571E0(u32 retraceCount);
    bool fn_80257464();
    bool fn_802574C8();
    bool fn_802575E4(u32 fsysId, bool param2, bool inMemory, bool loop, GStexture *texture);
    void fn_802576E8();
    u32 fn_802577A4();
    bool fn_802578F8();
    void fn_80257BEC();
    static void fn_80257CA8(u32 fsysId, Unk8025716C *player, u32 param2);
    bool fn_80257CEC(s32 frame, s32 track);
    static void fn_80257E4C(u32 fsysId, Unk8025716C *player, u32 param2);
    bool fn_80257F20();
    bool fn_80257FC4();
    void fn_802580C0();
    s32 fn_80258168();
    u32 fn_8025821C();
    void fn_80258224();
    bool fn_80258280();
    void fn_802585C4();
    void fn_802589B4(u64 end);
    void fn_802589E8(u64 played);
    u32 fn_80258A4C(s16 *left, s16 *right, u32 count, s32 *status);
    void fn_80258CC8(s16 *left, s16 *right, u32 count);
    void fn_80258DB4();
    void fn_80258EF8(bool secondHalf);
    void fn_80259000();
    void fn_80259054();
    void fn_802590C0(AXVPB **left, AXVPB **right);
    static void fn_802590D4();

    // .unsorted/8025A710
    BOOL fn_8025A710();
    void fn_8025A7A8();
    void fn_8025A7BC();
    static void fn_8025A850(u32 fsysId, Unk8025716C *player, u32 param2);
    void fn_8025A880(Unk8025ACEC *frame);
    static void *fn_8025A984(void *param);
    Unk8025ACEC *fn_8025AC88();
    void fn_8025ACE0(Unk8025ACEC *frame);
    Unk8025ACEC *fn_8025ACEC();
    void fn_8025AD1C(Unk8025ACEC *frame);
    Unk8025ACEC *fn_8025AD28();
    void fn_8025AD58(Unk8025ACEC *frame);

    // .unsorted/8025AD84
    BOOL fn_8025AD84();
    void fn_8025AE20();
    void fn_8025AE34();
    static void *fn_8025AE7C(void *param);
    static void *fn_8025AEF8(void *param);
    void fn_8025AFDC(Unk8025ACEC *frame);
    Unk8025B094 *fn_8025B094();
    bool fn_8025B0C4(Unk8025B094 *buffer);
    Unk8025B094 *fn_8025B0F8();
    void fn_8025B138(Unk8025B094 *buffer);

    // .unsorted/8025B164
    BOOL fn_8025B164();
    void fn_8025B200();
    void fn_8025B214();
    static void *fn_8025B25C(void *param);
    static void *fn_8025B368(void *param);
    s32 fn_8025B4E0(Unk8025ACEC *frame);
    Unk8025B5DC *fn_8025B5DC();
    bool fn_8025B60C(Unk8025B5DC *picture);
    Unk8025B5DC *fn_8025B640();
    void fn_8025B680(Unk8025B5DC *picture);

    /* 0x000 */ u32 _0;         // fsys archive that holds the movie
    /* 0x004 */ char mMagic[4]; // "THP"
    /* 0x008 */ u32 mVersion;
    /* 0x00C */ u32 mBufSize; // size of the largest frame
    /* 0x010 */ u32 mAudioMaxSamples;
    /* 0x014 */ f32 mFrameRate;
    /* 0x018 */ u32 mNumFrames;
    /* 0x01C */ u32 mFirstFrameSize;
    /* 0x020 */ u32 mMovieDataSize;
    /* 0x024 */ u32 mCompInfoDataOffset;
    /* 0x028 */ u32 mOffsetDataOffset;
    /* 0x02C */ u32 mMovieDataOffset;
    /* 0x030 */ u32 mFinalFrameDataOffset;
    /* 0x034 */ u32 mNumComponents;
    /* 0x038 */ u8 mFrameComp[16]; // type of each component of a frame, 0 for the picture and 1 for sound
    /* 0x048 */ Unk8025716C_48 mVideoInfo;
    /* 0x054 */ Unk8025716C_54 mAudioInfo;
    /* 0x064 */ void *_64; // work area of the picture decoder
    /* 0x068 */ u8 _68;    // state to go back to when playback starts again
    /* 0x069 */ u8 _69;    // state
    /* 0x06A */ u8 _6A;    // state of the callbacks
    /* 0x06B */ bool _6B;  // whether the movie has sound
    /* 0x06C */ bool _6C;  // whether the player is open
    /* 0x06D */ bool _6D;  // whether the whole movie is read to memory
    /* 0x06E */ bool _6E;  // whether the movie loops
    /* 0x06F */ bool _6F;  // whether the movie is drawn
    /* 0x070 */ bool _70;
    /* 0x071 */ bool _71; // whether to read from the first frame again
    /* 0x072 */ u8 _unk72[0x2];
    /* 0x074 */ bool _74;         // whether the movie is widescreen
    /* 0x075 */ s8 _75;           // -1 after a read error
    /* 0x076 */ s16 _76;          // result of the picture decoder
    /* 0x078 */ u8 *_78;          // read buffer, or first frame of the loop for a movie in memory
    /* 0x07C */ u32 _7C;          // size of the read buffer
    /* 0x080 */ volatile u32 _80; // 1 when a read is over, set by the callback of the read
    /* 0x084 */ u32 _84;          // offset of the first frame to play
    /* 0x088 */ u32 _88;          // offset of the next read
    /* 0x08C */ u32 _8C;          // size of the first frame to play
    /* 0x090 */ u32 _90;          // number of the first frame to play
    /* 0x094 */ u32 _94;          // size of the next frame
    /* 0x098 */ u32 _98;          // size of the frames read
    /* 0x09C */ u32 _9C;          // number of frames read
    /* 0x0A0 */ s32 _A0;          // number of pictures to skip
    /* 0x0A8 */ s64 _A8;          // retraces since the start of playback
    /* 0x0B0 */ s32 _B0;          // number of the frame shown at the last retrace
    /* 0x0B4 */ s32 _B4;          // number of the frame to show
    /* 0x0B8 */ s32 _B8;          // number of pictures decoded
    /* 0x0BC */ u32 _BC;          // sound track to play
    /* 0x0C0 */ s32 _C0;          // number of the picture to show
    /* 0x0C4 */ s32 _C4;          // number of sound buffers played
    /* 0x0C8 */ Unk8025B5DC *_C8; // picture shown
    /* 0x0CC */ Unk8025B094 *_CC; // sound buffer that is played
    /* 0x0D0 */ Unk8025ACEC _D0[10];
    /* 0x120 */ Unk8025B5DC _120[3];
    /* 0x150 */ Unk8025B094 _150[6];
    /* 0x198 */ u8 *_198;             // frames of a movie in memory, NULL when it is read from the disc
    /* 0x19C */ void *_19C;           // memory of all buffers
    /* 0x1A0 */ AXVPB *_1A0;          // left voice, or the only one
    /* 0x1A4 */ AXVPB *_1A4;          // right voice
    /* 0x1A8 */ s16 *_1A8;            // buffer of the left voice
    /* 0x1AC */ s16 *_1AC;            // buffer of the right voice
    /* 0x1B0 */ u64 _1B0[5];          // sample at which each queued sound buffer ends
    /* 0x1D8 */ s32 _1D8;             // first entry of _1B0
    /* 0x1DC */ s32 _1DC;             // end of _1B0
    /* 0x1E0 */ u32 _1E0;             // address that the voice had reached at the last callback
    /* 0x1E8 */ u64 _1E8;             // number of samples played
    /* 0x1F0 */ u64 _1F0;             // number of samples written to the voice buffers
    /* 0x1F8 */ u32 _1F8;             // draw sync token
    /* 0x1FC */ GStexture *_1FC;      // texture to draw to, NULL for the screen
    /* 0x200 */ GSthreadHandle *_200; // read thread
    /* 0x204 */ GSthreadHandle *_204; // picture decoding thread
    /* 0x208 */ GSthreadHandle *_208; // sound decoding thread
    /* 0x20C */ OSMessageQueue _20C;  // free frames
    /* 0x22C */ OSMessage _22C[10];
    /* 0x254 */ OSMessageQueue _254; // frames for the sound decoding thread
    /* 0x274 */ OSMessage _274[10];
    /* 0x29C */ OSMessageQueue _29C; // frames for the picture decoding thread
    /* 0x2BC */ OSMessage _2BC[10];
    /* 0x2E4 */ OSMessageQueue _2E4; // pictures that are not shown any more
    /* 0x304 */ OSMessage _304[3];
    /* 0x310 */ OSMessageQueue _310; // free pictures
    /* 0x330 */ OSMessage _330[3];
    /* 0x33C */ OSMessageQueue _33C; // decoded pictures
    /* 0x35C */ OSMessage _35C[3];
    /* 0x368 */ OSMessageQueue _368; // free sound buffers
    /* 0x388 */ OSMessage _388[6];
    /* 0x3A0 */ OSMessageQueue _3A0; // decoded sound buffers
    /* 0x3C0 */ OSMessage _3C0[6];
};

// NOTE Name known from RTTI
// size: 0x1C
class GSmovieModule : public GSrenderModule {
public:
    GSmovieModule(u32 numPlayers);

    void set_10(u32 key) {
        _10 = key;
    }

    void set_14(u32 key) {
        _14 = key;
    }

    /* 0x08 */ virtual void update(f32 deltaTime);
    /* 0x10 */ virtual void fn_80236AE4(GScamera *camera);
    /* 0x14 */ virtual ~GSmovieModule();

    bool fn_802592DC();
    void fn_80259390();

    /* 0x10 */ u32 _10;   // render pass of the movies drawn to a texture
    /* 0x14 */ u32 _14;   // render pass of the movies drawn to the screen
    /* 0x18 */ void *_18; // memory of the sound mixer
};

void fn_80259408(bool stereo);
Unk8025716C *fn_80259420(u32 fsysId);
void fn_80259798(u32 fsysId, bool param2, bool inMemory, bool loop, GStexture *texture);
void fn_80259844(u32 fsysId);
void fn_802598A0(u32 fsysId);
bool fn_802598D8(u32 fsysId);
void fn_80259930();
void fn_80259934();
s32 fn_80259938(u32 fsysId);
void *fn_8025999C(u32 fsysId, u32 fileId);
void fn_802599D0(u32 fsysId, u32 fileId);
