#include "common.h"

extern char D_003FBE18[];
extern void func_002A6A80(char *);
extern char D_003FBE28[];

void njCalcVectors(void) {
    func_002A6A80(D_003FBE18);
}

void njCameraAction(void) {
    func_002A6A80(D_003FBE28);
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
extern Raw D_002E6C58;
extern void func_0025CAF8(s32);
extern s32 func_00268EE8(s32, void *, s32);

void func_00256EC0(C *c, s32 m) {
    Vec v;
    s32 n;

    func_0025CAF8(m);
    if (func_00268EE8(1, &v, 0) != 0) {
        c->pos.x = v.x;
        c->pos.y = v.y;
        c->pos.z = v.z;
    }
    if (func_00268EE8(8, &v, 0) != 0) {
        c->dir.x = v.x;
        c->dir.y = v.y;
        c->dir.z = v.z;
    } else if (func_00268EE8(0x40, &v, 0) != 0) {
        c->dir.x = v.x - c->pos.x;
        c->dir.y = v.y - c->pos.y;
        c->dir.z = v.z - c->pos.z;
    }
    if (func_00268EE8(0x80, &n, 0) != 0) {
        c->a = n;
    }
    if (func_00268EE8(0x100, &n, 0) != 0) {
        c->b = n;
    }
    D_002E6C58 = *(Raw *)c;
}
