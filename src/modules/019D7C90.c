#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_019D8078(s32);

void func_019D7C90(s32 a0, s32 a1, s32 a2) {
    s32 vC;
    s32 v10;
    s32 v14;
    vC = M(s32, a0, 0x118);
    v10 = (s32)((u8 *)&((struct { u8 pad[20]; struct { u8 b[12]; } e[1]; } *)(M(s32, a0, 0x118)))->e[a1]);
    *(s32 *)v10 = a2;
    M(s32, v10, 0x4) = 0;
    M(f32, v10, 0x8) = 1.0f;
    v14 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[a2]);
    func_019D8078(v14);
    M(f32, v14, 0x84) = -1.5e+02f;
    M(s32, v14, 0x28) = M(s32, vC, 0x8);
    M(s32, v14, 0x38) = 0;
}
