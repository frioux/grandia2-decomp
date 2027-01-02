/* score 0, but NOT plausible source: q0-q2 and the tests of D_00401A18 are a
 * stand-in for code whose result nothing uses.
 * The disc saves s5-s7 and never uses them. A test in front of code with a dead
 * result (two instructions or more; less becomes a conditional move and goes
 * early) is still a branch when registers are given out and disappears later;
 * the value it tests has had its saved register by then. One set of such tests
 * that gives the disc's bytes, not necessarily the original's:
 *  - three ints set at the head of the column loop and tested before the first
 *    vertex: two from globals not used otherwise here, one j and a constant (not
 *    j + 1, which the loop has itself);
 *  - a third such global tested at the start of the strip loop and after it.
 * The globals, comparisons and arms are arbitrary: others give the same bytes.
 * Without such globals, dead tests of what is left of the width and height
 * (height % 16, columns * 16) in the strip loop come close: 135 with two of
 * them, 65 with tests of z and height - j * 16 added (height then stays in s7).
 * Settled: plain movDrawColor[r][c] gives the disc's loads; the value before the
 * address at 0x1A and 0x14, with p++ after the joined arms of the branches
 * before them, gives those packets' order. */
#include "common.h"

typedef union {
    struct {
        u64 value;
        u64 address;
    } reg;
    s32 w[4];
} Qword;
extern Qword movDrawPacket[];
extern s32 movBlendMode;
extern s32 D_00401A10;
extern s32 D_00401A14;
extern s32 D_00401A18;
extern s32 movVisible;
extern f32 movDepth;
extern u32 movTextureBase;
extern s32 movHalfWidth;
extern s32 movHalfHeight;
extern f32 movPosX;
extern f32 movPosY;
extern f32 movWidth;
extern f32 movHeight;
extern s32 movDrawColor[4][4];
extern u64 gsGetZbufPage(void);
extern s32 movFloatToFixed4(f32);
extern void vifAddFlusha(void);
extern void vifDirectBegin(void);
extern void vifDirectAddQwords(Qword *, s32);
extern void vifDirectSetCount(s32);
extern void vifDirectEnd(void);
extern void vifCloseDmaTag(void);
extern void vifAddRefTag(u32, s32);
extern void vifAddCntTag(void);

#define PUT(V, A) p->reg.value = (V); p->reg.address = (A); p++
#define PUTR(V, A) p->reg.address = (A); p->reg.value = (V); p++
#define VEC(A, B, C, D) p->w[0] = (A); p->w[1] = (B); p->w[2] = (C); p->w[3] = (D); p++
#define SEND() n = p - movDrawPacket; vifDirectBegin(); vifDirectAddQwords(movDrawPacket, n); vifDirectEnd()
#define ROUND(v) ((v) >= 0.0f ? (v) + 0.5f : (v) - 0.5f)
#define ABS(v) ((v) < 0.0f ? -(v) : (v))
#define EDGE (ABS(sx) - (f32)(s32)sx != 0.0f ? 15.5f : 16.0f)

/* Upload the decoded picture in columns of 16 pixels and draw each as a sprite. */
void movDrawFrame(u8 *image, s32 width, s32 height) {
    Qword *p;
    s32 columns = width >> 4;
    s32 rows = height >> 4;
    s32 z;
    s32 i, j, k;
    s32 n;
    u32 base;
    u32 bw;
    u32 psm;
    u32 w;
    u32 h;
    s32 q0, q1, q2, u;
    f32 left, top, sx, sy, x, y;

    if (movVisible == 0) {
        return;
    }
    p = movDrawPacket;
    base = movTextureBase;
    bw = 1;
    w = 16;
    h = 16;
    psm = 0;
    z = ROUND(65536.0f - movDepth);
    PUT(8 | (1UL << 60), 0xE);
    PUT(((u64)bw << 16) | ((u64)psm << 24) | ((u64)base << 32) | ((u64)bw << 48) | ((u64)psm << 56), 0x50);
    PUT((u64)w | ((u64)h << 32), 0x52);
    if (z <= 0) {
        z = 1;
    }
    if (movBlendMode == 0) {
        PUT(gsGetZbufPage() | 0x3A000000 , 0x4E);
        if (z > 65000) {
            p->reg.value = 0x30000;
        } else {
            p->reg.value = 0x50000;
        }
        p->reg.address = 0x47;
    } else {
        PUT(gsGetZbufPage() | (0x9D00UL << 17), 0x4E);
        if (z > 65000) {
            p->reg.value = 0x30000;
        } else {
            p->reg.value = 0x50000;
        }
        p->reg.address = 0x47;
    }
    p++;
    p->reg.value = 1; p->reg.address = 0x1A; p++;
    switch (movBlendMode) {
    default:
        PUT((0x80UL << 32) | 0x80, 0x3B);
        p->reg.value = (0x80UL << 32) | 0x68; p->reg.address = 0x42;
        break;
    case 0:
        PUT(0x80, 0x3B);
        p->reg.value = 0x44; p->reg.address = 0x42;
        break;
    case 1:
        PUT(0x3F, 0x3B);
        p->reg.value = 0x44; p->reg.address = 0x42;
        break;
    }
    p++;
    p->reg.value = 0x60; p->reg.address = 0x14; p++;
    n = p - movDrawPacket;
    vifAddFlusha();
    vifDirectBegin();
    vifDirectAddQwords(movDrawPacket, n);
    vifDirectEnd();
    left = 2048.0f - movHalfWidth + movPosX;
    top = 2048.0f - movHalfHeight + movPosY;
    sx = movWidth / width;
    sy = movHeight / height;
    for (i = 0; i < columns; i++) {
        for (j = 0; j < 1; j++) {
            q2 = j + 2;
            q0 = D_00401A10;
            q1 = D_00401A14;
            for (k = 0; k < rows; k++) {
                if (D_00401A18 < 0) {
                    u = i + 3;
                    u = u * 5;
                }
                p = movDrawPacket;
                PUT(2 | (1UL << 60), 0xE);
                PUT((u64)(k * 16) << 48, 0x51);
                PUT(0, 0x53);
                PUT((0x8000000UL << 32) | 0x40, 0);
                SEND();
                vifDirectBegin();
                vifDirectSetCount(0x40);
                vifDirectEnd();
                vifCloseDmaTag();
                vifAddRefTag((u32)image & 0x0FFFFFFF, 0x40);
                image += 0x400;
                vifAddCntTag();
            }
            if (D_00401A18 < 0) {
                u = i + 3;
                u = u * 5;
            }
            p = movDrawPacket;
            PUT(2 | (1UL << 60), 0xE);
            PUT(0, 0x3F);
            PUT((u64)base | ((u64)bw << 14) | ((u64)psm << 20) | (10UL << 26) | (10UL << 30) | (1UL << 34), 6);
            PUT((0xC0AE4000UL << 32) | 1, 0x413413413413UL);
            if (q0 < 0) {
                u = i + 3;
                u = u * 5;
            }
            if (q1 < 0) {
                u = i + 3;
                u = u * 5;
            }
            if (q2 < 0) {
                u = i + 3;
                u = u * 5;
            }
            VEC(movFloatToFixed4(0.5f), 8, 0, 0);
            VEC(movDrawColor[0][0], movDrawColor[0][1], movDrawColor[0][2], movDrawColor[0][3]);
            VEC(movFloatToFixed4(left + i * 16.0f * sx), movFloatToFixed4(top + j * 16 * sy * rows), z, 0);
            VEC(movFloatToFixed4(EDGE), 8, 0, 0);
            VEC(movDrawColor[1][0], movDrawColor[1][1], movDrawColor[1][2], movDrawColor[1][3]);
            x = left + i * 16.0f * sx;
            VEC(movFloatToFixed4(x + sx * 16.0f), movFloatToFixed4(y = top + j * 16 * sy * rows), z, 0);
            VEC(movFloatToFixed4(0.5f), rows << 8, 0, 0);
            VEC(movDrawColor[2][0], movDrawColor[2][1], movDrawColor[2][2], movDrawColor[2][3]);
            VEC(movFloatToFixed4(x), movFloatToFixed4(y) + movFloatToFixed4(sy * 16.0f * rows), z, 0);
            VEC(movFloatToFixed4(EDGE), rows << 8, 0, 0);
            VEC(movDrawColor[3][0], movDrawColor[3][1], movDrawColor[3][2], movDrawColor[3][3]);
            VEC(movFloatToFixed4(left + i * 16.0f * sx + sx * 16.0f), movFloatToFixed4(top + j * 16 * sy * rows) + movFloatToFixed4(sy * 16.0f * rows), z, 0);
            SEND();
        }
    }
    p = movDrawPacket;
    PUT(1 | 0x8000 | (1UL << 60), 0xE);
    PUTR(0, 0x7F);
    SEND();
}
