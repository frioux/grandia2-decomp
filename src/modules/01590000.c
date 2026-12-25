#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001080FC[];
extern s32 func_01590320();

s32 func_01590000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(32);
    v4 = M(s32, a0, 0x14);
    *(s32 *)v4 = 0;
    M(s32, v4, 0x4) = 0;
    M(s32, v4, 0x8) = 0;
    M(s32, v4, 0xc) = 0;
    M(s32, v4, 0x10) = 0;
    M(f32, v4, 0x14) = M(f32, v4, 0x18) = M(f32, v4, 0x1c) = 0.0f;
    return func_01590320;
}
