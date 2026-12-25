#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <stdio.h>
#include <string.h>

extern const char *lbl_8044BB78[254]; // names of the keys
// 0 until fn_803394D4 ends. It stores 2 if bit 0 of the answer is set, else 3 if bit 1 is set, else 1. It also stores 1
// when it has no socket, or no answer 2000 ms after it sent its packet again.
extern s32 lbl_80640368;

// Clears _830 if a server has its address.
static inline void clearAddress(Unk8035E8B0 *browser, const Unk8035D660 *server) {
    if (server != NULL && server->_00 == browser->_830 && server->_04 == browser->_834) {
        browser->_830 = 0;
    }
}

// TODO Name: function that the list of servers calls
void fn_8035E084(Unk8035F028 *list, Unk8035F028Event event, Unk8035D660 *server, void *param) {
    Unk8035E8B0 *browser = (Unk8035E8B0 *)param;

    switch (event) {
        case UNK_8035F028_ADDED:
            browser->_838(browser, UNK_8035E3B8_ADDED, server, browser->_83C);
            if ((!(server->_14 & UNK_8035D660_KEYS) || !(server->_14 & UNK_8035D660_ANSWERED)) &&
                !(server->_14 & UNK_8035D660_ANY_ASK) && !browser->_82C) {
                Unk8035CD38Type type;
                if (server->_15 & UNK_803605F0_1) {
                    if (browser->_04C._000 == UNK_8035F028_LOCAL || browser->_000._40 == 0) {
                        type = UNK_8035CD38_ALL_KEYS;
                    } else {
                        type = UNK_8035CD38_SOME_KEYS;
                    }
                } else {
                    type = UNK_8035CD38_NOTHING;
                }
                if (list->_7D0 & UNK_8035F028_NUMBER_FIRST) {
                    fn_8035CD38(&browser->_000, server, FALSE, type, TRUE);
                } else {
                    fn_8035CD38(&browser->_000, server, FALSE, type, FALSE);
                }
            }
            break;
        case UNK_8035F028_UPDATED:
            if (!(server->_14 & (UNK_8035D660_KEYS | UNK_8035D660_ANSWERED))) {
                browser->_838(browser, UNK_8035E3B8_NO_KEYS, server, browser->_83C);
            } else {
                browser->_838(browser, UNK_8035E3B8_KEYS, server, browser->_83C);
            }
            break;
        case UNK_8035F028_REMOVED:
            if (server->_14 & UNK_8035D660_ANY_ASK) {
                fn_8035D384(&browser->_000, server);
            }
            browser->_838(browser, UNK_8035E3B8_REMOVED, server, browser->_83C);
            break;
        case UNK_8035F028_END:
            if (browser->_828) {
                fn_80360044(list);
            }
            if (fn_80335EE8(list->_004) == 0 || browser->_000._08.mCount == 0) {
                browser->_838(browser, UNK_8035E3B8_END, NULL, browser->_83C);
            }
            break;
        case UNK_8035F028_ERROR:        browser->_838(browser, UNK_8035E3B8_ERROR, NULL, browser->_83C); break;
        case UNK_8035F028_OWN_ADDRESS:  fn_8035CCBC(&browser->_000, browser->_04C._6A4); break;
        case UNK_8035F028_DISCONNECTED:
        case UNK_8035F028_7:            break;
    }
    clearAddress(browser, server);
}

// TODO Name: function that is called when servers send their keys
void fn_8035E2BC(Unk8035CC1C *, Unk8035CC1CEvent event, Unk8035D660 *server, void *param) {
    Unk8035E8B0 *browser = (Unk8035E8B0 *)param;

    switch (event) {
        case UNK_8035CC1C_NO_ANSWER: browser->_838(browser, UNK_8035E3B8_NO_KEYS, server, browser->_83C); break;
        case UNK_8035CC1C_ANSWER:    browser->_838(browser, UNK_8035E3B8_KEYS, server, browser->_83C); break;
        case UNK_8035CC1C_END:       browser->_838(browser, UNK_8035E3B8_END, server, browser->_83C); break;
        case UNK_8035CC1C_NUMBER:    browser->_838(browser, UNK_8035E3B8_NUMBER, server, browser->_83C); return;
    }
    clearAddress(browser, server);
}

// TODO Name: allocates a search for servers; returns NULL unless lbl_80640368 is 1 or noCheck is set
Unk8035E8B0 *fn_8035E3B8(const char *arg0,
                         const char *arg1,
                         const char *arg2,
                         s32 arg3,
                         s32 limit,
                         Unk8035CC1CKind kind,
                         BOOL noCheck,
                         Unk8035E3B8Callback callback,
                         void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return NULL;
    }
    Unk8035E8B0 *browser = (Unk8035E8B0 *)fn_80339314(sizeof(Unk8035E8B0));
    if (browser == NULL) {
        return NULL;
    }
    browser->_838 = callback;
    browser->_83C = param;
    browser->_82C = FALSE;
    fn_8035F24C(&browser->_04C, arg0, arg1, arg2, arg3, noCheck, fn_8035E084, browser);
    fn_8035CC1C(&browser->_000, limit, kind, noCheck, fn_8035E2BC, browser);
    return browser;
}

// TODO Name: frees a search for servers
void fn_8035E49C(Unk8035E8B0 *browser) {
    fn_803601B0(&browser->_04C);
    fn_8035CCE4(&browser->_000);
    fn_80339338(browser);
}

// TODO Name: asks for the list of servers; without async, returns when it is complete and all servers were asked
Unk8035F028Result fn_8035E4DC(Unk8035E8B0 *browser,
                              BOOL async,
                              BOOL disconnect,
                              const u8 *keys,
                              s32 keyCount,
                              const char *filter,
                              s32 options,
                              s32 limit) {
    char names[256] = {0};
    const char *name;
    s32 length = 0;
    Unk8035F028Result result;

    browser->_828 = disconnect;
    browser->_000._40 = 0;
    for (s32 i = 0; i < keyCount; i++) {
        name = lbl_8044BB78[keys[i]];
        s32 nameLength = strlen(name);
        if (length + nameLength + 1 >= 256) {
            break;
        }
        length += sprintf(names + length, "\\%s", name);
        fn_8035D364(&browser->_000, keys[i]);
    }
    result = fn_8035F880(&browser->_04C, names, filter, options, limit);
    if (result != UNK_8035F028_SUCCESS) {
        return result;
    }
    if (!async) {
        while (browser->_04C._000 == UNK_8035F028_LIST ||
               (browser->_000._08.mCount > 0 && result == UNK_8035F028_SUCCESS)) {
            fn_80339024(10);
            fn_8035D1E8(&browser->_000);
            result = fn_80362518(&browser->_04C);
        }
    }
    return result;
}

// TODO
Unk8035F028Result fn_8035E620(
    Unk8035E8B0 *browser, BOOL async, BOOL disconnect, const u8 *keys, s32 keyCount, const char *filter, s32 limit) {
    return fn_8035E4DC(browser, async, disconnect, keys, keyCount, filter, UNK_8035E4DC_LIMIT, limit);
}

// TODO Name: searches servers in the local network, on the ports from firstPort to lastPort
Unk8035F028Result fn_8035E62C(Unk8035E8B0 *browser, BOOL async, u16 firstPort, u16 lastPort) {
    Unk8035F028Result result = UNK_8035F028_SUCCESS;

    fn_80360044(&browser->_04C);
    fn_8035CCC4(&browser->_000);
    fn_8035FD80(&browser->_04C, firstPort, lastPort, browser->_000._00);
    if (!async) {
        while (browser->_04C._000 == UNK_8035F028_LOCAL ||
               (browser->_000._08.mCount > 0 && result == UNK_8035F028_SUCCESS)) {
            fn_80339024(10);
            fn_8035D1E8(&browser->_000);
            result = fn_80362518(&browser->_04C);
        }
    }
    return result;
}

// TODO Name: sends data to a server through the server that gives the list
Unk8035F028Result fn_8035E6DC(Unk8035E8B0 *browser, const char *address, u16 port, const void *data, s32 size) {
    return fn_803621E4(&browser->_04C, fn_80337F70(address), SOHtoNs(port), data, size);
}

// TODO Name: sends a number to a server through the server that gives the list
Unk8035F028Result fn_8035E744(Unk8035E8B0 *browser, const char *address, u16 port, u32 cookie) {
    return fn_803622E8(&browser->_04C, fn_80337F70(address), SOHtoNs(port), cookie);
}

// TODO Name: removes a server from the list; fn_8032F848 then prints "Deleted server [%d]"
void fn_8035E7B4(Unk8035E8B0 *browser, Unk8035D660 *server) {
    s32 index = fn_8035EF00(&browser->_04C, server);
    if (index != -1) {
        fn_8035EF88(&browser->_04C, index);
    }
}

// TODO Name: reads what came from the servers and for the list
Unk8035F028Result fn_8035E7F8(Unk8035E8B0 *browser) {
    fn_8035D1E8(&browser->_000);
    return fn_80362518(&browser->_04C);
}

// TODO Name: stops and removes all servers
void fn_8035E82C(Unk8035E8B0 *browser) {
    fn_80360044(&browser->_04C);
    fn_8035CCC4(&browser->_000);
    fn_8035F050(&browser->_04C);
}

// TODO
Unk8035E86CState fn_8035E86C(Unk8035E8B0 *browser) {
    if (browser->_000._08.mCount > 0) {
        return UNK_8035E86C_SERVERS;
    }
    if (browser->_04C._000 == UNK_8035F028_LIST || browser->_04C._000 == UNK_8035F028_LOCAL) {
        return UNK_8035E86C_LIST;
    }
    if (browser->_04C._000 == UNK_8035F028_CLOSED) {
        return UNK_8035E86C_CLOSED;
    }
    return UNK_8035E86C_OPEN;
}

// TODO Returns a server of the list; fn_8032F848 prints its index ("Deleted server [%d]").
Unk8035D660 *fn_8035E8B0(Unk8035E8B0 *browser, s32 index) {
    return fn_8035F028(&browser->_04C, index);
}

// TODO Name: number of servers
s32 fn_8035E8B8(Unk8035E8B0 *browser) {
    return fn_8035F020(&browser->_04C);
}

// TODO Name: sorts the servers by the value of a key
void fn_8035E8C0(Unk8035E8B0 *browser, BOOL ascending, const char *name, Unk8035ED94Type type) {
    Unk8035ED94 key;
    key._100 = type;
    strcpy(key._000, name);
    fn_8035ED94(&browser->_04C, ascending, key);
}
