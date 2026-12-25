#include <nw4r/db/db_assert.h>
#include <nw4r/db/db_console.h>

#include <cstdarg>
#include <revolution/base/PPCArch.h>
#include <revolution/os.h>
#include <revolution/vi.h>

namespace nw4r {
namespace db {

static ConsoleHandle sAssertionConsole = NULL;

static void Log(const char* pFmt, ...) {
    va_list args;
    va_start(args, pFmt);
    if (sAssertionConsole != NULL) {
        Console_VFPrintf(sAssertionConsole, pFmt, args);
    } else {
        OSVReport(pFmt, args);
    }
    va_end(args);
}

static void ShowStack(u32 sp) {
    u32 i;
    u32* pStack = reinterpret_cast<u32*>(sp);

    Log("-------------------------------- TRACE\n");
    Log("Address:   BackChain   LR save\n");
    for (i = 0; i < 16; i++) {
        if (pStack == NULL) {
            return;
        }
        if (pStack == reinterpret_cast<u32*>(0xFFFFFFFF)) {
            return;
        }
        if (!(reinterpret_cast<u32>(pStack) & 0x80000000)) {
            return;
        }
        Log("%08X:  %08X    %08X ", pStack, pStack[0], pStack[1]);
        Log("\n");
        pStack = reinterpret_cast<u32*>(pStack[0]);
    }
}

void VPanic(const char* pFile, int line, const char* pFmt, va_list args, bool halt) {
    register u32 stackPointer;

    asm {
        lwz stackPointer, 0(r1)
    }

    OSDisableInterrupts();
    OSDisableScheduler();
    VISetPreRetraceCallback(NULL);
    VISetPostRetraceCallback(NULL);
    ShowStack(stackPointer);
    if (sAssertionConsole != NULL) {
        Console_Printf(sAssertionConsole, "%s:%d Panic:", pFile, line);
        Console_VFPrintf(sAssertionConsole, pFmt, args);
        Console_Printf(sAssertionConsole, "\n");
        Console_ShowLatestLine(sAssertionConsole);
        Console_SetVisible(sAssertionConsole, true);
    } else {
        OSReport("%s:%d Panic:", pFile, line);
        OSVReport(pFmt, args);
        OSReport("\n");
    }
    if (halt) {
        PPCHalt();
    }
}

void Panic(const char* pFile, int line, const char* pFmt, ...) {
    va_list args;
    va_start(args, pFmt);
    VPanic(pFile, line, pFmt, args, true);
    PPCHalt();
    va_end(args);
}

// The linker stripped it.
void Warning(const char* pFile, int line, const char* pFmt, ...) {
    va_list args;
    va_start(args, pFmt);
    Log("%s:%d Warning:", pFile, line);
    OSVReport(pFmt, args);
    va_end(args);
}

} // namespace db
} // namespace nw4r
