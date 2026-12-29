#include "common.h"
#include "slots.h"

extern void FieldMatrixRotate(void);
extern void MtxTransScale(f32, f32, f32);
extern s32 D_002450E0;
extern s32 D_002450F0;

void func_002146B0(void) {
    FieldMatrixRotate();
}

void FieldNodeScale(void) {
    njScaleV();
}

void MtxScale(f32 fparg0, f32 fparg1, f32 fparg2) {
    scePrintf(&D_002450E0);
    MtxTransScale(fparg0, fparg1, fparg2);
}

void MtxPushMatrix(void) {
    scePrintf(&D_002450F0);
}
