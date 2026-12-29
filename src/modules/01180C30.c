#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod118Draw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    M(f32, M(s32, v4, 0x8), 0x8) = M(f32, v4, 0x18);
    M(f32, M(s32, v4, 0x8), 0xc) = M(f32, v4, 0x1c);
    M(f32, M(s32, v4, 0x8), 0x10) = M(f32, v4, 0x20);
    M(s32, M(s32, v4, 0x8), 0x14) = M(s32, v4, 0x24);
    v10 = (M(f32, v4, 0x34) - 1.0f);
    v14 = v18 = v1C = 0.0f;
    njSetConstantMaterial(((u8 *)&v10));
    if (!(EnvLightPickNearest((v4 + 24), a0))) {
        njCnkEasyDrawObject(M(s32, v4, 0x8));
        DrawViewSet(0);
    } else {
        njCnkEasyMultiDrawObject(M(s32, v4, 0x8));
    }
    v10 = v14 = v18 = v1C = 1.0f;
    njSetConstantMaterial(((u8 *)&v10));
    njControl3D(0x100);
}
