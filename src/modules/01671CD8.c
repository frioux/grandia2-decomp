#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01671CD8(s32 a0, f32 a1, f32 a2, f32 a3) {
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    s32 v20;
    s32 v24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    v14 = (a0 + 0x3f8);
    v10 = 0;
    while (v10 < 11) {
        if (!(*(s32 *)v14)) break;
        v10 = (v10 + 1);
        v14 = (v14 + 84);
    }
    if (v10 >= 11) return;
    *(s32 *)v14 = 1;
    M(f32, v14, 0x4) = a1;
    M(f32, v14, 0x8) = a2;
    M(f32, v14, 0xc) = a3;
    SePlayHeld(0x667, (v14 + 4));
    M(s32, v14, 0x14) = ((s32)((((double)(atan2f((M(f32, (((M(s32, a0, 0x1c)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80) - a1), (M(f32, (((M(s32, a0, 0x1c)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88) - a3)))) * 65536.0) / 6.283184));
    M(s32, v14, 0x10) = ((s32)(((((f32)(syRand())) / 32768.0f) * 7168.0f) + 2.048e+04f));
    M(f32, v14, 0x18) = ((((f32)(syRand())) / 32768.0f) * 2e+02f);
    M(s32, v14, 0x1c) = 0;
    njPushMatrixEx();
    njUnitMatrix(0);
    njTranslate(0, M(f32, v14, 0x4), M(f32, v14, 0x8), M(f32, v14, 0xc));
    njRotateXYZ(0, M(s32, v14, 0x10), M(s32, v14, 0x14), 0);
    v20 = 0;
    v24 = 0;
    v28 = (M(f32, v14, 0x18) - 2.6e+02f);
    njCalcPoint(0, ((u8 *)&v20), ((u8 *)&v30));
    M(f32, v14, 0x20) = v30;
    M(f32, v14, 0x24) = v34;
    M(f32, v14, 0x28) = v38;
    njPopMatrixEx();
    M(f32, v14, 0x2c) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+01f);
    M(f32, v14, 0x30) = (((((f32)(syRand())) / 32768.0f) * 3e+01f) + 5.0f);
    M(f32, v14, 0x34) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+01f);
    M(f32, v14, 0x38) = (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.5f);
    M(s32, v14, 0x3c) = M(s32, v14, 0x10);
    M(s32, v14, 0x44) = M(s32, v14, 0x14);
    M(s32, v14, 0x4c) = 0;
    M(s32, v14, 0x40) = ((s32)(((((f32)(syRand())) / 32768.0f) - 0.5f) * 24576.0f));
    M(s32, v14, 0x48) = ((s32)(((((f32)(syRand())) / 32768.0f) - 0.5f) * 24576.0f));
    M(s32, v14, 0x50) = ((s32)(((((f32)(syRand())) / 32768.0f) - 0.5f) * 24576.0f));
}
