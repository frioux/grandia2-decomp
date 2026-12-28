#include "common.h"
#include "slots.h"

extern void MtxRotateXYZ(void);
extern void MtxTransScale(f32, f32, f32);
extern s32 D_001830A0;
extern s32 D_001830B0;

void func_0017DD60(void) {
    MtxRotateXYZ();
}

void MtxScaleV(void) {
    njScaleV();
}

void MtxScale(f32 fparg0, f32 fparg1, f32 fparg2) {
    scePrintf(&D_001830A0);
    MtxTransScale(fparg0, fparg1, fparg2);
}

void MtxPushMatrix(void) {
    scePrintf(&D_001830B0);
}
