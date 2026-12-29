#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 D_01233CC0[];
extern u8 D_01233E18[];

void func_01231CA0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    f32 v20;
    s32 v24;
    s32 v28;
    s32 v2C;
    f32 v30[4];
    v4 = M(s32, a0, 0x118);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    v30[0] = 1.0f;
    v30[1] = 1.0f;
    v30[2] = 1.0f;
    v30[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v30));
    if (!(M(s32, v4, 0x308))) {
        *(Block12 *)((u8 *)v10) = M(Block12, v4, 0x318);
        v10[3] = v20 = (M(f32, v4, 0x334) * 2.0f);
        v24 = 0;
        v28 = (v4 + 216);
        v2C = D_01233CC0;
        njDrawSprite3D(((u8 *)v10), (((M(s32, a0, 0x4c)) >> 1) % 16), 50);
        njDrawSprite3D(((u8 *)v10), ((((M(s32, a0, 0x4c)) >> 1) + 8) % 16), 50);
        njDrawSprite3D(((u8 *)v10), 16, 50);
    }
    v8 = (v4 + 0x33c);
    vC = (v4 + 0x133c);
    while ((u32)v8 < vC) {
        if (M(s16, v8, 0x2)) {
            *(Block12 *)((u8 *)v10) = M(Block12, v8, 8);
            if (!(*(s16 *)v8)) {
                v10[3] = v20 = 0.8f;
                if (v10[1] <= 32.0f) {
                    v10[1] = 32.0f;
                }
            } else {
                v10[3] = v20 = (1.0f - ((((f32)(M(s32, v8, 0x4))) / 32.0f) * 0.5f));
            }
            v24 = 0;
            v28 = (v4 + 0x260);
            v2C = D_01233E18;
            njDrawSprite3D(((u8 *)v10), ((M(s32, v8, 0x4)) >> 1), 50);
        }
        v8 = (v8 + 32);
    }
    njFogEnable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
