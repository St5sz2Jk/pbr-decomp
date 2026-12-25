#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <string.h>

// TODO Name: reads the answer "\rn\"
Unk8033FC68Result fn_80347E24(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    if (fn_80347F94(connection, text, TRUE)) {
        return UNK_8033FC68_SERVER_ERROR;
    }
    if (strncmp(text, "\\rn\\", 4) != 0) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    Unk8033CE74 callback = request->_0C;
    if (callback._0 != NULL) {
        Unk80347E24 *result = (Unk80347E24 *)fn_80339314(sizeof(Unk80347E24));
        if (result == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        result->_0 = UNK_8033FC68_SUCCESS;
        Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
        if (queued != UNK_8033FC68_SUCCESS) {
            return queued;
        }
    }
    fn_8034405C(connection, request);
    return UNK_8033FC68_SUCCESS;
}
