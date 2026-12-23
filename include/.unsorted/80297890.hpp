#pragma once

#include <revolution/ax.h>
#include <revolution/types.h>

#ifdef __cplusplus
extern "C" {
#endif

// The sound mixer library of the SDK
#define MIX_CHANNEL_SIZE 0xB4

void MIXInit(void);
void MIXInitSpecifyMem(void *memory);
void MIXQuit(void);
void MIXSetSoundMode(u32 mode);
void MIXInitChannel(AXVPB *voice, u32 mode, int input, int auxA, int auxB, int auxC, int pan, int span, int fader);
void MIXReleaseChannel(AXVPB *voice);
void MIXSetInput(AXVPB *voice, int dB);
void MIXSetFader(AXVPB *voice, int dB);
void MIXUpdateSettings(void);

#ifdef __cplusplus
}
#endif
