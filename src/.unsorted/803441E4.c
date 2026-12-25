#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/so/SOOption.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PEER_TIME_LIMIT 300 // seconds
#define SOCKET_ERROR -1

// TODO Goes on with a connection to a peer that this side started.
Unk8033FC68Result fn_803441E4(Unk8033DB54 **connection, Unk80344F40 *peer) {
    Unk80348138State state;
    s32 received;
    BOOL closed;
    Unk8033DB54 *data = *connection;
    char *end;
    Unk80344F40 *other;
    Unk8033FC68Result result;
    const char *text;
    BOOL isLast;
    Unk80345578 *profile;

    switch (peer->_00) {
        case UNK_80344F40_PROFILE_REQUESTED: break;
        case UNK_80344F40_102:
            result = fn_80345098(connection, peer);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            break;
        case UNK_80344F40_103:
            result = fn_80348138(connection, peer->_08, &state);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            if (state == UNK_80348138_FAILED) {
                fn_80348458(connection, "Error connecting to a peer.");
                return UNK_8033FC68_SOCKET_ERROR;
            }
            if (state == UNK_80348138_CONNECTED) {
                isLast = TRUE;
                if (!fn_803458D0(connection, peer->_0C, &profile)) {
                    fn_80348458(connection, "Error connecting to a peer.");
                    return UNK_8033FC68_SOCKET_ERROR;
                }
                fn_8033F4A0(connection, &peer->_2C, "\\auth\\");
                fn_8033F4A0(connection, &peer->_2C, "\\pid\\");
                fn_8033F4FC(connection, &peer->_2C, data->_1A0);
                fn_8033F4A0(connection, &peer->_2C, "\\nick\\");
                fn_8033F4A0(connection, &peer->_2C, data->_110);
                fn_8033F4A0(connection, &peer->_2C, "\\sig\\");
                fn_8033F4A0(connection, &peer->_2C, profile->_18);
                fn_8033F4A0(connection, &peer->_2C, "\\final\\");
                for (other = data->_450; other != NULL; other = other->_40) {
                    if (other->_0C == peer->_0C && other != peer && other->_00 <= UNK_80344F40_103) {
                        isLast = FALSE;
                    }
                }
                if (isLast) {
                    fn_80339338(profile->_18);
                    profile->_18 = NULL;
                    if (fn_80345CC4(profile)) {
                        fn_80345AB0(connection, profile);
                    }
                }
                peer->_00 = UNK_80344F40_104;
            }
            break;
        case UNK_80344F40_104:
            result = fn_8033F854(connection, peer->_08, &peer->_1C, &received, &closed, "PR");
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            end = strstr(peer->_1C.mData, "\\final\\");
            if (end != NULL) {
                *end = '\0';
                text = peer->_1C.mData;
                if (strncmp(text, "\\anack\\", 7) == 0) {
                    peer->_18++;
                    if (peer->_18 > 1) {
                        fn_80348458(connection, "Error getting buddy authorization.");
                        return UNK_8033FC68_SOCKET_ERROR;
                    }
                    result = fn_80345010(connection, peer);
                    if (result != UNK_8033FC68_SUCCESS) {
                        return result;
                    }
                } else if (strncmp(text, "\\aack\\", 6) != 0) {
                    fn_80348458(connection, "Error parsing buddy message.");
                    return UNK_8033FC68_SOCKET_ERROR;
                }
                peer->_00 = UNK_80344F40_OPEN;
                peer->_1C.mLength = 0;
            }
            break;
    }
    if (peer->_2C.mLength > 0) {
        result = fn_8033F994(connection, peer->_08, &peer->_2C, &closed, TRUE, "PR");
        if (closed || result != UNK_8033FC68_SUCCESS) {
            peer->_00 = UNK_80344F40_CLOSED;
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: reads the first message of a peer that connected: checks its signature and answers
Unk8033FC68Result fn_80344544(Unk8033DB54 **connection, Unk80344F40 *peer) {
    char text[0x100];
    char signature[33];
    char digest[33];
    char nick[31];
    char number[16];
    s32 received;
    BOOL closed;
    s32 profileId;
    char *end;
    Unk8033DB54 *data = *connection;
    Unk8033FC68Result result = fn_8033F854(connection, peer->_08, &peer->_1C, &received, &closed, "PR");

    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    if (closed) {
        peer->_00 = UNK_80344F40_CLOSED;
        return UNK_8033FC68_SUCCESS;
    }
    end = strstr(peer->_1C.mData, "\\final\\");
    if (end != NULL) {
        *end = '\0';
        if (strncmp(peer->_1C.mData, "\\auth\\", 6) == 0) {
            if (!fn_8034808C(peer->_1C.mData, "\\pid\\", number, sizeof(number))) {
                peer->_00 = UNK_80344F40_CLOSED;
                return UNK_8033FC68_SUCCESS;
            }
            profileId = atoi(number);
            if (!fn_8034808C(peer->_1C.mData, "\\nick\\", nick, sizeof(nick))) {
                peer->_00 = UNK_80344F40_CLOSED;
                return UNK_8033FC68_SUCCESS;
            }
            if (!fn_8034808C(peer->_1C.mData, "\\sig\\", signature, sizeof(signature))) {
                peer->_00 = UNK_80344F40_CLOSED;
                return UNK_8033FC68_SUCCESS;
            }
            sprintf(text, "%s%d%d", data->_177, data->_1A0, profileId);
            fn_80337A0C(text, strlen(text), digest);
            if (strcmp(signature, digest) != 0) {
                fn_8033F4A0(connection, &peer->_2C, "\\anack\\");
                fn_8033F4A0(connection, &peer->_2C, "\\final\\");
                peer->_00 = UNK_80344F40_CLOSED;
                return UNK_8033FC68_SUCCESS;
            }
            fn_8033F4A0(connection, &peer->_2C, "\\aack\\");
            fn_8033F4A0(connection, &peer->_2C, "\\final\\");
            peer->_0C = profileId;
            peer->_00 = UNK_80344F40_OPEN;
        } else {
            peer->_00 = UNK_80344F40_CLOSED;
            return UNK_8033FC68_SUCCESS;
        }
        peer->_1C.mLength = 0;
    }
    return UNK_8033FC68_SUCCESS;
}

// Sends the messages that wait for a peer.
static inline Unk8033FC68Result sendMessages(Unk8033DB54 **connection, Unk80344F40 *peer) {
    Unk80345290 *message;
    BOOL closed;
    Unk8033FC68Result result;

    if (peer->_2C.mLength != 0) {
        return UNK_8033FC68_SUCCESS;
    }
    while (fn_80335EE8(peer->_3C) != 0) {
        message = (Unk80345290 *)fn_80335EF0(peer->_3C, 0);
        result = fn_8033F994(connection, peer->_08, &message->_00, &closed, FALSE, "PR");
        if (closed || result != UNK_8033FC68_SUCCESS) {
            peer->_00 = UNK_80344F40_CLOSED;
            return UNK_8033FC68_SUCCESS;
        }
        if (message->_00._C != message->_00.mLength) {
            break;
        }
        fn_80336270(peer->_3C, 0);
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Sends to a peer and receives from it.
Unk8033FC68Result fn_80344744(Unk8033DB54 **connection, Unk80344F40 *peer) {
    s32 received;
    BOOL closed;
    char *message;
    s32 type;
    s32 length;
    Unk8033FC68Result result;
    Unk8033CE74 callback;
    Unk8033DB54 *data = *connection;

    if (peer->_2C.mLength != 0) {
        result = fn_8033F994(connection, peer->_08, &peer->_2C, &closed, TRUE, "PR");
        if (closed || result != UNK_8033FC68_SUCCESS) {
            peer->_00 = UNK_80344F40_CLOSED;
            return UNK_8033FC68_SUCCESS;
        }
    }
    if (peer->_2C.mLength == 0) {
        result = sendMessages(connection, peer);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        if (peer->_00 == UNK_80344F40_CLOSED) {
            return UNK_8033FC68_SUCCESS;
        }
    }
    result = fn_8033F854(connection, peer->_08, &peer->_1C, &received, &closed, "PR");
    if (result != UNK_8033FC68_SUCCESS) {
        peer->_00 = UNK_80344F40_CLOSED;
        return UNK_8033FC68_SUCCESS;
    }
    if (received > 0) {
        peer->_10 = fn_80338B08(NULL) + PEER_TIME_LIMIT;
    }
    do {
        result = fn_8033FA94(connection, &peer->_1C, &message, &type, &length);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        if (message != NULL) {
            switch (type) {
                case 1: {
                    callback = data->_1A8[3];
                    if (callback._0 != NULL) {
                        Unk8033E4C0 *info = (Unk8033E4C0 *)fn_80339314(sizeof(Unk8033E4C0));
                        if (info == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        info->_0 = peer->_0C;
                        info->_8 = fn_80338F04(message);
                        info->_4 = fn_80338B08(NULL);
                        result = fn_8033FD28(connection, callback, info, NULL, UNK_8033FD28_2);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                    break;
                }
                case 5: {
                    callback = data->_1A8[4];
                    if (callback._0 != NULL) {
                        Unk8033E4C0 *info = (Unk8033E4C0 *)fn_80339314(sizeof(Unk8033E4C0));
                        if (info == NULL) {
                            fn_80348458(connection, "Out of memory.");
                            return UNK_8033FC68_OUT_OF_MEMORY;
                        }
                        info->_0 = peer->_0C;
                        info->_8 = fn_80338F04(message);
                        info->_4 = fn_80338B08(NULL);
                        result = fn_8033FD28(connection, callback, info, NULL, UNK_8033FD28_2);
                        if (result != UNK_8033FC68_SUCCESS) {
                            return result;
                        }
                    }
                    break;
                }
                case 102: fn_8033EED0(connection, peer->_0C, 103, "1", 0); break;
                case 200:
                case 201:
                case 202:
                case 203:
                case 204:
                case 205:
                case 206:
                case 207:
                case 208: fn_80347D3C(connection, peer, type, peer->_1C.mData, message, length); break;
            }
            fn_8033FBE8(connection, &peer->_1C);
        }
    } while (message != NULL);
    if (closed) {
        peer->_00 = UNK_80344F40_CLOSED;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: closes the connection to a peer and frees it
void fn_80344AEC(Unk8033DB54 **, Unk80344F40 *peer) {
    fn_80337C30(peer->_08, 2);
    fn_80337BFC(peer->_08);
    fn_80339338(peer->_1C.mData);
    peer->_1C.mData = NULL;
    fn_80339338(peer->_2C.mData);
    peer->_2C.mData = NULL;
    if (peer->_3C != NULL) {
        fn_80335E54(peer->_3C);
        peer->_3C = NULL;
    }
    fn_80339338(peer);
}

// TODO Removes a connection to a peer. The messages that were not sent go through the server.
void fn_80344B68(Unk8033DB54 **connection, Unk80344F40 *peer) {
    Unk80344F40 *previous;
    const Unk80345290 *message;
    Unk8033DB54 *data = *connection;

    if (data->_450 == peer) {
        data->_450 = peer->_40;
    } else {
        previous = data->_450;
        while (previous->_40 != peer) {
            if (previous->_40 == NULL) {
                return;
            }
            previous = previous->_40;
        }
        previous->_40 = peer->_40;
    }
    while (fn_80335EE8(peer->_3C) != 0) {
        message = (Unk80345290 *)fn_80335EF0(peer->_3C, 0);
        if (message->_10 < 100) {
            fn_8033EDDC(connection, peer->_0C, message->_10, message->_00.mData + message->_14);
        }
        fn_80336270(peer->_3C, 0);
    }
    fn_80344AEC(connection, peer);
}

// Sets the sizes of the buffers of a socket for messages to peers.
static inline void prepareSocket(s32 socket) {
    fn_803386CC(socket, 0x4000);
    fn_803386CC(socket, 0x8000);
    fn_803386CC(socket, 0x10000);
    fn_803386CC(socket, 0x20000);
    fn_803386CC(socket, 0x40000);
    fn_80338728(socket, 0x4000);
    fn_80338728(socket, 0x8000);
    fn_80338728(socket, 0x10000);
    fn_80338784(socket);
    fn_803387E8(socket);
}

// TODO Accepts a peer and goes on with all the connections to peers.
Unk8033FC68Result fn_80344C7C(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    Unk80344F40 *next;
    Unk80344F40 *peer;
    s32 socket;
    Unk8033FC68Result result;

    if (data->_220 != SOCKET_ERROR && fn_8033884C(data->_220)) {
        socket = fn_80337D74(data->_220, NULL, NULL);
        if (socket != SOCKET_ERROR) {
            peer = fn_80344F40(connection, -1, FALSE);
            if (peer != NULL) {
                peer->_00 = UNK_80344F40_104;
                peer->_08 = socket;
                fn_80338654(socket, FALSE);
                prepareSocket(peer->_08);
            } else {
                fn_80337BFC(socket);
            }
        }
    }
    for (peer = data->_450; peer != NULL; peer = next) {
        next = peer->_40;
        result = UNK_8033FC68_SUCCESS;
        if (peer->_00 != UNK_80344F40_OPEN) {
            if (peer->_04) {
                result = fn_803441E4(connection, peer);
            } else {
                result = fn_80344544(connection, peer);
            }
        }
        if (result == UNK_8033FC68_SUCCESS && peer->_00 == UNK_80344F40_OPEN) {
            result = fn_80344744(connection, peer);
        }
        if (peer->_00 == UNK_80344F40_CLOSED || result != UNK_8033FC68_SUCCESS || fn_80338B08(NULL) > peer->_10) {
            fn_80344B68(connection, peer);
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: finds the open connection to a profile
Unk80344F40 *fn_80344ED0(Unk8033DB54 **connection, s32 profileId) {
    for (Unk80344F40 *peer = (*connection)->_450; peer != NULL; peer = peer->_40) {
        if (peer->_0C == profileId && peer->_00 == UNK_80344F40_OPEN) {
            return peer;
        }
    }
    return NULL;
}

// TODO Name: called by fn_80335E54 and fn_80336270 for each message to a peer
void fn_80344F08(void *element) {
    Unk80345290 *message = (Unk80345290 *)element;
    fn_80339338(message->_00.mData);
    message->_00.mData = NULL;
}

// TODO Name: adds a connection to a peer
Unk80344F40 *fn_80344F40(Unk8033DB54 **connection, s32 profileId, BOOL here) {
    Unk80344F40 *peer;
    Unk8033DB54 *data = *connection;
    peer = (Unk80344F40 *)fn_80339314(sizeof(Unk80344F40));
    if (peer == NULL) {
        return NULL;
    }
    memset(peer, 0, sizeof(Unk80344F40));
    peer->_00 = UNK_80344F40_CREATED;
    peer->_04 = here;
    peer->_08 = -1;
    peer->_0C = profileId;
    peer->_10 = fn_80338B08(NULL) + PEER_TIME_LIMIT;
    peer->_40 = data->_450;
    peer->_3C = fn_80335DB8(sizeof(Unk80345290), 0, fn_80344F08);
    data->_450 = peer;
    return peer;
}

// TODO Name: asks for the profile of a peer
Unk8033FC68Result fn_80345010(Unk8033DB54 **connection, Unk80344F40 *peer) {
    Unk80343EDC *request;
    Unk8033FC68Result result = fn_80343EDC(connection, UNK_80343EDC_PROFILE, NULL, &request, FALSE, NULL, NULL);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_80343790(connection, peer->_0C, request->_18);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    peer->_00 = UNK_80344F40_PROFILE_REQUESTED;
    return UNK_8033FC68_SUCCESS;
}

// TODO Starts to connect to a peer.
Unk8033FC68Result fn_80345098(Unk8033DB54 **connection, Unk80344F40 *peer) {
    SOSockAddrIn address;
    Unk80345578 *profile;

    if (!fn_803458D0(connection, peer->_0C, &profile)) {
        fn_80348458(connection, "Error connecting to a peer.");
        return UNK_8033FC68_SOCKET_ERROR;
    }
    peer->_08 = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, 0);
    if (peer->_08 == SOCKET_ERROR) {
        fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error creating a socket.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_FALSE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    if (!fn_80338654(peer->_08, FALSE)) {
        fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error making a socket non-blocking.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_FALSE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    prepareSocket(peer->_08);
    memset(&address, 0, sizeof(address));
    address.family = SO_PF_INET;
    address.addr.addr = profile->_08->_10;
    address.port = profile->_08->_14;
    if (fn_80337CDC(peer->_08, &address, sizeof(address)) == SOCKET_ERROR) {
        s32 error = fn_80337FA8(peer->_08);
        if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error connecting a socket.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
    }
    peer->_00 = UNK_80344F40_103;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: adds a message to the array of a peer
Unk8033FC68Result fn_80345290(Unk8033DB54 **connection, Unk80344F40 *peer, s32 type, const char *text) {
    Unk80345290 message;
    s32 length = strlen(text);
    memset(&message, 0, sizeof(message));
    message._10 = type;
    Unk8033FC68Result result = fn_8033F4A0(connection, &message._00, "\\m\\");
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4FC(connection, &message._00, type);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4A0(connection, &message._00, "\\len\\");
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4FC(connection, &message._00, length);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4A0(connection, &message._00, "\\msg\\\n");
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    message._14 = message._00.mLength;
    result = fn_8033F3C4(connection, &message._00, text, length);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F31C(connection, &message._00, '\0');
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    fn_80335F20(peer->_3C, &message);
    peer->_10 = fn_80338B08(NULL) + PEER_TIME_LIMIT;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a header with "\xfer\" to a peer
Unk8033FC68Result fn_803453EC(Unk8033DB54 **connection, Unk80344F40 *peer, s32 type, const Unk80347D3C *transfer) {
    char text[64];
    sprintf(text, "\\m\\%d\\xfer\\%d %u %u", type, transfer->_0, transfer->_4, transfer->_8);
    return fn_8033F7F8(connection, peer, text);
}

// TODO Name: sends the end of a header and the text of the message; a length of -1 stands for the length of the string
Unk8033FC68Result fn_80345454(Unk8033DB54 **connection, Unk80344F40 *peer, const char *text, s32 length) {
    char header[32];
    if (text == NULL) {
        text = "";
    }
    if (length == -1) {
        length = strlen(text);
    }
    sprintf(header, "\\len\\%d\\msg\\\n", length);
    Unk8033FC68Result result = fn_8033F7F8(connection, peer, header);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F70C(connection, peer, text, length);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F660(connection, peer, '\0');
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    peer->_10 = fn_80338B08(NULL) + PEER_TIME_LIMIT;
    return UNK_8033FC68_SUCCESS;
}
