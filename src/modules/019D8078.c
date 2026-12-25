#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_00108050[];
extern u8 D_001081A4[];
extern u8 D_00108310[];
extern u8 D_0010836C[];

void func_019D8078(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    (*(s32 *)(*(s32 *)D_00108310))++;
    M(s32, a0, 0x1c0) = 0;
    M(s32, a0, 0x134) = M(s32, a0, 0x130);
    M(s32, a0, 0x60) = 0;
    M(s32, a0, 0xdc) = 128;
    M(s32, a0, 0xe0) = 0;
    (*(s32 (**)(s32, s32))D_00108050)(a0, 128);
    M(s32, a0, 0x54) = 1;
    M(f32, a0, 0x3c) = 0.5f;
    M(f32, a0, 0xc4) = -64.0f;
    M(s32, a0, 0xc0) = 1;
    M(f32, a0, 0xc8) = ((((f32)((*(s32 *)a0) - 5)) * 0.1f) + 1.0f);
    M(f32, a0, 0xb4) = M(f32, a0, 0xb8) = M(f32, a0, 0xbc) = 1.0f;
    M(s32, a0, 0xc) = 0;
    if (*(s32 *)(*(s32 *)D_0010836C) < 101) {
        (*(s32 (**)(s32, s32))D_001081A4)(((u8 *)&v10), 1);
        M(f32, a0, 0x8c) = v10;
        M(f32, a0, 0x94) = v14;
    }
    M(Block12, a0, 128) = M(Block12, a0, 140);
}
