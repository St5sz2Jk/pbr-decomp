#include ".unsorted/80050324.hpp"

#include "gs/GSmath.hpp"

#include <math.h>

namespace eftseq {

template <typename T>
AnimNode<T>::AnimNode() {
    _00 = 0;
}

// TODO Name: moves *out from from to to in duration, with the easing curve chosen by easing (0 to 8).
template <typename T>
BOOL AnimNode<T>::fn_8005033C(const T &from, const T &to, T *out, u32 easing, f32 duration) {
    if (duration == 0.0f) {
        *out = to;
        return FALSE;
    }
    _00 = 1;
    _04 = from;
    _08 = to;
    _10 = duration;
    _14 = 0.0f;
    _18 = easing;
    _0c = out;
    return TRUE;
}

// TODO Name: stops the animation without touching the animated value.
template <typename T>
void AnimNode<T>::fn_80050388() {
    _00 = 0;
}

// TODO Name: the update of a frame. Returns whether the animated value was written.
template <typename T>
BOOL AnimNode<T>::fn_80050394(f32 deltaTime) {
    if (_00 == 0) {
        return FALSE;
    }
    _14 += deltaTime;
    f32 t = _14 / _10;
    if (t >= 1.0f) {
        *_0c = _08;
        _00 = 0;
        return TRUE;
    }
    f32 rate;
    switch (_18) {
        case 0: rate = t; break;
        case 1: rate = t * t; break;
        case 4: rate = t * t * t; break;
        case 2: rate = 1.0f - (t - 1.0f) * (t - 1.0f); break;
        case 5: rate = 1.0f + (t - 1.0f) * (t - 1.0f) * (t - 1.0f); break;
        case 3:
            if (t < 0.5f) {
                rate = 0.5f * (2.0f * t) * (2.0f * t);
            } else {
                rate = 0.5f + 0.5f * (1.0f - (2.0f * (t - 1.0f)) * (2.0f * (t - 1.0f)));
            }
            break;
        case 6:
            if (t < 0.5f) {
                rate = 0.5f * (2.0f * t) * (2.0f * t) * (2.0f * t);
            } else {
                rate = 0.5f + 0.5f * (1.0f + (2.0f * (t - 1.0f)) * (2.0f * (t - 1.0f)) * (2.0f * (t - 1.0f)));
            }
            break;
        case 7:  rate = t * t * t * t; break;
        case 8:  rate = 1.0f - (t - 1.0f) * (t - 1.0f) * (t - 1.0f) * (t - 1.0f); break;
        default: return FALSE;
    }
    T value = _08;
    ((value -= _04) *= rate) += _04;
    *_0c = value;
    _00 = 1;
    return TRUE;
}

template class AnimNode<f32>;
template class AnimNode<GSvec>;
// Member by member: the game has no fn_80050388 for this instance.
template AnimNode<GScolor<u8> >::AnimNode();
template BOOL AnimNode<GScolor<u8> >::fn_8005033C(
    const GScolor<u8> &from, const GScolor<u8> &to, GScolor<u8> *out, u32 easing, f32 duration);
template BOOL AnimNode<GScolor<u8> >::fn_80050394(f32 deltaTime);
template class AnimNode<GScolor<f32> >;

AnimNodeShake::AnimNodeShake() {}

// TODO Name: starts the shake. arg0 is doubled and divides the duration arg6.
BOOL AnimNodeShake::fn_80050E7C(s32 arg0, f32 *arg1, u32 arg2, u8 arg3, u8 arg4, f32 arg5, f32 arg6) {
    if (arg6 == 0.0f) {
        *arg1 = 0.0f;
        return FALSE;
    }
    _00 = 1;
    _24 = arg5;
    _28 = arg0 * 2;
    _2c = 0;
    _10 = arg6;
    _14 = 0.0f;
    _0c = arg1;
    _30 = _10 / _28;
    _34 = arg3;
    _35 = arg4;
    _38 = arg5;
    _18 = arg2;
    return TRUE;
}

// TODO Name: the update of a frame, as in AnimNode. _3c goes from one swing to the next.
BOOL AnimNodeShake::fn_80050394(f32 deltaTime) {
    if (_00 == 0) {
        return FALSE;
    }
    _14 += deltaTime;
    f32 t = _14 / _10;
    if (t >= 1.0f) {
        if (_35) {
            *_0c = 0.5f * _38;
        } else {
            *_0c = 0.0f;
        }
        _00 = 0;
        return TRUE;
    }
    s32 swing = _2c;
    if (_14 >= _30 * swing) {
        f32 amplitude;
        f32 target;
        if (swing >= _28 - 1) {
            amplitude = target = 0.0f;
        } else {
            if (_34) {
                amplitude = _24 * static_cast<f32>(cos(1.5707964f * t));
            } else {
                amplitude = _24;
            }
            if (swing % 2 == 0) {
                target = 0.5f * amplitude;
            } else {
                target = 0.5f * -amplitude;
            }
        }
        if (_35) {
            target += 0.5f * _38 - 0.5f * amplitude;
        }
        f32 duration = _30;
        _3c.fn_8005033C(*_0c, target, _0c, _18, duration);
        _2c++;
    }
    _3c.fn_80050394(deltaTime);
    _00 = 1;
    return TRUE;
}

AnimNodeSpring::AnimNodeSpring() {}

// TODO Name: starts _3c for arg5, then _60 for arg6.
BOOL AnimNodeSpring::fn_80051134(
    s32 arg0, f32 *arg1, u32 arg2, BOOL arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    if (arg5 == 0.0f || arg6 == 0.0f) {
        *arg1 = 0.0f;
        return FALSE;
    }
    _00 = 1;
    _14 = 0.0f;
    _0c = arg1;
    _24 = arg4;
    _28 = arg5;
    _2c = arg6;
    _10 = arg5 + arg6;
    _38 = arg7;
    _3c.fn_8005033C(*arg1, *arg1 + _24, arg1, arg2, _28);
    if (arg3) {
        f32 end = *arg1 + _24;
        _30 = arg7 - 0.5f * arg8;
        _34 = end - _30;
        _60.fn_80050E7C(arg0, &_34, 0, 1, 1, arg8, arg6);
    } else {
        _30 = *arg1;
        _38 = *arg1;
        _34 = _24;
        _60.fn_80050E7C(arg0, &_34, 0, 1, 0, -_24, arg6);
    }
    return TRUE;
}

// TODO Name: the update of a frame, as in AnimNode.
BOOL AnimNodeSpring::fn_80050394(f32 deltaTime) {
    if (_00 == 0) {
        return FALSE;
    }
    _14 += deltaTime;
    if (_14 >= _10) {
        *_0c = _38;
        _00 = 0;
        return TRUE;
    }
    if (_14 < _28) {
        _3c.fn_80050394(deltaTime);
    } else if (_60.fn_80050394(deltaTime)) {
        *_0c = _30 + _34;
        if (*_0c < 0.01f) {
            *_0c = 0.01f;
        }
    }
    _00 = 1;
    return TRUE;
}
} // namespace eftseq
