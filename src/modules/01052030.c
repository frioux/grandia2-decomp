#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01052030(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 232);
    vC = 0;
    while (vC < 12) {
        *(f32 *)v8 = M(f32, v8, 0x24) = 1.0f;
        M(f32, v8, 0x10) = ((((f32)(syRand())) / 32768.0f) - 0.5f);
        M(f32, v8, 0x18) = ((((f32)(syRand())) / 32768.0f) - 0.5f);
        M(f32, v8, 0x14) = (((((f32)(syRand())) / 32768.0f) * 0.5f) + 0.2f);
        njUnitVector((v8 + 16));
        M(f32, v8, 0x1c) = 25.0f;
        M(f32, v8, 0x4) = (M(f32, v4, 0x34) + ((M(f32, v8, 0x10) * 25.0f) * 2.0f));
        M(f32, v8, 0x8) = (M(f32, v4, 0x38) + ((M(f32, v8, 0x14) * 25.0f) * 3.0f));
        M(f32, v8, 0xc) = (M(f32, v4, 0x3c) + ((M(f32, v8, 0x18) * 25.0f) * 2.0f));
        M(s32, v8, 0x20) = FxTrailCreate((v8 + 4), (v8 + 36), 16, 3, 4.0f, 0.0f);
        (*(s32 (**)(s32, s32, s32))PointTrailSetColorsSlot)(M(s32, v8, 0x20), 0x80ffffff, 0xffffff);
        vC = (vC + 1);
        v8 = (v8 + 40);
    }
}
