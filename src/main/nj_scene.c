/* Ninja's cameras and scene set-up. */
#include "common.h"

typedef struct {
    f32 m[4][4];
} M;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    Vec pos;
    Vec dir;
    s32 a;
    s32 b;
    u8 rest[0x20];
} C;

typedef struct {
    u8 d[0x40];
} __attribute__((packed)) Raw;

extern s32 (*njVSyncCallback)();
extern char D_003FBDB0[];
extern void scePrintf(char *);
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;
extern char D_003FBDC0[];
extern char D_003FBDD0[];
extern M *njCurrentMatrix;
extern char D_003FBDE0[];
extern char D_003FBDF0[];
extern char D_003FBE00[];
extern s32 njVectorNormalize;
extern f32 sqrtf(f32);
extern char D_003FBE18[];
extern char D_003FBE28[];
extern Raw njCameraMotionLast;
extern void njCnkStartMotion(s32);
extern s32 thMotionGetValue(s32, void *, s32);

void func_00256BB8(void) {
}

s32 njVSyncHandler(void) {
    if (njVSyncCallback != 0) {
        njVSyncCallback();
    }
    return 0;
}

void njAddMatrix(void) {
    scePrintf(D_003FBDB0);
}

void njAddVector(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0) = (f32) (*(f32 *)((u8 *)(arg0) + 0) + *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 4) = (f32) (*(f32 *)((u8 *)(arg0) + 4) + *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (*(f32 *)((u8 *)(arg0) + 8) + *(f32 *)((u8 *)(arg1) + 8));
}

void njAdjustDisplay(s32 arg0, s32 arg1) {
    njDisplayOffsetX = arg0;
    njDisplayOffsetY = arg1;
}

void njAlphaMode(void) {
    scePrintf(D_003FBDC0);
}

void njBezierSpline(void) {
    scePrintf(D_003FBDD0);
}

void njCalcPoint(M *m, Vec *in, Vec *out) {
    Vec v;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    v.x = m->m[0][0] * in->x + m->m[1][0] * in->y + m->m[2][0] * in->z + m->m[3][0];
    v.y = m->m[0][1] * in->x + m->m[1][1] * in->y + m->m[2][1] * in->z + m->m[3][1];
    v.z = m->m[0][2] * in->x + m->m[1][2] * in->y + m->m[2][2] * in->z + m->m[3][2];
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}

void njCalcPoints(void) {
    scePrintf(D_003FBDE0);
}

void njCalcScreen(void) {
    scePrintf(D_003FBDF0);
}

s32 njCalcTexture(void) {
    return 0x500000;
}

void njCalcTextureSize(void) {
    scePrintf(D_003FBE00);
}

static inline f32 root(f32 x) {
    f32 r;

    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

void njCalcVector(M *m, Vec *in, Vec *out) {
    volatile Vec v;
    f32 x, y, z;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    x = in->x * m->m[0][0] + in->y * m->m[1][0] + in->z * m->m[2][0];
    v.x = x;
    y = in->x * m->m[0][1] + in->y * m->m[1][1] + in->z * m->m[2][1];
    v.y = y;
    z = in->x * m->m[0][2] + in->y * m->m[1][2] + in->z * m->m[2][2];
    out->x = x;
    out->y = y;
    v.z = z;
    out->z = z;
    if (njVectorNormalize != 0) {
        f32 length = sqrtf(out->x * out->x + out->y * out->y + out->z * out->z);

        if (length > 0.0f) {
            f32 scale = 1.0f / length;

            out->x *= scale;
            out->y *= scale;
            out->z *= scale;
        }
    }
}

void njCalcVectors(void) {
    scePrintf(D_003FBE18);
}

void njCameraAction(void) {
    scePrintf(D_003FBE28);
}

void njCameraMotion(C *c, s32 m) {
    Vec v;
    s32 n;

    njCnkStartMotion(m);
    if (thMotionGetValue(1, &v, 0) != 0) {
        c->pos.x = v.x;
        c->pos.y = v.y;
        c->pos.z = v.z;
    }
    if (thMotionGetValue(8, &v, 0) != 0) {
        c->dir.x = v.x;
        c->dir.y = v.y;
        c->dir.z = v.z;
    } else if (thMotionGetValue(0x40, &v, 0) != 0) {
        c->dir.x = v.x - c->pos.x;
        c->dir.y = v.y - c->pos.y;
        c->dir.z = v.z - c->pos.z;
    }
    if (thMotionGetValue(0x80, &n, 0) != 0) {
        c->a = n;
    }
    if (thMotionGetValue(0x100, &n, 0) != 0) {
        c->b = n;
    }
    njCameraMotionLast = *(Raw *)c;
}
