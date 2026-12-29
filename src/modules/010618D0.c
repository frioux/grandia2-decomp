#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_010618D0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = ((M(s32, a0, 0x118)) + 36);
    v8 = M(s32, a0, 0x120);
    vC = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
    *(s32 *)v4 = 1;
    M(s32, v4, 0x4) = 0;
    M(s32, v4, 0x8) = 0;
    ModelToggleNodeHidden(M(s32, a0, 0x20), M(s32, v8, 0x28));
    ModelToggleNodeHidden(M(s32, a0, 0x20), M(s32, v8, 0x2c));
    v10 = UnitPartPosition(*(s32 *)a0, M(s32, v8, 0x2c));
    M(f32, v4, 0xc) = *(f32 *)v10;
    M(f32, v4, 0x10) = M(f32, v10, 0x4);
    M(f32, v4, 0x14) = M(f32, v10, 0x8);
    M(s32, v4, 0x1c) = ((s32)((((double)(atan2f((M(f32, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80) - M(f32, a0, 0x80)), (M(f32, (((M(s32, a0, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
    M(s32, v4, 0x20) = 0;
    M(s32, v4, 0x28) = 0x8000;
    M(s32, v4, 0x24) = 0;
    M(s32, v4, 0x2c) = 0;
    M(f32, v4, 0x30) = 1.0f;
}
