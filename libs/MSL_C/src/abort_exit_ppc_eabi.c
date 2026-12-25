// Imported from SMGCommunity/Petari (CC0), src/MSL_C/abort_exit_ppc_eabi.c
// The game only has this variable: nothing calls abort, so the linker removed it and __aborting.
#include "abort_exit.h"

void (*__stdio_exit)(void) = 0;
