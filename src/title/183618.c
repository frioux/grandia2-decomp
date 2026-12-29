#include "common.h"

extern s32 titleSndManager;
extern f32 D_0018C9A0;
extern f32 D_0018C9A4;
extern u8 D_0017FBC0[];
extern f32 D_0017FBB0;
extern f32 D_0017FBB4;
extern s32 D_0018F078;

s32 *SoundGetManager(void) {
    return &titleSndManager;
}

void func_00183628(f32 value) {
    D_0018C9A0 = value;
}

f32 func_00183638(void) {
    return D_0018C9A0;
}

void func_00183648(f32 value) {
    D_0018C9A4 = value;
}

f32 func_00183658(void) {
    return D_0018C9A4;
}

void func_00183668(s32 a, s32 b) {
    D_0018F078 = b;
}
