#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_01242820(s32, s32);
extern s32 func_01242D30(s32, s32);
extern s32 func_01243728(s32, s32);
extern s32 func_01243C88(s32, s32);

void BtlMod124Draw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    njFogDisable();
    func_01242820(a0, v4);
    func_01242D30(a0, v4);
    func_01243728(a0, v4);
    func_01243C88(a0, v4);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    v10 = v14 = v18 = v1C = 1.0f;
    njSetConstantMaterial(((u8 *)&v10));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
