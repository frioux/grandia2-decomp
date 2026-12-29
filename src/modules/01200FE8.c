#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01200FE8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x11c);
    *(s32 *)v4 = 1;
    M(f32, v4, 0x4) = 1.0f;
    M(f32, v4, 0x8) = 14.0f;
    v8 = UnitPartPosition(*(s32 *)a0, 18);
    M(f32, v4, 0xc) = *(f32 *)v8;
    M(f32, v4, 0x10) = M(f32, v8, 0x4);
    M(f32, v4, 0x14) = M(f32, v8, 0x8);
    v8 = UnitPartPosition(M(s32, a0, 0x58), 1);
    if (((((((s32)((((double)(atan2f((*(f32 *)v8 - M(f32, v4, 0xc)), (M(f32, v8, 0x8) - M(f32, v4, 0x14))))) * 65536.0) / 6.283184)) - (M(s32, a0, 0xa8))) + 0x1800) & 0xffff) < 0x3000)) {
        M(f32, v4, 0x18) = (*(f32 *)v8 - M(f32, v4, 0xc));
        M(f32, v4, 0x1c) = (M(f32, v8, 0x4) - M(f32, v4, 0x10));
        M(f32, v4, 0x20) = (M(f32, v8, 0x8) - M(f32, v4, 0x14));
    } else {
        M(f32, v4, 0x18) = (njSin(M(s32, a0, 0xa8)) * njSqrt((((*(f32 *)v8 - M(f32, v4, 0xc)) * (*(f32 *)v8 - M(f32, v4, 0xc))) + ((M(f32, v8, 0x8) - M(f32, v4, 0x14)) * (M(f32, v8, 0x8) - M(f32, v4, 0x14))))));
        M(f32, v4, 0x20) = (njCos(M(s32, a0, 0xa8)) * njSqrt((((*(f32 *)v8 - M(f32, v4, 0xc)) * (*(f32 *)v8 - M(f32, v4, 0xc))) + ((M(f32, v8, 0x8) - M(f32, v4, 0x14)) * (M(f32, v8, 0x8) - M(f32, v4, 0x14))))));
        M(f32, v4, 0x1c) = (M(f32, v8, 0x4) - M(f32, v4, 0x10));
    }
    njUnitVector((v4 + 24));
    M(s32, v4, 0x24) = ((s32)((((double)(atan2f(M(f32, v4, 0x18), M(f32, v4, 0x20)))) * 65536.0) / 6.283184));
    M(f32, v4, 0x18) = (M(f32, v4, 0x18) * M(f32, v4, 0x8));
    M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) * M(f32, v4, 0x8));
    M(f32, v4, 0x20) = (M(f32, v4, 0x20) * M(f32, v4, 0x8));
    v8 = UnitPartPosition(M(s32, a0, 0x58), 1);
    M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) + (njSqrt((((*(f32 *)v8 - M(f32, v4, 0xc)) * (*(f32 *)v8 - M(f32, v4, 0xc))) + ((M(f32, v8, 0x8) - M(f32, v4, 0x14)) * (M(f32, v8, 0x8) - M(f32, v4, 0x14))))) * 0.032f));
    M(s32, v4, 0x28) = 0;
    M(s32, v4, 0x2c) = M(s32, a0, 0x58);
    M(s32, v4, 0x30) = M(s32, a0, 0x48);
    M(s32, v4, 0x34) = M(s32, a0, 0x74);
    M(s32, v4, 0x38) = FxTrailCreate((v4 + 12), (v4 + 4), 16, 4, 1e+01f, 0.0f);
    (*(s32 (**)(s32, s32, s32))PointTrailSetColorsSlot)(M(s32, v4, 0x38), -0x7f008000, 0xc04000);
}
