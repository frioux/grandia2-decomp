/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* libvu0: vectors and matrices on vector unit 0 in macro mode. The two `.word`
 * instructions are `vsqrt`, which the assembler encodes differently. */
typedef f32 sceVu0FVECTOR[4];

typedef f32 sceVu0FMATRIX[4][4];

typedef s32 sceVu0IVECTOR[4];

extern s128 sceVpu0ResetPacket[];

void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "sqc2 $vf9, 0x0(%0)\n"
        : : "r"(v0), "r"(m0), "r"(v1));
}

void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "li $7, 4\n"
        "1:\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "sqc2 $vf9, 0x0(%0)\n"
        ".set noreorder\n"
        "addi $7, $7, -1\n"
        "addi %2, %2, 0x10\n"
        "bne $0, $7, 1b\n"
        "addi %0, %0, 0x10\n"
        ".set reorder\n"
        : : "r"(m0), "r"(m1), "r"(m2));
}

void sceVu0OuterProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf4\n"
        "vsub.w $vf6, $vf6, $vf6\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

f32 sceVu0InnerProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1) {
    f32 ret;

    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vmul.xyz $vf5, $vf4, $vf5\n"
        "vaddy.x $vf5, $vf5, $vf5y\n"
        "vaddz.x $vf5, $vf5, $vf5z\n"
        "qmfc2 $2, $vf5\n"
        "mtc1 $2, %0\n"
        : "=f"(ret) : "r"(v0), "r"(v1));
    return ret;
}

void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "vmul.xyz $vf5, $vf4, $vf4\n"
        "vaddy.x $vf5, $vf5, $vf5y\n"
        "vaddz.x $vf5, $vf5, $vf5z\n"
        ".word 0x4A0503BD\n"
        "vwaitq\n"
        "vaddq.x $vf5, $vf0, Q\n"
        "vdiv Q, $vf0w, $vf5x\n"
        "vsub.xyzw $vf6, $vf0, $vf0\n"
        "vwaitq\n"
        "vmulq.xyz $vf6, $vf4, Q\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) {
    asm volatile(
        "lq $8, 0x0(%1)\n"
        "lq $9, 0x10(%1)\n"
        "lq $10, 0x20(%1)\n"
        "lq $11, 0x30(%1)\n"
        "\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "pcpyud $11, $13, $15\n"
        "sq $8, 0x0(%0)\n"
        "sq $9, 0x10(%0)\n"
        "sq $10, 0x20(%0)\n"
        "sq $11, 0x30(%0)\n"
        : : "r"(m0), "r"(m1));
}

void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) {
    asm volatile(
        "lq $8, 0x0(%1)\n"
        "lq $9, 0x10(%1)\n"
        "lq $10, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "vmove.xyzw $vf5, $vf4\n"
        "vsub.xyz $vf4, $vf4, $vf4\n"
        "vmove.xyzw $vf9, $vf4\n"
        "qmfc2 $11, $vf4\n"
        "\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "qmtc2 $8, $vf6\n"
        "qmtc2 $9, $vf7\n"
        "qmtc2 $10, $vf8\n"
        "vmulax.xyz ACC, $vf6, $vf5x\n"
        "vmadday.xyz ACC, $vf7, $vf5y\n"
        "vmaddz.xyz $vf4, $vf8, $vf5z\n"
        "vsub.xyz $vf4, $vf9, $vf4\n"
        "sq $8, 0x0(%0)\n"
        "sq $9, 0x10(%0)\n"
        "sq $10, 0x20(%0)\n"
        "sqc2 $vf4, 0x30(%0)\n"
        : : "r"(m0), "r"(m1));
}

void sceVu0DivVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 q) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf5\n"
        "vdiv Q, $vf0w, $vf5x\n"
        "vwaitq\n"
        "vmulq.xyzw $vf4, $vf4, Q\n"
        "sqc2 $vf4, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "f"(q));
}

void sceVu0DivVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 q) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf5\n"
        "vdiv Q, $vf0w, $vf5x\n"
        "vwaitq\n"
        "vmulq.xyz $vf4, $vf4, Q\n"
        "sqc2 $vf4, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "f"(q));
}

void sceVu0InterVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, f32 t) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "mfc1 $8, %3\n"
        "qmtc2 $8, $vf6\n"
        "vaddw.x $vf7, $vf0, $vf0w\n"
        "vsub.x $vf8, $vf7, $vf6\n"
        "vmulax.xyzw ACC, $vf4, $vf6x\n"
        "vmaddx.xyzw $vf9, $vf5, $vf8x\n"
        "sqc2 $vf9, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2), "f"(t));
}

void sceVu0AddVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vadd.xyzw $vf6, $vf4, $vf5\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

void sceVu0SubVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vsub.xyzw $vf6, $vf4, $vf5\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

void sceVu0MulVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "vmul.xyzw $vf6, $vf4, $vf5\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 t) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf5\n"
        "vmulx.xyzw $vf6, $vf4, $vf5x\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "f"(t));
}

void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv) {
    asm volatile(
        "lqc2 $vf4, 0x0(%2)\n"
        "lqc2 $vf5, 0x30(%1)\n"
        "lq $7, 0x0(%1)\n"
        "lq $8, 0x10(%1)\n"
        "lq $9, 0x20(%1)\n"
        "vadd.xyz $vf5, $vf5, $vf4\n"
        "sq $7, 0x0(%0)\n"
        "sq $8, 0x10(%0)\n"
        "sq $9, 0x20(%0)\n"
        "sqc2 $vf5, 0x30(%0)\n"
        : : "r"(m0), "r"(m1), "r"(tv));
}

void sceVu0CopyVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1) {
    asm volatile(
        "lq $6, 0x0(%1)\n"
        "sq $6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1) {
    asm volatile(
        "lq $6, 0x0(%1)\n"
        "lq $7, 0x10(%1)\n"
        "lq $8, 0x20(%1)\n"
        "lq $9, 0x30(%1)\n"
        "sq $6, 0x0(%0)\n"
        "sq $7, 0x10(%0)\n"
        "sq $8, 0x20(%0)\n"
        "sq $9, 0x30(%0)\n"
        : : "r"(m0), "r"(m1));
}

void sceVu0FTOI4Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "vftoi4.xyzw $vf5, $vf4\n"
        "sqc2 $vf5, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

void sceVu0FTOI0Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "vftoi0.xyzw $vf5, $vf4\n"
        "sqc2 $vf5, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

void sceVu0ITOF4Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "vitof4.xyzw $vf5, $vf4\n"
        "sqc2 $vf5, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

void sceVu0ITOF0Vector(sceVu0FVECTOR v0, sceVu0IVECTOR v1) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "vitof0.xyzw $vf5, $vf4\n"
        "sqc2 $vf5, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

void sceVu0UnitMatrix(sceVu0FMATRIX m0) {
    asm volatile(
        "vsub.xyzw $vf4, $vf0, $vf0\n"
        "vadd.w $vf4, $vf4, $vf0\n"
        "vmr32.xyzw $vf5, $vf4\n"
        "vmr32.xyzw $vf6, $vf5\n"
        "vmr32.xyzw $vf7, $vf6\n"
        "sqc2 $vf4, 0x30(%0)\n"
        "sqc2 $vf5, 0x20(%0)\n"
        "sqc2 $vf6, 0x10(%0)\n"
        "sqc2 $vf7, 0x0(%0)\n"
        : : "r"(m0));
}

/* Sine and cosine for the rotations: the angle is in vf6 (its distance from a
 * quarter turn), a3 says which sign the sine has, the result is in vf4. */
void _sceVu0ecossin(void) {
    asm volatile(
        "la $8, _sceVu0SinCosTable\n"
        "lqc2 $vf5, 0x0($8)\n"
        "vmr32.w $vf6, $vf6\n"
        "vaddx.x $vf4, $vf0, $vf6x\n"
        "vmul.x $vf6, $vf6, $vf6\n"
        "vmulx.yzw $vf4, $vf4, $vf0x\n"
        "vmulw.xyzw $vf8, $vf5, $vf6w\n"
        "vsub.xyzw $vf5, $vf0, $vf0\n"
        "vmulx.xyzw $vf8, $vf8, $vf6x\n"
        "vmulx.xyz $vf8, $vf8, $vf6x\n"
        "vaddw.x $vf4, $vf4, $vf8w\n"
        "vmulx.xy $vf8, $vf8, $vf6x\n"
        "vaddz.x $vf4, $vf4, $vf8z\n"
        "vmulx.x $vf8, $vf8, $vf6x\n"
        "vaddy.x $vf4, $vf4, $vf8y\n"
        "vaddx.x $vf4, $vf4, $vf8x\n"
        "vaddx.xy $vf4, $vf5, $vf4x\n"
        "vmul.x $vf7, $vf4, $vf4\n"
        "vsubx.w $vf7, $vf0, $vf7x\n"
        ".word 0x4B8703BD\n"
        "vwaitq\n"
        ".set noreorder\n"
        "bnez $7, 1f\n"
        "vaddq.x $vf7, $vf0, Q\n"
        "b 2f\n"
        "vaddx.x $vf4, $vf5, $vf7x\n"
        "1:\n"
        "vsubx.x $vf4, $vf5, $vf7x\n"
        "2:\n"
        ".set reorder\n");
}

void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, f32 r) {
    asm volatile(
        "mtc1 $0, $f0\n"
        "c.lt.s %0, $f0\n"
        "li.s $f0, 1.57079637050628662109375\n"
        "bc1f 1f\n"
        "add.s %0, $f0, %0\n"
        ".set noreorder\n"
        "j 2f\n"
        "li $7, 1\n"
        ".set reorder\n"
        "1:\n"
        "sub.s %0, $f0, %0\n"
        "move $7, $0\n"
        "2:\n"
        : : "f"(r));
    asm volatile(
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf6\n"
        "move $6, $31\n"
        "jal _sceVu0ecossin\n"
        "move $31, $6\n"
        "vmove.xyzw $vf6, $vf5\n"
        "vmove.xyzw $vf7, $vf5\n"
        "vmove.xyzw $vf9, $vf0\n"
        "vsub.xyz $vf9, $vf9, $vf9\n"
        "vmr32.xyzw $vf8, $vf9\n"
        "vsub.zw $vf4, $vf4, $vf4\n"
        "vaddx.y $vf6, $vf5, $vf4x\n"
        "vaddy.x $vf6, $vf5, $vf4y\n"
        "vsubx.x $vf7, $vf5, $vf4x\n"
        "vaddy.y $vf7, $vf5, $vf4y\n"
        "li $7, 4\n"
        "3:\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "vmulax.xyzw ACC, $vf6, $vf4x\n"
        "vmadday.xyzw ACC, $vf7, $vf4y\n"
        "vmaddaz.xyzw ACC, $vf8, $vf4z\n"
        "vmaddw.xyzw $vf5, $vf9, $vf4w\n"
        "sqc2 $vf5, 0x0(%0)\n"
        ".set noreorder\n"
        "addi $7, $7, -1\n"
        "addi %1, %1, 0x10\n"
        "bne $0, $7, 3b\n"
        "addi %0, %0, 0x10\n"
        ".set reorder\n"
        : : "r"(m0), "r"(m1), "f"(r));
}

void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, f32 r) {
    asm volatile(
        "mtc1 $0, $f0\n"
        "c.lt.s %0, $f0\n"
        "li.s $f0, 1.57079637050628662109375\n"
        "bc1f 1f\n"
        "add.s %0, $f0, %0\n"
        ".set noreorder\n"
        "j 2f\n"
        "li $7, 1\n"
        ".set reorder\n"
        "1:\n"
        "sub.s %0, $f0, %0\n"
        "move $7, $0\n"
        "2:\n"
        : : "f"(r));
    asm volatile(
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf6\n"
        "move $6, $31\n"
        "jal _sceVu0ecossin\n"
        "move $31, $6\n"
        "vmove.xyzw $vf6, $vf5\n"
        "vmove.xyzw $vf7, $vf5\n"
        "vmove.xyzw $vf8, $vf5\n"
        "vmove.xyzw $vf9, $vf5\n"
        "vaddw.x $vf6, $vf5, $vf0w\n"
        "vaddw.w $vf9, $vf5, $vf0w\n"
        "vsub.zw $vf4, $vf4, $vf4\n"
        "vaddx.z $vf7, $vf5, $vf4x\n"
        "vaddy.y $vf7, $vf5, $vf4y\n"
        "vsubx.y $vf8, $vf5, $vf4x\n"
        "vaddy.z $vf8, $vf5, $vf4y\n"
        "li $7, 4\n"
        "3:\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "vmulax.xyzw ACC, $vf6, $vf4x\n"
        "vmadday.xyzw ACC, $vf7, $vf4y\n"
        "vmaddaz.xyzw ACC, $vf8, $vf4z\n"
        "vmaddw.xyzw $vf5, $vf9, $vf4w\n"
        "sqc2 $vf5, 0x0(%0)\n"
        ".set noreorder\n"
        "addi $7, $7, -1\n"
        "addi %1, %1, 0x10\n"
        "bne $0, $7, 3b\n"
        "addi %0, %0, 0x10\n"
        ".set reorder\n"
        : : "r"(m0), "r"(m1), "f"(r));
}

void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, f32 r) {
    asm volatile(
        "mtc1 $0, $f0\n"
        "c.lt.s %0, $f0\n"
        "li.s $f0, 1.57079637050628662109375\n"
        "bc1f 1f\n"
        "add.s %0, $f0, %0\n"
        ".set noreorder\n"
        "j 2f\n"
        "li $7, 1\n"
        ".set reorder\n"
        "1:\n"
        "sub.s %0, $f0, %0\n"
        "move $7, $0\n"
        "2:\n"
        : : "f"(r));
    asm volatile(
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf6\n"
        "move $6, $31\n"
        "jal _sceVu0ecossin\n"
        "move $31, $6\n"
        "vmove.xyzw $vf6, $vf5\n"
        "vmove.xyzw $vf7, $vf5\n"
        "vmove.xyzw $vf8, $vf5\n"
        "vmove.xyzw $vf9, $vf5\n"
        "vaddw.y $vf7, $vf5, $vf0w\n"
        "vaddw.w $vf9, $vf5, $vf0w\n"
        "vsub.zw $vf4, $vf4, $vf4\n"
        "vsubx.z $vf6, $vf5, $vf4x\n"
        "vaddy.x $vf6, $vf5, $vf4y\n"
        "vaddx.x $vf8, $vf5, $vf4x\n"
        "vaddy.z $vf8, $vf5, $vf4y\n"
        "li $7, 4\n"
        "3:\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "vmulax.xyzw ACC, $vf6, $vf4x\n"
        "vmadday.xyzw ACC, $vf7, $vf4y\n"
        "vmaddaz.xyzw ACC, $vf8, $vf4z\n"
        "vmaddw.xyzw $vf5, $vf9, $vf4w\n"
        "sqc2 $vf5, 0x0(%0)\n"
        ".set noreorder\n"
        "addi $7, $7, -1\n"
        "addi %1, %1, 0x10\n"
        "bne $0, $7, 3b\n"
        "addi %0, %0, 0x10\n"
        ".set reorder\n"
        : : "r"(m0), "r"(m1), "f"(r));
}

void sceVu0RotMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR rot) {
    sceVu0RotMatrixZ(m0, m1, rot[2]);
    sceVu0RotMatrixY(m0, m0, rot[1]);
    sceVu0RotMatrixX(m0, m0, rot[0]);
}

void sceVu0ClampVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 min, f32 max) {
    asm volatile(
        "mfc1 $8, %2\n"
        "mfc1 $9, %3\n"
        "lqc2 $vf6, 0x0(%1)\n"
        "qmtc2 $8, $vf4\n"
        "qmtc2 $9, $vf5\n"
        "vmaxx.xyzw $vf6, $vf6, $vf4x\n"
        "vminix.xyzw $vf6, $vf6, $vf5x\n"
        "sqc2 $vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "f"(min), "f"(max));
}

void sceVu0CameraMatrix(sceVu0FMATRIX m, sceVu0FVECTOR p, sceVu0FVECTOR zd, sceVu0FVECTOR yd) {
    sceVu0FMATRIX m0;
    sceVu0FVECTOR xd;

    sceVu0UnitMatrix(m0);
    sceVu0OuterProduct(xd, yd, zd);
    sceVu0Normalize(m0[0], xd);
    sceVu0Normalize(m0[2], zd);
    sceVu0OuterProduct(m0[1], m0[2], m0[0]);
    sceVu0TransMatrix(m0, m0, p);
    sceVu0InversMatrix(m, m0);
}

void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2) {
    sceVu0FVECTOR t;

    sceVu0ScaleVector(t, l0, -1.0f);
    sceVu0Normalize(m[0], t);
    sceVu0ScaleVector(t, l1, -1.0f);
    sceVu0Normalize(m[1], t);
    sceVu0ScaleVector(t, l2, -1.0f);
    sceVu0Normalize(m[2], t);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}

void sceVu0LightColorMatrix(sceVu0FMATRIX m, sceVu0FVECTOR c0, sceVu0FVECTOR c1, sceVu0FVECTOR c2, sceVu0FVECTOR a) {
    sceVu0CopyVector(m[0], c0);
    sceVu0CopyVector(m[1], c1);
    sceVu0CopyVector(m[2], c2);
    sceVu0CopyVector(m[3], a);
}

void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, f32 scrz, f32 ax, f32 ay, f32 cx, f32 cy, f32 zmin, f32 zmax, f32 nearz, f32 farz) {
    f32 az;
    f32 cz;
    sceVu0FMATRIX mt;
    cz = (((-zmax) * nearz) + (zmin * farz)) / ((-nearz) + farz);
    az = ((farz * nearz) * ((-zmin) + zmax)) / ((-nearz) + farz);
    sceVu0UnitMatrix(m);
    m[1][1] = m[0][0] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[2][3] = m[3][2] = 1.0f;
    sceVu0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;
    sceVu0MulMatrix(m, mt, m);
}
