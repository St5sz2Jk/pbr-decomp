#include ".unsorted/80336CA4.hpp"

#include ".unsorted/8031C124.hpp"

#include <cstdio>
#include <cstring>

#define DIGEST_SIZE 16u

extern "C" {

u8 lbl_8044A3E0[0x40] = {0x80}; // what follows the data

// TODO Starts a hash; the four constants and those of fn_80336F54 are the ones of MD5.
void fn_80336CA4(Unk80336CA4 *state) {
    state->_10[0] = state->_10[1] = 0;
    state->_00[0] = 0x67452301;
    state->_00[1] = 0xEFCDAB89;
    state->_00[2] = 0x98BADCFE;
    state->_00[3] = 0x10325476;
}

// TODO Adds data to a hash.
void fn_80336CE4(Unk80336CA4 *state, const u8 *data, u32 size) {
    u32 used = state->_10[0] / 8 % sizeof(state->_18);
    u32 bits = size * 8;
    u32 offset;

    state->_10[0] += bits;
    if (state->_10[0] < bits) {
        state->_10[1]++;
    }
    state->_10[1] += size >> 29;
    offset = sizeof(state->_18) - used;
    if (size >= offset) {
        memcpy(&state->_18[used], data, offset);
        fn_80336F54(state->_00, state->_18);
        while (offset + sizeof(state->_18) - 1 < size) {
            fn_80336F54(state->_00, (u8 *)&data[offset]);
            offset += sizeof(state->_18);
        }
        used = 0;
    } else {
        offset = 0;
    }
    memcpy(&state->_18[used], &data[offset], size - offset);
}

// Writes a word, low byte first.
static inline void writeWords(u8 *bytes, u32 *words, int size) {
    int i;
    int j;

    for (i = 0, j = 0; j < size; i++, j += 4) {
        bytes[j + 0] = static_cast<u8>(words[i] & 0xFF);
        bytes[j + 1] = static_cast<u8>((words[i] >> 8) & 0xFF);
        bytes[j + 2] = static_cast<u8>((words[i] >> 16) & 0xFF);
        bytes[j + 3] = static_cast<u8>((words[i] >> 24) & 0xFF);
    }
}

// TODO Ends a hash and clears its state.
void fn_80336DD0(u8 *digest, Unk80336CA4 *state) {
    u8 bits[8];
    u32 used;

    writeWords(bits, state->_10, sizeof(bits));
    used = state->_10[0] / 8 % sizeof(state->_18);
    fn_80336CE4(state, lbl_8044A3E0, used < 0x38 ? 0x38 - used : 0x78 - used);
    fn_80336CE4(state, bits, sizeof(bits));
    writeWords(digest, state->_00, DIGEST_SIZE);
    memset(state, 0, sizeof(*state));
}

static inline u32 mixFirst(u32 second, u32 third, u32 fourth) {
    return (second & third) | (~second & fourth);
}

static inline u32 mixSecond(u32 second, u32 third, u32 fourth) {
    return (second & fourth) | (third & ~fourth);
}

static inline u32 mixThird(u32 second, u32 third, u32 fourth) {
    return second ^ third ^ fourth;
}

static inline u32 mixFourth(u32 second, u32 third, u32 fourth) {
    return third ^ (second | ~fourth);
}

// One of the 64 steps of fn_80336F54. It changes the first of the four words of the state.
#define HASH_STEP(mix, first, second, third, fourth, word, constant, bits)                                             \
    do {                                                                                                               \
        first += mix(second, third, fourth) + (word) + (constant);                                                     \
        first = rotateLeft(first, bits);                                                                               \
        first += second;                                                                                               \
    } while (0)

// Reads words, low byte first.
static inline void readWords(u32 *words, u8 *bytes, u32 size) {
    u32 i;
    u32 offset;

    for (i = 0, offset = 0; offset < size; i++, offset += 4) {
        words[i] = bytes[offset] | bytes[offset + 1] << 8 | bytes[offset + 2] << 16 | bytes[offset + 3] << 24;
    }
}

// TODO Name: adds a block of 64 bytes to a hash
void fn_80336F54(u32 *state, u8 *block) {
    u32 state0 = state[0];
    u32 state1 = state[1];
    u32 state2 = state[2];
    u32 state3 = state[3];
    u32 words[16];

    readWords(words, block, sizeof(words));

    HASH_STEP(mixFirst, state0, state1, state2, state3, words[0], 0xD76AA478, 7);
    HASH_STEP(mixFirst, state3, state0, state1, state2, words[1], 0xE8C7B756, 12);
    HASH_STEP(mixFirst, state2, state3, state0, state1, words[2], 0x242070DB, 17);
    HASH_STEP(mixFirst, state1, state2, state3, state0, words[3], 0xC1BDCEEE, 22);
    HASH_STEP(mixFirst, state0, state1, state2, state3, words[4], 0xF57C0FAF, 7);
    HASH_STEP(mixFirst, state3, state0, state1, state2, words[5], 0x4787C62A, 12);
    HASH_STEP(mixFirst, state2, state3, state0, state1, words[6], 0xA8304613, 17);
    HASH_STEP(mixFirst, state1, state2, state3, state0, words[7], 0xFD469501, 22);
    HASH_STEP(mixFirst, state0, state1, state2, state3, words[8], 0x698098D8, 7);
    HASH_STEP(mixFirst, state3, state0, state1, state2, words[9], 0x8B44F7AF, 12);
    HASH_STEP(mixFirst, state2, state3, state0, state1, words[10], 0xFFFF5BB1, 17);
    HASH_STEP(mixFirst, state1, state2, state3, state0, words[11], 0x895CD7BE, 22);
    HASH_STEP(mixFirst, state0, state1, state2, state3, words[12], 0x6B901122, 7);
    HASH_STEP(mixFirst, state3, state0, state1, state2, words[13], 0xFD987193, 12);
    HASH_STEP(mixFirst, state2, state3, state0, state1, words[14], 0xA679438E, 17);
    HASH_STEP(mixFirst, state1, state2, state3, state0, words[15], 0x49B40821, 22);

    HASH_STEP(mixSecond, state0, state1, state2, state3, words[1], 0xF61E2562, 5);
    HASH_STEP(mixSecond, state3, state0, state1, state2, words[6], 0xC040B340, 9);
    HASH_STEP(mixSecond, state2, state3, state0, state1, words[11], 0x265E5A51, 14);
    HASH_STEP(mixSecond, state1, state2, state3, state0, words[0], 0xE9B6C7AA, 20);
    HASH_STEP(mixSecond, state0, state1, state2, state3, words[5], 0xD62F105D, 5);
    HASH_STEP(mixSecond, state3, state0, state1, state2, words[10], 0x02441453, 9);
    HASH_STEP(mixSecond, state2, state3, state0, state1, words[15], 0xD8A1E681, 14);
    HASH_STEP(mixSecond, state1, state2, state3, state0, words[4], 0xE7D3FBC8, 20);
    HASH_STEP(mixSecond, state0, state1, state2, state3, words[9], 0x21E1CDE6, 5);
    HASH_STEP(mixSecond, state3, state0, state1, state2, words[14], 0xC33707D6, 9);
    HASH_STEP(mixSecond, state2, state3, state0, state1, words[3], 0xF4D50D87, 14);
    HASH_STEP(mixSecond, state1, state2, state3, state0, words[8], 0x455A14ED, 20);
    HASH_STEP(mixSecond, state0, state1, state2, state3, words[13], 0xA9E3E905, 5);
    HASH_STEP(mixSecond, state3, state0, state1, state2, words[2], 0xFCEFA3F8, 9);
    HASH_STEP(mixSecond, state2, state3, state0, state1, words[7], 0x676F02D9, 14);
    HASH_STEP(mixSecond, state1, state2, state3, state0, words[12], 0x8D2A4C8A, 20);

    HASH_STEP(mixThird, state0, state1, state2, state3, words[5], 0xFFFA3942, 4);
    HASH_STEP(mixThird, state3, state0, state1, state2, words[8], 0x8771F681, 11);
    HASH_STEP(mixThird, state2, state3, state0, state1, words[11], 0x6D9D6122, 16);
    HASH_STEP(mixThird, state1, state2, state3, state0, words[14], 0xFDE5380C, 23);
    HASH_STEP(mixThird, state0, state1, state2, state3, words[1], 0xA4BEEA44, 4);
    HASH_STEP(mixThird, state3, state0, state1, state2, words[4], 0x4BDECFA9, 11);
    HASH_STEP(mixThird, state2, state3, state0, state1, words[7], 0xF6BB4B60, 16);
    HASH_STEP(mixThird, state1, state2, state3, state0, words[10], 0xBEBFBC70, 23);
    HASH_STEP(mixThird, state0, state1, state2, state3, words[13], 0x289B7EC6, 4);
    HASH_STEP(mixThird, state3, state0, state1, state2, words[0], 0xEAA127FA, 11);
    HASH_STEP(mixThird, state2, state3, state0, state1, words[3], 0xD4EF3085, 16);
    HASH_STEP(mixThird, state1, state2, state3, state0, words[6], 0x04881D05, 23);
    HASH_STEP(mixThird, state0, state1, state2, state3, words[9], 0xD9D4D039, 4);
    HASH_STEP(mixThird, state3, state0, state1, state2, words[12], 0xE6DB99E5, 11);
    HASH_STEP(mixThird, state2, state3, state0, state1, words[15], 0x1FA27CF8, 16);
    HASH_STEP(mixThird, state1, state2, state3, state0, words[2], 0xC4AC5665, 23);

    HASH_STEP(mixFourth, state0, state1, state2, state3, words[0], 0xF4292244, 6);
    HASH_STEP(mixFourth, state3, state0, state1, state2, words[7], 0x432AFF97, 10);
    HASH_STEP(mixFourth, state2, state3, state0, state1, words[14], 0xAB9423A7, 15);
    HASH_STEP(mixFourth, state1, state2, state3, state0, words[5], 0xFC93A039, 21);
    HASH_STEP(mixFourth, state0, state1, state2, state3, words[12], 0x655B59C3, 6);
    HASH_STEP(mixFourth, state3, state0, state1, state2, words[3], 0x8F0CCC92, 10);
    HASH_STEP(mixFourth, state2, state3, state0, state1, words[10], 0xFFEFF47D, 15);
    HASH_STEP(mixFourth, state1, state2, state3, state0, words[1], 0x85845DD1, 21);
    HASH_STEP(mixFourth, state0, state1, state2, state3, words[8], 0x6FA87E4F, 6);
    HASH_STEP(mixFourth, state3, state0, state1, state2, words[15], 0xFE2CE6E0, 10);
    HASH_STEP(mixFourth, state2, state3, state0, state1, words[6], 0xA3014314, 15);
    HASH_STEP(mixFourth, state1, state2, state3, state0, words[13], 0x4E0811A1, 21);
    HASH_STEP(mixFourth, state0, state1, state2, state3, words[4], 0xF7537E82, 6);
    HASH_STEP(mixFourth, state3, state0, state1, state2, words[11], 0xBD3AF235, 10);
    HASH_STEP(mixFourth, state2, state3, state0, state1, words[2], 0x2AD7D2BB, 15);
    HASH_STEP(mixFourth, state1, state2, state3, state0, words[9], 0xEB86D391, 21);

    state[0] += state0;
    state[1] += state1;
    state[2] += state2;
    state[3] += state3;
    memset(words, 0, sizeof(words));
}

// Writes a hash as digits of base 16.
static inline void writeDigits(char *text, const u8 *digest) {
    int i;

    for (i = 0; i < DIGEST_SIZE; i++) {
        sprintf(&text[i * 2], "%02x", digest[i]);
    }
}

// TODO Writes the hash of data as a text of 32 digits.
void fn_80337A0C(const char *data, s32 length, char *text) {
    Unk80336CA4 state;
    u8 digest[DIGEST_SIZE];

    fn_80336CA4(&state);
    fn_80336CE4(&state, reinterpret_cast<const u8 *>(data), length);
    fn_80336DD0(digest, &state);
    writeDigits(text, digest);
}

} // extern "C"
