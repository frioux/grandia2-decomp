#include "common.h"

extern char D_003FCD80[];
extern void func_002A6A80(char *);
extern char D_003FCD90[];
extern char D_003FCDA8[];

void njRenderStart(void) {
    func_002A6A80(D_003FCD80);
}

void njRenderTextureNum(void) {
    func_002A6A80(D_003FCD90);
}

void func_0025B770(void) {
}

void njResMatrix(void) {
    func_002A6A80(D_003FCDA8);
}

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    u8 pad0[0xC];
    Vec pos;
    s32 angle;
    u8 pad1C[0xC];
    Vec a;
    Vec b;
} O;
typedef struct {
    f32 m[4][4];
} M;
extern M D_002E6B60;
extern void func_0025D860(M *);
extern void func_0025B878(M *, Vec *, s32);
extern void func_00256D60(M *, Vec *, Vec *);
extern void func_0025D920(Vec *);

void func_0025B788(O *o, s32 delta) {
    Vec v0, v1, v2;

    o->angle += delta;
    func_0025D860(&D_002E6B60);
    v0.x = o->pos.x;
    v0.y = o->pos.y;
    v0.z = o->pos.z;
    func_0025B878(&D_002E6B60, &v0, delta);
    v1.x = o->a.x;
    v1.y = o->a.y;
    v1.z = o->a.z;
    func_00256D60(&D_002E6B60, &v1, &o->a);
    func_0025D920(&o->a);
    v2.x = o->b.x;
    v2.y = o->b.y;
    v2.z = o->b.z;
    func_00256D60(&D_002E6B60, &v2, &o->b);
    func_0025D920(&o->b);
}
