#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void func_011C20A0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    s32 pad24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    s32 v34;
    f32 v38;
    s32 pad3C;
    s32 pad40;
    s32 v44;
    s32 v48;
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    v10 = (a1 + 0x160);
    v14 = (a1 + 0x1a4);
    *(s32 *)v14 = 0;
    M(s32, v14, 0x4) = 0;
    M(f32, v14, 0x8) = M(f32, vC, 0x80);
    M(s32, v14, 0xc) = 0;
    M(f32, v14, 0x10) = M(f32, vC, 0x88);
    M(f32, v14, 0x14) = M(f32, a1, 0x154);
    v44 = (v14 + 24);
    v48 = (v14 + 0x498);
    while (((u32)v44 < v48)) {
        M(s32, v44, 0x20) = 0;
        v44 = (v44 + 36);
    }
    v48 = (v14 + 0x498);
    v44 = (v14 + 0x3098);
    while (((u32)v48 < v44)) {
        *(s32 *)v48 = 48;
        v48 = (v48 + 44);
    }
    *(s32 *)v10 = 0;
    M(s32, v10, 0x4) = 0;
    M(Block12, v10, 8) = *(Block12 *)(UnitPartPosition(*(s32 *)a0, 2));
    v30 = (M(f32, vC, 0x80) - M(f32, v10, 0x8));
    v34 = 0;
    v38 = (M(f32, vC, 0x88) - M(f32, v10, 0x10));
    M(f32, v10, 0x34) = (*(f32 (**)(s32))njUnitVectorSlot)(((u8 *)&v30));
    v20 = (M(f32, vC, 0x80) + (v30 * M(f32, a1, 0x154)));
    v28 = (M(f32, vC, 0x88) + (v38 * M(f32, a1, 0x154)));
    M(f32, v10, 0x14) = (v20 - M(f32, v10, 0x8));
    M(f32, v10, 0x18) = (1.3e+02f - M(f32, v10, 0xc));
    M(f32, v10, 0x1c) = (v28 - M(f32, v10, 0x10));
    M(f32, v10, 0x20) = (*(f32 (**)(s32))njUnitVectorSlot)((v10 + 20));
    M(s32, v10, 0x24) = (((s32)((((double)(acosf(M(f32, v10, 0x18)))) * 65536.0) / 6.283184)) + 0x4000);
    M(s32, v10, 0x28) = ((s32)((((double)(atan2f(M(f32, v10, 0x14), M(f32, v10, 0x1c)))) * 65536.0) / 6.283184));
    M(f32, v10, 0x2c) = 1.0f;
    M(s32, v10, 0x30) = 0;
    M(s32, v10, 0x38) = 0;
    M(s32, v10, 0x3c) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
    M(s32, v10, 0x40) = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
}
