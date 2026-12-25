#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <assert.h>

// TODO fn_80336828 with buckets of 4 elements.
Unk80336828 *fn_8033680C(s32 elementSize,
                         s32 bucketCount,
                         Unk80336828HashCallback hashCallback,
                         Unk80336430CompareCallback compareCallback,
                         Unk80335DB8FreeCallback freeCallback) {
    return fn_80336828(elementSize, bucketCount, 4, hashCallback, compareCallback, freeCallback);
}

// TODO Makes a hash table, whose buckets are arrays.
Unk80336828 *fn_80336828(s32 elementSize,
                         s32 bucketCount,
                         s32 bucketSize,
                         Unk80336828HashCallback hashCallback,
                         Unk80336430CompareCallback compareCallback,
                         Unk80335DB8FreeCallback freeCallback) {
    Unk80336828 *table;
    s32 i;

    assert(hashCallback != NULL);
    assert(compareCallback != NULL);
    assert(elementSize != 0);
    assert(bucketCount != 0);
    table = (Unk80336828 *)fn_80339314(sizeof(Unk80336828));
    table->_00 = (Unk80335EE8 **)fn_80339314(bucketCount * sizeof(Unk80335EE8 *));
    for (i = 0; i < bucketCount; i++) {
        table->_00[i] = fn_80335DB8(elementSize, bucketSize, freeCallback);
    }
    table->_04 = bucketCount;
    table->_08 = freeCallback;
    table->_10 = compareCallback;
    table->_0C = hashCallback;
    return table;
}

// TODO Frees a hash table.
void fn_803368CC(Unk80336828 *table) {
    s32 i;

    if (table == NULL) {
        return;
    }
    for (i = 0; i < table->_04; i++) {
        fn_80335E54(table->_00[i]);
    }
    fn_80339338(table->_00);
    fn_80339338(table);
}

// TODO Returns the number of elements of a hash table.
s32 fn_80336948(const Unk80336828 *table) {
    s32 i;
    s32 count = 0;

    if (table == NULL) {
        return 0;
    }
    for (i = 0; i < table->_04; i++) {
        count += fn_80335EE8(table->_00[i]);
    }
    return count;
}

// TODO Puts an element in a hash table, in place of the one that compares equal.
void fn_803369D0(Unk80336828 *table, const void *element) {
    s32 bucket;
    s32 idx;

    if (table == NULL) {
        return;
    }
    bucket = table->_0C(element, table->_04);
    idx = fn_80336430(table->_00[bucket], element, table->_10, 0, 0);
    if (idx == -1) {
        fn_80335F20(table->_00[bucket], element);
    } else {
        fn_80336360(table->_00[bucket], element, idx);
    }
}

// TODO Removes an element from a hash table; tells whether it was there.
BOOL fn_80336A78(Unk80336828 *table, const void *element) {
    s32 bucket;
    s32 idx;

    if (table == NULL) {
        return FALSE;
    }
    bucket = table->_0C(element, table->_04);
    idx = fn_80336430(table->_00[bucket], element, table->_10, 0, 0);
    if (idx == -1) {
        return FALSE;
    }
    fn_80336270(table->_00[bucket], idx);
    return TRUE;
}

// TODO Returns the element of a hash table that compares equal, or NULL.
void *fn_80336B1C(const Unk80336828 *table, const void *element) {
    s32 bucket;
    s32 idx;

    if (table == NULL) {
        return NULL;
    }
    bucket = table->_0C(element, table->_04);
    idx = fn_80336430(table->_00[bucket], element, table->_10, 0, 0);
    if (idx == -1) {
        return NULL;
    }
    return fn_80335EF0(table->_00[bucket], idx);
}

// TODO Calls fn_803365C8 for each bucket of a hash table.
void fn_80336BBC(Unk80336828 *table, Unk803365C8Callback callback, void *param) {
    s32 i;

    for (i = 0; i < table->_04; i++) {
        fn_803365C8(table->_00[i], callback, param);
    }
}

// TODO Calls fn_80336664 for each bucket of a hash table until it finds an element.
void *fn_80336C28(Unk80336828 *table, Unk80336664Callback callback, void *param) {
    s32 i;

    for (i = 0; i < table->_04; i++) {
        void *element = fn_80336664(table->_00[i], callback, param);

        if (element != NULL) {
            return element;
        }
    }
    return NULL;
}
