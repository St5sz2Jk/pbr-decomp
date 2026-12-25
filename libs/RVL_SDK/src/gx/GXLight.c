// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/gx/GXLight.c
// The functions up to GXInitLightDistAttn from SMGCommunity/Petari (CC0), src/RVL_SDK/gx/GXLight.c
#include <math.h>

#include <private/os.h>
#include <revolution/os.h>

#include <private/gx.h>
#include <revolution/gx.h>


#include <private/hollywood.h>

#include <revolution/base/PPCArch.h>

#pragma optimizewithasm off

#define PI 3.14159265358979323846f
#define LARGE_NUMBER -1.0e18f

inline void PushLight(const register GXLightObj* lt_obj, register void* dest) {
    register u32 zero, color;
    register f32 a0_a1, a2_k0, k1_k2;
    register f32 px_py, pz_dx, dy_dz;
    // clang-format off
#ifdef __MWERKS__
    asm volatile {
        lwz     color, 12(lt_obj)
        xor     zero, zero, zero
        psq_l   a0_a1, 16(lt_obj), 0, 0
        psq_l   a2_k0, 24(lt_obj), 0, 0
        psq_l   k1_k2, 32(lt_obj), 0, 0
        psq_l   px_py, 40(lt_obj), 0, 0
        psq_l   pz_dx, 48(lt_obj), 0, 0
        psq_l   dy_dz, 56(lt_obj), 0, 0

        stw     zero,  0(dest)
        stw     zero,  0(dest)
        stw     zero,  0(dest)

        stw     color, 0(dest)
        psq_st  a0_a1, 0(dest), 0, 0
        psq_st  a2_k0, 0(dest), 0, 0
        psq_st  k1_k2, 0(dest), 0, 0
        psq_st  px_py, 0(dest), 0, 0
        psq_st  pz_dx, 0(dest), 0, 0
        psq_st  dy_dz, 0(dest), 0, 0
    }
#endif
    // clang-format on
}

void GXInitLightAttn(GXLightObj *lt_obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    __GXLightObjInt *obj = (__GXLightObjInt *)lt_obj;

    obj->a[0] = a0;
    obj->a[1] = a1;
    obj->a[2] = a2;
    obj->k[0] = k0;
    obj->k[1] = k1;
    obj->k[2] = k2;
}

void GXInitLightSpot(GXLightObj *lt_obj, f32 cutoff, GXSpotFn spot_func) {
    f32 r, d, cr, a0, a1, a2;
    __GXLightObjInt *obj = (__GXLightObjInt *)lt_obj;

    if (cutoff <= 0.0f || cutoff > 90.0f) {
        spot_func = GX_SP_OFF;
    }

    r = cutoff * PI / 180.0f;
    cr = cos(r);

    switch (spot_func) {
        case GX_SP_FLAT: {
            a0 = -1000.0f * cr;
            a1 = 1000.0f;
            a2 = 0.0f;
            break;
        }
        case GX_SP_COS: {
            a1 = 1.0f / (1.0f - cr);
            a0 = -cr * a1;
            a2 = 0.0f;
            break;
        }
        case GX_SP_COS2: {
            a2 = 1.0f / (1.0f - cr);
            a0 = 0.0f;
            a1 = -cr * a2;
            break;
        }
        case GX_SP_SHARP: {
            d = 1.0f / ((1.0f - cr) * (1.0f - cr));
            a0 = cr * (cr - 2.0f) * d;
            a1 = 2.0f * d;
            a2 = -d;
            break;
        }
        case GX_SP_RING1: {
            d = 1.0f / ((1.0f - cr) * (1.0f - cr));
            a2 = -4.0f * d;
            a0 = a2 * cr;
            a1 = 4.0f * (1.0f + cr) * d;
            break;
        }
        case GX_SP_RING2: {
            d = 1.0f / ((1.0f - cr) * (1.0f - cr));
            a0 = 1.0f - 2.0f * cr * cr * d;
            a1 = 4.0f * cr * d;
            a2 = -2.0f * d;
            break;
        }
        case GX_SP_OFF:
        default:        {
            a0 = 1.0f;
            a1 = 0.0f;
            a2 = 0.0f;
            break;
        }
    }

    obj->a[0] = a0;
    obj->a[1] = a1;
    obj->a[2] = a2;
}

void GXInitLightDistAttn(GXLightObj *lt_obj, f32 ref_dist, f32 ref_br, GXDistAttnFn dist_func) {
    f32 k0, k1, k2;
    __GXLightObjInt *obj = (__GXLightObjInt *)lt_obj;

    if (ref_dist < 0.0f) {
        dist_func = GX_DA_OFF;
    }

    if (ref_br <= 0.0f || ref_br >= 1.0f) {
        dist_func = GX_DA_OFF;
    }

    switch (dist_func) {
        case GX_DA_GENTLE: {
            k0 = 1.0f;
            k1 = (1.0f - ref_br) / (ref_br * ref_dist);
            k2 = 0.0f;
            break;
        }
        case GX_DA_MEDIUM: {
            k0 = 1.0f;
            k1 = 0.5f * (1.0f - ref_br) / (ref_br * ref_dist);
            k2 = 0.5f * (1.0f - ref_br) / (ref_br * ref_dist * ref_dist);
            break;
        }
        case GX_DA_STEEP: {
            k0 = 1.0f;
            k1 = 0.0f;
            k2 = (1.0f - ref_br) / (ref_br * ref_dist * ref_dist);
            break;
        }
        case GX_DA_OFF:
        default:        {
            k0 = 1.0f;
            k1 = 0.0f;
            k2 = 0.0f;
            break;
        }
    }

    obj->k[0] = k0;
    obj->k[1] = k1;
    obj->k[2] = k2;
}

void GXInitLightPos(GXLightObj* lt_obj, f32 x, f32 y, f32 z) {
    __GXLightObjInt* obj = (__GXLightObjInt*)lt_obj;

    obj->lpos[0] = x;
    obj->lpos[1] = y;
    obj->lpos[2] = z;
}

// Not in the imported sources, up to GXInitSpecularDirHA: written from the original binary.
void GXInitLightDir(GXLightObj* lt_obj, f32 nx, f32 ny, f32 nz) {
    __GXLightObjInt* obj = (__GXLightObjInt*)lt_obj;

    obj->ldir[0] = -nx;
    obj->ldir[1] = -ny;
    obj->ldir[2] = -nz;
}

void GXInitSpecularDir(GXLightObj* lt_obj, f32 nx, f32 ny, f32 nz) {
    f32 mag, vx, vy, vz;
    __GXLightObjInt* obj = (__GXLightObjInt*)lt_obj;

    vx = -nx;
    vy = -ny;
    vz = -nz + 1.0f;

    mag = (vx * vx) + (vy * vy) + (vz * vz);
    if (mag != 0.0f) {
        mag = 1.0f / sqrtf(mag);
    }

    obj->ldir[0] = vx * mag;
    obj->ldir[1] = vy * mag;
    obj->ldir[2] = vz * mag;
    obj->lpos[0] = nx * LARGE_NUMBER;
    obj->lpos[1] = ny * LARGE_NUMBER;
    obj->lpos[2] = nz * LARGE_NUMBER;
}

void GXInitSpecularDirHA(GXLightObj* lt_obj, f32 nx, f32 ny, f32 nz, f32 hx, f32 hy, f32 hz) {
    __GXLightObjInt* obj = (__GXLightObjInt*)lt_obj;

    obj->ldir[0] = hx;
    obj->ldir[1] = hy;
    obj->ldir[2] = hz;
    obj->lpos[0] = nx * LARGE_NUMBER;
    obj->lpos[1] = ny * LARGE_NUMBER;
    obj->lpos[2] = nz * LARGE_NUMBER;
}

void GXInitLightColor(GXLightObj* lt_obj, GXColor color) {
    __GXLightObjInt* obj = (__GXLightObjInt*)lt_obj;

    *(u32*)&obj->Color = *(u32*)&color;
}

void GXLoadLightObjImm(const GXLightObj* lt_obj, GXLightID light) {
    u32 addr;
    u32 idx;
    __GXLightObjInt* obj;

    obj = (__GXLightObjInt*)lt_obj;

    idx = 31 - __cntlzw(light);

    idx &= 7;

    addr = idx * 0x10 + 0x600;
    GX_WRITE_U8(0x10);
    GX_WRITE_U32(addr | 0xF0000);

    PushLight(lt_obj, (void*)GXFIFO_ADDR);

    __GXData->bpSentNot = GX_TRUE;
}

#define GXCOLOR_AS_U32(color) (*((u32*)&(color)))
void GXSetChanAmbColor(GXChannelID chan, GXColor amb_color) {
    u32 reg;
    u32 rgb;
    u32 colIdx;

    switch (chan) {
        case GX_COLOR0: {
            reg = __GXData->ambColor[GX_COLOR0];
            rgb = GXCOLOR_AS_U32(amb_color) >> 8;
            GX_SET_REG_FIELD(reg, 24, 8, rgb);
            colIdx = 0;
            break;
        }
        case GX_COLOR1: {
            reg = __GXData->ambColor[GX_COLOR1];
            rgb = GXCOLOR_AS_U32(amb_color) >> 8;
            GX_SET_REG_FIELD(reg, 24, 8, rgb);
            colIdx = 1;
            break;
        }
        case GX_ALPHA0: {
            reg = __GXData->ambColor[GX_COLOR0];
            GX_SET_REG_FIELD(reg, 8, 0, amb_color.a);
            colIdx = 0;
            break;
        }
        case GX_ALPHA1: {
            reg = __GXData->ambColor[GX_COLOR1];
            GX_SET_REG_FIELD(reg, 8, 0, amb_color.a);
            colIdx = 1;
            break;
        }
        case GX_COLOR0A0: {
            reg = GXCOLOR_AS_U32(amb_color);
            colIdx = 0;
            break;
        }
        case GX_COLOR1A1: {
            reg = GXCOLOR_AS_U32(amb_color);
            colIdx = 1;
            break;
        }
        default: {
            return;
        }
    }

    __GXData->dirtyState |= 0x100 << colIdx;
    *(u32*)&__GXData->ambColor[colIdx] = reg;
}

void GXSetChanMatColor(GXChannelID chan, GXColor mat_color) {
    u32 reg;
    u32 rgb;
    u32 colIdx;

    switch (chan) {
        case GX_COLOR0: {
            reg = __GXData->matColor[GX_COLOR0];
            rgb = GXCOLOR_AS_U32(mat_color) >> 8;
            GX_SET_REG_FIELD(reg, 24, 8, rgb);
            colIdx = 0;
            break;
        }
        case GX_COLOR1: {
            reg = __GXData->matColor[GX_COLOR1];
            rgb = GXCOLOR_AS_U32(mat_color) >> 8;
            GX_SET_REG_FIELD(reg, 24, 8, rgb);
            colIdx = 1;
            break;
        }
        case GX_ALPHA0: {
            reg = __GXData->matColor[GX_COLOR0];
            GX_SET_REG_FIELD(reg, 8, 0, mat_color.a);
            colIdx = 0;
            break;
        }
        case GX_ALPHA1: {
            reg = __GXData->matColor[GX_COLOR1];
            GX_SET_REG_FIELD(reg, 8, 0, mat_color.a);
            colIdx = 1;
            break;
        }
        case GX_COLOR0A0: {
            reg = GXCOLOR_AS_U32(mat_color);
            colIdx = 0;
            break;
        }
        case GX_COLOR1A1: {
            reg = GXCOLOR_AS_U32(mat_color);
            colIdx = 1;
            break;
        }
        default: {
            return;
        }
    }

    __GXData->dirtyState |= 0x400 << colIdx;
    *(u32*)&__GXData->matColor[colIdx] = reg;
}

void GXSetNumChans(u8 nChans) {
    GX_SET_REG_FIELD(__GXData->genMode, 3, 4, nChans);
    __GXData->dirtyState |= 0x1000000;
    __GXData->dirtyState |= 0x04;
}

void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb_src, GXColorSrc mat_src, u32 light_mask, GXDiffuseFn diff_fn, GXAttnFn attn_fn) {
    u32 idx = chan & 3;
    u32 reg = 0;

    GX_SET_REG_FIELD(reg, 1, 1, enable);
    GX_SET_REG_FIELD(reg, 1, 0, mat_src);
    GX_SET_REG_FIELD(reg, 1, 6, amb_src);

    GX_SET_REG_FIELD(reg, 2, 7, (attn_fn == GX_AF_SPEC) ? GX_DF_NONE : diff_fn);
    GX_SET_REG_FIELD(reg, 1, 9, (attn_fn != GX_AF_NONE));
    GX_SET_REG_FIELD(reg, 1, 10, (attn_fn != GX_AF_SPEC));

    GX_SET_REG_FIELD(reg, 4, 2, light_mask & 0xF);
    GX_SET_REG_FIELD(reg, 4, 11, (light_mask >> 4) & 0xF);

    __GXData->chanCtrl[idx] = reg;
    __GXData->dirtyState |= 0x1000 << (idx);

    if (chan == GX_COLOR0A0) {
        __GXData->chanCtrl[GX_ALPHA0] = reg;
        __GXData->dirtyState |= (1 << 12);
        __GXData->dirtyState |= (1 << 14);
    } else if (chan == GX_COLOR1A1) {
        __GXData->chanCtrl[GX_ALPHA1] = reg;
        __GXData->dirtyState |= (1 << 13);
        __GXData->dirtyState |= (1 << 15);
    }
}
