#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01003448(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0x12c);
    vC = ((*(s32 *)btlUnitsPtr) + ((M(s32, a0, 0x58)) * 0x254));
    *(s32 *)v8 = 1;
    M(f32, v8, 0x8) = (M(f32, a0, 0x80) + (njSin(((M(s32, a0, 0xa8)) + 0x9000)) * 5e+02f));
    M(f32, v8, 0x10) = (M(f32, a0, 0x88) + (njCos(((M(s32, a0, 0xa8)) + 0x9000)) * 5e+02f));
    M(s32, v8, 0x1c) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, v8, 0x8)), (M(f32, vC, 0x88) - M(f32, v8, 0x10))))) * 65536.0) / 6.283184));
    M(f32, v8, 0xc) = 5e+02f;
    M(f32, v8, 0x18) = -15.0f;
    M(f32, v8, 0x14) = 2e+01f;
    M(s32, v8, 0x24) = 0;
    M(s32, v8, 0x20) = M(s32, v4, 0x120);
}
