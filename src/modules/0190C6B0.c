#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod190Unit5Attack1Draw(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    f32 v20[4];
    f32 v30;
    f32 v34;
    f32 v38;
    s32 v3C;
    f32 v40;
    f32 v44;
    f32 v48;
    s32 v4C;
    f32 v50;
    f32 v54;
    f32 v58;
    s32 v5C;
    union { s32 w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; } v60;
    v4 = M(s32, a0, 0x118);
    njSetTexture(M(s32, v4, 0x8));
    v8 = ((M(s32, a0, 0x118)) + 76);
    vC = 0;
    while (vC < 24) {
        if (!((M(s32, v8, 0xc) <= 0) || !(0.0f < M(f32, v8, 0x30)))) {
            if (M(f32, v8, 0x30) < 1.0f) {
                njControl3D(0x920);
                njSetConstantAttr(0xffffffff, 0x800);
                v10[0] = (M(f32, v8, 0x30) - 1.0f);
                v10[1] = v10[2] = v10[3] = 0.0f;
                njSetConstantMaterial(((u8 *)v10));
            } else {
                v10[0] = v10[1] = v10[2] = v10[3] = 1.0f;
                njSetConstantMaterial(((u8 *)v10));
                njControl3D(0x100);
            }
            M(f32, M(s32, v4, 0xc), 0x8) = *(f32 *)v8;
            M(f32, M(s32, v4, 0xc), 0xc) = M(f32, v8, 0x4);
            M(f32, M(s32, v4, 0xc), 0x10) = M(f32, v8, 0x8);
            M(s32, M(s32, v4, 0xc), 0x18) = M(s32, v8, 0x1c);
            if (!(EnvLightPickNearest(v8, a0))) {
                njCnkEasyDrawObject(M(s32, v4, 0xc));
            } else {
                njCnkEasyMultiDrawObject(M(s32, v4, 0xc));
            }
        }
        vC = (vC + 1);
        v8 = (v8 + 52);
    }
    DrawViewSet(0);
    v10[0] = v10[1] = v10[2] = v10[3] = 1.0f;
    njSetConstantMaterial(((u8 *)v10));
    njControl3D(0x100);
    vC = ((M(s32, a0, 0x118)) + 76);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njDrawPolygon3DExStart(1);
    v8 = 0;
    while (v8 < 24) {
        if (!((M(s32, vC, 0xc) <= 0) || !(0.0f < M(f32, vC, 0x30)))) {
            v60.w = M(s32, v4, 0x44);
            v60.sb[3] = ((s32)(M(f32, vC, 0x30) * 255.0f));
            *(s32 *)&v20[3] = v3C = v60.w;
            v4C = v5C = M(s32, v4, 0x48);
            v20[0] = v30 = *(f32 *)vC;
            v20[2] = v38 = M(f32, vC, 0x8);
            v40 = v50 = M(f32, vC, 0x24);
            v48 = v58 = M(f32, vC, 0x2c);
            v20[1] = (M(f32, vC, 0x4) + 1e+01f);
            v34 = (M(f32, vC, 0x4) - 1e+01f);
            v44 = (M(f32, vC, 0x28) + 1e+01f);
            v54 = (M(f32, vC, 0x28) - 1e+01f);
            njDrawPolygon3DExSetData(((u8 *)v20), 4);
        }
        v8 = (v8 + 1);
        vC = (vC + 52);
    }
    njDrawPolygon3DExEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
