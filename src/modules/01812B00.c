#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01810878(s32, s32);

void func_01812B00(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x14);
    if (*(s32 *)v4) {
        func_01810878(v4, v4);
    }
    njFogDisable();
    vC = *(s32 *)btlUnitsPtr;
    v10 = (v4 + 120);
    njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
    njCnkSetEasyLightIntensity(0.0f, 1.0f);
    njCnkSetEasyLight(0.0f, 1.0f, 0.0f);
    njSetTexture(M(s32, v4, 0xac));
    v8 = 0;
    while (v8 < 12) {
        if (*(s32 *)v10 >= 2) {
            M(f32, M(s32, v4, 0xa8), 0x8) = M(f32, vC, 0x80);
            M(s32, M(s32, v4, 0xa8), 0xc) = 0;
            M(f32, M(s32, v4, 0xa8), 0x10) = M(f32, vC, 0x88);
            M(s32, M(s32, v4, 0xa8), 0x18) = M(s32, vC, 0xa8);
            njCnkEasyDrawObject(M(s32, v4, 0xa8));
        }
        v8 = (v8 + 1);
        vC = (vC + 0x254);
        v10 = (v10 + 4);
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
    DrawViewSet(0);
}
