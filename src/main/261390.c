#include "common.h"

extern u32 D_00845998;
extern f32 D_008459B0;
extern f32 D_008459B4;
extern f32 D_008459B8;
extern u32 D_0084599C;
extern f32 D_008459BC;
extern f32 D_008459C0;
extern f32 D_008459C4;

void func_00261390(u32 c) {
    D_00845998 = c;
    D_008459B0 = (s32)((c >> 16) & 0xFF) * 0.00392157f;
    D_008459B4 = (s32)((c & 0xFF00) >> 8) * 0.00392157f;
    D_008459B8 = (s32)(c & 0xFF) * 0.00392157f;
}

void func_002613F8(u32 c) {
    D_0084599C = c;
    D_008459BC = (s32)((c >> 16) & 0xFF) * 0.00392157f;
    D_008459C0 = (s32)((c & 0xFF00) >> 8) * 0.00392157f;
    D_008459C4 = (s32)(c & 0xFF) * 0.00392157f;
}
