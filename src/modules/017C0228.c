#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_017C0058(s32, s32);
extern s32 func_017C0778();
extern s32 BtlMod17CCameraShot();

void func_017C0228(s32 a0) {
    s32 pad4;
    s32 v8;
    s32 vC;
    f32 v10;
    v8 = M(s32, a0, 0x14);
    vC = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a0, 0x18), 0x58)) * 0x254));
    switch (M(s32, a0, 0x8)) {
    case 0:
        *(s32 *)v8 = 1;
        M(s32, v8, 0x4) = 0;
        M(s32, a0, 0x24) = func_017C0778;
        M(s32, a0, 0xc) = 0;
        CameraStart(2, 128, M(s32, a0, 0x18), 0);
        M(s32, a0, 0x8)++;
    case 1:
    case 2:
        func_017C0058(a0, v8);
        if (M(s32, a0, 0xc) == 64) {
            CameraStart(0, 120, vC, BtlMod17CCameraShot);
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
        }
        if (!((M(s32, a0, 0x8) != 2) || *(s32 *)v8)) {
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, M(s32, v8, 0x8), 0x8) = 0;
        M(f32, M(s32, v8, 0x8), 0xc) = 0.5f;
        M(s32, M(s32, v8, 0x8), 0x10) = 0;
        M(s32, a0, 0xc) = -1;
        M(s32, a0, 0x8)++;
    case 4:
        M(s32, M(s32, v8, 0x8), 0x18) = ((M(s32, M(s32, v8, 0x8), 0x18)) + 0x200);
        ModelTreeScrollUv(M(s32, v8, 0x8), 4, -2);
        if (M(s32, a0, 0xc) < 32) {
            if (M(f32, v8, 0x4) < 1.0f) {
                M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.05f);
                v10 = (1.0f - M(f32, v8, 0x4));
                v10 = (v10 * v10);
                M(f32, M(s32, v8, 0x8), 0x20) = M(f32, M(s32, v8, 0x8), 0x28) = (((v10 * 8.0f) + 1.0f) * 6.0f);
                M(f32, M(s32, v8, 0x8), 0x24) = (M(f32, v8, 0x4) * M(f32, v8, 0x4));
            } else {
                M(f32, v8, 0x4) = M(f32, M(s32, v8, 0x8), 0x20) = M(f32, M(s32, v8, 0x8), 0x28) = 6.0f;
                M(f32, M(s32, v8, 0x8), 0x24) = 1.0f;
            }
        } else if (M(s32, a0, 0xc) < 224) {
            if (M(s32, a0, 0xc) == 192) {
                M(s32, M(s32, a0, 0x18), 0x50)++;
                M(s32, M(s32, a0, 0x18), 0x54) = 0;
            } else if (M(s32, a0, 0xc) == 223) {
                BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
            }
        } else if (M(s32, a0, 0xc) < 0x100) {
            if (0.0f < M(f32, v8, 0x4)) {
                M(f32, v8, 0x4) = (M(f32, v8, 0x4) - 0.05f);
            } else {
                M(s32, v8, 0x4) = 0;
            }
        } else {
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
        njReleaseTexture(M(s32, v8, 0xc));
        BattleFree(M(s32, v8, 0xc));
        BattleFree(M(s32, v8, 0x8));
        BattleFree(M(s32, a0, 0x14));
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        CameraStart(1, 64, 0, 0);
        break;
    }
}
