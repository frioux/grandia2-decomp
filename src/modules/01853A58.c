#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01853A58(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = ((M(s32, a0, 0x118)) + 36);
    v8 = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
    *(s32 *)v4 = 1;
    M(s32, v4, 0x4) = 0;
    M(s32, v4, 0x8) = 0;
    BtlUnitPartDispSet(a0, 25, 0);
    BtlUnitPartDispSet(a0, 32, 0);
    vC = UnitPartPosition(*(s32 *)a0, 32);
    M(f32, v4, 0xc) = *(f32 *)vC;
    M(f32, v4, 0x10) = M(f32, vC, 0x4);
    M(f32, v4, 0x14) = M(f32, vC, 0x8);
    M(s32, v4, 0x1c) = ((s32)((((double)(atan2f((M(f32, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80) - M(f32, a0, 0x80)), (M(f32, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
    M(s32, v4, 0x20) = 0;
    M(s32, v4, 0x28) = 0x8000;
    M(s32, v4, 0x24) = 0;
    M(s32, v4, 0x2c) = 0;
    M(f32, v4, 0x30) = 1.0f;
}
