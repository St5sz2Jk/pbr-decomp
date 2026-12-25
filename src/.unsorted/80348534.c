#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <stdlib.h>
#include <string.h>

// Questions and answers hold characters from '!' to '}'. fn_80348534 can also store '~', as it adds 1 to some of them.
#define FIRST_CHARACTER '!'
#define CHARACTER_COUNT 93
#define QUESTION_LENGTH 32

char lbl_8044B5E0[33] = "3b8dd8995f7c40a9a5c5b7dd5b481341"; // text of 32 characters, from which fn_80348644 takes two

// Computes whether "byte" is odd, from its index, the first byte of the question, the byte before it and whether that
// one was odd.
static inline BOOL isOdd(const u8 *byte, u8 first, s32 index, BOOL previousOdd) {
    return previousOdd ^ ((index ^ byte[-1]) & 1) ^ (first & 1) ^
           (first < FIRST_CHARACTER + CHARACTER_COUNT / 2 ? 1 : 0) ^ (byte[-1] < first ? 1 : 0);
}

// TODO Name: makes the 32 bytes that the other side has to answer
u8 *fn_80348534(u8 *question) {
    s32 i;
    BOOL odd;

    srand(fn_80338FD8());
    question[0] = rand() % CHARACTER_COUNT + FIRST_CHARACTER;
    odd = FALSE;
    for (i = 1; i < QUESTION_LENGTH; i++) {
        odd = isOdd(&question[i], question[0], i, odd);
        question[i] = rand() % CHARACTER_COUNT + FIRST_CHARACTER;
        if ((odd && (question[i] & 1) == 0) || (!odd && (question[i] & 1) == 1)) {
            question[i]++;
        }
    }
    return question;
}

// Tells whether a question comes from fn_80348534.
static inline BOOL isRight(const u8 *question) {
    s32 i;
    BOOL odd = FALSE;

    for (i = 1; i < QUESTION_LENGTH; i++) {
        odd = isOdd(&question[i], question[0], i, odd);
        if ((odd && (question[i] & 1) == 0) || (!odd && (question[i] & 1) == 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: computes the answer to a question
u8 *fn_80348644(u8 *answer, const u8 *question) {
    s32 length = strlen(lbl_8044B5E0);
    BOOL right = isRight(question);
    s32 i;

    for (i = 0; i < QUESTION_LENGTH; i++) {
        if (!right || i == 0 || i == 13) {
            answer[i] = rand() % CHARACTER_COUNT + FIRST_CHARACTER;
        } else {
            char previous;

            if (i == 1 || i == 14) {
                previous = question[i];
            } else {
                previous = question[i - 1];
            }
            answer[i] = abs(question[(i * question[i] + lbl_8044B5E0[(question[i] + i) % length]) % QUESTION_LENGTH] ^
                            lbl_8044B5E0[previous * (i * 0x4647) % length]) %
                            CHARACTER_COUNT +
                        FIRST_CHARACTER;
        }
    }
    return answer;
}

// TODO Name: whether two answers of fn_80348644 are the same. Bytes 0 and 13 are random and not compared
BOOL fn_80348834(const u8 *answer0, const u8 *answer1) {
    for (s32 i = 0; i < QUESTION_LENGTH; i++) {
        if (i != 0 && i != 13 && answer0[i] != answer1[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: allocates a buffer
BOOL fn_803488F8(Unk80348950 *buffer, s32 size) {
    buffer->mData = (u8 *)fn_80339314(size);
    if (buffer->mData == NULL) {
        return FALSE;
    }
    buffer->mSize = size;
    return TRUE;
}

// TODO Name: free space of a buffer
s32 fn_80348950(const Unk80348950 *buffer) {
    return buffer->mSize - buffer->mLength;
}

// TODO Name: appends a byte
void fn_80348960(Unk80348950 *buffer, u8 value) {
    buffer->mData[buffer->mLength++] = value;
}

// TODO Name: appends a 16-bit value, high byte first
void fn_80348978(Unk80348950 *buffer, u16 value) {
    buffer->mData[buffer->mLength++] = value >> 8;
    buffer->mData[buffer->mLength++] = value;
}

// TODO Name: appends data; a length of -1 stands for the length of the string
void fn_803489A4(Unk80348950 *buffer, const void *data, s32 length) {
    if (data == NULL || length == 0) {
        return;
    }
    if (length == -1) {
        length = strlen((const char *)data);
    }
    memcpy(buffer->mData + buffer->mLength, data, length);
    buffer->mLength += length;
}

// TODO Name: removes data; a start of -1 stands for the last bytes of the buffer
void fn_80348A30(Unk80348950 *buffer, s32 start, s32 length) {
    if (start == -1) {
        start = buffer->mLength - length;
    }
    memmove(buffer->mData + start, buffer->mData + start + length, buffer->mLength - start - length);
    buffer->mLength -= length;
}
