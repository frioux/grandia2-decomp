#include "common.h"

extern u8 D_00237238[];
extern f32 D_00237228;
extern f32 D_0023722C;

u8 *func_0019C260(void) {
    return D_00237238;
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
