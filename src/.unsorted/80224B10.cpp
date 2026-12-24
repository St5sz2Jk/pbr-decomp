#include ".unsorted/80224B10.hpp"

#include ".unsorted/80025390.hpp"
#include ".unsorted/8022910C.hpp"
#include ".unsorted/8022D72C.hpp"
#include "gs/GSmath.hpp"

#include <math.h>
#include <stdio.h>

#include "common.hpp"

#define RAD_TO_DEG 57.29578f

static inline GSvec rotate(const GSvec &vec, GSquat &rotation) {
    GSvec rotated(vec);
    GSmath::rotateVecByQuat(&rotated, &rotation);
    return rotated;
}

static inline bool isNearZero(const GSvec &vec) {
    if (vec.x < EPSILON && vec.x > -EPSILON && vec.y < EPSILON && vec.y > -EPSILON && vec.z < EPSILON &&
        vec.z > -EPSILON) {
        return true;
    }
    return false;
}

// The commands of numbers: functions and flags of the script. Returns 2 for the commands that wait.
s32 fn_80224B10(GSscript::Tiga *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    s32 index = 0;
    s32 id;

    switch (command) {
        case 16:
            if (script->fn_8022A768(&script->mCode[args[1].toInt()], &index, &id)) {
                result->setInt(id);
            }
            break;
        case 17: result->setInt(script->fn_8022A900(args[1].toInt()) == 1); break;
        case 18: result->setInt(script->mThreadCount); break;
        case 19: script->fn_8022A8A8(args[1].toInt()); break;
        case 20: script->setFlag(args[1].toInt(), args[2].toInt()); break;
        case 21: result->setInt(script->getFlag(args[1].toInt())); break;
        case 22:
            if (GSscript::Tiga::isFlag(args[1].toInt())) {
                if (script->getFlag(args[1].toInt()) < args[2].toInt()) {
                    return 2;
                }
            }
            break;
        case 23:
            if (GSscript::Tiga::isFlag(args[1].toInt())) {
                if (script->getFlag(args[1].toInt()) != args[2].toInt()) {
                    return 2;
                }
            }
            break;
        case 24: break;
    }
    return 1;
}

// The commands of vectors
s32 fn_80224FEC(GSscript::Tiga *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    char string[256];
    GSvec *vec = NULL;
    GSvec temp(0.0f, 0.0f, 0.0f);
    GSvec a;
    GSvec b;
    GSquat rotation;

    if (command != 1) {
        if (args->_0 != 4) {
            args->clear();
            args->setVec(&temp);
            args->retain();
        }
        vec = args->_4.asVec;
    }

    switch (command) {
        case 3:
            sprintf(string, "<%.3f,%.3f,%.3f>", vec->x, vec->y, vec->z);
            script->setResultString(string);
            break;
        case 16: vec->x = vec->y = vec->z = 0.0f; break;
        case 17:
            if (vec->x != 0.0f || vec->y != 0.0f || vec->z != 0.0f) {
                vec->normalize();
            }
            break;
        case 18:
            vec->x = args[1].toFloat();
            vec->y = args[2].toFloat();
            vec->z = args[3].toFloat();
            break;
        case 19:
            vec->x = args[1].toFloat();
            vec->y = args[2].toFloat();
            vec->z = args[3].toFloat();
            break;
        case 20: vec->x = vec->y = vec->z = args[1].toFloat(); break;
        case 21:
            vec->x = vec->x >= 0.0f ? vec->x : -vec->x;
            vec->y = vec->y >= 0.0f ? vec->y : -vec->y;
            vec->z = vec->z >= 0.0f ? vec->z : -vec->z;
            break;
        case 22:
            vec->x = -vec->x;
            vec->y = -vec->y;
            vec->z = -vec->z;
            break;
        case 23:
            if (isNearZero(*vec)) {
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        case 24:
            if (args[1]._0 == 4) {
                VECCrossProduct(vec, toVec(&args[1]), &temp);
                script->setResultVec(temp);
            }
            break;
        case 25:
            if (args[1]._0 == 4) {
                result->setFloat(VECDotProduct(vec, toVec(&args[1])));
            } else {
                result->setFloat(0.0f);
            }
            break;
        case 26: result->setFloat(VECMag(vec)); break;
        case 27: result->setFloat(VECSquareMag(vec)); break;
        case 28:
            // The angle between two vectors in degrees
            if (args[1]._0 == 4) {
                VECNormalize(vec, &a);
                VECNormalize(toVec(&args[1]), &b);
                f32 angle = RAD_TO_DEG * safeAcos(VECDotProduct(&a, &b));
                while (angle > 360.0f) {
                    angle -= 360.0f;
                }
                while (angle < 0.0f) {
                    angle += 360.0f;
                }
                result->setFloat(angle);
            } else {
                result->setFloat(0.0f);
            }
            break;
        case 33:
            // The distance between two points
            if (args[1]._0 == 4) {
                a = *vec - *toVec(&args[1]);
                result->setFloat(VECMag(&a));
            } else {
                result->setFloat(0.0f);
            }
            break;
        case 34:
            // The same on the ground
            if (args[1]._0 == 4) {
                a = *vec;
                b = *toVec(&args[1]);
                a.y = b.y = 0.0f;
                a = a - b;
                result->setFloat(VECMag(&a));
            } else {
                result->setFloat(0.0f);
            }
            break;
        case 29:
            rotation.setRotAxisRad(GSmath::sXAxis, DEG_TO_RAD * args[1].toFloat());
            *vec = rotate(*vec, rotation);
            break;
        case 30:
            rotation.setRotAxisRad(GSmath::sYAxis, DEG_TO_RAD * args[1].toFloat());
            *vec = rotate(*vec, rotation);
            break;
        case 31:
            rotation.setRotAxisRad(GSmath::sZAxis, DEG_TO_RAD * args[1].toFloat());
            *vec = rotate(*vec, rotation);
            break;
        case 32:
            if (args[2]._0 == 4) {
                a = *toVec(&args[2]);
                if (!isNearZero(a)) {
                    rotation.setRotAxisRad(a, DEG_TO_RAD * args[1].toFloat());
                    *vec = rotate(*vec, rotation);
                }
            }
            break;
    }
    return 1;
}

// The commands of arrays
s32 fn_80225A48(GSscript::Tiga *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    char string[256];
    s32 i;
    s32 count;
    Unk8022DB40 *array = NULL;

    if (command != 1) {
        array = args->_4.asEntries;
        if (args->_0 != 7 || array == NULL) {
            return 1;
        }
    }

    switch (command) {
        case 0: break;
        case 3:
            sprintf(string, "tarray: size=%d", array->mCount);
            script->setResultString(string);
            break;
        case 16: {
            count = array->mCount;
            s32 index = args[1].toInt();
            if (index >= count) {
                result->setInt(0);
            } else {
                script->setResultValue(array->fn_8022DBE0(index), result);
            }
            break;
        }
        case 17: array->fn_8022DC20(args[1].toInt(), &args[2]); break;
        case 18: result->setInt(args->_4.asEntries->mCount); break;
        case 19: array->fn_8022DD2C(args[1].toInt()); break;
        case 25: {
            count = args[1].toInt();
            Unk8022DD34 *value = &args[2];
            for (i = 0; i < count; i++) {
                array->fn_8022DD30(value);
                value++;
            }
            break;
        }
        case 20: array->fn_8022DD30(&args[1]); break;
        case 22: array->_4 = 0; break;
        case 23: script->setResultValue(array->fn_8022DCE8(), result); break;
        case 24:
            // Whether the array has no more entries for command 23
            result->_0 = 1;
            if (array->mCount <= (s32)array->_4) {
                result->_4.asInt = 1;
            } else {
                result->_4.asInt = 0;
            }
            break;
        case 26: break;
    }
    return 1;
}
