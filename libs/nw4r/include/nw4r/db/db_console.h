#ifndef NW4R_DB_CONSOLE_H
#define NW4R_DB_CONSOLE_H

#include <nw4r/types_nw4r.h>
#include <nw4r/ut/ut_CharWriter.h>

#include <revolution/os.h>

namespace nw4r {
namespace db {
namespace detail {

struct ConsoleHead {
    u8* textBuf;                 // at 0x0
    u16 width;                   // at 0x4
    u16 height;                  // at 0x6
    u16 priority;                // at 0x8
    u16 attr;                    // at 0xA
    u16 printTop;                // at 0xC
    u16 printXPos;               // at 0xE
    u16 ringTop;                 // at 0x10
    s32 ringTopLineCnt;          // at 0x14
    s32 viewTopLine;             // at 0x18
    s16 viewPosX;                // at 0x1C
    s16 viewPosY;                // at 0x1E
    u16 viewLines;               // at 0x20
    bool isVisible;              // at 0x22
    ut::CharWriter* writer;      // at 0x24
    ConsoleHead* next;           // at 0x28
};

} // namespace detail

typedef detail::ConsoleHead* ConsoleHandle;

void Console_Printf(ConsoleHandle console, const char* pFmt, ...);
s32 Console_GetTotalLines(ConsoleHandle console);

static inline void Console_VFPrintf(ConsoleHandle console, const char* pFmt, va_list args) {
#pragma unused(console, pFmt, args)
}

static inline u16 Console_GetViewHeight(ConsoleHandle console) {
    return console->viewLines;
}

static inline s32 Console_SetViewBaseLine(ConsoleHandle console, s32 line) {
    s32 before = console->viewTopLine;
    console->viewTopLine = line;
    return before;
}

static inline bool Console_SetVisible(ConsoleHandle console, bool isVisible) {
    bool before = console->isVisible;
    console->isVisible = isVisible;
    return before;
}

static inline void Console_ShowLatestLine(ConsoleHandle console) {
    s32 baseLine = Console_GetTotalLines(console) - Console_GetViewHeight(console);
    if (baseLine < 0) {
        baseLine = 0;
    }
    Console_SetViewBaseLine(console, baseLine);
}

} // namespace db
} // namespace nw4r

#endif
