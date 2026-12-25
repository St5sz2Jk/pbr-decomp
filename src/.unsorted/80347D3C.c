#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <stdio.h>

// TODO Answers a transfer: sends a header with the same numbers and the result, then an empty text.
Unk8033FC68Result sendTransferReply(
    Unk8033DB54 **connection, const Unk80347D3C *transfer, Unk80344F40 *peer, s32 transferResult, const char *message) {
    char reply[32];

    if (message == NULL) {
        message = "";
    }
    if (fn_803453EC(connection, peer, 201, transfer) != UNK_8033FC68_SUCCESS) {
        return UNK_8033FC68_SOCKET_ERROR;
    }
    sprintf(reply, "\\version\\%d\\result\\%d", 1, transferResult);
    if (fn_8033F7F8(connection, peer, reply) != UNK_8033FC68_SUCCESS) {
        return UNK_8033FC68_SOCKET_ERROR;
    }
    return fn_80345454(connection, peer, message, -1);
}

// TODO Name: refuses each transfer that a message with "\xfer\" asks for
void fn_80347D3C(Unk8033DB54 **connection, Unk80344F40 *peer, s32, const char *text, const char *, s32) {
    char value[64];
    Unk80347D3C transfer;
    if (fn_8034808C(text, "\\xfer\\", value, sizeof(value)) &&
        sscanf(value, "%d %u %u", &transfer._0, &transfer._4, &transfer._8) == 3) {
        sendTransferReply(connection, &transfer, peer, 2, NULL);
    }
}
