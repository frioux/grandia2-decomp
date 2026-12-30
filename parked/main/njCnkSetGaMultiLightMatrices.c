/* parked score 190 (2026-12-29): levers gave 355 (empty_loop do-while), permute
 * 355->200->190. Shape is now right: 320 bytes, all 8 s-regs saved, and the y
 * access goes through the same s4+s7 addu as the disc. Remaining differences
 * are register/offset assignment: the disc's two copy pointers are z-biased
 * (s0/s1 = base+20, loads/stores at -8/-4/0), while gcc biases the source copy
 * pointer to x (base+12, z at +8); the countdown and call pointer copies sit
 * in s2/s3 vs the disc's s3/s2. Field orders x,y,z and y,z,x single collapse
 * to a compact 288-byte loop; z,z,y,x (dup store, above) keeps the 320-byte
 * shape. permute 374k iters from 200 found only the do-while(0) nudge (190). */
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
  do { D_002E7614[i].z = D_002E75E4[i].z; D_002E7614[i].z = D_002E75E4[i].z; D_002E7614[i].y = D_002E75E4[i].y; D_002E7614[i].x = D_002E75E4[i].x; } while (0);
        }
    }
}
