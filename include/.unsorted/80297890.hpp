#pragma once

#include <revolution/ax.h>
#include <revolution/types.h>

// Size of the memory of a channel for MIXInitSpecifyMem.
#define MIX_CHANNEL_SIZE 0xB4

// The library is C code.
extern "C" {
u16 fn_80297944(s32 gain);
void MIXInit();
void MIXInitSpecifyMem(void *memory);
void MIXQuit();
void MIXSetSoundMode(u32 mode);
void MIXInitChannel(AXVPB *voice,
                    u32 flags,
                    s32 voiceGain,
                    s32 auxAGain,
                    s32 auxBGain,
                    s32 auxCGain,
                    s32 pan,
                    s32 surroundPan,
                    s32 mainGain);
void MIXReleaseChannel(AXVPB *voice);
void MIXSetInput(AXVPB *voice, s32 voiceGain);
void MIXSetFader(AXVPB *voice, s32 mainGain);
void MIXUpdateSettings();
void fn_8029A964(u32 index, AXVPB *voice);
void fn_8029ADA0(u32 index);
}
