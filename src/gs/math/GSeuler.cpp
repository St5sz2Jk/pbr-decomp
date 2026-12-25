#include "gs/GSmath.hpp"

#include "common.hpp"

static GSquat sIdentity(0.0f, 0.0f, 0.0f, 1.0f);

void GSmath::eulerToQuat(GSquat *quat, GSvec *euler) {
    GSvec half;
    PSVECScale(euler, &half, 0.5f);

    f32 cosX = cosf(half.x);
    f32 cosY = cosf(half.y);
    f32 cosZ = cosf(half.z);
    f32 sinX = ::sin(half.x);
    f32 sinY = sinf(half.y);
    f32 sinZ = sinf(half.z);

    f32 cosYcosZ = cosY * cosZ;
    f32 sinYsinZ = sinY * sinZ;
    f32 cosYsinZ = cosY * sinZ;
    f32 sinYcosZ = sinY * cosZ;

    quat->w = cosX * cosYcosZ + sinX * sinYsinZ;
    quat->x = sinX * cosYcosZ - cosX * sinYsinZ;
    quat->y = cosX * sinYcosZ + sinX * cosYsinZ;
    quat->z = cosX * cosYsinZ - sinX * sinYcosZ;
}
