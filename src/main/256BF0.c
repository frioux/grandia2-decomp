#include "common.h"

extern char D_003FBDB0[];
extern void func_002A6A80(char *);
extern s32 D_002E7184;
extern s32 D_002E7188;

void njAddMatrix(void) {
    func_002A6A80(D_003FBDB0);
}

void func_00256C00(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0) = (f32) (*(f32 *)((u8 *)(arg0) + 0) + *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 4) = (f32) (*(f32 *)((u8 *)(arg0) + 4) + *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (*(f32 *)((u8 *)(arg0) + 8) + *(f32 *)((u8 *)(arg1) + 8));
}

void func_00256C38(s32 arg0, s32 arg1) {
    D_002E7184 = arg0;
    D_002E7188 = arg1;
}
