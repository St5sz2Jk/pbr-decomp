#include <revolution/types.h>

// DSP microcode of the sound mixer, extracted from the game when it is split
u16 axDspInitVector = 0x10;
u16 axDspResumeVector = 0x37;
u8 axDspSlave[0x2000] ALIGN32 = {
#include <revolution/ax/axDspSlave.inc>
};
u16 axDspSlaveLength = sizeof(axDspSlave);
