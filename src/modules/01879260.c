#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01879260(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x1b8);
    if (M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x48) >= 64) {
        v8 = UnitPartPosition(*(s32 *)a0, 51);
        *(f32 *)v4 = 1.0f;
        M(f32, v4, 0x4) = *(f32 *)v8;
        M(f32, v4, 0x8) = 0.1f;
        M(f32, v4, 0xc) = M(f32, v8, 0x8);
        M(f32, v4, 0x10) = 1.0f;
        M(f32, v4, 0x14) = 1.0f;
    }
    v4 = (v4 + 24);
    if (M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x48) >= 64) {
        v8 = UnitPartPosition(*(s32 *)a0, 55);
        *(f32 *)v4 = 1.0f;
        M(f32, v4, 0x4) = *(f32 *)v8;
        M(f32, v4, 0x8) = 0.1f;
        M(f32, v4, 0xc) = M(f32, v8, 0x8);
        M(f32, v4, 0x10) = 1.0f;
        M(f32, v4, 0x14) = 1.0f;
    }
}
