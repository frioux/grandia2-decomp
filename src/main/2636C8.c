#include "common.h"

extern void njMultiMatrix(void *, s32);
extern void func_002694B8(void *, void *);

void func_002636C8(void *arg0, s32 arg1, void *arg2) {
    u8 sp[64];
    func_002694B8(sp, arg2);
    njMultiMatrix(sp, arg1);
    func_002694B8(arg0, sp);
}

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} P;
extern M *njCurrentMatrix;
extern void func_00269498(s32, P *);

void func_00263718(M *m, P *in, s32 a) {
    P p;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    p.x = in->x * m->m[0][0] + in->y * m->m[1][0] + in->z * m->m[2][0] + m->m[3][0];
    p.y = in->x * m->m[0][1] + in->y * m->m[1][1] + in->z * m->m[2][1] + m->m[3][1];
    p.z = in->x * m->m[0][2] + in->y * m->m[1][2] + in->z * m->m[2][2] + m->m[3][2];
    func_00269498(a, &p);
}

typedef struct {
    u8 pad[8];
    u16 mask;
    u16 count;
} S;

s32 func_002637E0(S *s, s32 want) {
    s32 i;
    s32 n;
    u32 mask;
    s32 bit;

    if (s == 0) {
        return -1;
    }
    n = s->count & 0xF;
    mask = s->mask;
    for (i = 0; i < n; i++) {
        bit = 0;
        if (mask & 1) {
            bit = 1;
        } else if (mask & 0x2002) {
            bit = (mask & 2) ? 2 : 0x2000;
        } else if (mask & 4) {
            bit = 4;
        } else if (mask & 0x48) {
            bit = (mask & 8) ? 8 : 0x40;
        } else if (mask & 0x10) {
            bit = 0x10;
        } else if (mask & 0x20) {
            bit = 0x20;
        } else if (mask & 0x80) {
            bit = 0x80;
        } else if (mask & 0x100) {
            bit = 0x100;
        } else if (mask & 0x200) {
            bit = 0x200;
        } else if (mask & 0x400) {
            bit = 0x400;
        } else if (mask & 0x1800) {
            bit = (mask & 0x800) ? 0x800 : 0x1000;
        }
        if (bit != 0) {
            if (want == bit) {
                return i;
            }
            mask &= ~bit;
        }
    }
    return -1;
}
