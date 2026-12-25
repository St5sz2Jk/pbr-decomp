#include ".unsorted/802ED204.hpp"
#include ".unsorted/8031C124.hpp"

#include <cstdio>
#include <cstring>
#include <revolution/os.h>

#define CRC32_POLYNOMIAL 0xEDB88320
#define CRC8_POLYNOMIAL 0x07

extern "C" {

char lbl_80449C08[33] = "0123456789abcdefghijklmnopqrstuv"; // digits of base 32

#define BLOCK_SIZE 0x40

#define LENGTH_OFFSET 0x38 // of the length in the last block

// Size left when the end of the data takes one padded block, which is then the first one.
#define SINGLE_BLOCK_LEFT (BLOCK_SIZE - 1)

#define ROTATE_LEFT(value, count) (((value) << (count)) | ((value) >> (32 - (count))))

#define CHOOSE(x, y, z) (((x) & (y)) | (~(x) & (z)))

#define PARITY(x, y, z) ((x) ^ (y) ^ (z))

#define MAJORITY(x, y, z) (((x) & (y)) | ((x) & (z)) | ((y) & (z)))

#define ROUND(function, constant)                                                                                      \
    do {                                                                                                               \
        mixed = function(b, c, d);                                                                                     \
        temp = ROTATE_LEFT(a, 5);                                                                                      \
        temp += mixed + e + constant + *word++;                                                                        \
        e = d;                                                                                                         \
        d = c;                                                                                                         \
        c = ROTATE_LEFT(b, 30);                                                                                        \
        b = a;                                                                                                         \
        a = temp;                                                                                                      \
    } while (0)

#define ROUNDS(function, constant)                                                                                     \
    do {                                                                                                               \
        ROUND(function, constant);                                                                                     \
        ROUND(function, constant);                                                                                     \
        ROUND(function, constant);                                                                                     \
        ROUND(function, constant);                                                                                     \
        ROUND(function, constant);                                                                                     \
    } while (0)

// TODO Computes the SHA-1 of the data.
void fn_80331A4C(u8 *digest, const u8 *data, u32 size) {
    u8 padded[BLOCK_SIZE * 2]; // end of the data, 0x80, zeros, then the length in bits
    u32 words[80];
    u32 h0 = 0x67452301;
    u32 h1 = 0xEFCDAB89;
    u32 h2 = 0x98BADCFE;
    u32 h3 = 0x10325476;
    u32 h4 = 0xC3D2E1F0;
    s32 rest = size & (BLOCK_SIZE - 1);
    u32 *word;

    if (rest > 0) {
        memcpy(padded, data + (size - rest), rest);
    }
    padded[rest++] = 0x80;
    if (rest <= LENGTH_OFFSET) {
        memset(padded + rest, 0, LENGTH_OFFSET - rest);
        rest = LENGTH_OFFSET;
    } else {
        memset(padded + rest, 0, BLOCK_SIZE + LENGTH_OFFSET - rest);
        rest = BLOCK_SIZE + LENGTH_OFFSET;
    }
    padded[rest++] = 0;
    padded[rest++] = 0;
    padded[rest++] = 0;
    padded[rest++] = 0;
    padded[rest++] = size >> 21;
    padded[rest++] = size >> 13;
    padded[rest++] = size >> 5;
    padded[rest++] = size << 3;

    // From here on, the size left.
    rest = rest == BLOCK_SIZE ? (size + 8) | (BLOCK_SIZE - 1) : ((size + 8) | (BLOCK_SIZE - 1)) + 1;

    while (rest > 0) {
        const u32 *block;
        u32 a;
        u32 b;
        u32 c;
        u32 d;
        u32 e;
        u32 mixed;
        u32 temp;
        s32 i;

        // SHA-1 reads the bytes as big-endian words, which a load of the console gives.
        switch (rest) {
            case SINGLE_BLOCK_LEFT: block = (const u32 *)padded; break;
            case BLOCK_SIZE:        block = &((const u32 *)padded)[BLOCK_SIZE / sizeof(u32)]; break;
            case BLOCK_SIZE * 2:    block = (const u32 *)padded; break;
            default:
                block = (const u32 *)data;
                data += BLOCK_SIZE;
                break;
        }

        word = words;
        for (i = 0; i < 16; i++) {
            *word++ = *block++;
        }
        for (i = 16; i < 80; i++) {
            u32 value = word[-3] ^ word[-8] ^ word[-14] ^ word[-16];
            *word++ = ROTATE_LEFT(value, 1);
        }

        word = words;
        a = h0;
        b = h1;
        c = h2;
        d = h3;
        e = h4;
        ROUNDS(CHOOSE, 0x5A827999);
        ROUNDS(CHOOSE, 0x5A827999);
        ROUNDS(CHOOSE, 0x5A827999);
        ROUNDS(CHOOSE, 0x5A827999);

        ROUNDS(PARITY, 0x6ED9EBA1);
        ROUNDS(PARITY, 0x6ED9EBA1);
        ROUNDS(PARITY, 0x6ED9EBA1);
        ROUNDS(PARITY, 0x6ED9EBA1);

        ROUNDS(MAJORITY, 0x8F1BBCDC);
        ROUNDS(MAJORITY, 0x8F1BBCDC);
        ROUNDS(MAJORITY, 0x8F1BBCDC);
        ROUNDS(MAJORITY, 0x8F1BBCDC);

        ROUNDS(PARITY, 0xCA62C1D6);
        ROUNDS(PARITY, 0xCA62C1D6);
        ROUNDS(PARITY, 0xCA62C1D6);
        ROUNDS(PARITY, 0xCA62C1D6);

        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
        rest -= BLOCK_SIZE;
    }

    word = (u32 *)digest;
    word[0] = h0;
    word[1] = h1;
    word[2] = h2;
    word[3] = h3;
    word[4] = h4;
}

// Flags of a friend entry or of an id of the login.
static inline u32 getFlags(const Unk803331D0 *ids) {
    return ids->_0 >> 11;
}

// Leaves the entry as it is when the flags do not fit.
static inline void setFlags(Unk803331D0 *ids, u32 flags) {
    if (flags & ~0x1FFFFF) {
        return;
    }
    ids->_0 = (ids->_0 & 0x7FF) | flags << 11;
}

// CRC-32 of the words of the ids with their bytes reversed, without the last word, which holds it.
static inline u32 getChecksum(const Unk80333578 *loginIds) {
    const s32 wordCount = sizeof(Unk80333578) / sizeof(u32);
    u32 table[256];
    u32 words[wordCount];
    s32 i;

    fn_802EE6D8(table, CRC32_POLYNOMIAL);
    for (i = 0; i < wordCount; i++) {
        words[i] = swap32(reinterpret_cast<const u32 *>(loginIds)[i]);
    }
    return fn_802EE848(table, reinterpret_cast<const u8 *>(words), offsetof(Unk80333578, _3C));
}

// TODO Returns the "UserID" that fn_80320E98 prints.
u64 fn_80332B0C(const Unk803331D0 *ids) {
    return static_cast<u64>(ids->_0 & 0x7FF) << 32 | ids->_4;
}

// TODO Returns the "PlayerID" that fn_80320E98 prints.
u32 fn_80332B1C(const Unk803331D0 *arg0) {
    return arg0->_8;
}

// TODO Sets the "UserID" of fn_80332B0C; fn_80321720 calls it.
void fn_80332B24(Unk803331D0 *ids, u64 id) {
    u32 high = id >> 32;

    if ((high & ~0x7FF) == 0) {
        ids->_0 = (ids->_0 & ~0x7FF) | high;
    }
    ids->_4 = id;
}

// TODO Sets the "PlayerID" of fn_80332B1C; fn_80321554 calls it.
void fn_80332B44(Unk803331D0 *arg0, u32 arg1) {
    arg0->_8 = arg1;
}

// TODO Tells whether flag 4 of a friend entry of type 3 is set; the friend list functions test it.
BOOL fn_80332B4C(const Unk803331D0 *friendData) {
    if ((getFlags(friendData) & 3) == 3) {
        return (getFlags(friendData) & 4) != 0;
    }
    return FALSE;
}

// TODO Bits 11 and 12 of a friend entry; the friend list functions test them.
s32 fn_80332B70(const Unk803331D0 *arg0) {
    return arg0->_0 >> 11 & 0x3;
}

// TODO Sets the flag of fn_80332B4C.
void fn_80332B7C(Unk803331D0 *friendData) {
    u32 flags = getFlags(friendData);

    if ((flags & 3) == 3) {
        setFlags(friendData, (flags & ~4) | 4);
    }
}

// TODO Clears the flag of fn_80332B4C.
void fn_80332BB4(Unk803331D0 *friendData) {
    if ((getFlags(friendData) & 3) == 3) {
        setFlags(friendData, getFlags(friendData) & ~4);
    }
}

// Copies words with the bytes of each reversed.
static inline void swapWords(u32 *to, const u32 *from, s32 count) {
    s32 i;

    for (i = 0; i < count; i++, to++, from++) {
        *to = swap32(*from);
    }
}

// Bits 0 to 6 of the CRC-8 of a profile ID and of the game code, with the bytes of both reversed. It is the high word
// of a friend entry of type 2.
static inline s32 getFriendCheck(u32 profileId, u32 gameCode) {
    u8 table[256];
    u32 words[2];
    u32 values[2] = {profileId, gameCode};

    fn_802EE638(table, CRC8_POLYNOMIAL);
    swapWords(words, values, 2);
    return fn_802EE778(table, reinterpret_cast<const u8 *>(words), sizeof(words)) & 0x7F;
}

// TODO Tells whether the high word of a friend key is the one that fn_803338A4 makes for its low word, a profile ID.
// Returns FALSE when bit 31 of the low word is set.
BOOL fn_80332BE8(const Unk80333578 *loginIds, u64 friendKey) {
    u32 gameCode = loginIds->_24;
    s32 check;

    if (friendKey & 0x80000000) {
        return FALSE;
    }
    check = getFriendCheck(friendKey, gameCode);
    return check == friendKey >> 32;
}

#define USER_TEXT_LENGTH 9
#define PLAYER_TEXT_LENGTH 7
#define LOGIN_TEXT_SIZE 21

// Writes a value in base 32.
static inline void writeDigits(char *text, u64 value, s32 length) {
    const char *digits = lbl_80449C08;
    s32 i;

    for (i = length - 1; i >= 0; i--) {
        text[i] = digits[value & 0x1F];
        value >>= 5;
    }
    text[length] = '\0';
}

// TODO Writes ids of type 1 as text: the user ID, the game code and the player ID.
void fn_80332CA8(const Unk803331D0 *ids, u32 gameCode, char *text) {
    char userText[LOGIN_TEXT_SIZE];
    char playerText[LOGIN_TEXT_SIZE];
    writeDigits(userText, fn_80332B0C(ids), USER_TEXT_LENGTH);
    writeDigits(playerText, fn_80332B1C(ids), PLAYER_TEXT_LENGTH);
    snprintf(text,
             LOGIN_TEXT_SIZE,
             "%s%c%c%c%c%s",
             userText,
             gameCode >> 24,
             gameCode >> 16 & 0xFF,
             gameCode >> 8 & 0xFF,
             gameCode & 0xFF,
             playerText);
}

// TODO Clears the ids of the login and makes the pseudo ids.
void fn_80332E30(Unk80333578 *loginIds, u32 gameCode) {
    const s32 wordCount = sizeof(Unk80333578) / sizeof(u32);
    u32 table[256];
    u32 words[wordCount];
    s32 i;

    memset(loginIds, 0, sizeof(*loginIds));
    loginIds->_00 = sizeof(*loginIds);
    loginIds->_1C = 0;
    loginIds->_24 = gameCode;
    fn_80333088(&loginIds->_04);
    setFlags(&loginIds->_10, getFlags(&loginIds->_10) & ~3);
    fn_802EE6D8(table, CRC32_POLYNOMIAL);
    for (i = 0; i < wordCount; i++) {
        words[i] = swap32(reinterpret_cast<const u32 *>(loginIds)[i]);
    }
    loginIds->_3C = fn_802EE848(table, reinterpret_cast<const u8 *>(words), offsetof(Unk80333578, _3C));
    loginIds->_20 |= 1;
}

// TODO Makes ids of type 1 from the user ID of the console and a random player ID.
void fn_80333088(Unk803331D0 *ids) {
    u64 seed = static_cast<u32>(OSGetTime());

    fn_80332B24(ids, fn_80334A74());
    fn_80332B44(ids, (seed * 0x5D588B656C078965 + 0x269EC3) >> 32);
    setFlags(ids, (getFlags(ids) & ~3) | 1);
}

// TODO Tells whether the user ID of ids is the one of the console.
BOOL fn_80333150(const Unk803331D0 *ids) {
    return fn_80332B0C(ids) == fn_80334A74();
}

// TODO Tells whether ids are of type 1; fn_80321554 tests the ones of the login.
BOOL fn_803331A0(const Unk803331D0 *ids) {
    return (getFlags(ids) & 3) == 1;
}

// TODO Tells whether the authentic ids of the login are of type 1.
BOOL fn_803331B8(const Unk80333578 *loginIds) {
    return (getFlags(&loginIds->_10) & 3) == 1;
}

// TODO Tells whether a friend entry has a type.
s32 fn_803331D0(const Unk803331D0 *friendData) {
    return (getFlags(friendData) & 3) != 0;
}

// TODO Same code as fn_803331D0; fn_8032AFF4 calls it.
BOOL fn_803331E8(const Unk803331D0 *friendData) {
    return (getFlags(friendData) & 3) != 0;
}

// TODO Makes the ids of the login for the game code of fn_8031C598.
void fn_80333200(Unk80333578 *loginIds) {
    fn_80332E30(loginIds, fn_8031C8D8());
}

// TODO Tells whether the CRC of the ids of the login is right.
BOOL fn_80333238(const Unk80333578 *loginIds) {
    u32 checksum = getChecksum(loginIds);
    if (checksum == loginIds->_3C) {
        return TRUE;
    }
    return FALSE;
}

// TODO Tells whether the ids of the login have authentic ids and a profile ID.
BOOL fn_803333B4(const Unk80333578 *loginIds) {
    BOOL result = (getFlags(&loginIds->_10) & 3) == 1 && loginIds->_1C > 0;
    return result != FALSE;
}

// TODO Sets the authentic ids and the profile ID of the login; fn_8032196C calls it.
void fn_803333E8(Unk80333578 *loginIds, const Unk803331D0 *ids, s32 profileId) {
    loginIds->_10 = *ids;
    loginIds->_1C = profileId;
    loginIds->_3C = getChecksum(loginIds);
    loginIds->_20 |= 1;
}

// TODO The game tests it after the login, then calls fn_80333584.
s32 fn_80333578(const Unk80333578 *loginIds) {
    return loginIds->_20 & 0x1;
}

// TODO The game calls it when fn_80333578 returns 1; fn_80333588 clears that bit.
void fn_80333584(Unk80333578 *loginIds) {
    fn_80333588(loginIds);
}

// TODO Clears the bit that fn_80333578 returns and makes the CRC again.
void fn_80333588(Unk80333578 *loginIds) {
    const s32 wordCount = sizeof(Unk80333578) / sizeof(u32);
    u32 table[256];
    u32 words[wordCount];
    s32 i;

    loginIds->_20 &= ~1;
    fn_802EE6D8(table, CRC32_POLYNOMIAL);
    for (i = 0; i < wordCount; i++) {
        words[i] = swap32(reinterpret_cast<const u32 *>(loginIds)[i]);
    }
    loginIds->_3C = fn_802EE848(table, reinterpret_cast<const u8 *>(words), offsetof(Unk80333578, _3C));
}

// Returns the friend key of a friend entry of type 2.
static inline u64 getFriendKey(const Unk803331D0 *friendData) {
    return static_cast<u64>(friendData->_8) << 32 | friendData->_4;
}

// Returns the profile ID of a friend key, or 0 for a wrong one.
static inline s32 getKeyProfileId(const Unk80333578 *loginIds, u64 friendKey) {
    if (fn_80332BE8(loginIds, friendKey)) {
        return friendKey & 0xFFFFFFFF;
    }
    return 0;
}

// TODO Returns the profile ID of a friend entry: 0 for none, -1 for ids without one.
s32 fn_803336FC(const Unk80333578 *loginIds, const Unk803331D0 *friendData) {
    switch (getFlags(friendData) & 3) {
        case 2: {
            u64 friendKey = getFriendKey(friendData);

            if (fn_80332BE8(loginIds, friendKey)) {
                return getKeyProfileId(loginIds, friendKey);
            }
            return 0;
        }
        case 3:  return friendData->_4;
        case 1:  return -1;
        default: return 0;
    }
}

// TODO Returns the friend key of the profile ID of the login, 0 without a profile ID. The low word is the profile ID.
u64 fn_803338A4(const Unk80333578 *loginIds) {
    u32 profileId = loginIds->_1C;
    u64 friendKey = 0;

    if (profileId != 0) {
        friendKey = static_cast<u64>(getFriendCheck(profileId, loginIds->_24)) << 32 | profileId;
    }
    return friendKey;
}

// TODO Makes a friend entry of type 2 from a 64-bit value.
void fn_80333948(Unk803331D0 *friendData, u64 arg1) {
    memset(friendData, 0, sizeof(*friendData));
    friendData->_4 = arg1;
    friendData->_8 = arg1 >> 32;
    setFlags(friendData, (getFlags(friendData) & ~3) | 2);
}

// TODO Makes a friend entry from the ids of the login: the profile ID with authentic ids, else the pseudo ids.
void fn_803339C0(const Unk80333578 *loginIds, Unk803331D0 *friendData) {
    memset(friendData, 0, sizeof(*friendData));
    if ((getFlags(&loginIds->_10) & 3) == 1) {
        friendData->_4 = loginIds->_1C;
        setFlags(friendData, (getFlags(friendData) & ~3) | 3);
    } else {
        *friendData = loginIds->_04;
    }
}

// TODO Makes a friend entry of type 3 from a profile ID.
void fn_80333A5C(Unk803331D0 *friendData, s32 profileId) {
    memset(friendData, 0, sizeof(*friendData));
    friendData->_4 = profileId;
    setFlags(friendData, (getFlags(friendData) & ~3) | 3);
}

// Writes ids of type 1 as text, with the game code of the login.
static inline void writeLoginText(u32 gameCode, const Unk803331D0 *ids, char *text) {
    char userText[LOGIN_TEXT_SIZE];
    char playerText[LOGIN_TEXT_SIZE];

    writeDigits(userText, fn_80332B0C(ids), USER_TEXT_LENGTH);
    writeDigits(playerText, fn_80332B1C(ids), PLAYER_TEXT_LENGTH);
    snprintf(text,
             LOGIN_TEXT_SIZE,
             "%s%c%c%c%c%s",
             userText,
             gameCode >> 24,
             gameCode >> 16 & 0xFF,
             gameCode >> 8 & 0xFF,
             gameCode & 0xFF,
             playerText);
}

// TODO Writes a friend entry of type 1 as text.
void fn_80333AC4(const Unk80333578 *loginIds, const Unk803331D0 *friendData, char *text) {
    writeLoginText(loginIds->_24, friendData, text);
}

// Returns the type of a friend entry.
static inline u32 getType(const Unk803331D0 *friendData) {
    return getFlags(friendData) & 3;
}

// TODO Tells whether two friend entries are equal.
BOOL fn_80333C4C(const Unk803331D0 *friendData1, const Unk803331D0 *friendData2) {
    u32 type = getType(friendData1);

    if (type != getType(friendData2)) {
        return FALSE;
    }
    if (type == 3) {
        return friendData1->_4 == friendData2->_4;
    } else if (type == 1) {
        return fn_80332B0C(friendData1) == fn_80332B0C(friendData2) &&
               fn_80332B1C(friendData1) == fn_80332B1C(friendData2);
    } else if (type == 2) {
        return getFriendKey(friendData1) == getFriendKey(friendData2);
    }
    return FALSE;
}

// TODO Prints ids, from the strings it leaves. The linker stripped it.
void printIds(const Unk803331D0 *ids) {
    if ((getFlags(ids) & 3) != 0) {
        fn_8031CB34(-1, "%08x: %08x\n", ids->_0, ids->_4);
    } else {
        fn_8031CB34(-1, "invalid\n");
    }
}

// TODO Prints a friend entry.
void fn_80333D0C(const Unk80333578 *loginIds, const Unk803331D0 *friendData) {
    u32 type = getFlags(friendData) & 3;

    if (type == 3) {
        if (fn_80332B4C(friendData)) {
            fn_8031CB34(-1, " GS_ID : %d (ok)\n", friendData->_4);
        } else {
            fn_8031CB34(-1, " GS_ID : %d\n", friendData->_4);
        }
    } else if (type == 2) {
        char text[13];

        snprintf(text, sizeof(text), "%012llu", getFriendKey(friendData));
        fn_8031CB34(-1, " F_KEY : %s\n", text);
    } else if (type == 1) {
        char text[LOGIN_TEXT_SIZE];

        writeLoginText(loginIds->_24, friendData, text);
        fn_8031CB34(-1, " LN_ID : %s\n", text);
    } else {
        fn_8031CB34(-1, " NO_DATA \n");
    }
}

// TODO Prints the ids of the login.
void fn_80333F58(Unk80333578 *loginIds) {
    fn_8031CB34(-1, "*******************************\n");
    fn_8031CB34(-1, " [pseudo login id]\n");
    fn_80333D0C(loginIds, &loginIds->_04);
    fn_8031CB34(-1, "+++++++++++++++++++++++++++++++\n");
    fn_8031CB34(-1, " [authentic login id]\n");
    fn_80333D0C(loginIds, &loginIds->_10);
    fn_8031CB34(-1, "+++++++++++++++++++++++++++++++\n");
    fn_8031CB34(-1, " GS_ID : %d\n", loginIds->_1C);
    fn_8031CB34(-1, "*******************************\n");
}

} // extern "C"
