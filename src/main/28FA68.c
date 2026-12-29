/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "gs.h"
/* G: 8 */

/* libvu0, from sceVu0DropShadowMatrix on. */

typedef f32 sceVu0FVECTOR[4];
typedef f32 sceVu0FMATRIX[4][4];
typedef s32 sceVu0IVECTOR[4];

extern s128 sceVpu0ResetPacket[];

void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, f32 a, f32 b, f32 c, s32 mode) {
    if (mode) {
        f32 x = lp[0], y = lp[1], z = lp[2];
        f32 d = 1.0f - (a * x + b * y + c * z);

        m[0][0] = a * x + d;
        m[1][0] = b * x;
        m[2][0] = c * x;
        m[3][0] = -x;
        m[0][1] = a * y;
        m[1][1] = b * y + d;
        m[2][1] = c * y;
        m[3][1] = -y;
        m[0][2] = a * z;
        m[1][2] = b * z;
        m[2][2] = c * z + d;
        m[3][2] = -z;
        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][3] = d - 1.0f;
    } else {
        f32 x = lp[0], y = lp[1], z = lp[2];
        f32 d = a * x + b * y + c * z;
        f32 n = -1.0f / d;

        m[0][0] = n * (a * x - d);
        m[1][0] = n * (b * x);
        m[2][0] = n * (c * x);
        m[3][0] = n * -x;
        m[0][1] = n * (a * y);
        m[1][1] = n * (b * y - d);
        m[2][1] = n * (c * y);
        m[3][1] = n * -y;
        m[0][2] = n * (a * z);
        m[1][2] = n * (b * z);
        m[2][2] = n * (c * z - d);
        m[3][2] = n * -z;
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = n * -d;
    }
}

void sceVu0RotTransPersN(sceVu0IVECTOR *v0, sceVu0FMATRIX m0, sceVu0FVECTOR *v1, s32 n, s32 mode) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x10(%1)\n"
        "lqc2 $vf6, 0x20(%1)\n"
        "lqc2 $vf7, 0x30(%1)\n"
        "1:\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
        "vdiv Q, $vf0w, $vf9w\n"
        "vwaitq\n"
        "vmulq.xyz $vf9, $vf9, Q\n"
        ".set noreorder\n"
        "beqz %4, 2f\n"
        "vftoi4.xyzw $vf10, $vf9\n"
        "vftoi0.zw $vf10, $vf9\n"
        "2:\n"
        "sqc2 $vf10, 0x0(%0)\n"
        "addi %3, %3, -1\n"
        "addi %2, %2, 0x10\n"
        "bne $0, %3, 1b\n"
        "addi %0, %0, 0x10\n"
        ".set reorder\n"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(n), "r"(mode));
}

void sceVu0RotTransPers(sceVu0IVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1, s32 mode) {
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
        "vdiv Q, $vf0w, $vf9w\n"
        "vwaitq\n"
        "vmulq.xyz $vf9, $vf9, Q\n"
        ".word 0x10E00002\n"
        "vftoi4.xyzw $vf10, $vf9\n"
        "vftoi0.zw $vf10, $vf9\n"
        "sqc2 $vf10, 0x0(%0)\n"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(mode));
}

void sceVu0CopyVectorXYZ(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 4) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 8) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}

void sceVu0InterVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, f32 t) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "mfc1 $8, %3\n"
        "qmtc2 $8, $vf6\n"
        "vmove.w $vf9, $vf4\n"
        "vaddw.x $vf7, $vf0, $vf0w\n"
        "vsub.x $vf8, $vf7, $vf6\n"
        "vmulax.xyz ACC, $vf4, $vf6x\n"
        "vmaddx.xyz $vf9, $vf5, $vf8x\n"
        "sqc2 $vf9, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2), "f"(t));
}

void sceVu0ScaleVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, f32 t) {
    asm volatile(
        "lqc2 $vf4, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf5\n"
        "vmulx.xyz $vf4, $vf4, $vf5x\n"
        "sqc2 $vf4, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "f"(t));
}

s32 sceVu0ClipScreen(sceVu0FVECTOR v0) {
    s32 ret;

    asm volatile(
        "vsub.xyzw $vf4, $vf0, $vf0\n"
        "dli $2, 0x4580000045800000\n"
        "lqc2 $vf7, 0x0(%1)\n"
        "qmtc2 $2, $vf6\n"
        "ctc2 $0, $vi16\n"
        "vsub.xyw $vf5, $vf7, $vf4\n"
        "vsub.xy $vf5, $vf6, $vf7\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2 %0, $vi16\n"
        "andi %0, %0, 0xC0\n"
        : "=r"(ret) : "r"(v0));
    return ret;
}

s32 sceVu0ClipScreen3(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2) {
    s32 ret;

    asm volatile(
        "vsub.xyzw $vf4, $vf0, $vf0\n"
        "dli $2, 0x4580000045800000\n"
        "lqc2 $vf6, 0x0(%1)\n"
        "lqc2 $vf8, 0x0(%2)\n"
        "lqc2 $vf9, 0x0(%3)\n"
        "qmtc2 $2, $vf7\n"
        "ctc2 $0, $vi16\n"
        "vsub.xyw $vf5, $vf6, $vf4\n"
        "vsub.xy $vf5, $vf7, $vf6\n"
        "vsub.xyw $vf5, $vf8, $vf4\n"
        "vsub.xy $vf5, $vf7, $vf8\n"
        "vsub.xyw $vf5, $vf9, $vf4\n"
        "vsub.xy $vf5, $vf7, $vf9\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2 %0, $vi16\n"
        "andi %0, %0, 0xC0\n"
        : "=r"(ret) : "r"(v0), "r"(v1), "r"(v2));
    return ret;
}

s32 sceVu0ClipAll(sceVu0FVECTOR minv, sceVu0FVECTOR maxv, sceVu0FMATRIX ms, sceVu0FVECTOR *vm, s32 n) {
    s32 ret;

    asm volatile(
        "lqc2 $vf8, 0x0(%4)\n"
        "lqc2 $vf4, 0x0(%3)\n"
        "lqc2 $vf5, 0x10(%3)\n"
        "lqc2 $vf6, 0x20(%3)\n"
        "lqc2 $vf7, 0x30(%3)\n"
        "lqc2 $vf9, 0x0(%1)\n"
        "lqc2 $vf10, 0x0(%2)\n"
        "lqc2 $vf11, 0x0(%1)\n"
        "lqc2 $vf12, 0x0(%2)\n"
        "1:\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf8, $vf7, $vf8w\n"
        "vmulw.xyz $vf11, $vf9, $vf8w\n"
        "vmulw.xyz $vf12, $vf10, $vf8w\n"
        "vnop\n"
        "vnop\n"
        "ctc2 $0, $vi16\n"
        "vsub.xyw $vf11, $vf8, $vf11\n"
        "vsub.xyw $vf12, $vf12, $vf8\n"
        "vmove.w $vf11, $vf9\n"
        "vmove.w $vf12, $vf10\n"
        "vnop\n"
        "addi %4, %4, 0x10\n"
        "lqc2 $vf8, 0x0(%4)\n"
        "addi %5, %5, -1\n"
        "cfc2 %0, $vi16\n"
        "andi %0, %0, 0xC0\n"
        "beqz %0, 2f\n"
        "bne $0, %5, 1b\n"
        "addi %0, $0, 1\n"
        "2:\n"
        : "=&r"(ret) : "r"(minv), "r"(maxv), "r"(ms), "r"(vm), "r"(n));
    return ret;
}

void sceVpu0Reset(void) {
    *(volatile u32 *)0x10003830 = 0;
    *(volatile u32 *)0x10003820 = 0;
    *(volatile u32 *)0x10003810 = 1;
    asm volatile(
        "cfc2 $8, $vi28\n"
        "ori $8, $8, 2\n"
        "ctc2 $8, $vi28\n"
        "sync.p\n");
    *(volatile s128 *)0x10004000 = sceVpu0ResetPacket[0];
    *(volatile s128 *)0x10004000 = sceVpu0ResetPacket[1];
}


extern s32 dbgFontTbp;
extern s32 dbgFontCbp;

/* The GS settings the debug font is drawn with: its two textures. */
u64 *dbgFontSetup(u64 *p, s64 alpha) {
    p[0] = 0x1000000000000009UL;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = GS_SET_TEX0(dbgFontTbp, 2, 0x13, 10, 10, 1, 0, dbgFontCbp, 2, 0, 0, 4);
    p[5] = 6;
    p[6] = GS_SET_TEX0(dbgFontTbp, 2, 0x14, 10, 10, 1, 0, dbgFontCbp, 2, 0, alpha, 0);
    p[7] = 6;
    p[8] = 0;
    p[9] = 0x14;
    p[10] = 0x8000000000UL;
    p[11] = 0x3B;
    p[12] = 0x6000200000UL;
    p[13] = 8;
    p[14] = 0x44;
    p[15] = 0x42;
    p[16] = 0;
    p[17] = 0x7F;
    p[18] = 1;
    p[19] = 0x1A;
    return p + 20;
}


extern s32 dbgScreenWidth;
extern s32 dbgScreenHeight;

u32 *dbgFontPutChar(u32 *packet, s32 x, s32 y, s32 width, s32 height, u8 ch) {
    s32 c = (ch >= 0x7B) ? (ch - 0x3A) : (ch - 0x20);
    s16 row;
    s16 col;
    s32 x0;
    s32 y0;
    s32 h;
    x0 = x + (0x800 - (dbgScreenWidth >> 1));
    y0 = (y >> 1) + (0x800 - (dbgScreenHeight >> 1));
    h = (dbgScreenHeight == 0x1C0) ? height >> 1 : height;
    col = c % 32;
    row = c / 32;
    *((u64 *) packet) = 0x60AB400000000001UL;
    *((u64 *) (packet + 2)) = 0x413413;
    packet[4] = col << 6;
    packet[5] = row << 7;
    packet[6] = 0;
    packet[7] = 0;
    packet[8] = 0xFF;
    packet[9] = 0x40;
    packet[10] = 0x20;
    packet[11] = 0x80;
    packet[12] = x0 << 4;
    packet[13] = y0 << 4;
    packet[14] = 0xFFFFFF;
    packet[15] = 0;
    packet[16] = (col * 4 + 4) << 4;
    packet[17] = (row * 8 + 8) << 4;
    packet[18] = 0;
    packet[19] = 0;
    packet[20] = 0xFF;
    packet[21] = 0xFF;
    packet[22] = 0xFF;
    packet[23] = 0x80;
    packet[24] = (x0 + width) << 4;
    packet[25] = (y0 + h) << 4;
    packet[26] = 0xFFFFFF;
    packet[27] = 0;
    return packet + 28;
}
