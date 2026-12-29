#include "common.h"

extern char D_003FBE18[];
extern void scePrintf(char *);
extern char D_003FBE28[];

void njCalcVectors(void) {
    scePrintf(D_003FBE18);
}

void njCameraAction(void) {
    scePrintf(D_003FBE28);
}

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    Vec pos;
    Vec dir;
    s32 a, b;
    u8 rest[0x20];
} C;
typedef struct {
    u8 d[0x40];
} __attribute__((packed)) Raw;
extern Raw njCameraMotionLast;
extern void njCnkStartMotion(s32);
extern s32 thMotionGetValue(s32, void *, s32);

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
