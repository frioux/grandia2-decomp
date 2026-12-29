#include "common.h"

extern u8 gSndManager[];
extern f32 D_00237228;
extern f32 D_0023722C;
extern s32 D_00246748;

u8 *SndGetManager(void) {
    return gSndManager;
}

void func_0019C270(f32 value) {
    D_00237228 = value;
}

f32 func_0019C280(void) {
    return D_00237228;
}

void func_0019C290(f32 value) {
    D_0023722C = value;
}

f32 func_0019C2A0(void) {
    return D_0023722C;
}

void func_0019C2B0(s32 arg0, s32 arg1) {
    D_00246748 = arg1;
}
