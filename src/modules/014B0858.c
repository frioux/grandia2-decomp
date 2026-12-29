#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_014B1378(s32, s32);

void func_014B0858(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    s32 v20;
    v4 = M(s32, a0, 0x14);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    njControl3D(0x104);
    njSetConstantAttr(0xffffffff, 0x800);
    v20 = 0;
    while (((u32)v20 < 12)) {
        func_014B1378((s32)((u8 *)&((struct { u8 pad[40]; struct { u8 b[0x228]; } e[1]; } *)v4)->e[v20]), v4);
        v20 = (v20 + 1);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
    njControl3D(0x100);
    v10 = v14 = v18 = v1C = 1.0f;
    njSetConstantMaterial(((u8 *)&v10));
    DrawViewSet(0);
}
