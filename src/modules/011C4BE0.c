#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_011C4BE0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    v8 = M(s32, M(s32, a1, 0xc), 0x118);
    vC = UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1);
    v10 = UnitPartPosition(M(s32, v8, 0x14c), 1);
    v20 = (*(f32 *)v10 - *(f32 *)vC);
    v24 = (M(f32, v10, 0x4) - M(f32, vC, 0x4));
    v28 = (M(f32, v10, 0x8) - M(f32, vC, 0x8));
    v30 = ((*(f32 (**)(s32))njUnitVectorSlot)(((u8 *)&v20)) + M(f32, v8, 0x154));
    v20 = ((v20 * v30) * 0.5f);
    v24 = ((v24 * v30) * 0.5f);
    v28 = ((v28 * v30) * 0.5f);
    v30 = ((njScalor(((u8 *)&v20)) / 9e+02f) * 1.8e+03f);
    if (v30 < 6e+02f) {
        M(f32, a0, 0x58) = 6e+02f;
    } else {
        M(f32, a0, 0x58) = v30;
    }
    M(f32, a0, 0x34) = (*(f32 *)vC + v20);
    M(f32, a0, 0x3c) = (M(f32, vC, 0x8) + v28);
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x38) = (M(f32, vC, 0x4) + v24);
        M(s32, a1, 0x8)++;
    }
    M(s32, a0, 0x4c) = 0x3000;
    M(s32, a0, 0x54) = 0;
}
