#pragma once

#include <revolution/types.h>

#ifdef __cplusplus
extern "C" {
#endif

BOOL THPInit(void);
s32 THPVideoDecode(void *file, void *tileY, void *tileU, void *tileV, void *work);
u32 THPAudioDecode(s16 *audioBuffer, u8 *audioFrame, s32 flag);

#ifdef __cplusplus
}
#endif
