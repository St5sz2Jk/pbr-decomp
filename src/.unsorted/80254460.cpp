#include ".unsorted/80254460.hpp"

#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSthread.hpp"
#include <nw4r/db/db_assert.h>

#include <math.h>
#include <revolution/ai.h>
#include <revolution/ax.h>
#include <string.h>

#include "common.hpp"

using namespace nw4r::snd;

#define DEFAULT_HEAP_SIZE 0x7D0000

// The number of effects of each bus
#define EFFECT_COUNT 1

GSsound *GSsound::sInstance;

// TODO Name: creates the sound system
void GSsound::fn_80254460(const char *path, MEMHeapHandle heap, u32 heapCount, u32 *heapSizes, int firstFreeHandle) {
    sInstance = new GSsound;
    sInstance->fn_802545D0(path, heap, heapCount, heapSizes, firstFreeHandle);
}

// TODO Name: returns the sound system
GSsound *GSsound::fn_802544D0() {
    return sInstance;
}

// TODO Name: sets the output mode
void GSsound::fn_802544D8(OutputMode mode) {
    SoundSystem::SetOutputMode(mode);
}

GSsound::GSsound()
    : mArchive(NULL),
      mArchivePlayer(NULL),
      m_soundHeap(NULL),
      mHandles(NULL),
      mSound3DManager(NULL),
      mListener(NULL),
      _18(0),
      mHeapCount(0),
      mHandleCount(0),
      mPlayerCount(0),
      _28(0),
      mFirstFreeHandle(0),
      mRequestCount(0),
      _ac(0),
      _ad(0),
      _b0(0),
      _b4(0),
      mHeap(NULL),
      _d4(0) {
    memset(mEffects, 0, sizeof(mEffects));
    memset(mEffectWorkSizes, 0, sizeof(mEffectWorkSizes));
}

// TODO Name: starts the audio hardware, then the sound system
bool GSsound::fn_802545D0(const char *path, MEMHeapHandle heap, u32 heapCount, u32 *heapSizes, int firstFreeHandle) {
    AIInit(NULL);
    AXInit();
    return fn_8025463C(path, heap, heapCount, heapSizes, firstFreeHandle);
}

// TODO Name: opens the sound archive and creates everything that plays its sounds
bool GSsound::fn_8025463C(const char *path, MEMHeapHandle heap, u32 heapCount, u32 *heapSizes, int firstFreeHandle) {
    SoundSystem::InitSoundSystem(4, 3);
    mArchive = new DvdSoundArchive;
    mHeapCount = heapCount;
    mFirstFreeHandle = firstFreeHandle;
    mHeap = heap;
    if (!mArchive->Open(path)) {
        delete mArchive;
        mArchive = NULL;
        return false;
    }
    u32 headerSize = mArchive->GetHeaderSize();
    if (!mArchive->LoadHeader(MEMAllocFromExpHeapEx(mHeap, headerSize, 32), headerSize)) {
        delete mArchive;
        mArchive = NULL;
        return false;
    }
    mArchivePlayer = new SoundArchivePlayer;
    m_soundHeap = new SoundHeap[heapCount];
    mSound3DManager = new Sound3DManager;
    mListener = new Sound3DListener;

    u32 playerSize = mArchivePlayer->GetRequiredMemSize(mArchive);
    void *playerBuffer = MEMAllocFromExpHeapEx(mHeap, playerSize, 32);
    memset(playerBuffer, 0, playerSize);
    u32 streamSize = mArchivePlayer->GetRequiredStrmBufferSize(mArchive);
    void *streamBuffer = MEMAllocFromExpHeapEx(mHeap, streamSize, 32);
    mArchivePlayer->Setup(mArchive, playerBuffer, playerSize, streamBuffer, streamSize);

    u32 player;
    u32 handleCount;
    u32 playerCount;
    u32 usedPlayers;
    playerCount = mArchivePlayer->GetSoundPlayerCount();
    handleCount = 0;
    usedPlayers = 0;
    for (player = 0; player < 31; player++) {
        int count = mArchivePlayer->GetSoundPlayer(player).GetPlayableSoundCount();
        if (count > 0) {
            handleCount += count;
            usedPlayers++;
        }
        if (usedPlayers == playerCount) {
            break;
        }
    }
    handleCount *= 2;
    mHandles = new SoundHandle[handleCount];
    mHandleCount = handleCount;
    mPlayerCount = player + 1;

    u32 i;
    u32 count = mHeapCount;
    for (i = 0; i < count; i++) {
        u32 size;
        if (heapSizes != NULL) {
            size = heapSizes[i];
        } else {
            size = DEFAULT_HEAP_SIZE;
        }
        void *buffer = MEMAllocFromExpHeapEx(mHeap, size, 32);
        m_soundHeap[i].Create(buffer, size);
        NW4R_ASSERT("GSsound.cpp", 361, m_soundHeap[i].IsValid());
    }

    u32 managerSize = mSound3DManager->GetRequiredMemSize(mArchive);
    mSound3DManager->Setup(mArchive, GSmem::alloc(managerSize), managerSize);
    mSound3DManager->SetMaxPriorityReduction(32);
    mSound3DManager->AddListener(mListener);
    fn_80255A00(nw4r::math::VEC3(0.0f, 0.0f, 0.0f), 0.0f);
    fn_80255B30(1.0f);
    fn_80255B9C(2.0f);
    fn_80255C04(2.0f);
    OSInitMutex(&mMutex);
    return true;
}

// TODO Name: updates the sound system. Must run once in each frame.
void GSsound::fn_802549D0() {
    nw4r::ut::detail::AutoLock<OSMutex> lock(mMutex);
    if (mRequestCount > 0) {
        fn_80254C74();
    }
    mArchivePlayer->Update();
}

// TODO Name: loads a group of the archive into a heap
bool GSsound::fn_80254A30(u32 group, int heap, u32 blockSize) {
    if (group >= fn_80255904()) {
        return false;
    }
    if (blockSize != 0 && (blockSize & 0x3F) != 0) {
        blockSize = OSRoundUp32B(blockSize);
    }
    return mArchivePlayer->LoadGroup(group, &m_soundHeap[heap], blockSize) != 0;
}

// TODO Name: frees everything in a heap
void GSsound::fn_80254AD0(int heap) {
    m_soundHeap[heap].Clear();
}

// TODO Name: returns the size of a heap
u32 GSsound::fn_80254B24(int heap) {
    return m_soundHeap[heap].GetSize();
}

// TODO Name: returns the number of used bytes of a heap
u32 GSsound::fn_80254B80(int heap) {
    u32 size = m_soundHeap[heap].GetSize();
    return size - m_soundHeap[heap].GetFreeSize();
}

// TODO Name: returns the number of free bytes of a heap
u32 GSsound::fn_80254C18(int heap) {
    return m_soundHeap[heap].GetFreeSize();
}

// A random number below max
static inline u32 randomBelow(int max) {
    u32 *seed = GSmath::getRandSeed();
    if (max != 0) {
        *seed = *seed * 0x343FD + 0x269EC3;
        u32 high = *seed >> 16;
        *seed = *seed * 0x343FD + 0x269EC3;
        return ((*seed & 0xFFFF0000) | high) % max;
    }
    return 0;
}

// TODO Name: starts the requested sounds whose time has come
void GSsound::fn_80254C74() {
    int i;
    int count = mRequestCount;
    for (i = 0; i < count; i++) {
        Request &request = mRequests[i];
        switch (request.mState) {
            case 0: break;
            case 1:
                if (--request._8 == 0) {
                    fn_80254E70(request.mSoundId, 0, 0, NULL);
                    request.mState = 0;
                    mRequestCount--;
                }
                break;
            case 2:
                request._8 = (request._8 >> 16) + randomBelow((request._8 & 0xFFFF) - (request._8 >> 16) + 1);
                if (--request._8 == 0) {
                    fn_80254E70(request.mSoundId, 0, 0, NULL);
                    request.mState = 0;
                    mRequestCount--;
                } else {
                    request.mState = 1;
                }
                break;
        }
    }
    if (count != mRequestCount) {
        // Move the last requests to the free places
        for (int i = 0; i < mRequestCount; i++) {
            if (mRequests[i].mState == 0) {
                for (int j = count - 1; j > i; j--) {
                    if (mRequests[j].mState != 0) {
                        count--;
                        mRequests[i] = mRequests[j];
                        mRequests[j].mState = 0;
                        break;
                    }
                }
            }
        }
    }
}

// TODO Name: starts a sound. Returns the index of its handle, or -1.
int GSsound::fn_80254E70(u32 soundId, int fadeFrames, int arg2, SoundStartable *startable) {
    if (soundId >= fn_802558FC()) {
        return -1;
    }
    nw4r::ut::detail::AutoLock<OSMutex> lock(mMutex);
    int handle = fn_80255920(soundId);
    if (handle < 0) {
        return -1;
    }
    SoundStartable::StartResult result;
    if (startable != NULL) {
        result = startable->detail_StartSound(&mHandles[handle], soundId, NULL, NULL, NULL);
    } else {
        result = mArchivePlayer->detail_StartSound(&mHandles[handle], soundId, NULL, NULL, NULL);
    }
    if (result != SoundStartable::START_SUCCESS) {
        return -1;
    }
    if (fadeFrames > 0) {
        mHandles[handle].FadeIn(fadeFrames);
    }
    return handle;
}

// TODO Name: starts a sound with a given handle, which stops the sound that had it
int GSsound::fn_80254F9C(u32 soundId, int handle, int fadeFrames, int stopFrames, int arg4, SoundStartable *startable) {
    if (soundId >= fn_802558FC()) {
        return -1;
    }
    if (handle < 0) {
        return fn_80254E70(soundId, fadeFrames, arg4, startable);
    }
    nw4r::ut::detail::AutoLock<OSMutex> lock(mMutex);
    SoundHandle *soundHandle = &mHandles[handle];
    if (soundHandle->IsAttachedSound()) {
        soundHandle->Stop(stopFrames);
        soundHandle->DetachSound();
    }
    SoundStartable::StartResult result;
    if (startable != NULL) {
        result = startable->detail_StartSound(soundHandle, soundId, NULL, NULL, NULL);
    } else {
        result = mArchivePlayer->detail_StartSound(soundHandle, soundId, NULL, NULL, NULL);
    }
    if (result != SoundStartable::START_SUCCESS) {
        return -1;
    }
    if (fadeFrames > 0) {
        mHandles[handle].FadeIn(fadeFrames);
    }
    return handle;
}

// TODO Name: starts a sound, or continues it if it is paused
int GSsound::fn_802550F8(u32 soundId, int fadeFrames, int arg2, SoundStartable *startable) {
    int handle;
    if (soundId >= fn_802558FC()) {
        return -1;
    }
    nw4r::ut::detail::AutoLock<OSMutex> lock(mMutex);
    int playing = fn_80255968(soundId);
    if (playing >= 0) {
        SoundHandle *handles = mHandles;
        if (handles[playing].IsPause() == true) {
            handles[playing].Pause(false, fadeFrames);
        }
        return playing;
    }
    handle = fn_80255920(soundId);
    if (handle < 0) {
        return -1;
    }
    SoundStartable::StartResult result;
    if (startable != NULL) {
        result = startable->detail_StartSound(&mHandles[handle], soundId, NULL, NULL, NULL);
    } else {
        result = mArchivePlayer->detail_StartSound(&mHandles[handle], soundId, NULL, NULL, NULL);
    }
    if (result != SoundStartable::START_SUCCESS) {
        return -1;
    }
    if (fadeFrames > 0) {
        mHandles[handle].FadeIn(fadeFrames);
    }
    return handle;
}

// TODO Name: starts a sound that fn_802553B8 prepared
int GSsound::fn_802552AC(u32 soundId, int fadeFrames) {
    int handle = fn_80255968(soundId);
    if (handle >= 0) {
        SoundHandle *handles = mHandles;
        handles[handle].StartPrepared();
        if (fadeFrames > 0) {
            handles[handle].FadeIn(fadeFrames);
        }
    }
    return handle;
}

// TODO Name: stops a sound
void GSsound::fn_80255350(u32 soundId, int frames) {
    int handle = fn_80255968(soundId);
    if (handle >= 0) {
        mHandles[handle].Stop(frames);
    }
}

// TODO Name: prepares a sound. Returns the index of its handle, or -1.
int GSsound::fn_802553B8(u32 soundId, SoundStartable *startable) {
    if (soundId >= fn_802558FC()) {
        return -1;
    }
    int handle = fn_80255920(soundId);
    if (handle < 0) {
        return -1;
    }
    SoundStartable::StartResult result;
    if (startable != NULL) {
        result = startable->detail_PrepareSound(&mHandles[handle], soundId, NULL, NULL, NULL);
    } else {
        result = mArchivePlayer->detail_PrepareSound(&mHandles[handle], soundId, NULL, NULL, NULL);
    }
    if (result != SoundStartable::START_SUCCESS) {
        return -1;
    }
    return handle;
}

// TODO Name: stops all sounds of a player
void GSsound::fn_802554A0(int player, int frames) {
    mArchivePlayer->GetSoundPlayer(player).StopAllSound(frames);
}

// TODO Name: pauses or continues all sounds of a player
void GSsound::fn_802554D8(int player, bool pause, int frames) {
    mArchivePlayer->GetSoundPlayer(player).PauseAllSound(pause, frames);
}

// TODO Name: sets the volume of a player
void GSsound::fn_80255520(int player, f32 volume) {
    if (mArchivePlayer != NULL) {
        mArchivePlayer->GetSoundPlayer(player).SetVolume(volume);
    }
}

// TODO Name: starts the prepared sound of a handle
void GSsound::fn_80255560(int handle, int fadeFrames) {
    if (handle >= 0) {
        mHandles[handle].StartPrepared();
        if (fadeFrames > 0) {
            mHandles[handle].FadeIn(fadeFrames);
        }
    }
}

// TODO Name: stops the sound of a handle
void GSsound::fn_802555F4(int handle, int frames) {
    if (handle >= 0) {
        mHandles[handle].Stop(frames);
    }
}

// TODO Name: sets the volume of the sound of a handle
void GSsound::fn_80255628(int handle, int frames, f32 volume) {
    if (handle >= 0) {
        mHandles[handle].SetVolume(volume, frames);
    }
}

// TODO Name: sets how much of the sound of a handle goes to an effect bus
void GSsound::fn_8025565C(int handle, f32 send, int bus) {
    if (handle >= 0) {
        mHandles[handle].SetFxSend((AuxBus)bus, send);
    }
}

// TODO Name: sets how much of the sound of a handle goes to the main bus
void GSsound::fn_80255684(int handle, f32 send) {
    if (handle >= 0) {
        mHandles[handle].SetMainSend(send);
    }
}

// TODO Name: pauses or continues all sounds
void GSsound::fn_802556A8(bool pause, int frames) {
    u32 i;
    u32 count = mArchivePlayer->GetSoundPlayerCount();
    for (i = 0; i < count; i++) {
        fn_802554D8(i, pause, frames);
    }
}

// TODO Name: returns whether a sound has a handle
bool GSsound::fn_80255710(u32 soundId) {
    return fn_80255968(soundId) >= 0;
}

// TODO Name: returns whether a sound is ready to start
bool GSsound::fn_80255738(u32 soundId) {
    int handle = fn_80255968(soundId);
    if (handle >= 0) {
        return mHandles[handle].IsPrepared();
    }
    return false;
}

// TODO Name: returns whether a player plays any sound
bool GSsound::fn_802557AC(int player) {
    return mArchivePlayer->GetSoundPlayer(player).GetPlayingSoundCount() > 0;
}

// TODO Name: returns the number of sounds that a player plays
int GSsound::fn_802557E0(int player) {
    return mArchivePlayer->GetSoundPlayer(player).GetPlayingSoundCount();
}

// TODO Name: returns whether a handle has a sound
bool GSsound::fn_80255808(int handle) {
    if (handle < 0) {
        return false;
    }
    return mHandles[handle].IsAttachedSound();
}

// TODO Name: returns whether the sound of a handle is ready to start
bool GSsound::fn_80255834(int handle) {
    return mHandles[handle].IsPrepared();
}

// TODO Name: returns the number of sounds that all players play
int GSsound::fn_80255890() {
    int count = 0;
    for (u32 i = 0; i < mPlayerCount; i++) {
        count += mArchivePlayer->GetSoundPlayer(i).GetPlayingSoundCount();
    }
    return count;
}

// TODO Name: returns the number of sounds in the archive
u32 GSsound::fn_802558FC() {
    return mArchive->GetSoundCount();
}

// TODO Name: returns the number of groups in the archive
u32 GSsound::fn_80255904() {
    if (mArchive == NULL) {
        return 0;
    }
    return mArchive->GetGroupCount();
}

// TODO Name: returns the index of a free handle, or -1
int GSsound::fn_80255920(u32 soundId) {
    for (u32 i = mFirstFreeHandle; i < mHandleCount; i++) {
        if (!mHandles[i].IsAttachedSound()) {
            return i;
        }
    }
    return -1;
}

// TODO Name: returns the index of the handle of a sound, or -1
int GSsound::fn_80255968(u32 soundId) {
    if (soundId >= fn_802558FC()) {
        return -1;
    }
    for (u32 i = 0; i < mHandleCount; i++) {
        if (mHandles[i].GetId() == soundId) {
            return i;
        }
    }
    return -1;
}

// TODO Name: places the listener. The angle is in degrees.
void GSsound::fn_80255A00(const nw4r::math::VEC3 &position, f32 angle) {
    angle *= 0.0174532925f;
    nw4r::math::VEC3 up(0.0f, 1.0f, 0.0f);
    f32 z = cos(angle);
    f32 x = sin(angle);
    nw4r::math::VEC3 target(x, 0.0f, z);
    PSVECAdd(target, position, target);
    Mtx view;
    MTXLookAt(view, position, up, target);
    nw4r::math::MTX34 matrix;
    memcpy(&matrix, view, sizeof(matrix));
    mListener->SetMatrix(matrix);
}

// TODO Name: sets the distance up to which sounds have their full volume
void GSsound::fn_80255B30(f32 distance) {
    mListener->SetMaxVolumeDistance(distance);
}

// TODO Name: sets the unit distance of the listener
void GSsound::fn_80255B9C(f32 distance) {
    mListener->SetUnitDistance(distance);
}

// TODO Name: sets the interior size of the listener
void GSsound::fn_80255C04(f32 size) {
    mListener->SetInteriorSize(size);
}

#define ADD_EFFECT(type, bus, param)                                                                                   \
    type *effect = new type;                                                                                           \
    effect->SetParam(param);                                                                                           \
    u32 size = effect->GetRequiredMemSize();                                                                           \
    effect->AssignWorkBuffer(MEMAllocFromExpHeapEx(mHeap, size, 32), size);                                            \
    u32 i;                                                                                                             \
    for (i = 0; i < EFFECT_COUNT; i++) {                                                                               \
        if (mEffects[bus][i] == NULL) {                                                                                \
            mEffects[bus][i] = effect;                                                                                 \
            mEffectWorkSizes[bus][i] = size;                                                                           \
            break;                                                                                                     \
        }                                                                                                              \
    }                                                                                                                  \
    if (i == EFFECT_COUNT) {                                                                                           \
        delete effect;                                                                                                 \
        return false;                                                                                                  \
    }                                                                                                                  \
    return detail::AxManager::GetInstance().AppendEffect((AuxBus)bus, mEffects[bus][i]) != 0;

// TODO Name: sets the high-quality reverb of a bus
bool GSsound::fn_80255C6C(
    int bus, f32 preDelayTime, f32 fusedTime, f32 coloration, f32 damping, f32 crossTalk, f32 outGain) {
    if (!fn_80256520(bus)) {
        return false;
    }
    fn_8025643C(bus, 0, NULL, NULL);
    FxReverbHi::ReverbHiParam param;
    param.preDelayTime = preDelayTime;
    param.fusedTime = fusedTime;
    param.coloration = coloration;
    param.damping = damping;
    param.crossTalk = crossTalk;
    param.outGain = outGain;
    ADD_EFFECT(FxReverbHi, bus, param)
}

// TODO Name: sets the high-quality reverb for Dolby Pro Logic II of a bus
bool GSsound::fn_80255DF0(
    int bus, f32 preDelayTime, f32 fusedTime, f32 coloration, f32 damping, f32 crossTalk, f32 outGain) {
    if (!fn_80256520(bus)) {
        return false;
    }
    fn_8025643C(bus, 0, NULL, NULL);
    FxReverbHiDpl2::ReverbHiDpl2Param param;
    param.preDelayTime = preDelayTime;
    param.fusedTime = fusedTime;
    param.coloration = coloration;
    param.damping = damping;
    param.crossTalk = crossTalk;
    param.outGain = outGain;
    ADD_EFFECT(FxReverbHiDpl2, bus, param)
}

// TODO Name: sets the standard reverb of a bus
bool GSsound::fn_80255F74(int bus, f32 preDelayTime, f32 fusedTime, f32 coloration, f32 damping, f32 outGain) {
    if (!fn_80256520(bus)) {
        return false;
    }
    fn_8025643C(bus, 0, NULL, NULL);
    FxReverbStd::ReverbStdParam param;
    param.preDelayTime = preDelayTime;
    param.fusedTime = fusedTime;
    param.coloration = coloration;
    param.damping = damping;
    param.outGain = outGain;
    ADD_EFFECT(FxReverbStd, bus, param)
}

// TODO Name: sets the chorus of a bus
bool GSsound::fn_802560F0(int bus, f32 delayTime, f32 depth, f32 rate) {
    if (!fn_80256520(bus)) {
        return false;
    }
    fn_8025643C(bus, 0, NULL, NULL);
    FxChorus::ChorusParam param;
    param.delayTime = delayTime;
    param.depth = depth;
    param.rate = rate;
    ADD_EFFECT(FxChorus, bus, param)
}

// TODO Name: sets the delay of a bus
bool GSsound::fn_80256264(int bus, f32 delay, f32 feedback, f32 outGain) {
    if (!fn_80256520(bus)) {
        return false;
    }
    fn_8025643C(bus, 0, NULL, NULL);
    FxDelay::DelayParam param;
    param.delay = delay;
    param.feedback = feedback;
    param.outGain = outGain;
    ADD_EFFECT(FxDelay, bus, param)
}

// TODO Name: gives an existing effect back to a bus
bool GSsound::fn_802563D8(int bus, FxBase *effect, int index) {
    mEffects[bus][index] = effect;
    return detail::AxManager::GetInstance().AppendEffect((AuxBus)bus, effect) != 0;
}

// TODO Name: removes the effect of a bus. Without a place to store the effect it is deleted.
bool GSsound::fn_8025643C(int bus, int frames, FxBase **effect, u32 *workSize) {
    if (!fn_80256520(bus)) {
        return false;
    }
    detail::AxManager::GetInstance().ClearEffect((AuxBus)bus, frames);
    if (effect != NULL) {
        for (u32 i = 0; i < EFFECT_COUNT; i++) {
            if (mEffects[bus][i] != NULL) {
                effect[i] = mEffects[bus][i];
                if (workSize != NULL) {
                    workSize[i] = mEffectWorkSizes[bus][i];
                }
                mEffects[bus][i] = NULL;
                mEffectWorkSizes[bus][i] = 0;
            }
        }
    } else {
        for (u32 i = 0; i < EFFECT_COUNT; i++) {
            if (mEffects[bus][i] != NULL) {
                delete mEffects[bus][i];
                mEffects[bus][i] = NULL;
                mEffectWorkSizes[bus][i] = 0;
            }
        }
    }
    return true;
}

// TODO Name: returns whether a bus can have effects
bool GSsound::fn_80256520(int bus) {
    return true;
}

Unk80256850::Unk80256850()
    : mCount(0),
      _54(0),
      mIndex(-1),
      mHandle(-1),
      mNextHandle(-1),
      _64(0),
      _68(0),
      _ec(0),
      _f0(0),
      _f4(0),
      mSend(0.3f),
      mBus(0) {}

Unk80256850::~Unk80256850() {
    fn_80256BC0(0);
}

// TODO Name: fills the queue
void Unk80256850::fn_802565C0(int count, const u32 *soundIds, const u8 *arg2, int handle, int preparedCount) {
    fn_802567E8();
    _ec = 0;
    _f0 = 0;
    if (count != 0 && count <= SOUND_QUEUE_SIZE) {
        mCount = count;
        _64 = preparedCount;
        _68 = preparedCount;
        if (soundIds != NULL) {
            memcpy(mSoundIds, soundIds, count * sizeof(u32));
        } else {
            for (int i = 0; i < count; i++) {
                mSoundIds[i] = -1;
            }
        }
        if (arg2 != NULL) {
            memcpy(_44, arg2, count);
            for (int i = 0; i < count; i++) {
                if (arg2[i] == 1) {
                    _54++;
                }
            }
        } else {
            for (int i = 0; i < count; i++) {
                _44[i] = 1;
            }
            _54 = count;
        }
        mHandle = handle;
        mIndex = -1;
    }
}

// TODO Name: stops the sound and empties the queue
void Unk80256850::fn_802567E8() {
    fn_80256BC0(0);
    if (mCount > 0) {
        mCount = 0;
        _54 = 0;
    }
    if (_68 > 0) {
        _68 = 0;
    }
    mHandle = -1;
    mIndex = -1;
}

// TODO Name: sets a sound of the queue
void Unk80256850::fn_80256850(int index, u32 soundId, u8 arg2) {
    if (index < 0 || index >= mCount) {
        return;
    }
    mSoundIds[index] = soundId;
    _44[index] = arg2;
}

// TODO Name: sets how much of the sounds goes to an effect bus
void Unk80256850::fn_80256880(u8 arg0, f32 send, int bus) {
    _f4 = arg0;
    mSend = send;
    mBus = bus;
}

// TODO Name: returns a sound of the queue, or -1
u32 Unk80256850::fn_80256890(int index) {
    if (index < 0 || index >= mCount) {
        return -1;
    }
    return mSoundIds[index];
}

// TODO Name: starts the first sound
bool Unk80256850::fn_802568BC() {
    int handle;
    int currentHandle;
    int index;
    int next;
    int nextHandle;
    int prepared;
    int i;
    if (mCount == 0) {
        return false;
    }
    mIndex = 0;
    if (mSoundIds[mIndex] >= GSsound::fn_802544D0()->fn_802558FC()) {
        mHandle = -1;
        mIndex = -1;
        return false;
    }
    if (_54 > 0 && _54 <= _68) {
        prepared = 0;
        for (i = 0; i < mCount; i++) {
            if (_44[i] == 1) {
                _6c[prepared] = i;
                handle = _ac[prepared] = GSsound::fn_802544D0()->fn_802553B8(mSoundIds[i], NULL);
                if (handle < 0) {
                    mHandle = -1;
                    mIndex = -1;
                    return false;
                }
                if (_f4 == 1) {
                    GSsound::fn_802544D0()->fn_8025565C(handle, mSend, mBus);
                }
                while (true) {
                    if (GSsound::fn_802544D0()->fn_80255834(_ac[prepared]) == true) {
                        break;
                    }
                    GSthreadManager::sInstance->sleepCurrentThread();
                }
                prepared++;
                if (prepared == _54) {
                    break;
                }
            }
        }
        _64 = 0;
    } else {
        _64 = _68;
    }
    index = mIndex;
    if (_44[index] == 1 && _64 < _68 && index == _6c[_64]) {
        mHandle = _ac[_64];
        GSsound::fn_802544D0()->fn_80255560(mHandle, 0);
        _64++;
    } else {
        currentHandle = mHandle = GSsound::fn_802544D0()->fn_80254F9C(mSoundIds[index], mHandle, 0, 0, 0, NULL);
        if (currentHandle < 0) {
            mHandle = -1;
            mIndex = -1;
            return false;
        }
        if (_f4 == 1) {
            GSsound::fn_802544D0()->fn_8025565C(currentHandle, mSend, mBus);
        }
    }
    next = mIndex + 1;
    if (next < mCount) {
        if (_44[next] == 1 && _64 < _68 && next == _6c[_64]) {
            mNextHandle = _ac[_64];
            _64++;
        } else {
            nextHandle = mNextHandle = GSsound::fn_802544D0()->fn_802553B8(mSoundIds[next], NULL);
            if (nextHandle < 0) {
                mHandle = -1;
                mIndex = -1;
                return false;
            }
            if (_f4 == 1) {
                GSsound::fn_802544D0()->fn_8025565C(nextHandle, mSend, mBus);
            }
        }
    }
    _ec++;
    return true;
}

// TODO Name: stops the current sound
void Unk80256850::fn_80256BC0(int frames) {
    int handle;
    if (mIndex < 0 || (handle = mHandle) < 0) {
        return;
    }
    GSsound::fn_802544D0()->fn_802555F4(handle, frames);
    mHandle = -1;
    mIndex = -1;
}

static inline bool isPlaying(int handle) {
    return GSsound::fn_802544D0()->fn_80255808(handle);
}

// TODO Name: starts the next sound when the current one has ended. Returns false when no sound is left.
bool Unk80256850::fn_80256C34() {
    int next;
    if (mIndex < 0 || mHandle < 0) {
        return false;
    }
    if (isPlaying(mHandle) == true) {
        return true;
    }
    if (mIndex >= mCount - 1) {
        mHandle = -1;
        mIndex = -1;
        _f0++;
        return false;
    }
    mIndex++;
    if (mSoundIds[mIndex] >= GSsound::fn_802544D0()->fn_802558FC()) {
        mHandle = -1;
        mIndex = -1;
        return false;
    }
    mHandle = mNextHandle;
    GSsound::fn_802544D0()->fn_80255560(mHandle, 0);
    next = mIndex + 1;
    if (next < mCount) {
        if (_44[mIndex + 1] == 1 && _64 < _68 && next == _6c[_64]) {
            if (!GSsound::fn_802544D0()->fn_80255834(_ac[_64])) {
                mHandle = -1;
                mIndex = -1;
                return false;
            }
            mNextHandle = _ac[_64];
            _64++;
        } else {
            int nextHandle = mNextHandle = GSsound::fn_802544D0()->fn_802553B8(mSoundIds[next], NULL);
            if (nextHandle < 0) {
                mHandle = -1;
                mIndex = -1;
                return false;
            }
            if (_f4 == 1) {
                GSsound::fn_802544D0()->fn_8025565C(nextHandle, mSend, mBus);
            }
        }
    }
    return true;
}

// TODO Name: returns whether the queue plays
bool Unk80256850::fn_80256E24() {
    return mIndex >= 0;
}
