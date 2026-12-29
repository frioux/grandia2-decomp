#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlLightPtr[];

void BtlMod19DAttack1Draw(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    s32 pad1C;
    s32 v20;
    s32 v24;
    s32 v28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    v4 = M(s32, a0, 0x118);
    njControl3D(0x920);
    njSetConstantAttr(0xffffffff, 0x800);
    njCnkSetGaMultiAmbient(0.3f, 0.3f, 0.3f);
    njCnkSetGaMultiLightNum(1);
    *(Block12 *)((u8 *)&v10) = M(Block12, *(s32 *)btlLightPtr, 60);
    njUnitVector(((u8 *)&v10));
    njCnkSetGaMultiLightVector(v10, v14, v18);
    njCnkSetGaMultiLightColor(1, 1.0f, 1.0f, 1.0f);
    njCnkSetGaMultiLightSpecular(1, 1);
    njCnkSetGaMultiLightSpecularIntensity(1, 1.0f);
    njCnkSetGaMultiLightAlpha(1, 1.0f);
    njCnkSetGaMultiExtraColorSwitch(0);
    func_0025E0B8(0);
    njCnkSetGaMultiLightMatrices();
    njSetTexture(M(s32, v4, 0xc));
    v20 = (v4 + 20);
    v24 = 0;
    while (v24 < 4) {
        if (!((*(s32 *)v20 <= 0) || !(0.0f < M(f32, v20, 0x4)))) {
            v28 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[*(s32 *)v20]);
            v30 = (M(f32, v20, 0x4) - 1.0f);
            v34 = v38 = v3C = 0.0f;
            njSetConstantMaterial(((u8 *)&v30));
            M(f32, M(s32, v4, 0x10), 0x8) = M(f32, v28, 0x80);
            M(f32, M(s32, v4, 0x10), 0x10) = M(f32, v28, 0x88);
            M(f32, M(s32, v4, 0x10), 0xc) = M(f32, v28, 0x84);
            M(f32, M(s32, M(s32, v4, 0x10), 0x2c), 0x20) = M(f32, M(s32, M(s32, v4, 0x10), 0x2c), 0x24) = M(f32, M(s32, M(s32, v4, 0x10), 0x2c), 0x28) = M(f32, v20, 0x8);
            njCnkGaMultiDrawObject(M(s32, v4, 0x10));
        }
        v24 = (v24 + 1);
        v20 = (v20 + 12);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
