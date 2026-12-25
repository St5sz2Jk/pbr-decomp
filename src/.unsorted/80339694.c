#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <string.h>

#define SHORT_WORD_COUNT 32 // number of words up to which big numbers are multiplied word by word

Unk80610BD0 lbl_80610BD0[9] = {0};

// Measures the time of a function. The caller gives the index of its element in lbl_80610BD0.
static inline void startTimer(s32 index) {
    if (lbl_80610BD0[index]._C == 0) {
        lbl_80610BD0[index]._8++;
        lbl_80610BD0[index]._0 = fn_80339020();
        lbl_80610BD0[index]._C = 1;
    }
}

static inline void stopTimer(s32 index) {
    if (lbl_80610BD0[index]._C == 1) {
        lbl_80610BD0[index]._4 += fn_80339020() - lbl_80610BD0[index]._0;
        lbl_80610BD0[index]._C = 0;
    }
}

// Removes the words 0 at the end of a number.
static inline void trimNumber(Unk8033BF10 *number) {
    while (number->_000 != 0 && number->_004[number->_000 - 1] == 0) {
        number->_000--;
    }
}

// TODO Name: encrypts data with key, a modulus and an exponent; random bytes precede the data
s32 fn_80339694(const Unk80339694 *key, const u8 *data, u32 length, u8 *destination) {
    Unk8033BF10 number;
    u32 i;
    Unk80339694Block *block = (Unk80339694Block *)number._004;
    u32 count;

    if (length > sizeof(block->_02) - 9) {
        return -1;
    }
    block->_00 = 0;
    block->_01 = 2;
    fn_80339060(fn_80338FD8());
    count = sizeof(block->_02) - 1 - length;
    for (i = 0; i < count; i++) {
        block->_02[i] = fn_80339078(0, 255) + 1;
    }
    block->_02[count] = 0;
    memcpy(&block->_02[sizeof(block->_02) - length], data, length);
    number._000 = sizeof(*block) / sizeof(u32);
    if (!fn_8033BF10(&number) || !fn_8033B3E8(&number, &key->_104, &key->_000, &number) || !fn_8033BF10(&number)) {
        return -1;
    }
    memcpy(destination, number._004, sizeof(*block));
    return 0;
}

// TODO Name: changes the number of words of a number; fails if the number is longer
BOOL fn_803397B0(Unk8033BF10 *number, u32 count) {
    if (count > ARRAY_LENGTH(number->_004)) {
        return FALSE;
    }
    if (number->_000 >= count) {
        while (number->_000 > count && number->_004[number->_000 - 1] == 0) {
            number->_000--;
        }
        if (number->_000 == count) {
            return TRUE;
        }
        return FALSE;
    }
    memset(&number->_004[number->_000], 0, (count - number->_000) * sizeof(u32));
    number->_000 = count;
    return TRUE;
}

// TODO Name: finds the power of 2 that is not below the number of words of two numbers
BOOL fn_80339868(const Unk8033BF10 *number0, const Unk8033BF10 *number1, u32 *count) {
    s32 count0 = number0->_000;
    s32 count1 = number1->_000;
    u32 power;

    while (count0 > 0 && number0->_004[count0 - 1] == 0) {
        count0--;
    }
    while (count1 > 0 && number1->_004[count1 - 1] == 0) {
        count1--;
    }
    *count = count0 > count1 ? count0 : count1;
    power = 1;
    while (power < *count) {
        power <<= 1;
    }
    *count = power;
    return power <= ARRAY_LENGTH(number0->_004);
}

// TODO Name: compares two numbers; returns -1, 0 or 1
s32 fn_80339904(const u32 *words0, u32 count0, const u32 *words1, u32 count1) {
    while (words0[count0 - 1] == 0 && count0 != 0) {
        count0--;
    }
    while (words1[count1 - 1] == 0 && count1 != 0) {
        count1--;
    }
    if (count0 < count1) {
        return -1;
    }
    if (count0 > count1) {
        return 1;
    }
    while (count0 != 0) {
        if (words0[count0 - 1] < words1[count0 - 1]) {
            return -1;
        }
        if (words0[count0 - 1] > words1[count0 - 1]) {
            return 1;
        }
        count0--;
    }
    return 0;
}

// TODO Name: adds two numbers
BOOL fn_803399C0(
    const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount, u32 limit) {
    u32 count;
    const u32 *longer;
    u32 i = 0;
    u64 sum = 0;

    startTimer(3);
    if (limit < count0 || limit < count1) {
        return FALSE;
    }
    if (count0 < count1) {
        count = count0;
        longer = words1;
    } else {
        count = count1;
        count1 = count0;
        longer = words0;
    }
    for (; i < count; i++) {
        sum += words0[i];
        sum += words1[i];
        result[i] = sum;
        sum >>= 32;
    }
    while (sum != 0 && i < count1) {
        sum += longer[i];
        result[i] = sum;
        sum >>= 32;
        i++;
    }
    if (sum != 0) {
        if (limit <= i) {
            return FALSE;
        }
        result[i] = sum;
        sum = 0;
        i++;
    }
    if (i < count1) {
        if (&result[i] != &longer[i]) {
            memcpy(&result[i], &longer[i], (count1 - i) * sizeof(u32));
        }
        i = count1;
    }
    *resultCount = i;
    stopTimer(3);
    if (sum != 0) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: subtracts the first number from the second; fails if the result is negative
BOOL fn_80339C48(const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount) {
    u64 borrow = 0;
    u32 count = count0 < count1 ? count0 : count1;
    u32 i = 0;

    startTimer(4);
    for (; i < count; i++) {
        u64 difference = (u64)words1[i] - words0[i] - borrow;
        result[i] = difference;
        borrow = difference >> 63;
    }
    for (; i < count1; i++) {
        u64 difference = (u64)words1[i] - borrow;
        result[i] = difference;
        borrow = difference >> 63;
    }
    if (borrow != 0) {
        stopTimer(4);
        return FALSE;
    }
    for (; i < count0; i++) {
        if (words0[i] != 0) {
            stopTimer(4);
            return FALSE;
        }
    }
    *resultCount = count1;
    stopTimer(4);
    return TRUE;
}

// TODO Name: multiplies two numbers
BOOL fn_80339F94(
    const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount, u32 limit) {
    Unk8033BF10 product;
    u32 i;
    u32 j;

    memset(&product, 0, sizeof(product));
    *resultCount = 0;
    startTimer(0);
    for (i = 0; i < count1; i++) {
        if (words1[i] == 0) {
            continue;
        }
        for (j = 0; j < count0; j++) {
            u64 value = (u64)words0[j] * words1[i];
            u32 position = i + j;
            if (position >= limit) {
                stopTimer(0);
                return FALSE;
            }
            while (value != 0) {
                value += product._004[position];
                product._004[position] = value;
                value >>= 32;
                position++;
                if (position > limit || (position == limit && value != 0)) {
                    stopTimer(0);
                    return FALSE;
                }
            }
            if (position > product._000) {
                product._000 = position;
            }
        }
    }
    trimNumber(&product);
    *resultCount = product._000;
    memcpy(result, product._004, *resultCount * sizeof(u32));
    stopTimer(0);
    return TRUE;
}

// TODO Name: divides a number
BOOL fn_8033A1CC(
    const u32 *words, u32 count, const Unk8033BF10 *divisor, Unk8033BF10 *quotient, Unk8033BF10 *remainder) {
    Unk8033BF10 result;
    u32 rest[128];
    u32 digit;
    s32 bit = 31;
    s32 position;
    s32 length;
    u32 dividendCount = count;
    const u32 *divisorWords = divisor->_004;
    u32 divisorCount = divisor->_000;
    BOOL done = FALSE;

    startTimer(5);
    if (dividendCount > ARRAY_LENGTH(result._004) && quotient != NULL) {
        return FALSE;
    }
    while (dividendCount != 0 && words[dividendCount - 1] == 0) {
        dividendCount--;
    }
    while (divisorCount != 0 && divisorWords[divisorCount - 1] == 0) {
        divisorCount--;
    }
    memcpy(rest, words, dividendCount * sizeof(u32));
    memset(&result, 0, sizeof(result));
    if (dividendCount == 0 || divisorCount == 0) {
        if (quotient != NULL) {
            quotient->_004[0] = 0;
            quotient->_000 = 0;
        }
        if (remainder != NULL) {
            remainder->_004[0] = 0;
            remainder->_000 = 0;
        }
        stopTimer(5);
        if (divisorCount == 0) {
            return FALSE;
        }
        return TRUE;
    }
    if (fn_80339904(rest, dividendCount, divisorWords, divisorCount) == -1) {
        if (quotient != NULL) {
            quotient->_000 = 0;
            quotient->_004[0] = 0;
        }
        remainder->_000 = dividendCount;
        memcpy(remainder->_004, rest, dividendCount * sizeof(u32));
        stopTimer(5);
        return TRUE;
    }
    while (((1 << bit) & divisorWords[(s32)(divisorCount - 1)]) == 0 && bit >= 0) {
        bit--;
    }
    if (bit == -1) {
        stopTimer(5);
        return FALSE;
    }
    bit += (divisorCount - 1) * 32;
    position = dividendCount - divisorCount;
    length = divisorCount;
    do {
        s32 order = fn_80339904(&rest[position], length, divisorWords, divisorCount);
        if (order == -1) {
            if (position > 0) {
                position--;
                length++;
            } else {
                done = TRUE;
            }
        } else if (order == 0) {
            memset(&rest[position], 0, length * sizeof(u32));
            result._004[position]++;
            if (result._000 < position + length) {
                result._000 = position + length;
            }
            position -= length;
            length = 1;
            if (position < 0) {
                done = TRUE;
            }
        } else {
            digit = 0;
            if (!fn_8033A67C(&rest[position], length, divisorWords, divisorCount, bit, &digit)) {
                stopTimer(5);
                return FALSE;
            }
            result._004[position] += digit;
            if (result._000 < position + length) {
                result._000 = position + length;
            }
            while (rest[position + length - 1] == 0 && length > 1) {
                length--;
            }
            while (rest[position + length - 1] == 0 && position > 1) {
                position--;
            }
        }
    } while (!done);
    if (position >= 0) {
        memcpy(remainder->_004, &rest[position], length * sizeof(u32));
        remainder->_000 = length;
    } else {
        remainder->_004[0] = 0;
        remainder->_000 = 0;
    }
    if (quotient != NULL) {
        memcpy(quotient->_004, result._004, result._000 * sizeof(u32));
        quotient->_000 = result._000;
    }
    stopTimer(5);
    return TRUE;
}

// TODO Name: finds one word of a quotient and subtracts its product with the divisor
BOOL fn_8033A67C(u32 *words, u32 count, const u32 *divisor, u32 divisorCount, s32, u32 *digit) {
    Unk8033BF10 product;
    Unk8033BF10 quotient;
    u64 value;

    startTimer(6);
    if (count > divisorCount) {
        value = ((u64)words[(s32)(count - 1)] << 32) | (words[(s32)(count - 2)] & divisor[(s32)(divisorCount - 1)]);
    } else {
        value = words[(s32)(count - 1)];
    }
    value /= divisor[(s32)(divisorCount - 1)];
    memset(&quotient, 0, sizeof(quotient));
    quotient._004[0] = value;
    quotient._004[1] = value >> 32;
    if (quotient._004[1] != 0) {
        quotient._004[0] = 0xFFFFFFFF;
        quotient._004[1] = 0;
    }
    quotient._000 = 1;
    if (!fn_80339F94(divisor,
                     divisorCount,
                     quotient._004,
                     quotient._000,
                     product._004,
                     &product._000,
                     ARRAY_LENGTH(product._004))) {
        stopTimer(6);
        return FALSE;
    }
    while (fn_80339904(product._004, product._000, words, count) == 1) {
        quotient._004[0] >>= 1;
        if (!fn_80339F94(divisor,
                         divisorCount,
                         quotient._004,
                         quotient._000,
                         product._004,
                         &product._000,
                         ARRAY_LENGTH(product._004))) {
            stopTimer(6);
            return FALSE;
        }
    }
    fn_80339C48(product._004, product._000, words, count, words, &count);
    *digit = quotient._004[0];
    stopTimer(6);
    return TRUE;
}

// TODO Name: multiplies two numbers, with fn_8033AB70 for long numbers
BOOL fn_8033A8DC(const Unk8033BF10 *number0, const Unk8033BF10 *number1, Unk8033BF10 *result) {
    u32 count = 0;
    BOOL success;

    if (number0->_000 == 0 || number1->_000 == 0) {
        result->_000 = 0;
        return TRUE;
    }
    if ((number0->_000 > number1->_000 ? number0->_000 : number1->_000) < SHORT_WORD_COUNT) {
        success = fn_80339F94(number0->_004,
                              number0->_000,
                              number1->_004,
                              number1->_000,
                              result->_004,
                              &result->_000,
                              ARRAY_LENGTH(result->_004));
        if (!success) {
            memset(result, 0, sizeof(*result));
        }
        return success;
    }
    if (!fn_80339868(number0, number1, &count) || count > SHORT_WORD_COUNT) {
        success = fn_80339F94(number0->_004,
                              number0->_000,
                              number1->_004,
                              number1->_000,
                              result->_004,
                              &result->_000,
                              ARRAY_LENGTH(result->_004));
        if (!success) {
            memset(result, 0, sizeof(*result));
        }
        return success;
    }
    startTimer(2);
    Unk8033BF10 product;
    memset(&product, 0, sizeof(product));
    product._000 = 0;
    if (number0->_000 != count || number1->_000 != count) {
        Unk8033BF10 copy0;
        Unk8033BF10 copy1;
        memcpy(&copy0, number0, sizeof(copy0));
        memcpy(&copy1, number1, sizeof(copy1));
        fn_803397B0(&copy0, count);
        fn_803397B0(&copy1, count);
        success = fn_8033AB70(copy0._004, copy1._004, count, product._004, &product._000, ARRAY_LENGTH(product._004));
    } else {
        success =
            fn_8033AB70(number0->_004, number1->_004, count, product._004, &product._000, ARRAY_LENGTH(product._004));
    }
    if (success) {
        trimNumber(&product);
        memcpy(result, &product, sizeof(*result));
    }
    stopTimer(2);
    return success;
}

// TODO Name: multiplies two numbers of the same length, a power of 2, from three products of their halves
BOOL fn_8033AB70(const u32 *words0, const u32 *words1, u32 count, u32 *result, u32 *resultCount, u32 limit) {
    Unk8033BF10 sum0;
    Unk8033BF10 sum1;
    Unk8033BF10 middle;
    u32 half;

    if (count <= SHORT_WORD_COUNT) {
        return fn_80339F94(words0, count, words1, count, result, resultCount, limit);
    }
    half = count / 2;
    sum0._000 = 0;
    sum1._000 = 0;
    middle._000 = 0;
    fn_8033AB70(&words0[half], &words1[half], half, &result[count], resultCount, limit - count);
    fn_8033AB70(words0, words1, half, result, resultCount, limit);
    fn_803399C0(&words0[half], half, words0, half, sum0._004, &sum0._000, ARRAY_LENGTH(sum0._004));
    fn_803399C0(&words1[half], half, words1, half, sum1._004, &sum1._000, ARRAY_LENGTH(sum1._004));
    memset(&middle, 0, sizeof(middle));
    if (sum0._000 > half || sum1._000 > half) {
        fn_80339F94(sum0._004,
                    sum0._000,
                    sum1._004,
                    sum1._000,
                    &middle._004[half],
                    &middle._000,
                    ARRAY_LENGTH(middle._004) - half);
    } else {
        if (!fn_80339868(&sum0, &sum1, resultCount)) {
            return FALSE;
        }
        fn_803397B0(&sum0, *resultCount);
        fn_803397B0(&sum1, *resultCount);
        fn_8033AB70(sum0._004,
                    sum1._004,
                    *resultCount,
                    &middle._004[half],
                    &middle._000,
                    ARRAY_LENGTH(middle._004) - half);
    }
    middle._000 += half;
    memset(middle._004, 0, half * sizeof(u32));
    fn_80339C48(&result[count], count, &middle._004[half], middle._000 - half, &middle._004[half], &middle._000);
    middle._000 += half;
    fn_80339C48(result, count, &middle._004[half], middle._000 - half, &middle._004[half], &middle._000);
    middle._000 += half;
    fn_803399C0(result, count * 2, middle._004, middle._000, result, resultCount, limit);
    while (*resultCount != 0 && result[*resultCount - 1] == 0) {
        (*resultCount)--;
    }
    return TRUE;
}

// TODO Name: remainder of the square of a number
BOOL fn_8033ADE8(const Unk8033BF10 *number, const Unk8033BF10 *modulus, Unk8033BF10 *result) {
    u32 squares[128];
    u32 products[128];
    s32 length = number->_000;
    u64 sum = 0;
    u32 count = 0;
    u32 carry = 0;
    u32 *word;
    s32 i;
    s32 j;
    BOOL success;

    startTimer(7);
    memset(squares, 0, sizeof(squares));
    memset(products, 0, sizeof(products));
    for (i = 1; i < length; i++) {
        for (j = 0; j < i; j++) {
            sum = (u64)number->_004[i] * number->_004[j] + sum + products[i + j];
            products[i + j] = sum;
            sum >>= 32;
        }
        if (sum != 0) {
            products[i + j] = sum;
            sum >>= 32;
        }
    }
    s32 remaining = length * 2;
    word = products;
    while (remaining-- > 0) {
        u32 next = (*word & 0x80000000) ? 1 : 0;
        *word = carry + (*word << 1);
        carry = next;
        word++;
    }
    for (i = 0; i < length; i++) {
        u64 square = (u64)number->_004[i] * number->_004[i];
        squares[i << 1] = square;
        squares[(i << 1) + 1] = square >> 32;
    }
    count = length << 1;
    fn_803399C0(products, count, squares, count, squares, &count, ARRAY_LENGTH(squares));
    success = fn_8033A1CC(squares, count, modulus, NULL, result);
    stopTimer(7);
    return success;
}

// TODO Name: remainder of a power of a number
BOOL fn_8033B3E8(const Unk8033BF10 *base,
                 const Unk8033BF10 *exponent,
                 const Unk8033BF10 *modulus,
                 Unk8033BF10 *result) {
    Unk8033BF10 power;
    Unk8033BF10 remainder;
    Unk8033BF10 square;
    Unk8033BF10 one;
    Unk8033BF10 factor;
    Unk8033BF10 baseCopy;
    Unk8033BF10 exponentCopy;
    Unk8033BF10 modulusCopy;
    s32 bit;
    s32 i;

    startTimer(8);
    memset(&power, 0, sizeof(power));
    memset(&remainder, 0, sizeof(remainder));
    memset(&square, 0, sizeof(square));
    memset(&one, 0, sizeof(one));
    memset(&factor, 0, sizeof(factor));
    memcpy(&baseCopy, base, sizeof(baseCopy));
    memcpy(&exponentCopy, exponent, sizeof(exponentCopy));
    memcpy(&modulusCopy, modulus, sizeof(modulusCopy));
    trimNumber(&baseCopy);
    trimNumber(&exponentCopy);
    trimNumber(&modulusCopy);
    if (modulusCopy._000 == 0) {
        result->_000 = 0;
        stopTimer(8);
        return FALSE;
    }
    if (modulusCopy._000 == 1 && modulusCopy._004[0] == 1) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(8);
        return TRUE;
    }
    if (exponentCopy._000 == 0) {
        result->_000 = 1;
        result->_004[0] = 1;
        stopTimer(8);
        return TRUE;
    }
    if ((modulusCopy._004[0] & 1) == 0) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(8);
        return FALSE;
    }
    if (fn_80339904(baseCopy._004, baseCopy._000, modulusCopy._004, modulusCopy._000) != -1) {
        fn_8033A1CC(baseCopy._004, baseCopy._000, &modulusCopy, NULL, &baseCopy);
    }
    if (baseCopy._000 == 0) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(8);
        return TRUE;
    }
    bit = 32;
    while ((exponentCopy._004[(s32)(exponentCopy._000 - 1)] & (1 << (bit - 1))) == 0) {
        bit--;
    }
    bit += (exponentCopy._000 - 1) * 32;
    memset(&power, 0, sizeof(power));
    power._000 = modulusCopy._000 + 1;
    if (power._000 > ARRAY_LENGTH(power._004)) {
        return FALSE;
    }
    power._004[(s32)(power._000 - 1)] = 1;

    u64 inverse;
    u64 bitValue;
    u32 lowWord = modulusCopy._004[0];
    bitValue = 2;
    inverse = 1;
    for (i = 2; i <= 32; i++) {
        u64 product = inverse * lowWord;
        if (bitValue < (product & (bitValue * 2 - 1))) {
            inverse += bitValue;
        }
        bitValue <<= 1;
    }
    u32 negativeInverse = bitValue - inverse;
    if (!fn_8033A1CC(power._004, power._000, &modulusCopy, NULL, &remainder)) {
        stopTimer(8);
        return FALSE;
    }
    if (!fn_8033ADE8(&remainder, &modulusCopy, &square)) {
        stopTimer(8);
        return FALSE;
    }
    if (!fn_8033BA0C(&baseCopy, &square, &modulusCopy, negativeInverse, &factor)) {
        stopTimer(8);
        return FALSE;
    }
    memcpy(result, &remainder, sizeof(*result));
    for (i = bit - 1; i >= 0; i--) {
        fn_8033BA0C(result, result, &modulusCopy, negativeInverse, result);
        u32 mask = 1 << i;
        if ((mask & exponentCopy._004[i / 32]) == mask) {
            fn_8033BA0C(result, &factor, &modulusCopy, negativeInverse, result);
        }
    }
    one._000 = 1;
    one._004[0] = 1;
    fn_8033BA0C(result, &one, &modulusCopy, negativeInverse, result);
    stopTimer(8);
    return TRUE;
}

// TODO Name: remainder of a product, divided by the power of 2^32 that follows the modulus
BOOL fn_8033BA0C(
    Unk8033BF10 *number0, Unk8033BF10 *number1, const Unk8033BF10 *modulus, u32 inverse, Unk8033BF10 *result) {
    Unk8033BF10 sum;
    Unk8033BF10 product;
    Unk8033BF10 term;
    s32 count;
    u32 i;

    startTimer(1);
    trimNumber(number0);
    trimNumber(number1);
    count = modulus->_000;
    while (count > 0 && modulus->_004[count - 1] == 0) {
        count--;
    }
    if (count == 0) {
        result->_004[0] = 0;
        result->_000 = 0;
        stopTimer(1);
        return FALSE;
    }
    if (number0->_000 == 0) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(1);
        return TRUE;
    }
    if (number1->_000 == 0) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(1);
        return TRUE;
    }
    fn_803397B0(number0, modulus->_000);
    fn_803397B0(number1, modulus->_000);
    memset(&sum, 0, sizeof(sum));
    memset(&term, 0, sizeof(term));
    memset(&product, 0, sizeof(product));
    for (i = 0; i < modulus->_000; i++) {
        u64 digit = (u64)number0->_004[i] * number1->_004[0];
        digit += sum._004[0];
        digit *= inverse;

        memset(term._004, 0, number1->_000 * sizeof(u32));
        term._004[0] = number0->_004[i];
        term._000 = number1->_000;
        if (!fn_80339F94(term._004,
                         term._000,
                         number1->_004,
                         number1->_000,
                         product._004,
                         &product._000,
                         ARRAY_LENGTH(product._004))) {
            result->_000 = 0;
            result->_004[0] = 0;
            stopTimer(1);
            return FALSE;
        }
        memset(term._004, 0, modulus->_000 * sizeof(u32));
        term._004[0] = digit;
        term._000 = modulus->_000;
        if (!fn_8033A8DC(&term, modulus, &term)) {
            result->_000 = 0;
            result->_004[0] = 0;
            stopTimer(1);
            return FALSE;
        }
        if (!fn_803399C0(product._004, product._000, sum._004, sum._000, sum._004, &sum._000, ARRAY_LENGTH(sum._004))) {
            result->_000 = 0;
            result->_004[0] = 0;
            stopTimer(1);
            return FALSE;
        }
        if (!fn_803399C0(term._004, term._000, sum._004, sum._000, sum._004, &sum._000, ARRAY_LENGTH(sum._004))) {
            result->_000 = 0;
            result->_004[0] = 0;
            stopTimer(1);
            return FALSE;
        }
        if (sum._000 > 1) {
            memmove(&sum._004[0], &sum._004[1], (sum._000 - 1) * sizeof(u32));
            sum._004[sum._000 - 1] = 0;
            sum._000--;
        } else {
            sum._000 = 0;
            sum._004[0] = 0;
        }
    }
    if (fn_80339904(sum._004, sum._000, modulus->_004, modulus->_000) != -1) {
        fn_80339C48(modulus->_004, modulus->_000, sum._004, sum._000, result->_004, &result->_000);
    } else {
        memcpy(result, &sum, sizeof(*result));
    }
    stopTimer(1);
    return TRUE;
}

static inline void swapBytes(u8 *byte0, u8 *byte1) {
    u8 value = *byte0;
    *byte0 = *byte1;
    *byte1 = value;
}

// TODO Name: reverses the bytes of a number
BOOL fn_8033BF10(Unk8033BF10 *number) {
    if (number->_000 == 0) {
        return TRUE;
    }
    u8 *first = (u8 *)number->_004;
    u8 *last = (u8 *)number->_004 + number->_000 * sizeof(u32) - 1;
    while (first < last) {
        u8 byte = *first;
        *first++ = *last;
        *last-- = byte;
    }
    return TRUE;
}

// TODO Name: sets the state of a cipher from a key
void fn_8033BF60(Unk8033C2A4 *cipher, const u8 *key, s32 length) {
    u8 position = 0;
    u8 keyPosition = 0;
    s32 i;

    if (key == NULL || length == 0) {
        return;
    }
    cipher->_000 = 0;
    cipher->_001 = 0;
    for (i = 0; i < (s32)ARRAY_LENGTH(cipher->_002); i++) {
        cipher->_002[i] = i;
    }
    for (i = 0; i < (s32)ARRAY_LENGTH(cipher->_002); i++) {
        position = position + cipher->_002[i] + key[keyPosition];
        swapBytes(&cipher->_002[i], &cipher->_002[position]);
        keyPosition = (keyPosition + 1) % length;
    }
}

// TODO Name: encrypts or decrypts data
void fn_8033C2A4(Unk8033C2A4 *cipher, const u8 *source, u8 *destination, s32 length) {
    s32 i;

    for (i = 0; i < length; i++) {
        cipher->_000++;
        cipher->_001 += cipher->_002[cipher->_000];
        swapBytes(&cipher->_002[cipher->_000], &cipher->_002[cipher->_001]);
        destination[i] = source[i] ^ cipher->_002[(u8)(cipher->_002[cipher->_000] + cipher->_002[cipher->_001])];
    }
}

// TODO Name: starts a hash
s32 fn_8033C430(Unk8033C430 *state) {
    if (state == NULL) {
        return UNK_8033C430_NO_POINTER;
    }
    state->_14 = 0;
    state->_18 = 0;
    state->_1C = 0;
    state->_00[0] = 0x67452301;
    state->_00[1] = 0xEFCDAB89;
    state->_00[2] = 0x98BADCFE;
    state->_00[3] = 0x10325476;
    state->_00[4] = 0xC3D2E1F0;
    state->_60 = FALSE;
    state->_64 = UNK_8033C430_NONE;
    return UNK_8033C430_NONE;
}

// TODO Name: ends a hash
s32 fn_8033C49C(Unk8033C430 *state, u8 *hash) {
    s32 i;

    if (state == NULL || hash == NULL) {
        return UNK_8033C430_NO_POINTER;
    }
    if (state->_64 != UNK_8033C430_NONE) {
        return state->_64;
    }
    if (!state->_60) {
        fn_8033CCB4(state);
        for (i = 0; i < (s32)ARRAY_LENGTH(state->_1E); i++) {
            state->_1E[i] = 0;
        }
        state->_14 = 0;
        state->_18 = 0;
        state->_60 = TRUE;
    }
    for (i = 0; i < (s32)sizeof(state->_00); i++) {
        hash[i] = state->_00[i >> 2] >> 8 * (3 - (i & 3));
    }
    return UNK_8033C430_NONE;
}

// TODO Name: adds data to a hash
s32 fn_8033C68C(Unk8033C430 *state, const u8 *data, u32 size) {
    if (size == 0) {
        return UNK_8033C430_NONE;
    }
    if (state == NULL || data == NULL) {
        return UNK_8033C430_NO_POINTER;
    }
    if (state->_60) {
        state->_64 = UNK_8033C430_ENDED;
        return UNK_8033C430_ENDED;
    }
    if (state->_64 != UNK_8033C430_NONE) {
        return state->_64;
    }
    while (size-- && state->_64 == UNK_8033C430_NONE) {
        state->_1E[state->_1C++] = *data;
        state->_14 += 8;
        if (state->_14 == 0) {
            state->_18++;
            if (state->_18 == 0) {
                state->_64 = UNK_8033C430_NO_POINTER;
            }
        }
        if (state->_1C == (s32)ARRAY_LENGTH(state->_1E)) {
            fn_8033C7A0(state);
        }
        data++;
    }
    return UNK_8033C430_NONE;
}

// TODO Name: adds the block in the state to a hash
void fn_8033C7A0(Unk8033C430 *state) {
    const u32 constants[4] = {0x5A827999, 0x6ED9EBA1, 0x8F1BBCDC, 0xCA62C1D6};
    s32 i;
    u32 words[80];
    u32 word0;
    u32 word1;
    u32 word2;
    u32 word3;
    u32 word4;
    u32 next;

    for (i = 0; i < 16; i++) {
        s32 j = i * 4;
        // The masks change nothing, but the compiler unrolls the loop eight times without them.
        words[i] = ((state->_1E[j] & 0xFF) << 24) & 0xFF000000;
        words[i] |= ((state->_1E[j + 1] & 0xFF) << 16) & 0xFF0000;
        words[i] |= ((state->_1E[j + 2] & 0xFF) << 8) & 0xFF00;
        words[i] |= state->_1E[j + 3];
    }
    for (i = 16; i < 80; i++) {
        words[i] = (words[i - 3] ^ words[i - 8] ^ words[i - 14] ^ words[i - 16]) << 1;
        words[i] |= (words[i - 3] ^ words[i - 8] ^ words[i - 14] ^ words[i - 16]) >> 31;
    }
    word0 = state->_00[0];
    word1 = state->_00[1];
    word2 = state->_00[2];
    word3 = state->_00[3];
    word4 = state->_00[4];
    for (i = 0; i < 20; i++) {
        next = rotateLeft(word0, 5) + ((word1 & word2) | (~word1 & word3)) + word4 + words[i] + constants[0];
        word4 = word3;
        word3 = word2;
        word2 = rotateLeft(word1, 30);
        word1 = word0;
        word0 = next;
    }
    for (i = 20; i < 40; i++) {
        next = rotateLeft(word0, 5) + (word1 ^ word2 ^ word3) + word4 + words[i] + constants[1];
        word4 = word3;
        word3 = word2;
        word2 = rotateLeft(word1, 30);
        word1 = word0;
        word0 = next;
    }
    for (i = 40; i < 60; i++) {
        next = rotateLeft(word0, 5) + ((word1 & word2) | (word1 & word3) | (word2 & word3)) + word4 + words[i] +
               constants[2];
        word4 = word3;
        word3 = word2;
        word2 = rotateLeft(word1, 30);
        word1 = word0;
        word0 = next;
    }
    for (i = 60; i < 80; i++) {
        next = rotateLeft(word0, 5) + (word1 ^ word2 ^ word3) + word4 + words[i] + constants[3];
        word4 = word3;
        word3 = word2;
        word2 = rotateLeft(word1, 30);
        word1 = word0;
        word0 = next;
    }
    state->_00[0] += word0;
    state->_00[1] += word1;
    state->_00[2] += word2;
    state->_00[3] += word3;
    state->_00[4] += word4;
    state->_1C = 0;
}

// TODO Name: adds the end of the data to a hash: a byte 0x80, bytes 0 and the number of bits
void fn_8033CCB4(Unk8033C430 *state) {
    if (state->_1C > 55) {
        state->_1E[state->_1C++] = 0x80;
        while (state->_1C < 64) {
            state->_1E[state->_1C++] = 0;
        }
        fn_8033C7A0(state);
        while (state->_1C < 56) {
            state->_1E[state->_1C++] = 0;
        }
    } else {
        state->_1E[state->_1C++] = 0x80;
        while (state->_1C < 56) {
            state->_1E[state->_1C++] = 0;
        }
    }
    state->_1E[56] = state->_18 >> 24;
    state->_1E[57] = state->_18 >> 16;
    state->_1E[58] = state->_18 >> 8;
    state->_1E[59] = state->_18;
    state->_1E[60] = state->_14 >> 24;
    state->_1E[61] = state->_14 >> 16;
    state->_1E[62] = state->_14 >> 8;
    state->_1E[63] = state->_14;
    fn_8033C7A0(state);
}

// TODO fn_80354C14 calls it.
char *fn_8033CDDC(const Unk8033CDDC *arg0) {
    return arg0->_0;
}

// TODO The http functions call it.
s32 fn_8033CDE4(const Unk8033CDDC *arg0) {
    return arg0->_4;
}
