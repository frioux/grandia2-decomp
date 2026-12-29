#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod103Move77Draw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    if (M(f32, a0, 0xc) < 1.0f) {
        if (M(f32, a0, 0xc) <= 0.0f) return;
        njControl3D(0x920);
        njSetConstantAttr(0xffffffff, 0x800);
        v10 = (M(f32, a0, 0xc) - 1.0f);
        v14 = v18 = v1C = 0.0f;
        njSetConstantMaterial(((u8 *)&v10));
    }
    njSetTexture(M(s32, a0, 0x24));
    M(f32, M(s32, v4, 0x18), 0x8) = (M(f32, a0, 0x80) + M(f32, a0, 0x98));
    M(f32, M(s32, v4, 0x18), 0xc) = (M(f32, a0, 0x84) + M(f32, a0, 0x9c));
    M(f32, M(s32, v4, 0x18), 0x10) = (M(f32, a0, 0x88) + M(f32, a0, 0xa0));
    M(s32, M(s32, v4, 0x18), 0x14) = M(s32, a0, 0xa4);
    M(s32, M(s32, v4, 0x18), 0x18) = M(s32, a0, 0xa8);
    M(s32, M(s32, v4, 0x18), 0x1c) = M(s32, a0, 0xac);
    if (!(EnvLightPickNearest((a0 + 128), a0))) {
        njCnkEasyDrawMotion(M(s32, v4, 0x18), M(s32, v4, 0x1c), M(f32, a0, 0x38));
        DrawViewSet(0);
    } else {
        njCnkEasyMultiDrawMotion(M(s32, v4, 0x18), M(s32, v4, 0x1c), M(f32, a0, 0x38));
    }
    v10 = v14 = v18 = v1C = 1.0f;
    njSetConstantMaterial(((u8 *)&v10));
    njControl3D(0x100);
}
