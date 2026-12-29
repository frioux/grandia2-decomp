#include "common.h"

extern char D_003FCD80[];
extern void scePrintf(char *);
extern char D_003FCD90[];
extern char D_003FCDA8[];

void njRenderStart(void) {
    scePrintf(D_003FCD80);
}

void njRenderTextureNum(void) {
    scePrintf(D_003FCD90);
}

void func_0025B770(void) {
}

void njResMatrix(void) {
    scePrintf(D_003FCDA8);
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
extern M njCameraMatrix;
extern void njUnitMatrix(M *);
extern void njRotate(M *, Vec *, s32);
extern void njCalcVector(M *, Vec *, Vec *);
extern void njUnitVector(Vec *);

void njRollCameraInterest(O *o, s32 delta) {
    Vec v0, v1, v2;

    o->angle += delta;
    njUnitMatrix(&njCameraMatrix);
    v0.x = o->pos.x;
    v0.y = o->pos.y;
    v0.z = o->pos.z;
    njRotate(&njCameraMatrix, &v0, delta);
    v1.x = o->a.x;
    v1.y = o->a.y;
    v1.z = o->a.z;
    njCalcVector(&njCameraMatrix, &v1, &o->a);
    njUnitVector(&o->a);
    v2.x = o->b.x;
    v2.y = o->b.y;
    v2.z = o->b.z;
    njCalcVector(&njCameraMatrix, &v2, &o->b);
    njUnitVector(&o->b);
}
