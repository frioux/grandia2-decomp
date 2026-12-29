#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_01450108(s32);
extern s32 func_014507C8(s32);
extern s32 func_01451520();
extern s32 FxMod145Spawn(s32);
extern s32 func_01452130(s32);
extern s32 func_01452330(s32);
extern s32 FxMod145Spawn2(s32, s32);
extern s32 func_014526F8(s32);
extern s32 BtlMod145CameraShot();

void FxMod145Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    v4 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v4 = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, v4, 0x478) = -1;
        M(f32, v4, 0x480) = M(f32, v4, 0x484) = 0.0f;
        CameraStart(0, 0x200, M(s32, a0, 0x18), BtlMod145CameraShot);
        M(s32, a0, 0x8)++;
    case 1:
        func_01450108(v4);
        if (!(*(s32 *)v4)) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        break;
    case 3:
        M(s32, a0, 0x24) = func_01451520;
        v8 = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254));
        M(f32, M(s32, v4, 0xc), 0x8) = M(f32, M(s32, v4, 0x4), 0x8) = M(f32, v8, 0x80);
        M(f32, M(s32, v4, 0xc), 0xc) = M(f32, M(s32, v4, 0x4), 0xc) = 0.0f;
        M(f32, M(s32, v4, 0xc), 0x10) = M(f32, M(s32, v4, 0x4), 0x10) = M(f32, v8, 0x88);
        M(f32, v4, 0x484) = 0.25f;
        M(s32, v4, 0x488) = 0;
        M(s32, a0, 0xc) = 0;
        M(f32, v4, 0x27c) = M(f32, v4, 0x280) = 0.0f;
        M(s32, v4, 0x284) = 0;
        M(f32, v4, 0x2ec) = M(f32, v4, 0x2f0) = 0.2f;
        M(s32, v4, 0x2f4) = 0;
        M(s32, v4, 0x478) = EnvLightAlloc(0x50000);
        EnvLightSetPosition(M(s32, v4, 0x478), M(f32, M(s32, v4, 0x4), 0x8), 128.0f, M(f32, M(s32, v4, 0x4), 0x10));
        EnvLightSetColor(M(s32, v4, 0x478), 1.0f, 5.0f, 2.0f, 0.8f);
        EnvShadowSetLightSlot(M(s32, v4, 0x478));
        SePlayHeld(0x19e, ((M(s32, v4, 0x4)) + 8));
        M(s32, a0, 0x8)++;
    case 4:
        if (M(s32, a0, 0xc) < 20) {
            M(f32, v4, 0x27c) = (M(f32, v4, 0x27c) + (0.06f - (((f32)(M(s32, a0, 0xc))) * 0.0025f)));
            M(f32, v4, 0x280) = (M(f32, v4, 0x280) + 0.01f);
            M(f32, v4, 0x2ec) = (M(f32, v4, 0x2ec) + 0.04f);
            M(f32, v4, 0x2f0) = (M(f32, v4, 0x2f0) + 0.04f);
            if (M(s32, a0, 0xc) == 19) {
                M(f32, v4, 0x288) = (1.0f / ((1.0f - M(f32, v4, 0x27c)) * 1e+02f));
            }
        } else {
            M(f32, v4, 0x27c) = (M(f32, v4, 0x27c) + 0.01f);
            M(f32, v4, 0x280) = ((njSin(((s32)(((f32)(((M(s32, a0, 0xc)) - 20) * 0x4000)) * M(f32, v4, 0x288)))) * 0.8f) + 0.2f);
            if (1.0f <= M(f32, v4, 0x27c)) {
                M(f32, v4, 0x27c) = M(f32, v4, 0x280) = 1.0f;
                M(s32, a0, 0x8)++;
            }
            if (M(s32, a0, 0xc) == 26) {
                SePlayHeld(0x19d, ((M(s32, v4, 0x4)) + 8));
            }
            if (M(s32, a0, 0xc) == 40) {
                SePlayHeld(0x19c, ((M(s32, v4, 0x4)) + 8));
            }
        }
        EnvShadowSetLightBlend(M(f32, v4, 0x27c));
        M(f32, v4, 0x284) = (M(f32, v4, 0x27c) * 2.0f);
        if (1.0f < M(f32, v4, 0x284)) {
            M(f32, v4, 0x284) = 1.0f;
        }
        M(s32, M(s32, v4, 0x4), 0x18) = ((M(s32, M(s32, v4, 0x4), 0x18)) - 0x800);
        ModelTreeScrollUv(M(s32, v4, 0x4), -16, -4);
        M(s32, v4, 0x2f4)++;
        vC = (v4 + 0x28c);
        v8 = 0;
        while (v8 < 12) {
            *(f32 *)vC = (((M(f32, v4, 0x27c) * 5e+02f) * njSin((v8 * 0x1555))) + M(f32, M(s32, v4, 0x4), 0x8));
            M(f32, vC, 0x4) = (((M(f32, v4, 0x27c) * 5e+02f) * njCos((v8 * 0x1555))) + M(f32, M(s32, v4, 0x4), 0x10));
            v8 = (v8 + 1);
            vC = (vC + 8);
        }
        break;
    case 5:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 6:
        if (M(s32, a0, 0xc) >= 160) {
            M(f32, v4, 0x284) = (M(f32, v4, 0x284) - 0.03125f);
            M(f32, v4, 0x280) = (3.0f - (njSin(((s32)(M(f32, v4, 0x284) * 16384.0f))) * 2.0f));
            if (M(f32, v4, 0x284) <= 0.0f) {
                M(f32, v4, 0x284) = M(f32, v4, 0x280) = 0.0f;
                M(s32, a0, 0x8)++;
            }
            EnvShadowSetLightBlend(M(f32, v4, 0x284));
        } else {
            if (!((M(s32, a0, 0xc)) & 1)) {
                FxMod145Spawn(v4);
            }
            v10 = (((((((f32)(syRand())) / 32768.0f) - 0.5f) * 175.0f) * 2.0f) + M(f32, M(s32, v4, 0x4), 0x8));
            v14 = (((((f32)(syRand())) / 32768.0f) * 512.0f) * 2.0f);
            v18 = (((((((f32)(syRand())) / 32768.0f) - 0.5f) * 175.0f) * 2.0f) + M(f32, M(s32, v4, 0x4), 0x10));
            FxMod145Spawn2(((u8 *)&v10), v4);
            if (M(s32, a0, 0xc) == 128) {
                M(s32, M(s32, a0, 0x18), 0x50)++;
                M(s32, M(s32, a0, 0x18), 0x54) = 0;
            }
        }
        M(s32, M(s32, v4, 0x4), 0x18) = ((M(s32, M(s32, v4, 0x4), 0x18)) - 0x800);
        ModelTreeScrollUv(M(s32, v4, 0x4), -16, -4);
        M(f32, v4, 0x2f0) = M(f32, v4, 0x280);
        M(s32, v4, 0x2f4)++;
        break;
    case 7:
        BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 8:
        if (M(s32, a0, 0xc) >= 64) {
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            EnvLightFree(M(s32, v4, 0x478));
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            CameraStart(1, 64, 0, 0);
            EnvShadowSetLightBlend(0.0f);
            func_014507C8(v4);
            BattleFree(M(s32, a0, 0x14));
            return;
        }
        break;
    }
    if (*(s32 *)a0) {
        M(f32, v4, 0x47c) = ((((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f) * M(f32, v4, 0x284));
        EnvLightSetIntensity(M(s32, v4, 0x478), M(f32, v4, 0x47c));
        EnvLightSetRange(M(s32, v4, 0x478), 5e+02f, ((M(f32, v4, 0x47c) * 512.0f) + 6.4e+02f));
        func_01452130(v4);
        if (0.0f < M(f32, v4, 0x484)) {
            func_01452330(v4);
        }
        func_014526F8(v4);
    }
}
