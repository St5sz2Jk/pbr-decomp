#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>

extern const char *lbl_8044BB78[254]; // names of the keys

// TODO Name: gives a name to a key. The keys below 50 have theirs already
void fn_803507CC(s32 key, const char *name) {
    if (key < 50 || key > 254) {
        return;
    }
    lbl_8044BB78[key] = name;
}
