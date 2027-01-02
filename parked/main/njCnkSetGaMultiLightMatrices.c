/* parked score 155: 320 bytes, all 8 s-regs, y through the same s4+s7 addu as
 * the disc, and now the destination copy pointer is z-biased as on the disc
 * (do-while plus an empty `if` on the destination z, which leaves a second
 * address giv for z; doubled stores or self-assignments of it do the same).
 * Open: the source copy pointer is still x-biased (loads at 0/8 instead of
 * -8/0), and with it the offset/call-pointer registers s2/s4 are exchanged.
 * Without a second z reference the loop collapses to 288 bytes (x,y,z) or
 * keeps 320 with both pointers x-biased (z,y,x: 400). Ruled out for the source
 * side (some 30k variants): field orders, extra/dup/self statements, temps,
 * array/pointer/cast address forms (all normalise to the same code), inline
 * copy helpers, struct copy, loop forms and counter types, identical if arms,
 * integer-mode reads; one 9 min permute (-j 2) from 155 found nothing. */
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
            do {
                D_002E7614[i].x = D_002E75E4[i].x;
                if (D_002E7614[i].z != 0.0f) {
                }
                D_002E7614[i].y = D_002E75E4[i].y;
                D_002E7614[i].z = D_002E75E4[i].z;
            } while (0);
        }
    }
}
