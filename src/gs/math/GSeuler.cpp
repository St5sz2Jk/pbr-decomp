#include "gs/GSmath.hpp"

#include "common.hpp"

static GSquat sIdentity(0.0f, 0.0f, 0.0f, 1.0f);

void GSmath::eulerToQuat(GSquat *quat, GSvec *euler) {
    f32 cosZ;
    f32 sinZ;
    f32 sinX;
    f32 sinY;
    f32 cosY;
    f32 cosX;
    GSvec half = *euler * 0.5f;

    cosX = cosf(half.x);
    cosY = cosf(half.y);
    cosZ = cosf(half.z);
    sinX = sinf(half.x);
    sinY = sinf(half.y);
    sinZ = sinf(half.z);
    f32 cosYcosZ = cosY * cosZ;
    f32 sinYsinZ = sinY * sinZ;
    f32 cosYsinZ = cosY * sinZ;
    f32 sinYcosZ = sinY * cosZ;

    quat->w = cosX * cosYcosZ + sinX * sinYsinZ;
    quat->x = sinX * cosYcosZ - cosX * sinYsinZ;
    quat->y = cosX * sinYcosZ + sinX * cosYsinZ;
    quat->z = cosX * cosYsinZ - sinX * sinYcosZ;
}
