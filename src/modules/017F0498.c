#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern s32 func_017F0078(s32);
extern s32 func_017F03C0(s32);
extern s32 func_017F0CE8();
extern s32 BtlMod17FCameraShot();
extern s32 func_017F35C0(s32, s32, s32, s32);
extern s32 func_017F4088(s32);
extern s32 func_017F4118(s32);

void FxMod17FUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    v8 = M(s32, a0, 0x14);
    vC = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254));
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v8, 0x1c) = 1;
        *(s32 *)v8 = 0;
        M(s32, a0, 0x24) = func_017F0CE8;
        M(s32, a0, 0xc) = 0;
        CameraStart(4, 128, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_017F0078(v8);
        if (!(!(M(s32, a0, 0xc) < 65) || (M(s32, a0, 0xc) != 64))) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || M(s32, v8, 0x1c))) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        *(Block12 *)((u8 *)&v10) = M(Block12, vC, 128);
        v14 = 0;
        v4 = -2;
        while (v4 < 3) {
            v20 = njSin((((v4 * 0x1000) + (M(s32, M(s32, a0, 0x18), 0xa8))) + 0x8000));
            v24 = 0.5f;
            v28 = njCos((((v4 * 0x1000) + (M(s32, M(s32, a0, 0x18), 0xa8))) + 0x8000));
            func_017F35C0((v8 + 32), ((u8 *)&v10), ((M(s32, a0, 0x18)) + 128), ((u8 *)&v20));
            v4 = (v4 + 1);
        }
        CameraStart(0, 224, M(s32, a0, 0x18), BtlMod17FCameraShot);
        M(s32, a0, 0x8)++;
    case 4:
        if (!(func_017F4088((v8 + 32)))) {
            M(s32, v8, 0x4) = EnvLightAlloc(0x50000);
            EnvLightSetPosition(M(s32, v8, 0x4), M(f32, vC, 0x80), 1.6e+02f, M(f32, vC, 0x88));
            EnvLightSetColor(M(s32, v8, 0x4), 1.0f, 0.4f, 0.6f, 1.0f);
            EnvLightSetRange(M(s32, v8, 0x4), 3.2e+02f, 6.4e+02f);
            EnvLightSetIntensity(M(s32, v8, 0x4), 1.0f);
            M(f32, M(s32, v8, 0x8), 0x8) = M(f32, M(s32, v8, 0xc), 0x8) = M(f32, M(s32, v8, 0x10), 0x8) = M(f32, vC, 0x80);
            M(f32, M(s32, v8, 0x8), 0xc) = M(f32, M(s32, v8, 0xc), 0xc) = M(f32, M(s32, v8, 0x10), 0xc) = 0.0f;
            M(f32, M(s32, v8, 0x8), 0x10) = M(f32, M(s32, v8, 0xc), 0x10) = M(f32, M(s32, v8, 0x10), 0x10) = M(f32, vC, 0x88);
            M(f32, M(s32, v8, 0x8), 0x20) = M(f32, M(s32, v8, 0xc), 0x20) = M(f32, M(s32, v8, 0x10), 0x20) = M(f32, M(s32, v8, 0x8), 0x24) = M(f32, M(s32, v8, 0xc), 0x24) = M(f32, M(s32, v8, 0x10), 0x24) = M(f32, M(s32, v8, 0x8), 0x28) = M(f32, M(s32, v8, 0xc), 0x28) = M(f32, M(s32, v8, 0x10), 0x28) = 0.0f;
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = -1;
        }
        break;
    case 5:
        *(s32 *)v8 = 1;
        if (M(f32, M(s32, v8, 0x8), 0x20) < 0.8f) {
            M(f32, M(s32, v8, 0x8), 0x20) = (M(f32, M(s32, v8, 0x8), 0x20) + 0.1f);
            M(f32, M(s32, v8, 0x8), 0x24) = (M(f32, M(s32, v8, 0x8), 0x24) + 0.1f);
            M(f32, M(s32, v8, 0x8), 0x28) = (M(f32, M(s32, v8, 0x8), 0x28) + 0.1f);
            M(f32, M(s32, v8, 0xc), 0x20) = (M(f32, M(s32, v8, 0xc), 0x20) + 0.1f);
            M(f32, M(s32, v8, 0xc), 0x24) = (M(f32, M(s32, v8, 0xc), 0x24) + 0.1f);
            M(f32, M(s32, v8, 0xc), 0x28) = (M(f32, M(s32, v8, 0xc), 0x28) + 0.1f);
            M(f32, M(s32, v8, 0x10), 0x20) = (M(f32, M(s32, v8, 0x10), 0x20) + 0.1f);
            M(f32, M(s32, v8, 0x10), 0x24) = (M(f32, M(s32, v8, 0x10), 0x24) + 0.1f);
            M(f32, M(s32, v8, 0x10), 0x28) = (M(f32, M(s32, v8, 0x10), 0x28) + 0.1f);
        }
        if (M(s32, a0, 0xc) >= 128) {
            M(s32, a0, 0xc) = -1;
            M(s32, a0, 0x8)++;
            EnvLightFree(M(s32, v8, 0x4));
        } else if (M(s32, a0, 0xc) == 96) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        break;
    case 6:
        if (M(s32, a0, 0xc) < 32) {
            *(s32 *)v8 = 2;
        } else {
            BtlHitResolve(M(s32, a0, 0x18), vC, ((M(s32, M(s32, a0, 0x18), 0xa8)) + 0x8000));
            *(s32 *)v8 = 0;
            func_017F03C0(v8);
            BattleFree(M(s32, a0, 0x14));
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            CameraStart(1, 64, 0, 0);
        }
        break;
    }
    if (*(s32 *)a0) {
        func_017F4118((v8 + 32));
    }
}
