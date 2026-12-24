#include ".unsorted/80228970.hpp"

#include ".unsorted/80025390.hpp"

#include "common.hpp"

/* lbl_8063F658 */ u32 lbl_8063F658;

// TODO role: 1 when the upper half of a is 0x0596, else 2
s32 fn_80228970(u32 a) {
    s32 result = 2;
    if ((a & 0xFFFF0000) == 0x05960000) {
        result = 1;
    }
    return result;
}

// TODO role: builds four (1, value) pairs from the last four arguments and passes them to the function a of the script
u32 fn_8022898C(u32 a, u32 b, u32 c, u32 d, u32 e) {
    GSscript::Tiga *p;
    if (fn_80228970(a) == 1) {
        p = lbl_8063F640->_20;
    } else {
        p = lbl_8063F640->fn_80226910();
    }
    if (p == NULL) {
        return 0;
    }
    Unk8022DD34 x[4];
    x[0]._0 = 1;
    x[0]._4.asInt = b;
    x[1]._0 = 1;
    x[1]._4.asInt = c;
    x[2]._0 = 1;
    x[2]._4.asInt = d;
    x[3]._0 = 1;
    x[3]._4.asInt = e;
    u32 result = p->fn_8022A6A4(a, x, 4, NULL);
    lbl_8063F658 = p->fn_8022CFB8(result);
    return result;
}

// TODO role: checks the result of fn_80226910, its _940 field and fn_8022D02C, then forwards to fn_8022898C
u32 fn_80228A54(const char *a, u32 b, u32 c, u32 d, u32 e) {
    GSscript::Tiga *p = lbl_8063F640->fn_80226910();
    if (p == NULL) {
        return 0;
    }
    if (p->_940 == 0) {
        return 0;
    }
    u32 x = p->fn_8022D02C(a);
    if (x == 0) {
        return 0;
    }
    return fn_8022898C(x, b, c, d, e);
}
