#include "common.h"
#include "slots.h"

extern void func_0017DB58(void);
extern void func_0017DCE0(f32, f32, f32);
extern s32 D_001830A0;
extern s32 D_001830B0;

void func_0017DD60(void) {
    func_0017DB58();
}

void func_0017DD68(void) {
    njScaleV();
}

void func_0017DD90(f32 fparg0, f32 fparg1, f32 fparg2) {
    scePrintf(&D_001830A0);
    func_0017DCE0(fparg0, fparg1, fparg2);
}

void func_0017DDE8(void) {
    scePrintf(&D_001830B0);
}
