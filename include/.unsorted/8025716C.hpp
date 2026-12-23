#pragma once

#include <revolution/os.h>
#include <revolution/types.h>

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

// Player of THP movies, the THPPlayer of the SDK samples turned into a class.
// size: >= 0x3D8
class Unk8025716C {
public:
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

    /* 0x000 */ u32 _0; // fsys archive that holds the movie
    /* 0x004 */ u8 _unk4[0x8];
    /* 0x00C */ u32 mBufSize; // size of the largest frame
    /* 0x010 */ u8 _unk10[0x8];
    /* 0x018 */ u32 mNumFrames;
    /* 0x01C */ u8 _unk1C[0x4];
    /* 0x020 */ u32 mMovieDataSize;
    /* 0x024 */ u8 _unk24[0x8];
    /* 0x02C */ u32 mMovieDataOffset;
    /* 0x030 */ u8 _unk30[0x4];
    /* 0x034 */ u32 mNumComponents;
    /* 0x038 */ u8 mFrameComp[16]; // type of each component of a frame, 0 for the picture and 1 for sound
    /* 0x048 */ u8 _unk48[0x1C];
    /* 0x064 */ void *_64; // work area of the picture decoder
    /* 0x068 */ u8 _unk68[0x1];
    /* 0x069 */ u8 _69;
    /* 0x06A */ u8 _6A;
    /* 0x06B */ bool _6B; // whether the movie has sound
    /* 0x06C */ u8 _unk6C[0x2];
    /* 0x06E */ bool _6E; // whether the movie loops
    /* 0x06F */ u8 _unk6F[0x1];
    /* 0x070 */ bool _70;
    /* 0x071 */ bool _71; // whether to read from the first frame again
    /* 0x072 */ u8 _unk72[0x3];
    /* 0x075 */ s8 _75;  // -1 after a read error
    /* 0x076 */ s16 _76; // result of the picture decoder
    /* 0x078 */ u8 *_78; // read buffer, or first frame of the loop for a movie in memory
    /* 0x07C */ u32 _7C; // size of the read buffer
    /* 0x080 */ u32 _80; // 1 when a read is over
    /* 0x084 */ u32 _84; // offset of the first frame to play
    /* 0x088 */ u32 _88; // offset of the next read
    /* 0x08C */ u32 _8C; // size of the first frame to play
    /* 0x090 */ u32 _90; // number of the first frame to play
    /* 0x094 */ u32 _94; // size of the next frame
    /* 0x098 */ u32 _98; // size of the frames read
    /* 0x09C */ u32 _9C; // number of frames read
    /* 0x0A0 */ s32 _A0; // number of pictures to skip
    /* 0x0A4 */ u8 _unkA4[0x14];
    /* 0x0B8 */ s32 _B8; // number of pictures decoded
    /* 0x0BC */ u32 _BC; // sound track to play
    /* 0x0C0 */ s32 _C0; // number of the picture to show
    /* 0x0C4 */ u8 _unkC4[0xD4];
    /* 0x198 */ u8 *_198; // frames of a movie in memory, NULL when it is read from the disc
    /* 0x19C */ u8 _unk19C[0x64];
    /* 0x200 */ GSthreadHandle *_200; // read thread
    /* 0x204 */ GSthreadHandle *_204; // picture decoding thread
    /* 0x208 */ GSthreadHandle *_208; // sound decoding thread
    /* 0x20C */ OSMessageQueue _20C;  // free frames
    /* 0x22C */ OSMessage _22C[10];
    /* 0x254 */ OSMessageQueue _254; // frames for the sound decoding thread
    /* 0x274 */ OSMessage _274[10];
    /* 0x29C */ OSMessageQueue _29C; // frames for the picture decoding thread
    /* 0x2BC */ OSMessage _2BC[10];
    /* 0x2E4 */ u8 _unk2E4[0x2C];
    /* 0x310 */ OSMessageQueue _310; // free pictures
    /* 0x330 */ OSMessage _330[3];
    /* 0x33C */ OSMessageQueue _33C; // decoded pictures
    /* 0x35C */ OSMessage _35C[3];
    /* 0x368 */ OSMessageQueue _368; // free sound buffers
    /* 0x388 */ OSMessage _388[6];
    /* 0x3A0 */ OSMessageQueue _3A0; // decoded sound buffers
    /* 0x3C0 */ OSMessage _3C0[6];
};
