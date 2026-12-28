#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_01445858[];

void func_01441090(s32 a0, s32 a1) {
    s32 pad8;
    s32 padC;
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
    v28 = (a1 + 0x2f0);
    v2C = D_01445858;
    v24 = 0;
    v1C = v20 = 1.0f;
    v10 = M(f32, a0, 0x8);
    v14 = M(f32, a0, 0xc);
    v18 = M(f32, a0, 0x10);
    if (128.0f < M(f32, a0, 0x18)) {
        njDrawSprite3D(((u8 *)&v10), ((M(s32, a0, 0x4)) / 2), 48);
    } else {
        v34 = v38 = v3C = 1.0f;
        v30 = (M(f32, a0, 0x18) * 0.0078125f);
        njSetConstantMaterial(((u8 *)&v30));
        njDrawSprite3D(((u8 *)&v10), ((M(s32, a0, 0x4)) / 2), 50);
        v30 = v34 = v38 = v3C = 1.0f;
        njSetConstantMaterial(((u8 *)&v30));
    }
}
