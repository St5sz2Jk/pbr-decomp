// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/mtx/vec.c
// The functions up to PSVECScale, PSVECMag, PSVECDotProduct and PSVECDistance from SMGCommunity/Petari (CC0), src/RVL_SDK/mtx/vec.c
#include <math.h>
#include <revolution/mtx.h>

// clang-format off

#define V1_XY   fp2
#define V1_Z    fp3
#define V2_XY   fp4
#define V2_Z    fp5
#define D1_XY   fp6
#define D1_Z    fp7

asm void PSVECAdd
(
    const register Vec *vec1,
    const register Vec *vec2,
    register Vec *dst
)
{
    nofralloc;

    psq_l     V1_XY,  0(vec1), 0, 0;
    psq_l     V2_XY,  0(vec2), 0, 0;
    ps_add  D1_XY, V1_XY, V2_XY;
    psq_st    D1_XY,  0(dst), 0, 0;
    psq_l     V1_Z,   8(vec1), 1, 0;
    psq_l     V2_Z,   8(vec2), 1, 0;
    ps_add  D1_Z, V1_Z, V2_Z;
    psq_st    D1_Z,   8(dst), 1, 0;

    blr
}

asm void PSVECSubtract
(
    const register Vec *vec1,
    const register Vec *vec2,
          register Vec *dst
)
{
    nofralloc
    psq_l     V1_XY,  0(vec1), 0, 0;
    psq_l     V2_XY,  0(vec2), 0, 0;
    ps_sub  D1_XY, V1_XY, V2_XY;
    psq_st    D1_XY, 0(dst), 0, 0;
    psq_l     V1_Z,   8(vec1), 1, 0;
    psq_l     V2_Z,   8(vec2), 1, 0;
    ps_sub  D1_Z, V1_Z, V2_Z;
    psq_st    D1_Z,  8(dst), 1, 0;

    blr
}

void PSVECScale
(
    const register Vec *src,
          register Vec *dst,
          register f32 mult
)
{
    register f32    vxy, vz, rxy, rz;

    asm
    {
        psq_l     vxy, 0(src), 0, 0
        psq_l     vz,  8(src), 1, 0
        ps_muls0    rxy, vxy, mult
        psq_st    rxy, 0(dst), 0, 0
        ps_muls0    rz,  vz,  mult
        psq_st    rz,  8(dst), 1, 0
    }

}

void C_VECNormalize(const Vec* src, Vec* unit) {
    f32 mag;

    mag = (src->z * src->z) + ((src->x * src->x) + (src->y * src->y));

    mag = 1.0f/ sqrtf(mag);
    unit->x = src->x * mag;
    unit->y = src->y * mag;
    unit->z = src->z * mag;
}

void PSVECNormalize(const register Vec* src, register Vec* unit) {
    register float c_half = 0.5f;
    register float c_three = 3.0f;
    register float v1_xy;
    register float v1_z;
    register float xx_zz;
    register float xx_yy;
    register float sqsum;
    register float rsqrt;
    register float nwork0;
    register float nwork1;

    asm {
        psq_l v1_xy, 0x0(src), 0, 0
        ps_mul xx_yy, v1_xy, v1_xy
        psq_l v1_z, 0x8(src), 1, 0
        ps_madd xx_zz, v1_z, v1_z, xx_yy
        ps_sum0 sqsum, xx_zz, v1_z, xx_yy
        frsqrte rsqrt, sqsum
        fmuls nwork0, rsqrt, rsqrt
        fmuls nwork1, rsqrt, c_half
        fnmsubs nwork0, nwork0, sqsum, c_three
        fmuls rsqrt, nwork0, nwork1
        ps_muls0 v1_xy, v1_xy, rsqrt
        psq_st v1_xy, 0x0(unit), 0, 0
        ps_muls0 v1_z, v1_z, rsqrt
        psq_st v1_z, 0x8(unit), 1, 0
    }
}

// Not in the imported source: written from the original binary.
f32 PSVECSquareMag(register Vec* v) {
    register f32 xy, z;

    asm {
        psq_l xy, Vec.x(v), 0, 0
        ps_mul xy, xy, xy
        lfs z, Vec.z(v)
        ps_madd z, z, z, xy
        ps_sum0 z, z, xy, xy
    }

    return z;
}

f32 PSVECMag ( const register Vec *v )
{
    register f32    vxy, vzz, sqmag;
    register f32    rmag, nwork0, nwork1;
    register f32    c_three, c_half, c_zero;

    c_half = 0.5F;

    asm
    {
        psq_l       vxy, 0(v), 0, 0
        ps_mul      vxy, vxy, vxy
        lfs         vzz, 8(v)
        fsubs       c_zero, c_half, c_half
        ps_madd     sqmag, vzz, vzz, vxy
        ps_sum0     sqmag, sqmag, vxy, vxy
        fcmpu       cr0, sqmag, c_zero
        beq-        __exit
        frsqrte     rmag, sqmag
    }
    c_three = 3.0F;

    asm
    {
        fmuls       nwork0, rmag, rmag
        fmuls       nwork1, rmag, c_half
        fnmsubs     nwork0, nwork0, sqmag, c_three
        fmuls       rmag, nwork0, nwork1
        fmuls       sqmag, sqmag, rmag

    __exit:
    }

    return sqmag;
}

asm f32 PSVECDotProduct(const register Vec *vec1, const register Vec *vec2)
{
    nofralloc;

    psq_l    fp2, 4(vec1), 0, 0;
    psq_l    fp3, 4(vec2), 0, 0;

    ps_mul   fp2, fp2, fp3;

    psq_l    fp5, 0(vec1), 0, 0;
    psq_l    fp4, 0(vec2), 0, 0;

    ps_madd  fp3, fp5, fp4, fp2;
    ps_sum0  fp1, fp3, fp2, fp2;

    blr;
}

void C_VECCrossProduct(const Vec* a, const Vec* b, Vec* axb) {
    Vec vTmp;

    vTmp.x = (a->y * b->z) - (a->z * b->y);
    vTmp.y = (a->z * b->x) - (a->x * b->z);
    vTmp.z = (a->x * b->y) - (a->y * b->x);
    axb->x = vTmp.x;
    axb->y = vTmp.y;
    axb->z = vTmp.z;
}

asm void PSVECCrossProduct(const register Vec* a, const register Vec* b, register Vec* axb) {
    psq_l f1, Vec.x(b), 0, 0
    lfs f2, Vec.z(a)
    psq_l f0, Vec.x(a), 0, 0
    ps_merge10 f6, f1, f1
    lfs f3, Vec.z(b)
    ps_mul f4, f1, f2
    ps_muls0 f7, f1, f0
    ps_msub f5, f0, f3, f4
    ps_msub f8, f0, f6, f7
    ps_merge11 f9, f5, f5
    ps_merge01 f10, f5, f8
    psq_st f9, Vec.x(axb), 1, 0
    ps_neg f10, f10
    psq_st f10, Vec.y(axb), 0, 0
}

// Not in the imported source: written from the original binary.
void C_VECHalfAngle(const Vec *a, const Vec *b, Vec *half) {
    Vec aTmp, bTmp, hTmp;

    aTmp.x = -a->x;
    aTmp.y = -a->y;
    aTmp.z = -a->z;
    bTmp.x = -b->x;
    bTmp.y = -b->y;
    bTmp.z = -b->z;

    PSVECNormalize(&aTmp, &aTmp);
    PSVECNormalize(&bTmp, &bTmp);
    PSVECAdd(&aTmp, &bTmp, &hTmp);

    if (PSVECDotProduct(&hTmp, &hTmp) > 0.0f) {
        PSVECNormalize(&hTmp, half);
    } else {
        *half = hTmp;
    }
}

// Not in the imported source: written from the original binary.
void C_VECReflect(const Vec *src, const Vec *normal, Vec *dst) {
    Vec back, unitNormal;
    f32 cosA;

    back.x = -src->x;
    back.y = -src->y;
    back.z = -src->z;

    PSVECNormalize(&back, &back);
    PSVECNormalize(normal, &unitNormal);
    cosA = PSVECDotProduct(&back, &unitNormal);

    dst->x = 2.0f * unitNormal.x * cosA - back.x;
    dst->y = 2.0f * unitNormal.y * cosA - back.y;
    dst->z = 2.0f * unitNormal.z * cosA - back.z;
    PSVECNormalize(dst, dst);
}

f32 PSVECDistance( const register Vec *a, const register Vec *b )
{
    register f32    v0yz, v1yz, v0xy, v1xy;
    register f32    dyz, dxy, sqdist, rdist;
    register f32    nwork0, nwork1;
    register f32    c_half, c_three, c_zero;

    asm
    {
        psq_l       v0yz, 4(a), 0, 0
        psq_l       v1yz, 4(b), 0, 0
        ps_sub      dyz, v0yz, v1yz

        psq_l       v0xy, 0(a), 0, 0
        psq_l       v1xy, 0(b), 0, 0
        ps_mul      dyz, dyz, dyz
        ps_sub      dxy, v0xy, v1xy
    }
    c_half  = 0.5F;

    asm
    {
        ps_madd     sqdist, dxy, dxy, dyz
        fsubs       c_zero, c_half, c_half
        ps_sum0     sqdist, sqdist, dyz, dyz
        fcmpu       cr0, c_zero, sqdist
        beq-        __exit
    }
    c_three = 3.0F;

    asm
    {
        frsqrte     rdist, sqdist
        fmuls       nwork0, rdist, rdist
        fmuls       nwork1, rdist, c_half
        fnmsubs     nwork0, nwork0, sqdist, c_three
        fmuls       rdist, nwork0, nwork1
        fmuls       sqdist, sqdist, rdist

    __exit:
    }

    return sqdist;
}

// clang-format on
