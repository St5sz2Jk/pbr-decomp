#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cstring>

extern "C" {

Unk8031CF8C *lbl_806402F0;
s32 lbl_806402F4;

// TODO DWC_InitGHTTP, from the message it prints; counts its calls for fn_8031CEA0.
BOOL fn_8031CE5C(void *arg0) {
    fn_8031CB34(DWC_DEBUG, "DWC_InitGHTTP\n");
    fn_80353EC8();
    lbl_806402F4++;
    return TRUE;
}

// TODO DWC_ShutdownGHTTP, from the message it prints; the last call frees the list lbl_806402F0.
BOOL fn_8031CEA0() {
    fn_8031CB34(DWC_DEBUG, "DWC_ShutdownGHTTP\n");
    if (lbl_806402F4 <= 0) {
        return TRUE;
    }
    fn_80353F18();
    if (--lbl_806402F4 == 0) {
        Unk8031CF8C *entry;
        Unk8031CF8C *next = lbl_806402F0;

        while (next != NULL) {
            entry = next;
            next = next->_18;
            if (entry->_10 != NULL) {
                fn_8031C988(6, entry->_10, 0);
            }
            fn_8031C988(6, entry, 0);
        }
        lbl_806402F0 = NULL;
    }
    return TRUE;
}

// TODO ghttp function, from its counterparts fn_8031CE5C and fn_8031CEA0; fn_803541D0 goes through a list.
BOOL fn_8031CF54() {
    if (fn_8031C56C()) {
        return FALSE;
    }
    fn_803541D0();
    return TRUE;
}

// TODO GHTTPCompleteCallback, from the message it prints; gives the data to the callback of fn_8031D0E8.
BOOL fn_8031CF8C(s32 arg0, Unk80353C6CResult result, const char *data, s32 size, void *param) {
    Unk8031CF8C *entry = static_cast<Unk8031CF8C *>(param);
    Unk8031D0E8Callback callback = entry->_00._4;
    s32 isFreed = entry->_00._C;

    fn_8031CB34(DWC_DEBUG, "GHTTPCompleteCallback result : %d\n", result);
    if (callback != NULL) {
        if (result == 0) {
            callback(data, size, result, entry->_00._0);
        } else {
            if (size > 0) {
                char *text = static_cast<char *>(fn_8031C8EC(6, size + 1));

                memcpy(text, data, size);
                text[size] = '\0';
                fn_8031CB34(DWC_DEBUG, "%s\n", data);
                fn_8031C988(6, text, 0);
            }
            fn_8031D2FC(result);
            callback(NULL, 0, result, entry->_00._0);
        }
    } else {
        fn_8031CB34(DWC_DEBUG, "Callback is NULL\n");
    }
    if (result != 0 || isFreed == 1) {
        if (entry->_10 != NULL) {
            fn_8031C988(6, entry->_10, 0);
        } else {
            isFreed = 1;
        }
    }
    fn_8031D424(entry);
    return isFreed != 0;
}

// Adds an entry to the list lbl_806402F0.
static inline Unk8031CF8C *addEntry(const Unk8031D0E8 *params) {
    Unk8031CF8C *entry = static_cast<Unk8031CF8C *>(fn_8031C8EC(6, sizeof(Unk8031CF8C)));

    if (entry == NULL) {
        return NULL;
    }
    entry->_00 = *params;
    entry->_18 = NULL;
    entry->_10 = NULL;
    if (lbl_806402F0 == NULL) {
        lbl_806402F0 = entry;
        return entry;
    }
    entry->_18 = lbl_806402F0;
    lbl_806402F0 = entry;
    return entry;
}

// TODO Name; the linker stripped it, only its message is in the game: like fn_8031D0E8, with one more parameter.
s32 getDataWithOption(const char *address, s32 option, Unk8031D0E8Callback callback, void *param) {
    Unk8031D0E8 params;
    Unk8031CF8C *entry;
    s32 id;

    if (fn_8031C56C()) {
        return 0;
    }
    params._0 = param;
    params._4 = callback;
    params._8 = 0;
    params._C = option;
    entry = addEntry(&params);
    if (entry == NULL) {
        fn_8031D2FC(-5);
        fn_8031CB34(DWC_DEBUG, "DWC_Alloc Error\n");
        callback(NULL, 0, -5, param);
        return -5;
    }
    id = fn_80353F74(address, 0, fn_8031CF8C, entry);
    if (id < 0) {
        fn_8031D2FC(id);
        callback(NULL, 0, id, param);
        fn_8031D424(entry);
    }
    entry->_14 = id;
    return id;
}

// TODO DWC_GetGHTTPData, from the message it prints.
s32 fn_8031D0E8(const char *address, Unk8031D0E8Callback callback, void *param) {
    Unk8031D0E8 params;
    const Unk8031D0E8 *source = &params;
    Unk8031CF8C *entry;
    s32 id;

    fn_8031CB34(DWC_DEBUG, "DWC_GetGHTTPData\n");
    if (fn_8031C56C()) {
        return 0;
    }
    params._0 = param;
    params._4 = callback;
    params._8 = 0;
    params._C = 1;
    entry = addEntry(source);
    if (entry == NULL) {
        fn_8031D2FC(-5);
        fn_8031CB34(DWC_DEBUG, "DWC_Alloc Error\n");
        callback(NULL, 0, -5, param);
        return -5;
    }
    id = fn_80353F74(address, 0, fn_8031CF8C, entry);
    if (id < 0) {
        fn_8031D2FC(id);
        callback(NULL, 0, id, param);
        fn_8031D424(entry);
    }
    entry->_14 = id;
    fn_80354208(id, 1);
    return id;
}

// TODO Passes the value that fn_8031D0E8 returned to fn_803541DC, then frees the entry.
void fn_8031D280(s32 id) {
    Unk8031CF8C *entry;

    fn_803541DC(id);
    entry = lbl_806402F0;
    while (entry != NULL && entry->_14 != id) {
        entry = entry->_18;
    }
    if (entry != NULL) {
        if (entry->_10 != NULL) {
            fn_8031C988(6, entry->_10, 0);
        }
        fn_8031D424(entry);
    }
}

// TODO Turns a ghttp error into an error and a code for fn_8031C580 ("Main, DWCGHTTP error"); returns the ghttp error.
s32 fn_8031D2FC(s32 result) {
    s32 code = -98000;
    s32 error = 7;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Main, DWCGHTTP error %d\n", result);
    switch (result) {
        case -7: code -= 800; break;
        case -6: code -= 810; break;
        case -5: code -= 840; break;
        case -4:
        case -3:
        case -2: code -= 820; break;
        case -1: code -= 830; break;
        case 1:
        case 20:
            error = 9;
            code -= 1;
            break;
        case 2:  code -= 840; break;
        case 3:  code -= 850; break;
        case 4:  code -= 30; break;
        case 5:  code -= 50; break;
        case 6:
        case 11:
        case 12: code -= 20; break;
        case 7:  code -= 860; break;
        case 8:
        case 9:
        case 10: code -= 870; break;
        case 13:
        case 14: code -= 880; break;
        case 15: code -= 890; break;
        case 16: code -= 900; break;
        case 17: code -= 910; break;
    }
    fn_8031C580(error, code);
    return result;
}

// TODO Takes an entry out of the list lbl_806402F0 and frees it.
void fn_8031D424(Unk8031CF8C *entry) {
    Unk8031CF8C *previous;

    if (lbl_806402F0 == NULL) {
        return;
    }
    if (lbl_806402F0 == entry) {
        Unk8031CF8C *next = lbl_806402F0->_18;

        fn_8031C988(6, lbl_806402F0, 0);
        lbl_806402F0 = next;
        return;
    }
    previous = lbl_806402F0;
    while (previous->_18 != NULL) {
        Unk8031CF8C *current = previous->_18;

        if (current != entry) {
            previous = current;
            continue;
        }
        previous->_18 = current->_18;
        fn_8031C988(6, current, 0);
        break;
    }
}

} // extern "C"
