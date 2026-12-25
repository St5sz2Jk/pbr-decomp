#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>

// TODO Name: calls the function at 0x44. The data is not freed when it returns FALSE
void fn_803511C4(Unk80351284 *request) {
    if (request->_044 != NULL) {
        char *data;
        if (request->_00C == UNK_803567B0_KEEP) {
            data = request->_0E4.mData;
        } else {
            data = NULL;
        }
        BOOL freeData = request->_044(request->_004, request->_03C, data, request->_124, request->_048);
        if (data != NULL && !freeData) {
            request->_0E4._1C = TRUE;
        }
    }
}

// TODO Name: calls the function at 0x40
void fn_8035124C(Unk80351284 *request, const char *data, s32 length) {
    if (request->_040 != NULL) {
        request->_040(request->_004, request->_010, data, length, request->_124, request->_128, request->_048);
    }
}

// TODO Name: calls the function at 0x174
void fn_80351284(Unk80351284 *request) {
    if (request->_174 != NULL) {
        request->_174(request->_004,
                      request->_16C,
                      request->_170,
                      request->_168,
                      fn_80335EE8(request->_164),
                      request->_048);
    }
}
