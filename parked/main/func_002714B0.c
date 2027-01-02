/* score 375: every register is the disc's; only the end of the spot light is scheduled another way.
 * From cc1's dumps (-da): global alloc ranks by log2(refs)*refs/length, and
 * sched1 doubles the length of pointers set from constant addresses, so r5
 * needs 42 references against r0's 17 (36 without help). An `r5 += 4` undone by
 * `r5 -= 4` with a use of r5 nearby adds two and leaves the code alone. The
 * read of fr5 below is a natural one (post-increment load, then the stores
 * pre-decrement); the two bare pairs, before the switch and after the last
 * store, are stand-ins for whatever the source did. The two empty
 * do-while statements in the tail are also found by search, not source.
 * Tail: sched2 ranks the reload of fr1 below the load fr7 = F(r5), and the
 * load of fr6 above fr4 = F(r5); the disc has both the other way, as if the
 * chain from `r5 -= 4` were shorter or a dependence were missing. */
#include "common.h"

/* The registers this routine keeps between calls. */
typedef struct {
    s32 r[7];
    u32 r7;
    f32 fr[16];
} Registers;
typedef struct {
    f32 x, y, z, w;
} Vec4;

extern f32 D_002E82A0;
extern f32 D_002E8320[];
extern void thVec4DotToW(Vec4 *, Vec4 *);
extern void thVec4DotToWCopy(Vec4 *, Vec4 *);
extern void thVec4LengthSqToW(Vec4 *);
extern void thVec4LengthSqToWCopy(Vec4 *);
extern double sqrt(double);

/* out = x * a + y * b + z * c + w * d */
#define DOT(F, X, Y, Z, W, A, B, C, D, out) \
    { \
        Vec4 p; \
        Vec4 q; \
        p.x = X; \
        p.y = Y; \
        p.z = Z; \
        p.w = W; \
        q.x = A; \
        q.y = B; \
        q.z = C; \
        q.w = D; \
        F(&p, &q); \
        out = q.w; \
    }
#define LENGTH(F, X, Y, Z, W, out) \
    { \
        Vec4 p; \
        p.x = X; \
        p.y = Y; \
        p.z = Z; \
        p.w = W; \
        F(&p); \
        out = p.w; \
    }

#define F(address) (*(f32 *)(address))
#define LOAD(fr, r) \
    fr = F(r); \
    r += 4
/* Shift the lowest bit out, and back in at the top if it is set. */
#define ROTATE(r) \
    if (r & 1) { \
        r = (r >> 1) | 0x80000000; \
    } else { \
        r >>= 1; \
    }
#define INVERSE_ROOT(fr) fr = 1.0 / sqrt(fr)

/* Light one vertex: `regs` has its place and normal, the tables the lights. */
void func_002714B0(Registers *regs) {
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7;
    f32 fr8, fr9, fr10, fr11;
    s32 r0, r1, r2, r3, r4, r5, r6;
    u32 r7;
    f32 fr12, fr13, fr14, fr15;
    s32 dir;
    s32 t;
    s32 spot;

    fr1 = 0.0f;
    fr12 = regs->fr[12];
    fr13 = regs->fr[13];
    fr14 = regs->fr[14];
    fr0 = regs->fr[0];
    fr4 = regs->fr[4];
    fr5 = regs->fr[5];
    fr6 = regs->fr[6];
    fr7 = regs->fr[7];
    fr8 = regs->fr[8];
    fr9 = regs->fr[9];
    fr10 = regs->fr[10];
    fr11 = regs->fr[11];
    r0 = regs->r[0];
    r7 = regs->r7;
    r3 = (s32)D_002E8320;
    r1 = (s32)D_002E8320 - 0x8C;
    dir = (s32)D_002E8320 - 0x7C;
    r6 = (s32)D_002E8320 + 0x40;
    r5 = r6 - 0x10;
    r4 = *(s32 *)((s32)D_002E8320 - 0x80);
    r2 = r4;
    r4 >>= 16;
    D_002E8320[11] = fr1;
    D_002E8320[10] = fr1;
    D_002E8320[9] = fr1;
    D_002E8320[8] = fr1;
    fr1 = F(r1);
    fr2 = D_002E8320[-0x22];
    fr3 = D_002E8320[-0x21];
    if (!(r2 & 1)) {
        goto noSun;
    }
    fr7 = F((s32)D_002E8320 - 0x80);
    r2 = (r2 >> 1) | 0x80000000;
    fr11 = D_002E8320[8];
    fr4 = fr1;
    fr5 = fr2;
    fr6 = fr3;
    r0 = r1;
    DOT(thVec4DotToW, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11, fr11);
    if (fr11 < fr7) {
        goto sun;
    }
    r0 = (s32)D_002E8320 - 0x90;
    r1 = (s32)D_002E8320 - 0x70;
    if (!(*(s32 *)(r3 - 0x90) & 0x80000000)) {
        goto dark;
    }
    fr4 = F(r1 + 0x180);
    r4 >>= 1;
    fr5 = F(r1 + 0x184);
    fr0 = fr11;
    fr6 = F(r1 + 0x188);
    fr1 += fr0 * fr4;
    fr2 += fr0 * fr5;
    fr3 += fr0 * fr6;
    goto next;
noSun:
    r2 >>= 1;
    ROTATE(r4);
    r1 += 0x1C;
    goto next;
dark:
    r4 >>= 1;
    goto next;
sun:
    t = r4 & 1;
    if (t) {
        r4 = (r4 >> 1) | 0x80000000;
    } else {
        r4 >>= 1;
    }
    fr0 = -fr11;
    fr4 = F(dir);
    fr5 = F(dir + 4);
    fr6 = F(dir + 8);
    r1 = dir + 12;
    fr1 += fr0 * fr4;
    fr2 += fr0 * fr5;
    fr3 += fr0 * fr6;
    if (t == 0) {
        goto light;
    }
    fr7 = 1.0f / fr0;
    LENGTH(thVec4LengthSqToWCopy, fr12, fr13, fr14, 0.0f, fr15);
    LOAD(fr4, r0);
    LOAD(fr5, r0);
    LOAD(fr6, r0);
    INVERSE_ROOT(fr15);
    fr4 *= fr7;
    fr5 *= fr7;
    fr6 *= fr7;
    fr4 += fr8 + fr8;
    fr5 += fr9 + fr9;
    fr6 += fr10 + fr10;
    LENGTH(thVec4LengthSqToW, fr4, fr5, fr6, 0.0f, fr7);
    goto shine;
next:
    r3 += 8;
light:
    t = r2 & 1;
    if (t) {
        r3 = r5 + 0xC;
        r4 = r6;
        r2 = (s32)D_002E82A0;
        t = r2 >> 30;
        t &= 1;
        r2 = (r2 << 2) | t;
        if (t == 0) {
            goto done;
        }
        goto spots;
    }
    r2 >>= 1;
    t = r2 & 1;
    if (t == 0) {
        r2 >>= 1;
        ROTATE(r4);
        r1 += 0x20;
        goto next;
    }
    r2 = (r2 >> 1) | 0x80000000;
    LOAD(fr4, r1);
    LOAD(fr5, r1);
    LOAD(fr6, r1);
    fr4 -= fr12;
    fr5 -= fr13;
    fr6 -= fr14;
    fr11 = 0.0f;
    fr7 = fr11;
    fr0 = fr7;
    DOT(thVec4DotToW, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11, fr11);
    LOAD(fr15, r1);
    LENGTH(thVec4LengthSqToW, fr4, fr5, fr6, fr7, fr7);
    fr6 = F(r6 - 4);
    fr5 = F(r6 - 8);
    fr4 = F(r6 - 12);
    {
        s32 lit = 0;

        if (fr0 < fr11) {
            lit = 2;
        }
        if (fr7 < fr15) {
            lit |= 1;
        }
        r0 = lit;
    }
    if (r0 != 3) {
        r4 >>= 1;
        r1 += 0x10;
        goto next;
    }
    LOAD(fr15, r1);
    fr4 = fr7;
    INVERSE_ROOT(fr4);
    fr11 *= fr4;
    t = fr15 < fr7;
    fr7 = fr4;
    fr0 = fr11;
    if (t) {
        fr4 = fr7 * fr7;
        fr11 *= fr15 * fr4;
    }
    LOAD(fr4, r1);
    fr15 = fr0;
    t = r4 & 1;
    LOAD(fr5, r1);
    fr0 = fr11;
    LOAD(fr6, r1);
    if (t) {
        r4 = (r4 >> 1) | 0x80000000;
    } else {
        r4 >>= 1;
    }
    fr1 += fr11 * fr4;
    fr2 += fr11 * fr5;
    fr3 += fr11 * fr6;
    if (t == 0) {
        goto next;
    }
    r6 -= 0xC;
    fr7 /= fr15;
    LENGTH(thVec4LengthSqToWCopy, fr12, fr13, fr14, 0.0f, fr15);
    fr7 = -fr7;
    LOAD(fr4, r6);
    LOAD(fr5, r6);
    LOAD(fr6, r6);
    INVERSE_ROOT(fr15);
    fr4 *= fr7;
    fr5 *= fr7;
    fr6 *= fr7;
    fr4 += fr8 + fr8;
    fr5 += fr9 + fr9;
    fr6 += fr10 + fr10;
    LENGTH(thVec4LengthSqToW, fr4, fr5, fr6, 0.0f, fr7);
shine:
    INVERSE_ROOT(fr7);
    fr0 = fr15 * fr7;
    fr15 = 0.0f;
    fr7 = fr15;
    DOT(thVec4DotToWCopy, fr4, fr5, fr6, fr7, fr12, fr13, fr14, fr15, fr15);
    fr15 = -fr15;
    if (fr15 <= fr7) {
        goto next;
    }
    fr0 *= fr15;
    r7 <<= 1;
    LOAD(fr7, r3);
    switch (r7) {
    case 0:
        fr0 *= fr0;
    case 2:
        fr0 *= fr0;
    case 4:
        fr0 *= fr0;
    case 6:
        r7 >>= 1;
    case 8:
        fr0 *= fr0;
    default:
        fr0 *= fr0;
    }
    r5 += 4; r5 -= 4;
    fr4 = F(r1 - 0x30);
    fr5 = F(r1 - 0x20);
    fr6 = F(r1 - 0x10);
    fr0 *= fr7;
    LOAD(fr7, r5);
    LOAD(fr15, r5);
    LOAD(fr11, r5);
    fr7 += fr0 * fr4;
    LOAD(fr4, r5);
    fr15 += fr0 * fr5;
    fr11 += fr0 * fr6;
    LOAD(fr5, r5);
    r5 -= 4;
    fr5 += fr0 * fr4;
    F(r5) = fr5;
    r5 -= 4;
    F(r5) = fr11;
    r5 -= 4;
    F(r5) = fr15;
    r5 -= 4;
    F(r5) = fr7;
    r5 += 4; r5 -= 4;
    goto light;
spots:
    t = (u32)r2 >> 31;
    r2 = (r2 << 1) | t;
    r1 = r4;
    if (t) {
        fr4 = F(r4 + 0x20) - fr12;
        fr5 = F(r4 + 0x24) - fr13;
        fr6 = F(r4 + 0x28) - fr14;
        r6 -= 4;
        F(r6) = fr10;
        r6 -= 4;
        F(r6) = fr9;
        r6 -= 4;
        F(r6) = fr8;
        fr11 = 0.0f;
        fr8 = F(r4 + 0x2C);
        fr9 = F(r4 + 0x30);
        fr10 = F(r4 + 0x34);
        fr7 = fr11;
        fr0 = fr7;
        r1 = 0;
        DOT(thVec4DotToW, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr0, fr15);
        LOAD(fr8, r6);
        LOAD(fr9, r6);
        LOAD(fr10, r6);
        DOT(thVec4DotToW, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr15, fr11);
        fr15 = -fr15;
        LENGTH(thVec4LengthSqToW, fr4, fr5, fr6, fr7, fr7);
        fr6 = fr0;
        fr0 = fr7;
        fr4 = F(r4 + 0x38);
        fr5 = F(r4 + 0x3C);
        INVERSE_ROOT(fr7);
        if (fr6 < fr11) {
            r1 = 2;
        }
        r1 |= fr0 < fr5;
        fr15 *= fr7;
        fr11 *= fr7;
        t = fr4 < fr15;
        r0 = (r1 << 1) | t;
        if (r0 != 7) {
            r1 = r4 + 0x60;
            spot = r1;
        } else {
            fr7 = F(r4 + 0x40);
            r1 = r4 + 0x44;
            if (!(fr0 < fr7)) {
                fr0 -= fr5;
                fr7 = F(r1 - 0x2C);
                fr11 *= fr0 * fr7;
            }
            fr7 = F(r4 + 0x44);
            r1 = r4 + 0x48;
            if (!(fr7 < fr15)) {
                fr15 -= fr4;
                fr7 = F(r1 - 0x2C);
                fr11 *= fr15 * fr7;
            }
            fr4 = F(r4 + 0x48);
            fr7 = F(r5);
            spot = r4 + 0x60;
            do { } while (0);
            r5 += 0xC;
            do { } while (0);
            fr1 += fr11 * fr4;
            fr5 = F(r4 + 0x4C);
            fr4 = F(r5);
            r1 = r4 + 0x5C;
            fr6 = F(r4 + 0x50);
            fr2 += fr11 * fr5;
            fr0 = fr11 * fr7;
            r5 -= 4;
            fr3 += fr11 * fr6;
            fr11 = F(r5);
            r5 -= 8;
            fr5 = fr4;
            fr7 = F(r5);
        }
    } else {
        spot = r4 + 0x60;
    }
    t = (u32)r2 >> 31;
    r2 = (r2 << 1) | t;
    r4 = spot;
    if (t == 0) {
        goto spots;
    }
done:
    fr15 = F(r3);
    regs->fr[15] = fr15;
    regs->r[0] = r0;
    regs->r[1] = r1;
    regs->r[2] = r2;
    regs->r[3] = r3;
    regs->r[4] = r4;
    regs->r[5] = r5;
    regs->r[6] = r6;
    regs->r7 = r7;
    regs->fr[0] = fr0;
    regs->fr[1] = fr1;
    regs->fr[2] = fr2;
    regs->fr[3] = fr3;
    regs->fr[4] = fr4;
    regs->fr[5] = fr5;
    regs->fr[6] = fr6;
    regs->fr[7] = fr7;
    regs->fr[8] = fr8;
    regs->fr[9] = fr9;
    regs->fr[10] = fr10;
    regs->fr[11] = fr11;
    regs->fr[12] = fr12;
    regs->fr[13] = fr13;
    regs->fr[14] = fr14;
    regs->fr[15] = fr15;
}
