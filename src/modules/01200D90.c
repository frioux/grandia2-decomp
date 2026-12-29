#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01200D90(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    if (M(f32, a0, 0xc) <= 0.0f) return;
    v4 = M(s32, a0, 0x11c);
    v8 = M(s32, M(s32, a0, 0x120), 0x24);
    if (((*(s32 *)v4 > 0) && (0.0f < M(f32, v4, 0x4)))) {
        if (((M(f32, a0, 0xc) < 1.0f) || (M(f32, v4, 0x4) < 1.0f))) {
            njControl3D(0x920);
            njSetConstantAttr(0xffffffff, 0x800);
            v10 = ((M(f32, a0, 0xc) * M(f32, v4, 0x4)) - 1.0f);
            v14 = v18 = v1C = 0.0f;
            njSetConstantMaterial(((u8 *)&v10));
        }
        M(f32, *(s32 *)v8, 0x8) = M(f32, v4, 0xc);
        M(f32, *(s32 *)v8, 0xc) = M(f32, v4, 0x10);
        M(f32, *(s32 *)v8, 0x10) = M(f32, v4, 0x14);
        M(s32, *(s32 *)v8, 0x18) = M(s32, v4, 0x24);
        if (!(EnvLightPickNearest((v4 + 12), a0))) {
            njCnkEasyDrawObject(*(s32 *)v8);
            DrawViewSet(0);
        } else {
            njCnkEasyMultiDrawObject(*(s32 *)v8);
        }
        v10 = v14 = v18 = v1C = 1.0f;
        njSetConstantMaterial(((u8 *)&v10));
        njControl3D(0x100);
    }
}
