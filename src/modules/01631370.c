#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_01631370(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    vC = 1;
    v10 = (vC << 12);
    v8 = *(s32 *)btlUnitsPtr;
    while (((u32)vC < v10)) {
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & vC)) {
            if (!((M(s32, v8, 0x64)) & 2)) {
                M(f32, v8, 0x98) = ((njCos(((M(s32, a1, 0x2c)) * 2)) * M(f32, a1, 0x30)) * 2.0f);
                M(f32, v8, 0xa0) = ((njSin(((M(s32, a1, 0x2c)) * 2)) * M(f32, a1, 0x30)) * 2.0f);
            }
            M(s32, a1, 0x2c) = ((M(s32, a1, 0x2c)) + 0x888);
            M(f32, v8, 0x10) = (M(f32, a1, 0x28) * ((njSin(M(s32, a1, 0x2c)) * 0.125f) + 0.375f));
            M(f32, v8, 0x14) = 0.2f;
            M(f32, v8, 0x18) = 0.7f;
            M(f32, v8, 0x1c) = 0.2f;
        }
        v8 = (v8 + 0x254);
        vC = (vC + vC);
    }
}
