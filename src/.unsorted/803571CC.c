#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

#include <revolution/os/OSMutex.h>
#include <revolution/os/OSThread.h>
#include <string.h>

s32 lbl_806403B8 = 0;              // last integer of the functions from fn_80357438 to fn_80357CAC, and of fn_803580A0
f64 lbl_806403C0 = 0;              // last floating-point number of the same functions
Unk80336828 **lbl_806403C8 = NULL; // table for the functions that get none. No code writes it

static inline Unk803571CC *findElement(Unk80336828 **table, const char *name) {
    Unk803571CC key;
    if (table == NULL) {
        table = lbl_806403C8;
    }
    key._00 = (char *)name;
    return (Unk803571CC *)fn_80336B1C(*table, &key);
}

// Returns the string of an element, or the address of its number.
static inline void *getValue(Unk803571CC *element) {
    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_STRING) {
        return element->_10.mString;
    }
    return &element->_10;
}

// Copies a text, with '/' in place of '\\'.
static inline char *copyText(const char *text) {
    char *c;
    char *copy;
    if (text == NULL) {
        return NULL;
    }
    c = fn_80338F04(text);
    copy = c;
    while (*c != '\0') {
        if (*c == '\\') {
            *c = '/';
        }
        c++;
    }
    return copy;
}

static inline void setValue(Unk803571CC *element, const void *value) {
    if (element->_04 == UNK_803571CC_INTEGER) {
        element->_10.mInteger = *(const s32 *)value;
    } else if (element->_04 == UNK_803571CC_FLOAT) {
        element->_10.mFloat = *(const f64 *)value;
    } else if (element->_04 == UNK_803571CC_STRING) {
        if (element->_10.mString != NULL) {
            fn_80339338(element->_10.mString);
        }
        element->_10.mString = copyText((const char *)value);
    }
}

// TODO Name: adds a value to a table and returns its copy
void *fn_803571CC(Unk80336828 **table, const char *name, Unk803571CCType type, const void *value) {
    Unk803571CC element;

    if (table == NULL) {
        table = lbl_806403C8;
    }
    element._00 = fn_80338F04(name);
    element._04 = type;
    element._10.mString = NULL;
    element._08 = 1;
    setValue(&element, value);
    fn_803369D0(*table, &element);
    return getValue(findElement(table, name));
}

// TODO Name: changes a value of a table and returns its copy
void *fn_8035731C(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    element->_08 = 0;
    setValue(element, value);
    return getValue(element);
}

// Changes the value of an element, then returns what getValue gives for it.
static inline void *changeValue(Unk803571CC *element, const void *value) {
    setValue(element, value);
    return getValue(element);
}

// TODO Name: adds a number or a text to a value of a table and returns the result
void *fn_80357438(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)value + *(const s32 *)getValue(element);
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)value + *(const f64 *)getValue(element);
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return fn_80357F18(table, name, (const char *)value);
}

// TODO Name: subtracts a number from a value of a table and returns the result
void *fn_803577DC(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)getValue(element) - *(const s32 *)value;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)getValue(element) - *(const f64 *)value;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: multiplies a value of a table by a number and returns the result
void *fn_80357A48(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)value * *(const s32 *)getValue(element);
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)value * *(const f64 *)getValue(element);
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: divides a value of a table by a number and returns the result
void *fn_80357CAC(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)getValue(element) / *(const s32 *)value;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)getValue(element) / *(const f64 *)value;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: adds text to the end of a value of a table and returns the result
void *fn_80357F18(Unk80336828 **table, const char *name, const char *text) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    const char *start = (const char *)getValue(element);
    char *both = (char *)fn_80339314(strlen(start) + strlen(text) + 1);
    strcpy(both, start);
    strcat(both, text);
    setValue(element, both);
    fn_80339338(both);
    return getValue(element);
}

// TODO Name: puts a number in the average that a value of a table holds
void *fn_803580A0(Unk80336828 **table, const char *name, void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        s32 sum = *(const s32 *)value + element->_08 * *(const s32 *)getValue(element);
        element->_08++;
        lbl_806403B8 = sum / element->_08;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        f64 sum = *(const f64 *)value + element->_08 * *(const f64 *)getValue(element);
        element->_08++;
        lbl_806403C0 = sum / element->_08;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}
