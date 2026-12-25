#include ".unsorted/80336CA4.h"
#include ".unsorted/8033F008.h"

// TODO Name: prepares the call of the first function set by fn_8033CE74, with the last error
void fn_8033FC68(Unk8033DB54 **connection, Unk8033FC68Result result, Unk80345CC4Bool fatal) {
    Unk8033DB54 *data = *connection;
    if (fatal == UNK_80345CC4_TRUE) {
        data->_438 = TRUE;
    }
    Unk8033CE74 callback = data->_1A8[0];
    if (callback._0 != NULL) {
        Unk8033FC68 *error = (Unk8033FC68 *)fn_80339314(sizeof(Unk8033FC68));
        if (error != NULL) {
            error->_0 = result;
            error->_C = fatal;
            error->_4 = data->_434;
            error->_8 = data->_000;
        }
        fn_8033FD28(connection, callback, error, NULL, UNK_8033FD28_ERROR);
    }
}

// TODO Name: adds a call for fn_80340000
Unk8033FC68Result fn_8033FD28(
    Unk8033DB54 **connection, Unk8033CE74 callback, void *callData, const Unk80343EDC *request, Unk8033FD28Type type) {
    Unk8033DB54 *data = *connection;
    Unk8033FD28 *call = (Unk8033FD28 *)fn_80339314(sizeof(Unk8033FD28));
    if (call == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    call->_00 = callback;
    call->_08 = callData;
    if (request != NULL) {
        call->_10 = request->_18;
    } else {
        call->_10 = 0;
    }
    call->_0C = type;
    call->_14 = NULL;
    if (data->_454 == NULL) {
        data->_454 = call;
    }
    if (data->_458 != NULL) {
        data->_458->_14 = call;
    }
    data->_458 = call;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: makes a call and frees its data
void fn_8033FDF8(Unk8033DB54 **connection, Unk8033FD28 *call) {
    call->_00._0(connection, call->_08, call->_00._4);
    if (call->_0C == UNK_8033FD28_2) {
        fn_80339338(((Unk8033E4C0 *)call->_08)->_8);
        ((Unk8033E4C0 *)call->_08)->_8 = NULL;
    } else if (call->_0C == UNK_8033FD28_11) {
        fn_80339338(((Unk8033E4C0 *)call->_08)->_8);
        ((Unk8033E4C0 *)call->_08)->_8 = NULL;
    } else if (call->_0C == UNK_8033FD28_3) {
        s32 i;
        Unk80346F10 *result = (Unk80346F10 *)call->_08;
        for (i = 0; i < result->_38; i++) {
            fn_80339338(result->_3C[i]);
            result->_3C[i] = NULL;
            fn_80339338(result->_40[i]);
            result->_40[i] = NULL;
        }
        fn_80339338(result->_3C);
        result->_3C = NULL;
        fn_80339338(result->_40);
        result->_40 = NULL;
    } else if (call->_0C == UNK_8033FD28_4) {
        Unk803471CC *result = (Unk803471CC *)call->_08;
        fn_80339338(result->_C);
        result->_C = NULL;
    } else if (call->_0C == UNK_8033FD28_7) {
        Unk8033FDF8 *result = (Unk8033FDF8 *)call->_08;
        if (result->_10 != NULL) {
            fn_80339338(result->_10);
            result->_10 = NULL;
        }
    } else if (call->_0C == UNK_8033FD28_8) {
        Unk803476CC *result = (Unk803476CC *)call->_08;
        if (result->_8 != NULL) {
            fn_80339338(result->_8);
            result->_8 = NULL;
        }
    } else if (call->_0C == UNK_8033FD28_9) {
        s32 i;
        Unk803479D8 *result = (Unk803479D8 *)call->_08;
        for (i = 0; i < result->_4; i++) {
            fn_80339338(result->_8[i]);
            result->_8[i] = NULL;
        }
        fn_80339338(result->_8);
        result->_8 = NULL;
    } else if (call->_0C == UNK_8033FD28_12) {
        fn_8033F1A0(connection, ((Unk8033E8C8 *)call->_08)->_0, FALSE);
    }
    fn_80339338(call->_08);
    call->_08 = NULL;
    fn_80339338(call);
}

// TODO Name: makes the calls that wait: those for a request and the errors, or all with id 0
Unk8033FC68Result fn_80340000(Unk8033DB54 **connection, s32 id) {
    Unk8033DB54 *data = *connection;
    Unk8033FD28 *next;
    Unk8033FD28 *first;
    Unk8033FD28 *last;
    Unk8033FD28 *following;
    Unk8033FD28 *previous;
    Unk8033FD28 *call;

    if (id != 0) {
        first = data->_454;
        last = data->_458;
        data->_454 = NULL;
        data->_458 = NULL;
        previous = NULL;
        for (call = first; call != NULL; call = next) {
            next = call->_14;
            if (call->_10 == id || call->_0C == UNK_8033FD28_ERROR) {
                if (previous != NULL) {
                    previous->_14 = next;
                } else {
                    first = next;
                }
                if (last == call) {
                    last = previous;
                }
                fn_8033FDF8(connection, call);
            } else {
                previous = call;
            }
        }
        if (data->_454 != NULL) {
            data->_458->_14 = first;
            data->_458 = last;
        } else {
            data->_454 = first;
            data->_458 = last;
        }
        return UNK_8033FC68_SUCCESS;
    }
    while (data->_454 != NULL) {
        call = data->_454;
        data->_454 = NULL;
        data->_458 = NULL;
        while (call != NULL) {
            following = call->_14;
            fn_8033FDF8(connection, call);
            call = following;
        }
    }
    return UNK_8033FC68_SUCCESS;
}
