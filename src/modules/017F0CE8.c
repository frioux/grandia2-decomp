#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlFrameCountPtr[];
extern s32 FxMod17FElementsDraw(s32);

void FxMod17FDraw(s32 a0) {
    s32 pad4;
    s32 pad8;
    s32 padC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
    s32 v20;
    v20 = M(s32, a0, 0x14);
    if (*(s32 *)v20) {
        if (*(s32 *)v20 == 2) {
            njControl3D(0x920);
            njSetConstantAttr(0xffffffff, 0x800);
            v10 = (((f32)(M(s32, a0, 0xc))) * -0.03125f);
            v14 = v18 = v1C = 0.0f;
            njSetConstantMaterial(((u8 *)&v10));
        }
        njFogDisable();
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(0.0f, 1.0f, 0.0f);
        njSetTexture(M(s32, v20, 0x14));
        njCnkEasyDrawObject(M(s32, v20, 0xc));
        njFogEnable();
        njCnkSetEasyMultiLight(2);
        njCnkSetEasyMultiLightColor(1, 0.35f, 0.3f, 0.5f);
        njCnkSetEasyMultiLightVector(0.0f, -0.3f, -0.8f);
        njCnkSetEasyMultiLightSwitch(1, 1);
        njCnkSetEasyMultiLightColor(2, 0.35f, 0.3f, 0.5f);
        njCnkSetEasyMultiLightPoint(2, (M(f32, M(s32, v20, 0x8), 0x8) + (njSin((((*(s32 *)(*(s32 *)btlFrameCountPtr)) & 127) * 0x200)) * 384.0f)), 3.2e+02f, (M(f32, M(s32, v20, 0x8), 0x10) + (njCos((((*(s32 *)(*(s32 *)btlFrameCountPtr)) & 127) * 0x200)) * 384.0f)));
        njCnkSetEasyMultiLightRange(2, 64.0f, 768.0f);
        njCnkSetEasyMultiLightSwitch(2, 1);
        njCnkSetEasyMultiAmbient(0.4f, 0.4f, 0.4f);
        njCnkSetEasyMultiLightMatrices();
        njSetTexture(M(s32, v20, 0x14));
        njCnkSetEasyMultiLight(3);
        njCnkSetEasyMultiLightSwitch(1, 0);
        njCnkSetEasyMultiLightColor(2, 0.1f, 0.2f, 0.5f);
        njCnkSetEasyMultiLightPoint(2, M(f32, M(s32, v20, 0x10), 0x8), 32.0f, M(f32, M(s32, v20, 0x10), 0x10));
        njCnkSetEasyMultiLightRange(2, 64.0f, 1024.0f);
        njCnkSetEasyMultiLightSwitch(2, 1);
        njCnkSetEasyMultiLightColor(3, 0.3f, 0.2f, 0.5f);
        njCnkSetEasyMultiLightPoint(3, M(f32, M(s32, v20, 0x10), 0x8), -2e+02f, M(f32, M(s32, v20, 0x10), 0x10));
        njCnkSetEasyMultiLightRange(3, 128.0f, 1024.0f);
        njCnkSetEasyMultiLightSwitch(3, 1);
        njCnkSetEasyMultiAmbient(0.7f, 0.7f, 0.7f);
        njCnkSetEasyMultiLightMatrices();
        njSetTexture(M(s32, v20, 0x18));
        njCnkEasyMultiDrawObject(M(s32, v20, 0x10));
        v10 = v14 = v18 = v1C = 1.0f;
        njSetConstantMaterial(((u8 *)&v10));
        njControl3D(0x100);
    }
    FxMod17FElementsDraw((v20 + 32));
    DrawViewSet(0);
}
