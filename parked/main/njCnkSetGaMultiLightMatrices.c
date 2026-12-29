/* score 320: the disc indexes every array in the loop with i + 1 and starts from the plain symbols; here that merges i + 1 with the increment, so these are other elements. */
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
    if (njCnkGaMultiLightSwitch[0] != 0) {
        njCalcVector(0, &njCnkGaMultiLightVector, &njCnkGaMultiLightViewVector);
    } else {
        njCnkGaMultiLightViewVector.y = njCnkGaMultiLightVector.y;
        njCnkGaMultiLightViewVector.x = njCnkGaMultiLightVector.x;
        njCnkGaMultiLightViewVector.z = njCnkGaMultiLightVector.z;
    }
    for (i = 0; i < 3; i++) {
        if (njCnkGaMultiLightSwitch[i + 0x2] != 0) {
            njCalcPoint(0, &D_002E75E4[i + 0x1], &D_002E7614[i + 0x2]);
        } else {
            D_002E7614[i + 0x2].x = D_002E75E4[i + 0x2].x;
            D_002E7614[i + 0x2].y = D_002E75E4[i + 0x2].y;
            D_002E7614[i + 0x2].z = D_002E75E4[i + 0x2].z;
        }
    }
}
