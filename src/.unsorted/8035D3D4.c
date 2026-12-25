#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

extern Unk80336828 *lbl_80640440; // Unk8035F12C
extern Unk8035D660 *lbl_80640448;

// TODO Name: hash of a string, whatever the case of its letters
s32 fn_8035D3D4(const void *element, s32 bucketCount) {
    return hashText(((const Unk8035F12C *)element)->_0) % bucketCount;
}

// TODO
int fn_8035D448(const void *element0, const void *element1) {
    return strcmpi(((const Unk8035F12C *)element0)->_0, ((const Unk8035F12C *)element1)->_0);
}

// TODO Name: frees the string that an element points to
void fn_8035D454(void *element) {
    fn_80339338(*(char **)element);
}

// TODO Name: table of the strings that are shared, created at the first call
Unk80336828 *fn_8035D45C(Unk8035F028 *) {
    if (lbl_80640440 == NULL) {
        lbl_80640440 = fn_80336828(sizeof(Unk8035F12C), 500, 4, fn_8035D3D4, fn_8035D448, fn_8035D454);
    }
    return lbl_80640440;
}

// TODO Name: frees the table of the strings that are shared if it is empty
void fn_8035D4B4(Unk8035F028 *) {
    if (lbl_80640440 != NULL && fn_80336948(lbl_80640440) == 0) {
        fn_803368CC(lbl_80640440);
        lbl_80640440 = NULL;
    }
}

// TODO Name: frees a server
void fn_8035D4F8(Unk8035D660 **element) {
    Unk8035D660 *server = *element;
    fn_803368CC(server->_18);
    server->_18 = NULL;
    fn_80339338(server);
}

// TODO Name: sets the value of a key
void fn_8035D538(Unk8035D660 *server, const char *name, const char *value) {
    Unk8035D538 key;
    key._0 = fn_8035F12C(NULL, name);
    key._4 = fn_8035F12C(NULL, value);
    fn_803369D0(server->_18, &key);
}

// TODO Name: value of a key
const char *fn_8035D604(Unk8035D660 *server, const char *name, const char *defaultValue) {
    Unk8035D538 key;
    const Unk8035D538 *found;

    if (server == NULL) {
        return NULL;
    }
    key._0 = name;
    found = (const Unk8035D538 *)fn_80336B1C(server->_18, &key);
    if (found == NULL) {
        return defaultValue;
    }
    return found->_4;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicAddress      = %s".
char *fn_8035D7F8(const Unk8035D660 *server) {
    SOInAddr address;
    address.addr = server->_00;
    return SOInetNtoA(address);
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicInetAddres   = %x".
u32 fn_8035D824(const Unk8035D660 *server) {
    return server->_00;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicQueryPort    = %d".
u16 fn_8035D82C(const Unk8035D660 *server) {
    return SONtoHs(server->_04);
}

// TODO Name: public port in network order
u16 fn_8035D834(const Unk8035D660 *server) {
    return server->_04;
}

// TODO fn_8032F5D0 prints the result with "SBServerHasPrivateAddress     = %d".
BOOL fn_8035D83C(const Unk8035D660 *server) {
    return (server->_15 & UNK_803605F0_PRIVATE_ADDRESS) != 0;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateAddress     = %s".
char *fn_8035D848(const Unk8035D660 *server) {
    SOInAddr address;
    address.addr = server->_08;
    return SOInetNtoA(address);
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateInetAddress = %x".
u32 fn_8035D874(const Unk8035D660 *server) {
    return server->_08;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateQueryPort   = %d".
u16 fn_8035D87C(const Unk8035D660 *server) {
    return SONtoHs(server->_0C);
}

// TODO
void fn_8035D884(Unk8035D660 *server, Unk8035D660 *next) {
    server->_24 = next;
}

// TODO
Unk8035D660 *fn_8035D88C(const Unk8035D660 *server) {
    return server->_24;
}

// TODO Name: gives back the two strings of a key
void fn_8035DEA0(void *element) {
    Unk8035D538 *key = (Unk8035D538 *)element;
    fn_8035F1B4(NULL, key->_0);
    fn_8035F1B4(NULL, key->_4);
}

// TODO Name: hash of the name of a key. The DOL holds this function twice, see fn_8035D3D4.
s32 fn_8035DEE0(const void *element, s32 bucketCount) {
    return hashText(((const Unk8035D538 *)element)->_0) % bucketCount;
}

// TODO
int fn_8035DF54(const void *element0, const void *element1) {
    const Unk8035D538 *key0 = (const Unk8035D538 *)element0;
    const Unk8035D538 *key1 = (const Unk8035D538 *)element1;

    if (key0->_0 == NULL || key1->_0 == NULL) {
        return 1;
    }
    return strcmpi(key0->_0, key1->_0);
}

// TODO Name: allocates a server
Unk8035D660 *fn_8035DF7C(Unk8035F028 *, u32 address, u16 port) {
    Unk8035D660 *server = (Unk8035D660 *)fn_80339314(sizeof(Unk8035D660));
    if (server == NULL) {
        return NULL;
    }
    server->_18 = fn_80336828(sizeof(Unk8035D538), 8, 4, fn_8035DEE0, fn_8035DF54, fn_8035DEA0);
    if (server->_18 == NULL) {
        fn_80339338(server);
        return NULL;
    }
    server->_14 = 0;
    server->_15 = 0;
    server->_24 = NULL;
    server->_1C = 0;
    server->_10 = 0;
    server->_00 = address;
    server->_04 = port;
    server->_08 = 0;
    server->_0C = 0;
    return server;
}

// TODO
void fn_8035E044(Unk8035D660 *server, u8 flags) {
    server->_15 = flags;
}

// TODO Name: sets the private address and port, in network order
void fn_8035E04C(Unk8035D660 *server, u32 address, u16 port) {
    server->_08 = address;
    server->_0C = port;
}

// TODO
void fn_8035E058(Unk8035D660 *server, u32 address) {
    server->_10 = address;
}

// TODO
void fn_8035E060(Unk8035D660 *server, u8 state) {
    server->_14 = state;
}

// TODO
u8 fn_8035E068(const Unk8035D660 *server) {
    return server->_14;
}

// TODO Name: whether fn_8035DF7C failed. No code writes lbl_80640448, which is NULL.
BOOL fn_8035E070(const Unk8035D660 *server) {
    return server == lbl_80640448;
}
