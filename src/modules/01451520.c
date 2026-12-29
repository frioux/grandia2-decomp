#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];
extern u8 D_01452E90[];
extern s32 func_01452208(s32);
extern s32 func_01452460(s32);
extern s32 func_01452958(s32);

void func_01451520(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    s32 v20;
    s32 v24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    f32 v40;
    s32 v44;
    s32 v48;
    s32 v4C;
    f32 v50[4];
    s32 v60[4];
    v4 = M(s32, a0, 0x14);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    njSetTexture(M(s32, v4, 0x8));
    M(f32, M(s32, v4, 0x4), 0x20) = (M(f32, M(s32, v4, 0x4), 0x28) = M(f32, v4, 0x27c));
    M(f32, M(s32, v4, 0x4), 0x24) = M(f32, v4, 0x280);
    njCnkSetEasyMultiLight(3);
    njCnkSetEasyMultiLightSwitch(1, 0);
    njCnkSetEasyMultiAmbient(0.0f, 0.0f, 0.0f);
    v10[0] = M(f32, M(s32, v4, 0x4), 0x8) - M(f32, (*((s32 *) btlCameraShotPtr)), 0x20);
    v10[1] = M(f32, M(s32, v4, 0x4), 0xc) - M(f32, (*((s32 *) btlCameraShotPtr)), 0x24);
    v10[2] = M(f32, M(s32, v4, 0x4), 0x10) - M(f32, (*((s32 *) btlCameraShotPtr)), 0x28);
    njUnitVector((u8 *) v10);
    njCnkSetEasyMultiLightColor(2, M(f32, v4, 0x284) * 0.5f, M(f32, v4, 0x284) * 0.5f, M(f32, v4, 0x284) * 0.5f);
    njCnkSetEasyMultiLightColor(3, M(f32, v4, 0x284) * 0.5f, M(f32, v4, 0x284) * 0.5f, M(f32, v4, 0x284) * 0.5f);
    njCnkSetEasyMultiLightPoint(2, M(f32, M(s32, v4, 0x4), 0x8) + (v10[0] * 4096.0f), M(f32, M(s32, v4, 0x4), 0xc) + (v10[1] * 4096.0f), M(f32, M(s32, v4, 0x4), 0x10) + (v10[2] * 4096.0f));
    njCnkSetEasyMultiLightRange(2, 8192.0f, 8192.0f);
    njCnkSetEasyMultiLightPoint(3, M(f32, M(s32, v4, 0x4), 0x8) - (v10[0] * 4096.0f), M(f32, M(s32, v4, 0x4), 0xc) - (v10[1] * 4096.0f), M(f32, M(s32, v4, 0x4), 0x10) - (v10[2] * 4096.0f));
    njCnkSetEasyMultiLightRange(3, 8192.0f, 8192.0f);
    njCnkSetEasyMultiLightSwitch(2, 1);
    njCnkSetEasyMultiLightSwitch(3, 1);
    njCnkSetEasyMultiLightMatrices();
    njCnkEasyMultiDrawObject(M(s32, v4, 0x4));
    if (0.0f < M(f32, v4, 0x2ec)) {
        v24 = v4 + 0x28c;
        v50[1] = (v50[2] = (v50[3] = 1.0f));
        v50[0] = M(f32, v4, 0x284) * 0.75f;
        njSetConstantMaterial((u8 *) v50);
        v48 = v4 + 0x1a8;
        v4C = D_01452E90;
        v44 = -M(s32, (*((s32 *) btlCameraShotPtr)), 0x34);
        v30[1] = M(f32, v4, 0x2f0) * 2e+02f;
        v30[3] = M(f32, v4, 0x2ec);
        v40 = M(f32, v4, 0x2f0);
        v20 = 0;
        while (v20 < 12) {
            v30[0] = *((f32 *) v24);
            v30[2] = M(f32, v24, 0x4);
            njDrawSprite3D((u8 *) v30, ((s32) ((u8 *) (&((struct {
                struct {
                    u8 b[4];
                } e[1];
            } *) (M(s32, v4, 0x2f4) / 2))->e[v20]))) & 15, 51);
            v20 = v20 + 1;
            v24 = v24 + 8;
        }
        v50[0] = (v50[1] = (v50[2] = (v50[3] = 1.0f)));
        njSetConstantMaterial((u8 *) v50);
    }
    func_01452208(v4);
    if (M(s32, v4, 0x478) >= 0) {
        BtlKeyListAlloc12((u8 *) v60, 4);
        njSetTexture(v4 + 224);
        njSetTextureNum(16);
        *((s32 *) v60[1]) = (*((s32 *) (v60[1] + 4)) = (*((u32 *) (v60[1] + 8)) = (*((u32 *) (v60[1] + 12)) = 0xffffffff)));
        M(s8, v60[1], 0x3) = (M(s8, (v60[1] + 4), 0x3) = (M(s8, (v60[1] + 8), 0x3) = (M(s8, (v60[1] + 12), 0x3) = (s16) ((M(f32, v4, 0x47c) * 96.0f) + 96.0f))));
        *((s16 *) v60[2]) = 0;
        M(s16, v60[2], 0x2) = 0;
        *((s16 *) (v60[2] + 4)) = 255;
        M(s16, (v60[2] + 4), 0x2) = 0;
        *((s16 *) (v60[2] + 8)) = 0;
        M(s16, (v60[2] + 8), 0x2) = 255;
        *((s16 *) (v60[2] + 12)) = 255;
        M(s16, (v60[2] + 12), 0x2) = 255;
        *((f32 *) v60[0]) = M(f32, M(s32, v4, 0x4), 0x8) - (M(f32, v4, 0x47c) * 1.2e+03f);
        M(f32, v60[0], 0x4) = 0.2f;
        M(f32, v60[0], 0x8) = M(f32, M(s32, v4, 0x4), 0x10) - (M(f32, v4, 0x47c) * 1.2e+03f);
        *((f32 *) (v60[0] + 12)) = M(f32, M(s32, v4, 0x4), 0x8) + (M(f32, v4, 0x47c) * 1.2e+03f);
        M(f32, (v60[0] + 12), 0x4) = 0.2f;
        M(f32, (v60[0] + 12), 0x8) = M(f32, M(s32, v4, 0x4), 0x10) - (M(f32, v4, 0x47c) * 1.2e+03f);
        *((f32 *) (v60[0] + 24)) = M(f32, M(s32, v4, 0x4), 0x8) - (M(f32, v4, 0x47c) * 1.2e+03f);
        M(f32, (v60[0] + 24), 0x4) = 0.2f;
        M(f32, (v60[0] + 24), 0x8) = M(f32, M(s32, v4, 0x4), 0x10) + (M(f32, v4, 0x47c) * 1.2e+03f);
        *((f32 *) (v60[0] + 36)) = M(f32, M(s32, v4, 0x4), 0x8) + (M(f32, v4, 0x47c) * 1.2e+03f);
        M(f32, (v60[0] + 36), 0x4) = 0.2f;
        M(f32, (v60[0] + 36), 0x8) = M(f32, M(s32, v4, 0x4), 0x10) + (M(f32, v4, 0x47c) * 1.2e+03f);
        njDrawTriangle3D((u8 *) v60, 2, 0x80000062);
        BtlKeyListFree12((u8 *) v60);
    }
    if (0.0f < M(f32, v4, 0x484)) {
        func_01452460(v4);
    }
    func_01452958(v4);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
    DrawViewSet(0);
}
