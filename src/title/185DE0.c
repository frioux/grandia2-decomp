#include "common.h"
#include "slots.h"

extern void MtxTransScale(f32, f32, f32);
extern s32 D_0018EE98;
extern s32 D_0018EEA8;

void MtxScaleV(void) {
    njScaleV();
}

void MtxScale(f32 fparg0, f32 fparg1, f32 fparg2) {
    scePrintf(&D_0018EE98);
    MtxTransScale(fparg0, fparg1, fparg2);
}

void MtxPushMatrix(void) {
    scePrintf(&D_0018EEA8);
}
