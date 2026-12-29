#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlLightPtr[];

void func_01691CD0(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    s16 v10;
    s16 v12;
    s16 v14;
    s16 v16;
    s16 v18;
    s16 v1A;
    s16 v1C;
    s16 v1E;
    s16 v20;
    s16 v22;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    f32 v3C;
    f32 v40;
    s32 v44;
    s32 v48;
    s32 v4C;
    f32 v50;
    f32 v54;
    f32 v58;
    f32 v5C;
    s32 v60;
    s32 v64;
    f32 v68;
    f32 v6C;
    f32 v70;
    s32 pad74;
    s32 pad78;
    s32 pad7C;
    s32 pad80;
    s32 pad84;
    s32 pad88;
    s32 pad8C;
    f32 v90;
    f32 v94;
    f32 v98;
    f32 v9C;
    f32 vA0;
    f32 vA4;
    f32 vA8;
    s32 padAC;
    f32 vB0;
    f32 vB4;
    f32 vB8;
    f32 vBC;
    v4 = M(s32, a0, 0x14);
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    v6C = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x8)]), 0x80);
    v70 = M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x8)]), 0x88);
    v12 = 128;
    v10 = 128;
    v14 = v16 = (v10 / 2);
    v1A = 0;
    v18 = 0;
    v1E = 255;
    v1C = 255;
    v22 = 0;
    v48 = (v4 + 0x144);
    v4C = ((u8 *)&v10);
    v64 = (v4 + 0x75c);
    v60 = (v4 + 0x15c);
    while (((u32)v60 < v64)) {
        if (*(s32 *)v60) {
            v50 = v54 = v58 = v5C = (M(f32, v60, 0x8) * M(f32, v4, 0x1760));
            njSetConstantMaterial(((u8 *)&v50));
            v20 = ((M(s32, v60, 0x4)) >> 2);
            v68 = (1.0f - (((f32)(M(s32, v60, 0x4))) / 96.0f));
            v68 = ((1.0f - (v68 * v68)) * 2.5e+02f);
            v30 = (v6C + (njCos(M(s32, v60, 0x14)) * v68));
            v34 = ((M(f32, v60, 0xc) * 128.0f) * 0.5f);
            v38 = (v70 + (njSin(M(s32, v60, 0x14)) * v68));
            v3C = v40 = M(f32, v60, 0xc);
            v44 = M(s32, v60, 0x10);
            njDrawSprite3D(((u8 *)&v30), 0, 51);
        }
        v60 = (v60 + 24);
    }
    njSetConstantAttr(0xffffffff, 0x1800);
    njControl3D(0x820);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njSetTexture((v4 + 28));
    njSetTextureNum(0);
    v64 = (v4 + 0x75c);
    v60 = (s32)((u8 *)&((struct { u8 pad[0x75c]; struct { u8 b[32]; } e[1]; } *)v4)->e[M(s32, v4, 0x175c)]);
    while (((u32)v64 < v60)) {
        if (0.0f < M(f32, v64, 0x8)) {
            v90 = ((M(f32, v64, 0x8) * 0.7f) - 1.0f);
            v94 = v98 = v9C = 0.0f;
            njSetConstantMaterial(((u8 *)&v90));
            M(f32, M(s32, v4, 0xc), 0x8) = *(f32 *)(M(s32, v64, 0x1c));
            M(f32, M(s32, v4, 0xc), 0xc) = M(f32, M(s32, v64, 0x1c), 0x4);
            M(f32, M(s32, v4, 0xc), 0x10) = M(f32, M(s32, v64, 0x1c), 0x8);
            M(f32, M(s32, v4, 0xc), 0x20) = M(f32, M(s32, v4, 0xc), 0x24) = M(f32, M(s32, v4, 0xc), 0x28) = M(f32, v64, 0xc);
            M(s32, M(s32, v4, 0xc), 0x14) = M(s32, v64, 0x10);
            M(s32, M(s32, v4, 0xc), 0x18) = M(s32, v64, 0x14);
            M(s32, M(s32, v4, 0xc), 0x1c) = M(s32, v64, 0x18);
            njCnkSetGaMultiAmbient(0.5f, 0.5f, 0.5f);
            njCnkSetGaMultiLightNum(1);
            *(Block12 *)((u8 *)&vA0) = M(Block12, *(s32 *)btlLightPtr, 60);
            njUnitVector(((u8 *)&vA0));
            njCnkSetGaMultiLightVector(vA0, vA4, vA8);
            njCnkSetGaMultiLightColor(1, 1.1f, 1.1f, 1.1f);
            njCnkSetGaMultiLightSpecular(1, 1);
            njCnkSetGaMultiLightSpecularIntensity(1, 1.1f);
            njCnkSetGaMultiLightAlpha(1, 1.0f);
            njCnkSetGaMultiExtraColorSwitch(0);
            func_0025E0B8(0);
            njCnkSetGaMultiLightMatrices();
            njCnkGaMultiDrawObject(M(s32, v4, 0xc));
        }
        v64 = (v64 + 32);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    vB0 = vB4 = vB8 = vBC = 1.0f;
    njSetConstantMaterial(((u8 *)&vB0));
    njControl3D(0x100);
    DrawViewSet(0);
    njFogEnable();
}
