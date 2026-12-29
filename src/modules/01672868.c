#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01672868(s32 a0, f32 a1, f32 a2, f32 a3) {
    s32 pad10;
    s32 v14;
    v14 = (a0 + 0x794);
    if (*(s32 *)v14 > 0) {
    } else {
        *(s32 *)v14 = 1;
        M(s32, v14, 0x4) = 0;
        M(f32, v14, 0x8) = a1;
        M(f32, v14, 0xc) = a2;
        M(f32, v14, 0x10) = a3;
        M(s32, v14, 0x18) = ((s32)((((double)(atan2f((M(f32, (((M(s32, a0, 0x1c)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80) - a1), (M(f32, (((M(s32, a0, 0x1c)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88) - a3)))) * 65536.0) / 6.283184));
        M(s32, v14, 0x14) = 0x6800;
        M(s32, v14, 0x20) = 0;
    }
}
