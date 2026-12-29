#include "common.h"

typedef struct {
    f32 m[4][4];
} M;
typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    s32 flags;
    s32 unk4[3];
    Vec local;
    Vec world;
    s32 unk28[2];
} E;
extern s32 D_002E7260;
extern f32 njCnkSimpleMultiLightVecX, njCnkSimpleMultiLightVecY, njCnkSimpleMultiLightVecZ;
extern f32 njCnkSimpleMultiLightViewVecX, njCnkSimpleMultiLightViewVecY, njCnkSimpleMultiLightViewVecZ;
extern E njCnkSimpleMultiLights[];
extern void njCalcVector(M *, Vec *, Vec *);
extern void njCalcPoint(M *, Vec *, Vec *);

void njCnkSetSimpleMultiLightMatrices(void) {
    Vec v;
    Vec w;
    E *e;
    s32 i;

    if (D_002E7260 != 0) {
        v.x = njCnkSimpleMultiLightVecX;
        v.y = njCnkSimpleMultiLightVecY;
        v.z = njCnkSimpleMultiLightVecZ;
        njCalcVector(0, &v, &v);
        njCnkSimpleMultiLightViewVecX = v.x;
        njCnkSimpleMultiLightViewVecY = v.y;
        njCnkSimpleMultiLightViewVecZ = v.z;
    } else {
        njCnkSimpleMultiLightViewVecX = njCnkSimpleMultiLightVecX;
        njCnkSimpleMultiLightViewVecY = njCnkSimpleMultiLightVecY;
        njCnkSimpleMultiLightViewVecZ = njCnkSimpleMultiLightVecZ;
    }
    for (i = 2; i < 7; i++) {
        e = &njCnkSimpleMultiLights[i];
        if (e->flags != 0) {
            w.x = e->local.x;
            w.y = e->local.y;
            w.z = e->local.z;
            njCalcPoint(0, &w, &w);
            e->world.x = w.x;
            e->world.y = w.y;
            e->world.z = w.z;
        } else {
            e->world.x = e->local.x;
            e->world.y = e->local.y;
            e->world.z = e->local.z;
        }
    }
}
