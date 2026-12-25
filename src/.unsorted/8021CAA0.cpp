#include ".unsorted/8021CAA0.hpp"

#include "common.hpp"

// The functions of this file are written in assembly in the original: the frame is built by hand and the paired singles
// are interleaved. A position or direction is loaded as the pair (x, y) and the single z. The matrices are stored by
// columns, so each column is a pair and a single as well.

// clang-format off

// TODO Name
asm void fn_8021CAA0(const ROMtx mtx, const GSvec *src, GSvec *dst, u16 count) {
    nofralloc

    mtctr r6
    addi r4, r4, -4
    addi r5, r5, -4
    psq_l f6, 0x0(r3), 0, 0
    psq_l f7, 0x8(r3), 1, 0
    psq_l f8, 0xC(r3), 0, 0
    psq_l f9, 0x14(r3), 1, 0
    psq_l f10, 0x18(r3), 0, 0
    psq_l f11, 0x20(r3), 1, 0
    psq_l f12, 0x24(r3), 0, 0
    psq_l f13, 0x2C(r3), 1, 0
loop:
    psq_lu f0, 4(r4), 0, 0
    psq_lu f1, 8(r4), 1, 0
    ps_madds0 f4, f6, f0, f12
    ps_madds1 f4, f8, f0, f4
    ps_madds0 f2, f10, f1, f4
    psq_stu f2, 4(r5), 0, 0
    ps_madds0 f5, f7, f0, f13
    ps_madds1 f5, f9, f0, f5
    ps_madds0 f3, f11, f1, f5
    psq_stu f3, 8(r5), 1, 0
    bdnz loop
    blr
}

// TODO Name
asm void fn_8021CAFC(const ROMtx mtx, const GSposNrm *src, GSposNrm *dst, u16 count) {
    nofralloc

    mtctr r6
    addi r4, r4, -4
    addi r5, r5, -4
    psq_l f6, 0x0(r3), 0, 0
    psq_l f7, 0x8(r3), 1, 0
    psq_l f8, 0xC(r3), 0, 0
    psq_l f9, 0x14(r3), 1, 0
    psq_l f10, 0x18(r3), 0, 0
    psq_l f11, 0x20(r3), 1, 0
    psq_l f12, 0x24(r3), 0, 0
    psq_l f13, 0x2C(r3), 1, 0
loop:
    psq_lu f0, 4(r4), 0, 0
    psq_lu f1, 8(r4), 1, 0
    ps_madds0 f4, f6, f0, f12
    ps_madds1 f4, f8, f0, f4
    ps_madds0 f2, f10, f1, f4
    psq_stu f2, 4(r5), 0, 0
    ps_madds0 f5, f7, f0, f13
    ps_madds1 f5, f9, f0, f5
    psq_lu f0, 4(r4), 0, 0
    ps_madds0 f3, f11, f1, f5
    psq_lu f1, 8(r4), 1, 0
    psq_stu f3, 8(r5), 1, 0

    ps_muls0 f4, f6, f0
    ps_madds1 f4, f8, f0, f4
    ps_madds0 f2, f10, f1, f4
    psq_stu f2, 4(r5), 0, 0
    ps_muls0 f5, f7, f0
    ps_madds1 f5, f9, f0, f5
    ps_madds0 f3, f11, f1, f5
    psq_stu f3, 8(r5), 1, 0
    bdnz loop
    blr
}

// TODO Name
asm void fn_8021CB80(const ROMtx mtx, const GSposNbt *src, GSposNbt *dst, u16 count) {
    nofralloc

    mtctr r6
    addi r4, r4, -4
    addi r5, r5, -4
    psq_l f6, 0x0(r3), 0, 0
    psq_l f7, 0x8(r3), 1, 0
    psq_l f8, 0xC(r3), 0, 0
    psq_l f9, 0x14(r3), 1, 0
    psq_l f10, 0x18(r3), 0, 0
    psq_l f11, 0x20(r3), 1, 0
    psq_l f12, 0x24(r3), 0, 0
    psq_l f13, 0x2C(r3), 1, 0
loop:
    psq_lu f0, 4(r4), 0, 0
    psq_lu f1, 8(r4), 1, 0
    ps_madds0 f4, f6, f0, f12
    ps_madds1 f4, f8, f0, f4
    ps_madds0 f2, f10, f1, f4
    psq_stu f2, 4(r5), 0, 0
    ps_madds0 f5, f7, f0, f13
    ps_madds1 f5, f9, f0, f5
    psq_lu f0, 4(r4), 0, 0
    ps_madds0 f3, f11, f1, f5
    psq_lu f1, 8(r4), 1, 0
    psq_stu f3, 8(r5), 1, 0

    ps_muls0 f4, f6, f0
    ps_madds1 f4, f8, f0, f4
    ps_madds0 f2, f10, f1, f4
    psq_stu f2, 4(r5), 0, 0
    ps_muls0 f5, f7, f0
    ps_madds1 f5, f9, f0, f5
    psq_lu f0, 4(r4), 0, 0
    ps_madds0 f3, f11, f1, f5
    psq_lu f1, 8(r4), 1, 0
    psq_stu f3, 8(r5), 1, 0

    ps_muls0 f4, f6, f0
    ps_madds1 f4, f8, f0, f4
    ps_madds0 f2, f10, f1, f4
    psq_stu f2, 4(r5), 0, 0
    ps_muls0 f5, f7, f0
    ps_madds1 f5, f9, f0, f5
    psq_lu f0, 4(r4), 0, 0
    ps_madds0 f3, f11, f1, f5
    psq_lu f1, 8(r4), 1, 0
    psq_stu f3, 8(r5), 1, 0

    ps_muls0 f4, f6, f0
    ps_madds1 f4, f8, f0, f4
    ps_madds0 f2, f10, f1, f4
    psq_stu f2, 4(r5), 0, 0
    ps_muls0 f5, f7, f0
    ps_madds1 f5, f9, f0, f5
    ps_madds0 f3, f11, f1, f5
    psq_stu f3, 8(r5), 1, 0
    bdnz loop
    blr
}

// TODO Name
asm void fn_8021CC54(const ROMtx mtx0, const ROMtx mtx1, const u16 *weights, const GSvec *src, GSvec *dst, u16 count) {
    nofralloc

    stwu r1, -0xA0(r1)
    stfd f14, 0x8(r1)
    stfd f15, 0x10(r1)
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    stfd f19, 0x30(r1)
    stfd f20, 0x38(r1)
    stfd f21, 0x40(r1)
    stfd f22, 0x48(r1)
    stfd f23, 0x50(r1)
    stfd f24, 0x58(r1)
    stfd f25, 0x60(r1)
    stfd f26, 0x68(r1)
    stfd f27, 0x70(r1)
    stfd f28, 0x78(r1)

    mtctr r8
    addi r6, r6, -4
    addi r7, r7, -4
    addi r5, r5, -2
    psq_l f4, 0x0(r3), 0, 0
    psq_l f5, 0x8(r3), 1, 0
    psq_l f6, 0xC(r3), 0, 0
    psq_l f7, 0x14(r3), 1, 0
    psq_l f8, 0x18(r3), 0, 0
    psq_l f9, 0x20(r3), 1, 0
    psq_l f10, 0x24(r3), 0, 0
    psq_l f11, 0x2C(r3), 1, 0
    psq_l f12, 0x0(r4), 0, 0
    psq_l f13, 0x8(r4), 1, 0
    psq_l f14, 0xC(r4), 0, 0
    psq_l f15, 0x14(r4), 1, 0
    psq_l f16, 0x18(r4), 0, 0
    psq_l f17, 0x20(r4), 1, 0
    psq_l f18, 0x24(r4), 0, 0
    psq_l f19, 0x2C(r4), 1, 0
    ps_sub f4, f4, f12
    ps_sub f5, f5, f13
    ps_sub f6, f6, f14
    ps_sub f7, f7, f15
    ps_sub f8, f8, f16
    ps_sub f9, f9, f17
    ps_sub f10, f10, f18
    ps_sub f11, f11, f19
loop:
    psq_lu f28, 2(r5), 1, 3
    psq_lu f0, 4(r6), 0, 0
    psq_lu f1, 8(r6), 1, 0

    // matrix = mtx1 + (mtx0 - mtx1) * weight
    ps_madds0 f20, f4, f28, f12
    ps_madds0 f21, f5, f28, f13
    ps_madds0 f22, f6, f28, f14
    ps_madds0 f23, f7, f28, f15
    ps_madds0 f24, f8, f28, f16
    ps_madds0 f25, f9, f28, f17
    ps_madds0 f26, f10, f28, f18
    ps_madds0 f27, f11, f28, f19

    ps_madds0 f2, f20, f0, f26
    ps_madds1 f2, f22, f0, f2
    ps_madds0 f2, f24, f1, f2
    psq_stu f2, 4(r7), 0, 0
    ps_madds0 f3, f21, f0, f27
    ps_madds1 f3, f23, f0, f3
    ps_madds0 f3, f25, f1, f3
    psq_stu f3, 8(r7), 1, 0
    bdnz loop

    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    lfd f19, 0x30(r1)
    lfd f20, 0x38(r1)
    lfd f21, 0x40(r1)
    lfd f22, 0x48(r1)
    lfd f23, 0x50(r1)
    lfd f24, 0x58(r1)
    lfd f25, 0x60(r1)
    lfd f26, 0x68(r1)
    lfd f27, 0x70(r1)
    lfd f28, 0x78(r1)
    addi r1, r1, 0xA0
    blr
}

// TODO Name
asm void fn_8021CD98(const ROMtx mtx0, const ROMtx mtx1, const u16 *weights, const GSposNrm *src, GSposNrm *dst, u16 count) {
    nofralloc

    stwu r1, -0xA0(r1)
    stfd f14, 0x8(r1)
    stfd f15, 0x10(r1)
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    stfd f19, 0x30(r1)
    stfd f20, 0x38(r1)
    stfd f21, 0x40(r1)
    stfd f22, 0x48(r1)
    stfd f23, 0x50(r1)
    stfd f24, 0x58(r1)
    stfd f25, 0x60(r1)
    stfd f26, 0x68(r1)
    stfd f27, 0x70(r1)
    stfd f28, 0x78(r1)

    mtctr r8
    addi r6, r6, -4
    addi r7, r7, -4
    addi r5, r5, -2
    psq_l f4, 0x0(r3), 0, 0
    psq_l f5, 0x8(r3), 1, 0
    psq_l f6, 0xC(r3), 0, 0
    psq_l f7, 0x14(r3), 1, 0
    psq_l f8, 0x18(r3), 0, 0
    psq_l f9, 0x20(r3), 1, 0
    psq_l f10, 0x24(r3), 0, 0
    psq_l f11, 0x2C(r3), 1, 0
    psq_l f12, 0x0(r4), 0, 0
    psq_l f13, 0x8(r4), 1, 0
    psq_l f14, 0xC(r4), 0, 0
    psq_l f15, 0x14(r4), 1, 0
    psq_l f16, 0x18(r4), 0, 0
    psq_l f17, 0x20(r4), 1, 0
    psq_l f18, 0x24(r4), 0, 0
    psq_l f19, 0x2C(r4), 1, 0
    ps_sub f4, f4, f12
    ps_sub f5, f5, f13
    ps_sub f6, f6, f14
    ps_sub f7, f7, f15
    ps_sub f8, f8, f16
    ps_sub f9, f9, f17
    ps_sub f10, f10, f18
    ps_sub f11, f11, f19
loop:
    psq_lu f28, 2(r5), 1, 3
    psq_lu f0, 4(r6), 0, 0
    psq_lu f1, 8(r6), 1, 0

    // matrix = mtx1 + (mtx0 - mtx1) * weight
    ps_madds0 f20, f4, f28, f12
    ps_madds0 f21, f5, f28, f13
    ps_madds0 f22, f6, f28, f14
    ps_madds0 f23, f7, f28, f15
    ps_madds0 f24, f8, f28, f16
    ps_madds0 f25, f9, f28, f17
    ps_madds0 f26, f10, f28, f18
    ps_madds0 f27, f11, f28, f19

    ps_madds0 f2, f20, f0, f26
    ps_madds1 f2, f22, f0, f2
    ps_madds0 f2, f24, f1, f2
    psq_stu f2, 4(r7), 0, 0
    ps_madds0 f3, f21, f0, f27
    ps_madds1 f3, f23, f0, f3
    psq_lu f0, 4(r6), 0, 0
    ps_madds0 f3, f25, f1, f3
    psq_lu f1, 8(r6), 1, 0
    psq_stu f3, 8(r7), 1, 0

    ps_muls0 f2, f20, f0
    ps_madds1 f2, f22, f0, f2
    ps_madds0 f2, f24, f1, f2
    psq_stu f2, 4(r7), 0, 0
    ps_muls0 f3, f21, f0
    ps_madds1 f3, f23, f0, f3
    ps_madds0 f3, f25, f1, f3
    psq_stu f3, 8(r7), 1, 0
    bdnz loop

    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    lfd f19, 0x30(r1)
    lfd f20, 0x38(r1)
    lfd f21, 0x40(r1)
    lfd f22, 0x48(r1)
    lfd f23, 0x50(r1)
    lfd f24, 0x58(r1)
    lfd f25, 0x60(r1)
    lfd f26, 0x68(r1)
    lfd f27, 0x70(r1)
    lfd f28, 0x78(r1)
    addi r1, r1, 0xA0
    blr
}

// TODO Name
asm void fn_8021CF04(const ROMtx mtx0, const ROMtx mtx1, const u16 *weights, const GSposNbt *src, GSposNbt *dst, u16 count) {
    nofralloc

    stwu r1, -0xA0(r1)
    stfd f14, 0x8(r1)
    stfd f15, 0x10(r1)
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    stfd f19, 0x30(r1)
    stfd f20, 0x38(r1)
    stfd f21, 0x40(r1)
    stfd f22, 0x48(r1)
    stfd f23, 0x50(r1)
    stfd f24, 0x58(r1)
    stfd f25, 0x60(r1)
    stfd f26, 0x68(r1)
    stfd f27, 0x70(r1)
    stfd f28, 0x78(r1)

    mtctr r8
    addi r6, r6, -4
    addi r7, r7, -4
    addi r5, r5, -2
    psq_l f4, 0x0(r3), 0, 0
    psq_l f5, 0x8(r3), 1, 0
    psq_l f6, 0xC(r3), 0, 0
    psq_l f7, 0x14(r3), 1, 0
    psq_l f8, 0x18(r3), 0, 0
    psq_l f9, 0x20(r3), 1, 0
    psq_l f10, 0x24(r3), 0, 0
    psq_l f11, 0x2C(r3), 1, 0
    psq_l f12, 0x0(r4), 0, 0
    psq_l f13, 0x8(r4), 1, 0
    psq_l f14, 0xC(r4), 0, 0
    psq_l f15, 0x14(r4), 1, 0
    psq_l f16, 0x18(r4), 0, 0
    psq_l f17, 0x20(r4), 1, 0
    psq_l f18, 0x24(r4), 0, 0
    psq_l f19, 0x2C(r4), 1, 0
    ps_sub f4, f4, f12
    ps_sub f5, f5, f13
    ps_sub f6, f6, f14
    ps_sub f7, f7, f15
    ps_sub f8, f8, f16
    ps_sub f9, f9, f17
    ps_sub f10, f10, f18
    ps_sub f11, f11, f19
loop:
    psq_lu f28, 2(r5), 1, 3
    psq_lu f0, 4(r6), 0, 0
    psq_lu f1, 8(r6), 1, 0

    // matrix = mtx1 + (mtx0 - mtx1) * weight
    ps_madds0 f20, f4, f28, f12
    ps_madds0 f21, f5, f28, f13
    ps_madds0 f22, f6, f28, f14
    ps_madds0 f23, f7, f28, f15
    ps_madds0 f24, f8, f28, f16
    ps_madds0 f25, f9, f28, f17
    ps_madds0 f26, f10, f28, f18
    ps_madds0 f27, f11, f28, f19

    ps_madds0 f2, f20, f0, f26
    ps_madds1 f2, f22, f0, f2
    ps_madds0 f2, f24, f1, f2
    psq_stu f2, 4(r7), 0, 0
    ps_madds0 f3, f21, f0, f27
    ps_madds1 f3, f23, f0, f3
    psq_lu f0, 4(r6), 0, 0
    ps_madds0 f3, f25, f1, f3
    psq_lu f1, 8(r6), 1, 0
    psq_stu f3, 8(r7), 1, 0

    ps_muls0 f2, f20, f0
    ps_madds1 f2, f22, f0, f2
    ps_madds0 f2, f24, f1, f2
    psq_stu f2, 4(r7), 0, 0
    ps_muls0 f3, f21, f0
    ps_madds1 f3, f23, f0, f3
    psq_lu f0, 4(r6), 0, 0
    ps_madds0 f3, f25, f1, f3
    psq_lu f1, 8(r6), 1, 0
    psq_stu f3, 8(r7), 1, 0

    ps_muls0 f2, f20, f0
    ps_madds1 f2, f22, f0, f2
    ps_madds0 f2, f24, f1, f2
    psq_stu f2, 4(r7), 0, 0
    ps_muls0 f3, f21, f0
    ps_madds1 f3, f23, f0, f3
    psq_lu f0, 4(r6), 0, 0
    ps_madds0 f3, f25, f1, f3
    psq_lu f1, 8(r6), 1, 0
    psq_stu f3, 8(r7), 1, 0

    ps_muls0 f2, f20, f0
    ps_madds1 f2, f22, f0, f2
    ps_madds0 f2, f24, f1, f2
    psq_stu f2, 4(r7), 0, 0
    ps_muls0 f3, f21, f0
    ps_madds1 f3, f23, f0, f3
    ps_madds0 f3, f25, f1, f3
    psq_stu f3, 8(r7), 1, 0
    bdnz loop

    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    lfd f19, 0x30(r1)
    lfd f20, 0x38(r1)
    lfd f21, 0x40(r1)
    lfd f22, 0x48(r1)
    lfd f23, 0x50(r1)
    lfd f24, 0x58(r1)
    lfd f25, 0x60(r1)
    lfd f26, 0x68(r1)
    lfd f27, 0x70(r1)
    lfd f28, 0x78(r1)
    addi r1, r1, 0xA0
    blr
}

// clang-format on
