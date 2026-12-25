#include <nw4r/db/db_console.h>

#include <cstdarg>

namespace nw4r {
namespace db {

void Console_Printf(ConsoleHandle console, const char* pFmt, ...) {
    va_list args;
    va_start(args, pFmt);
    Console_VFPrintf(console, pFmt, args);
    va_end(args);
}

static u16 GetRingUsedLines_(ConsoleHandle console) {
    s32 lines = console->printTop - console->ringTop;
    if (lines < 0) {
        lines += console->height;
    }
    return static_cast<u16>(lines);
}

static u16 GetActiveLines_(ConsoleHandle console) {
    u16 lines = GetRingUsedLines_(console);
    if (console->printXPos != 0) {
        lines++;
    }
    return lines;
}

s32 Console_GetTotalLines(ConsoleHandle console) {
    BOOL enabled = OSDisableInterrupts();
    s32 count = console->ringTopLineCnt + GetActiveLines_(console);
    OSRestoreInterrupts(enabled);
    return count;
}

// The linker stripped it.
void Console_DrawDirect(ConsoleHandle console) {
    console->writer->SetTextColor(ut::Color(0, 255, 0, 255));
}

} // namespace db
} // namespace nw4r
