#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void func_01410838(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    M(s32, a1, 0x1dc) = 28;
    M(s32, a1, 0x1e0) = 29;
    UtilFillWords((a1 + 0x17c), 24, 0);
    v10 = (a1 + 0x1e4);
    v14 = (a1 + 0x4284);
    v18 = 0;
    while (((u32)v10 < v14)) {
        *(s32 *)v10 = 0;
        M(s32, v10, 0x4) = 0;
        M(Block12, v10, 8) = *(Block12 *)(UnitPartPosition(*(s32 *)a0, ((struct { u8 pad[0x1dc]; struct { s32 a; } e[1]; } *)a1)->e[v18].a));
        M(f32, v10, 0x14) = M(f32, v10, 0x8);
        M(f32, v10, 0x18) = 0.3f;
        M(f32, v10, 0x1c) = M(f32, v10, 0x10);
        M(f32, v10, 0x20) = njSin(M(s32, a0, 0xa8));
        M(s32, v10, 0x24) = 0;
        M(f32, v10, 0x28) = njCos(M(s32, a0, 0xa8));
        M(s32, v10, 0x2c) = M(s32, a0, 0xa8);
        M(s32, v10, 0x30) = -0x400;
        M(s32, v10, 0x34) = 0;
        M(f32, v10, 0x38) = 1.0f;
        M(f32, v10, 0x3c) = 0.3f;
        M(s32, v10, 0x204c) = 1;
        UtilFillWords((v10 + 64), 128, 0);
        UtilFillWords((v10 + 0x24c), 0x500, 0);
        UtilFillWords((v10 + 0x164c), 0x280, 0);
        v10 = (v10 + 0x2050);
        v18 = (v18 + 1);
    }
    v10 = (a1 + 0x1e4);
    M(f32, v10, 0x240) = ((njCos(((M(s32, v10, 0x30)) + 0x4000)) * 64.0f) * 1.5f);
    M(s32, v10, 0x244) = 0;
    M(f32, v10, 0x248) = ((njSin(((M(s32, v10, 0x30)) + 0x4000)) * 64.0f) * 1.5f);
    v10 = (a1 + 0x2234);
    M(f32, v10, 0x240) = ((njCos(((M(s32, v10, 0x30)) - 0x4000)) * 64.0f) * 1.5f);
    M(s32, v10, 0x244) = 0;
    M(f32, v10, 0x248) = ((njSin(((M(s32, v10, 0x30)) - 0x4000)) * 64.0f) * 1.5f);
}
