#include "common.h"
#include "slots.h"

extern void MtxRotateXYZ(void);
extern void MtxTransScale(f32, f32, f32);
extern s32 D_0016C1E8;
extern s32 D_0016C1F8;

void func_0015F6B8(void) {
    MtxRotateXYZ();
}

void MtxScaleV(void) {
    njScaleV();
}

void MtxScale(f32 fparg0, f32 fparg1, f32 fparg2) {
    scePrintf(&D_0016C1E8);
    MtxTransScale(fparg0, fparg1, fparg2);
}

void MtxPushMatrix(void) {
    scePrintf(&D_0016C1F8);
}
