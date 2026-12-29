#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void FxMod182Spawn(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = M(s32, a0, 0x11c);
    vC = 0;
    while (vC < 4) {
        if (!*(s32 *)v8) {
            break;
        }
        vC = (vC + 1);
        v8 = (v8 + 68);
    }
    if (vC >= 4) {
    } else {
        *(s32 *)v8 = 1;
        M(f32, v8, 0x4) = 1.0f;
        M(f32, v8, 0x8) = 3e+01f;
        vC = UnitPartPosition(*(s32 *)a0, 25);
        M(f32, v8, 0xc) = *(f32 *)vC;
        M(f32, v8, 0x10) = M(f32, vC, 0x4);
        M(f32, v8, 0x14) = M(f32, vC, 0x8);
        vC = UnitPartPosition(M(s32, a0, 0x58), 1);
        if (((((((s32)((((double)(atan2f((*(f32 *)vC - M(f32, v8, 0xc)), (M(f32, vC, 0x8) - M(f32, v8, 0x14))))) * 65536.0) / 6.283184)) - (M(s32, a0, 0xa8))) + 0x1800) & 0xffff) < 0x3000)) {
            M(f32, v8, 0x18) = (*(f32 *)vC - M(f32, v8, 0xc));
            M(f32, v8, 0x1c) = (M(f32, vC, 0x4) - M(f32, v8, 0x10));
            M(f32, v8, 0x20) = (M(f32, vC, 0x8) - M(f32, v8, 0x14));
        } else {
            M(f32, v8, 0x18) = (njSin(M(s32, a0, 0xa8)) * njSqrt((((*(f32 *)vC - M(f32, v8, 0xc)) * (*(f32 *)vC - M(f32, v8, 0xc))) + ((M(f32, vC, 0x8) - M(f32, v8, 0x14)) * (M(f32, vC, 0x8) - M(f32, v8, 0x14))))));
            M(f32, v8, 0x20) = (njCos(M(s32, a0, 0xa8)) * njSqrt((((*(f32 *)vC - M(f32, v8, 0xc)) * (*(f32 *)vC - M(f32, v8, 0xc))) + ((M(f32, vC, 0x8) - M(f32, v8, 0x14)) * (M(f32, vC, 0x8) - M(f32, v8, 0x14))))));
            M(f32, v8, 0x1c) = (M(f32, vC, 0x4) - M(f32, v8, 0x10));
        }
        njUnitVector((v8 + 24));
        M(s32, v8, 0x28) = ((s32)((((double)(acosf(M(f32, v8, 0x1c)))) * 65536.0) / 6.283184));
        M(s32, v8, 0x24) = ((s32)((((double)(atan2f(M(f32, v8, 0x18), M(f32, v8, 0x20)))) * 65536.0) / 6.283184));
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) * M(f32, v8, 0x8));
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) * M(f32, v8, 0x8));
        M(f32, v8, 0x20) = (M(f32, v8, 0x20) * M(f32, v8, 0x8));
        M(s32, v8, 0x2c) = 0;
        M(s32, v8, 0x30) = M(s32, a0, 0x58);
        M(s32, v8, 0x34) = M(s32, a0, 0x48);
        M(s32, v8, 0x38) = M(s32, a0, 0x74);
        M(s32, v8, 0x3c) = FxTrailCreate((v8 + 12), (v8 + 4), 5, 3, 3.0f, 0.0f);
        (*(s32 (**)(s32, s32, s32))PointTrailSetColorsSlot)(M(s32, v8, 0x3c), -0x7f010000, 0xff0000);
        M(s32, v8, 0x40) = a1;
    }
}
