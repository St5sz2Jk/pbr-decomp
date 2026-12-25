#pragma once

#include <nw4r/snd.h>
#include <revolution/mem.h>
#include <revolution/os.h>
#include <revolution/types.h>

#define SOUND_QUEUE_SIZE 16

// The sound system of the game, on top of nw4r::snd. The name comes from the file name in an assertion.
// size: 0xF0
struct GSsound {
    // A sound to start later.
    // size: 0xC
    struct Request {
        Request() : mState(0) {}
        ~Request() {}

        /* 0x0 */ int mState; // 0: free, 1: start after _8 frames, 2: choose a random number of frames first
        /* 0x4 */ u32 mSoundId;
        /* 0x8 */ u32 _8; // For state 2: the lower limit of the number in the high half, the upper one in the low half
    };

    GSsound();

    static GSsound *sInstance;

    static void fn_80254460(const char *path, MEMHeapHandle heap, u32 heapCount, u32 *heapSizes, int firstFreeHandle);
    static GSsound *fn_802544D0();
    static void fn_802544D8(nw4r::snd::OutputMode mode);

    bool fn_802545D0(const char *path, MEMHeapHandle heap, u32 heapCount, u32 *heapSizes, int firstFreeHandle);
    bool fn_8025463C(const char *path, MEMHeapHandle heap, u32 heapCount, u32 *heapSizes, int firstFreeHandle);
    void fn_802549D0();
    bool fn_80254A30(u32 group, int heap, u32 blockSize);
    void fn_80254AD0(int heap);
    u32 fn_80254B24(int heap);
    u32 fn_80254B80(int heap);
    u32 fn_80254C18(int heap);
    void fn_80254C74();
    int fn_80254E70(u32 soundId, int fadeFrames, int arg2, nw4r::snd::SoundStartable *startable);
    int fn_80254F9C(
        u32 soundId, int handle, int fadeFrames, int stopFrames, int arg4, nw4r::snd::SoundStartable *startable);
    int fn_802550F8(u32 soundId, int fadeFrames, int arg2, nw4r::snd::SoundStartable *startable);
    int fn_802552AC(u32 soundId, int fadeFrames);
    void fn_80255350(u32 soundId, int frames);
    int fn_802553B8(u32 soundId, nw4r::snd::SoundStartable *startable);
    void fn_802554A0(int player, int frames);
    void fn_802554D8(int player, bool pause, int frames);
    void fn_80255520(int player, f32 volume);
    void fn_80255560(int handle, int fadeFrames);
    void fn_802555F4(int handle, int frames);
    void fn_80255628(int handle, int frames, f32 volume);
    void fn_8025565C(int handle, f32 send, int bus);
    void fn_80255684(int handle, f32 send);
    void fn_802556A8(bool pause, int frames);
    bool fn_80255710(u32 soundId);
    bool fn_80255738(u32 soundId);
    bool fn_802557AC(int player);
    int fn_802557E0(int player);
    bool fn_80255808(int handle);
    bool fn_80255834(int handle);
    int fn_80255890();
    u32 fn_802558FC();
    u32 fn_80255904();
    int fn_80255920(u32 soundId);
    int fn_80255968(u32 soundId);
    void fn_80255A00(const nw4r::math::VEC3 &position, f32 angle);
    void fn_80255B30(f32 distance);
    void fn_80255B9C(f32 distance);
    void fn_80255C04(f32 size);
    bool fn_80255C6C(int bus, f32 preDelayTime, f32 fusedTime, f32 coloration, f32 damping, f32 crossTalk, f32 outGain);
    bool fn_80255DF0(int bus, f32 preDelayTime, f32 fusedTime, f32 coloration, f32 damping, f32 crossTalk, f32 outGain);
    bool fn_80255F74(int bus, f32 preDelayTime, f32 fusedTime, f32 coloration, f32 damping, f32 outGain);
    bool fn_802560F0(int bus, f32 delayTime, f32 depth, f32 rate);
    bool fn_80256264(int bus, f32 delay, f32 feedback, f32 outGain);
    bool fn_802563D8(int bus, nw4r::snd::FxBase *effect, int index);
    bool fn_8025643C(int bus, int frames, nw4r::snd::FxBase **effect, u32 *workSize);
    static bool fn_80256520(int bus);

    /* 0x00 */ nw4r::snd::DvdSoundArchive *mArchive;
    /* 0x04 */ nw4r::snd::SoundArchivePlayer *mArchivePlayer;
    /* 0x08 */ nw4r::snd::SoundHeap *m_soundHeap;
    /* 0x0C */ nw4r::snd::SoundHandle *mHandles;
    /* 0x10 */ nw4r::snd::Sound3DManager *mSound3DManager;
    /* 0x14 */ nw4r::snd::Sound3DListener *mListener;
    /* 0x18 */ int _18;
    /* 0x1C */ u32 mHeapCount;
    /* 0x20 */ u32 mHandleCount;
    /* 0x24 */ u32 mPlayerCount;
    /* 0x28 */ int _28;
    /* 0x2C */ int mFirstFreeHandle; // The handles before this one are never chosen for a new sound
    /* 0x30 */ nw4r::snd::FxBase *mEffects[nw4r::snd::AUX_BUS_NUM][1];
    /* 0x3C */ u32 mEffectWorkSizes[nw4r::snd::AUX_BUS_NUM][1];
    /* 0x48 */ int mRequestCount;
    /* 0x4C */ Request mRequests[8];
    /* 0xAC */ u8 _ac;
    /* 0xAD */ u8 _ad;
    /* 0xB0 */ int _b0;
    /* 0xB4 */ int _b4;
    /* 0xB8 */ u8 _unkb8[0x18];
    /* 0xD0 */ MEMHeapHandle mHeap;
    /* 0xD4 */ int _d4;
    /* 0xD8 */ OSMutex mMutex;
};

// Plays up to 16 sounds one after the other, and prepares the next one while a sound plays.
// size: 0x100
struct Unk80256850 {
    Unk80256850();
    ~Unk80256850();

    void fn_802565C0(int count, const u32 *soundIds, const u8 *arg2, int handle, int preparedCount);
    void fn_802567E8();
    void fn_80256850(int index, u32 soundId, u8 arg2);
    void fn_80256880(u8 arg0, f32 send, int bus);
    u32 fn_80256890(int index);
    bool fn_802568BC();
    void fn_80256BC0(int frames);
    bool fn_80256C34();
    bool fn_80256E24();

    /* 0x00 */ int mCount;
    /* 0x04 */ u32 mSoundIds[SOUND_QUEUE_SIZE];
    /* 0x44 */ u8 _44[SOUND_QUEUE_SIZE]; // Whether to prepare the sound before the first one starts
    /* 0x54 */ int _54;                  // Number of ones in _44
    /* 0x58 */ int mIndex;               // -1: not playing
    /* 0x5C */ int mHandle;
    /* 0x60 */ int mNextHandle;
    /* 0x64 */ u32 _64; // Next element of _6c and _ac to use
    /* 0x68 */ int _68; // Number of elements of _6c and _ac
    /* 0x6C */ int _6c[SOUND_QUEUE_SIZE];
    /* 0xAC */ int _ac[SOUND_QUEUE_SIZE];
    /* 0xEC */ int _ec;
    /* 0xF0 */ int _f0;
    /* 0xF4 */ u8 _f4; // Whether to use mSend and mBus
    /* 0xF8 */ f32 mSend;
    /* 0xFC */ int mBus;
};
