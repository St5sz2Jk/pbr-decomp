#include ".unsorted/8031C124.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cstdlib>
#include <cstring>

extern "C" {

// TODO Makes an array.
Unk80335EE8 *fn_80335DB8(s32 elementSize, s32 count, Unk80335DB8FreeCallback freeCallback) {
    Unk80335EE8 *array = static_cast<Unk80335EE8 *>(fn_80339314(sizeof(Unk80335EE8)));

    if (count == 0) {
        count = 8;
    }
    array->_00 = 0;
    array->_04 = count;
    array->_08 = elementSize;
    array->_0C = count;
    array->_10 = freeCallback;
    if (array->_04 != 0) {
        array->_14 = fn_80339314(array->_04 * array->_08);
    } else {
        array->_14 = NULL;
    }
    return array;
}

// Calls the callback of an array for an element that goes away.
static inline void freeElement(Unk80335EE8 *array, s32 index) {
    if (array->_10 != NULL) {
        array->_10(fn_80335EF0(array, index));
    }
}

// Makes room for more elements.
static inline void growArray(Unk80335EE8 *array) {
    array->_04 += array->_0C;
    array->_14 = fn_80339324(array->_14, array->_04 * array->_08);
}

static inline void setElement(Unk80335EE8 *array, const void *element, s32 index) {
    memcpy(fn_80335EF0(array, index), element, array->_08);
}

// TODO Frees an array and its elements.
void fn_80335E54(Unk80335EE8 *array) {
    s32 i;

    for (i = 0; i < array->_00; i++) {
        freeElement(array, i);
    }
    fn_80339338(array->_14);
    fn_80339338(array);
}

// TODO Returns the length of an array.
s32 fn_80335EE8(const Unk80335EE8 *array) {
    return array->_00;
}

// TODO Returns an element of an array, or NULL for an index out of range.
void *fn_80335EF0(Unk80335EE8 *array, s32 index) {
    if (index < 0 || index >= array->_00) {
        return NULL;
    }
    return static_cast<u8 *>(array->_14) + array->_08 * index;
}

// Puts an element in an array, in front of the element with that index.
static inline void insertElement(Unk80335EE8 *array, const void *element, s32 index) {
    if (array->_00 == array->_04) {
        growArray(array);
    }
    array->_00++;
    if (index < array->_00 - 1) {
        memmove(fn_80335EF0(array, index + 1), fn_80335EF0(array, index), (array->_00 - 1 - index) * array->_08);
    }
    setElement(array, element, index);
}

// Finds an element in a sorted list, or the place where it belongs.
static inline void *searchSorted(const void *element,
                                 void *list,
                                 s32 count,
                                 s32 elementSize,
                                 Unk80336430CompareCallback compareCallback,
                                 BOOL *found) {
    s32 first = 0;
    s32 last = count - 1;
    s32 middle;
    s32 result;

    *found = FALSE;
    while (first <= last) {
        middle = (first + last) >> 1;
        result = compareCallback(static_cast<u8 *>(list) + middle * elementSize, element);
        if (result == 0) {
            *found = TRUE;
        }
        if (result < 0) {
            first = middle + 1;
        }
        if (result >= 0) {
            last = middle - 1;
        }
    }
    return static_cast<u8 *>(list) + first * elementSize;
}

// Finds an element in a list, or returns NULL.
static inline void *
search(const void *element, void *list, s32 count, s32 elementSize, Unk80336430CompareCallback compareCallback) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (compareCallback(element, static_cast<u8 *>(list) + elementSize * i) == 0) {
            return static_cast<u8 *>(list) + elementSize * i;
        }
    }
    return NULL;
}

// TODO Adds an element at the end of an array.
void fn_80335F20(Unk80335EE8 *array, const void *element) {
    if (array != NULL) {
        insertElement(array, element, array->_00);
    }
}

// TODO Adds an element to a sorted array.
void fn_80336044(Unk80335EE8 *array, const void *element, Unk80336430CompareCallback compareCallback) {
    BOOL found;
    u8 *place = static_cast<u8 *>(searchSorted(element, array->_14, array->_00, array->_08, compareCallback, &found));

    insertElement(array, element, (place - static_cast<u8 *>(array->_14)) / array->_08);
}

// TODO Takes an element out of an array without its callback.
void fn_803361C4(Unk80335EE8 *array, s32 index) {
    if (index < array->_00 - 1) {
        memmove(fn_80335EF0(array, index), fn_80335EF0(array, index + 1), (array->_00 - 1 - index) * array->_08);
    }
    array->_00--;
}

// TODO Removes an element of an array.
void fn_80336270(Unk80335EE8 *array, s32 index) {
    freeElement(array, index);
    fn_803361C4(array, index);
}

// TODO Puts an element in place of the one with that index.
void fn_80336360(Unk80335EE8 *array, const void *element, s32 index) {
    freeElement(array, index);
    setElement(array, element, index);
}

// TODO Sorts an array.
void fn_80336418(Unk80335EE8 *array, Unk80336430CompareCallback compareCallback) {
    qsort(array->_14, array->_00, array->_08, compareCallback);
}

// TODO Finds an element of an array from an index on. Returns its index, or -1.
s32 fn_80336430(Unk80335EE8 *array,
                const void *element,
                Unk80336430CompareCallback compareCallback,
                s32 firstIndex,
                BOOL isSorted) {
    void *place;
    BOOL found = TRUE;

    if (array == NULL || array->_00 == 0) {
        return -1;
    }
    if (isSorted) {
        place = searchSorted(element,
                             fn_80335EF0(array, firstIndex),
                             array->_00 - firstIndex,
                             array->_08,
                             compareCallback,
                             &found);
    } else {
        place = search(element, fn_80335EF0(array, firstIndex), array->_00 - firstIndex, array->_08, compareCallback);
    }
    if (place != NULL && found) {
        return (static_cast<u8 *>(place) - static_cast<u8 *>(array->_14)) / array->_08;
    }
    return -1;
}

// TODO Calls a function for each element of an array, the last one first.
void fn_803365C8(Unk80335EE8 *array, Unk803365C8Callback callback, void *param) {
    s32 i;

    for (i = array->_00 - 1; i >= 0; i--) {
        callback(fn_80335EF0(array, i), param);
    }
}

// TODO Calls a function for each element of an array, the last one first, until it returns FALSE for an element.
// Returns that element.
void *fn_80336664(Unk80335EE8 *array, Unk80336664Callback callback, void *param) {
    s32 i;

    for (i = array->_00 - 1; i >= 0; i--) {
        void *element = fn_80335EF0(array, i);

        if (!callback(element, param)) {
            return element;
        }
    }
    return NULL;
}

// TODO Removes all elements of an array.
void fn_80336708(Unk80335EE8 *array) {
    s32 i;

    for (i = array->_00 - 1; i >= 0; i--) {
        fn_80336270(array, i);
    }
}

} // extern "C"
