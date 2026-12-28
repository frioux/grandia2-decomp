#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_011C6990[];

void func_011C4910(s32 a0, s32 a1) {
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
    s32 v40;
    s32 v44;
    s32 v48;
    f32 v4C;
    v40 = (a1 + 0x1a4);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v30 = 0;
    v34 = 0.47058824f;
    v38 = 0.47058824f;
    v3C = 0.27450982f;
    v24 = 0;
    v28 = (a1 + 0x140);
    v2C = D_011C6990;
    v44 = (v40 + 0x498);
    v48 = (v40 + 0x3098);
    while (((u32)v44 < v48)) {
        if (((u32)*(s32 *)v44 < 48)) {
            v4C = njSin((((*(s32 *)v44) * 0x4000) / 48));
            v10 = (M(f32, v44, 0x14) + (M(f32, v44, 0x20) * v4C));
            v18 = (M(f32, v44, 0x1c) + (M(f32, v44, 0x28) * v4C));
            v4C = (njSin(((((*(s32 *)v44) * 0x4000) / 48) + 0xc000)) + 1.0f);
            v14 = (((M(f32, v44, 0x8) * 76.8f) + M(f32, v44, 0x18)) + (M(f32, v44, 0x24) * v4C));
            v1C = v20 = (M(f32, v44, 0x8) * 1.2f);
            v24 = M(s32, v44, 0x10);
            v30 = (M(f32, v44, 0x4) * 0.75f);
            njSetConstantMaterial(((u8 *)&v30));
            njControl3D(32);
            njDrawSprite3D(((u8 *)&v10), ((*(s32 *)v44) >> 1), M(s32, v44, 0xc));
        }
        v44 = (v44 + 44);
    }
}
