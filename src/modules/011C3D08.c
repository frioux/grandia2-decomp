#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_011C3E20(s32, s32);
extern s32 func_011C4488(s32, s32);
extern s32 func_011C4910(s32, s32);

void BtlMod11CDraw2(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    func_011C3E20(a0, v4);
    func_011C4488(a0, v4);
    func_011C4910(a0, v4);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v10 = v14 = v18 = v1C = 1.0f;
    njSetConstantMaterial(((u8 *)&v10));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
