#ifndef NW4R_DB_ASSERT_H
#define NW4R_DB_ASSERT_H

// The file name and the line are arguments, because the originals are part of the data of the game.
#define NW4R_ASSERT(file, line, exp) \
    (void)((exp) || (nw4r::db::Panic(file, line, "NW4R:Failed assertion " #exp), 0))

namespace nw4r {
namespace db {

void Panic(const char* pFile, int line, const char* pFmt, ...);

} // namespace db
} // namespace nw4r

#endif
