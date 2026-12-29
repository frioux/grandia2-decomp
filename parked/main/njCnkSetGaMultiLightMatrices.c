/* score 400: the shape is right, but the loop walks its pointers from the x fields, on the disc from the z fields. */
#include "common.h"

typedef struct  {
    f32 m[4][4];
} M;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
extern s32 njCnkGaMultiLightSwitch[4];
extern Vec njCnkGaMultiLightVector;
extern Vec njCnkGaMultiLightViewVector;
extern Vec D_002E75E4[4];
extern Vec D_002E7614[4];
extern void njCalcVector(M *, Vec *, Vec *);
extern void njCalcPoint(M *, Vec *, Vec *);

void njCnkSetGaMultiLightMatrices(void) {
    s32 i;
    Vec unused;

    i = njCnkGaMultiLightSwitch[0] != 0;
    if (i) {
        njCalcVector(0, &njCnkGaMultiLightVector, &njCnkGaMultiLightViewVector);
    } else {
        njCnkGaMultiLightViewVector.y = njCnkGaMultiLightVector.y;
        njCnkGaMultiLightViewVector.x = njCnkGaMultiLightVector.x;
        njCnkGaMultiLightViewVector.z = njCnkGaMultiLightVector.z;
    }
    for (i = 1; i < 4; i++) {
        if (njCnkGaMultiLightSwitch[i] != 0) {
            njCalcPoint(0, &D_002E75E4[i], &D_002E7614[i]);
        } else {
            D_002E7614[i].z = D_002E75E4[i].z;
            D_002E7614[i].y = D_002E75E4[i].y;
            D_002E7614[i].x = D_002E75E4[i].x;
        }
    }
}
