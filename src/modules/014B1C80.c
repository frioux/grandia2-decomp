#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_014B39A8[];

void func_014B1C80(s32 a0, s32 a1, f32 a2, f32 a3) {
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    f32 v40;
    f32 v44;
    f32 v48;
    v40 = njCos(((M(s32, a0, 0x20)) * (M(s32, a0, 0x4))));
    v44 = njSin(((M(s32, a0, 0x24)) * (M(s32, a0, 0x4))));
    v48 = (M(f32, a0, 0x28) - ((f32)(M(s32, a0, 0x4))));
    switch (*(s32 *)a0) {
    case 1:
        if (2e+01f < v48) {
            v30 = v34 = v38 = v3C = 1.0f;
        } else {
            v30 = v34 = v38 = v3C = (v48 / 2e+01f);
        }
        njSetConstantMaterial(((u8 *)&v30));
        v28 = a1;
        v2C = D_014B39A8;
        v24 = (((s32)((((f32)(M(s32, a0, 0x4))) * v44) * 16383.0f)) & 0xffff);
        v1C = ((v40 * 0.25f) + 0.75f);
        v20 = ((v44 * 0.25f) + 0.75f);
        v10 = (a2 + (njCos(M(s32, a0, 0x10)) * M(f32, a0, 0xc)));
        v14 = M(f32, a0, 0x8);
        v18 = (a3 + (njSin(M(s32, a0, 0x10)) * M(f32, a0, 0xc)));
        njDrawSprite3D(((u8 *)&v10), 0, 51);
    }
}
