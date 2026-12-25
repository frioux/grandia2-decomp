#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100478[];
extern u8 D_00100490[];
extern u8 D_001080E4[];
extern u8 D_001080E8[];

void func_01150B28(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x118);
    M(f32, M(s32, v4, 0x8), 0x8) = M(f32, v4, 0x28);
    M(f32, M(s32, v4, 0x8), 0xc) = M(f32, v4, 0x2c);
    M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v4, 0x30);
    M(s32, M(s32, v4, 0x8), 0x14) = M(s32, v4, 0x20);
    M(s32, M(s32, v4, 0x8), 0x18) = M(s32, v4, 0x24);
    if (!(*(s32 (**)(s32, s32))D_001080E4)((v4 + 40), a0)) {
        (*(s32 (**)(s32))D_00100478)(M(s32, v4, 0x8));
        (*(s32 (**)(s32))D_001080E8)(0);
    } else {
        (*(s32 (**)(s32))D_00100490)(M(s32, v4, 0x8));
    }
}
