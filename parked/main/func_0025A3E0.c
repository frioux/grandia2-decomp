/* 250: matrix product; the destination is in v1 on the disc and v0 here. */
#include "ninja.h"

typedef struct {
    f32 m[16];
} Matrix;

void func_0025A3E0(f32 *m, f32 *b) {
    Matrix a;
    f32 *d;

    if (m != 0) {
        a = *(Matrix *)m;
        d = m;
    } else {
        d = D_002E6BA0;
        a = *(Matrix *)d;
    }
    d[0] = b[0] * a.m[0] + b[1] * a.m[4] + b[2] * a.m[8] + b[3] * a.m[12];
    d[1] = b[0] * a.m[1] + b[1] * a.m[5] + b[2] * a.m[9] + b[3] * a.m[13];
    d[2] = b[0] * a.m[2] + b[1] * a.m[6] + b[2] * a.m[10] + b[3] * a.m[14];
    d[3] = b[0] * a.m[3] + b[1] * a.m[7] + b[2] * a.m[11] + b[3] * a.m[15];
    d[4] = b[4] * a.m[0] + b[5] * a.m[4] + b[6] * a.m[8] + b[7] * a.m[12];
    d[5] = b[4] * a.m[1] + b[5] * a.m[5] + b[6] * a.m[9] + b[7] * a.m[13];
    d[6] = b[4] * a.m[2] + b[5] * a.m[6] + b[6] * a.m[10] + b[7] * a.m[14];
    d[7] = b[4] * a.m[3] + b[5] * a.m[7] + b[6] * a.m[11] + b[7] * a.m[15];
    d[8] = b[8] * a.m[0] + b[9] * a.m[4] + b[10] * a.m[8] + b[11] * a.m[12];
    d[9] = b[8] * a.m[1] + b[9] * a.m[5] + b[10] * a.m[9] + b[11] * a.m[13];
    d[10] = b[8] * a.m[2] + b[9] * a.m[6] + b[10] * a.m[10] + b[11] * a.m[14];
    d[11] = b[8] * a.m[3] + b[9] * a.m[7] + b[10] * a.m[11] + b[11] * a.m[15];
    d[12] = b[12] * a.m[0] + b[13] * a.m[4] + b[14] * a.m[8] + b[15] * a.m[12];
    d[13] = b[12] * a.m[1] + b[13] * a.m[5] + b[14] * a.m[9] + b[15] * a.m[13];
    d[14] = b[12] * a.m[2] + b[13] * a.m[6] + b[14] * a.m[10] + b[15] * a.m[14];
    d[15] = b[12] * a.m[3] + b[13] * a.m[7] + b[14] * a.m[11] + b[15] * a.m[15];
}
