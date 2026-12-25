#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>

// TODO Name: returns a number from 0 to limit that depends on the key
u8 fn_8035C4F4(const u8 *table, u32 limit, const u8 *key, u32 keyLength, u8 *sum, u32 *position) {
    u32 tries;
    u32 mask;
    u32 value;

    if (limit == 0) {
        return 0;
    }
    tries = 0;
    mask = 1;
    while (mask < limit) {
        mask = (mask << 1) + 1;
    }
    do {
        *sum = table[*sum] + key[(*position)++];
        if (*position >= keyLength) {
            *position = 0;
            *sum += keyLength;
        }
        value = mask & *sum;
        if (++tries > 11) {
            value %= limit;
        }
    } while (value > limit);
    return value;
}

// Sets up a cipher without a key.
static inline void initCipher(Unk8035C848 *cipher) {
    s32 i;
    s32 j;
    cipher->_100 = 1;
    cipher->_101 = 3;
    cipher->_102 = 5;
    cipher->_103 = 7;
    cipher->_104 = 11;
    for (i = 0, j = 255; i < 256; i++, j--) {
        cipher->_000[i] = j;
    }
}

// TODO Name: sets up a cipher from a key
void fn_8035C59C(Unk8035C848 *cipher, const u8 *key, u32 keyLength) {
    s32 i;
    u32 position;
    u8 sum;
    u8 other;
    u8 value;

    if (keyLength < 1) {
        initCipher(cipher);
        return;
    }
    for (i = 0; i < 256; i++) {
        cipher->_000[i] = i;
    }
    position = 0;
    sum = 0;
    for (i = 255; i >= 0; i--) {
        other = fn_8035C4F4(cipher->_000, i, key, keyLength, &sum, &position);
        value = cipher->_000[i];
        cipher->_000[i] = cipher->_000[other];
        cipher->_000[other] = value;
    }
    cipher->_100 = cipher->_000[1];
    cipher->_101 = cipher->_000[3];
    cipher->_102 = cipher->_000[5];
    cipher->_103 = cipher->_000[7];
    cipher->_104 = cipher->_000[sum];
}

// TODO Name: decrypts data in place
void fn_8035C848(Unk8035C848 *cipher, u8 *data, s32 length) {
    for (s32 i = 0; i < length; i++, data++) {
        u8 encrypted = *data;
        cipher->_101 += cipher->_000[cipher->_100];
        cipher->_100++;
        u8 value = cipher->_000[cipher->_104];
        cipher->_000[cipher->_104] = cipher->_000[cipher->_101];
        cipher->_000[cipher->_101] = cipher->_000[cipher->_103];
        cipher->_000[cipher->_103] = cipher->_000[cipher->_100];
        cipher->_000[cipher->_100] = value;
        cipher->_102 += cipher->_000[value];
        cipher->_103 = encrypted ^ cipher->_000[(u8)(cipher->_000[cipher->_102] + cipher->_000[cipher->_100])] ^
                       cipher->_000[cipher->_000[(u8)(cipher->_000[cipher->_101] +
                                                      (cipher->_000[cipher->_103] + cipher->_000[cipher->_104]))]];
        cipher->_104 = encrypted;
        *data = cipher->_103;
    }
}
