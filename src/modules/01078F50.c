#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod107Move94Draw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    s32 v20;
    v4 = M(s32, a0, 0x118);
    if ((((M(s32, a0, 0x8)) & 1) && (0.0f < M(f32, a0, 0xc)))) {
        if (M(f32, a0, 0xc) < 1.0f) {
            njControl3D(0x920);
            njSetConstantAttr(0xffffffff, 0x800);
            v10 = (M(f32, a0, 0xc) - 1.0f);
            v14 = v18 = v1C = 0.0f;
            njSetConstantMaterial(((u8 *)&v10));
        }
        njSetTexture(M(s32, a0, 0x24));
        v20 = EnvLightPickNearest((v4 + 76), a0);
        njPushMatrixEx();
        njTranslate(0, M(f32, v4, 0x4c), M(f32, v4, 0x50), M(f32, v4, 0x54));
        njRotateY(0, M(s32, v4, 0x5c));
        njRotateZ(0, M(s32, v4, 0x60));
        njRotateX(0, M(s32, v4, 0x58));
        if (!v20) {
            njCnkEasyDrawObject((v4 + 24));
        } else {
            njCnkEasyMultiDrawObject((v4 + 24));
        }
        njPopMatrixEx();
        DrawViewSet(0);
        v10 = v14 = v18 = v1C = 1.0f;
        njSetConstantMaterial(((u8 *)&v10));
        njControl3D(0x100);
    }
}
