#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void func_01701CB0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    s32 pad20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    s32 v40;
    v4 = M(s32, a0, 0x14);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v40 = 51;
    njFogDisable();
    v30[0] = 1.0f;
    v30[1] = 1.0f;
    v30[2] = 1.0f;
    v30[3] = 1.0f;
    v18 = (v4 + 104);
    v8 = (v4 + 0x16c);
    vC = (s32)((u8 *)&((struct { u8 pad[0x16c]; struct { u8 b[0x142c]; } e[1]; } *)v4)->e[M(s32, v4, 0x160)]);
    while (((u32)v8 < vC)) {
        if (M(s32, v8, 0x4) >= 2) {
            v10 = (v8 + 44);
            v14 = (v8 + 0x142c);
            while (((u32)v10 < v14)) {
                if (0.0f < M(f32, v10, 0x4)) {
                    *(Block12 *)v18 = M(Block12, v10, 12);
                    M(f32, v18, 0xc) = M(f32, v18, 0x10) = M(f32, v10, 0x8);
                    M(s32, v18, 0x14) = M(s32, v10, 0x1c);
                    v30[0] = (M(f32, v10, 0x4) * M(f32, v8, 0x20));
                    njSetConstantMaterial(((u8 *)v30));
                    njDrawSprite3D(v18, *(s32 *)v10, v40);
                }
                v10 = (v10 + 40);
            }
        }
        v8 = (v8 + 0x142c);
    }
    v30[0] = 1.0f;
    v30[1] = 1.0f;
    v30[2] = 1.0f;
    v30[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v30));
    njFogEnable();
}
