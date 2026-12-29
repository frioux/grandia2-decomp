#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern s32 BtlMod15DCameraShot();

void FxMod15DMovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    M(s32, v14, 0x34) = a1;
    switch (M(s32, v14, 0x1c)) {
    case 0:
    case 1:
        break;
        break;
    case 2:
        if (a1 >= 132) {
            M(s32, v14, 0x1c)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    case 3:
        if (a1 >= 147) {
            M(s32, v14, 0x1c)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
            v20 = ((*(s32 *)btlUnitsPtr) + 0x1bf0);
            v1C = *(s32 *)btlUnitsPtr;
            v18 = 1;
            while (((u32)v1C < v20)) {
                if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v18)) {
                    UnitHitReaction(v1C, M(s32, v1C, 0xa8), 0.0f, 0);
                }
                v1C = (v1C + 0x254);
                v18 = (v18 + v18);
            }
            M(s32, v14, 0x2c) = EnvLightAlloc(0x10000);
            M(s32, v14, 0x30) = EnvLightAlloc(0x10000);
            EnvLightSetColor(M(s32, v14, 0x2c), 1.0f, 0.5f, 1.0f, 1.0f);
            EnvLightSetColor(M(s32, v14, 0x30), 1.0f, 0.5f, 1.0f, 1.0f);
            EnvLightSetRange(M(s32, v14, 0x2c), 1e+04f, 1e+04f);
            EnvLightSetRange(M(s32, v14, 0x30), 1e+04f, 1e+04f);
            BtlCamShakeStart(248, 0.0f, 0.0f, 0.0f, 4.0f, 1);
            BtlCamShakeSetMoviePos(-21.333344f, -16.0f);
        }
        break;
    case 4:
        if (a1 >= 209) {
            M(s32, v14, 0x1c)++;
            BtlUnitHitAreaTargets(M(s32, v10, 0x18), 0);
            BtlFadeStart(1, 0xc06f7f7f, 0x6f7f7f, 116);
            BtlCamShakeStart(0, 0.0f, 0.0f, 0.0f, 0.0f, 0);
            v20 = ((M(s32, v10, 0x18)) + 0x108);
            *(s32 *)v20 = 116;
            M(f32, v20, 0x4) = 16.0f;
            CameraStart(0, 0, M(s32, v10, 0x18), BtlMod15DCameraShot);
            EnvLightFree(M(s32, v14, 0x2c));
            EnvLightFree(M(s32, v14, 0x30));
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    }
    switch (a1) {
    case 54:
        M(s32, v14, 0x40) = SePlayEx(0x624, 1, 212, 0);
        break;
    case 72:
        M(s32, v14, 0x3c) = SePlayEx(0x623, 1, 44, 0);
        break;
    case 95:
        SePlayHeld(0x626, 0);
        break;
    case 100:
        SePlayHeld(0x625, 0);
        break;
    case 111:
        SePlayHeld(0x627, 0);
        M(s32, v14, 0x44) = SePlayHeld(0x628, 0);
        break;
    case 120:
        if (M(s32, v14, 0x3c) >= 0) {
            sdStop(M(s32, v14, 0x3c));
        }
        if (M(s32, v14, 0x40) >= 0) {
            sdStop(M(s32, v14, 0x40));
        }
        break;
    case 131:
        SePlayHeld(0x629, 0);
        break;
    case 147:
        M(s32, v14, 0x48) = SePlayHeld(0x62a, 0);
        break;
    case 166:
        SePlayHeld(0x62b, 0);
        break;
    case 210:
        if (M(s32, v14, 0x44) >= 0) {
            sdStop(M(s32, v14, 0x44));
        }
        if (M(s32, v14, 0x48) >= 0) {
            sdStop(M(s32, v14, 0x48));
        }
        break;
    case 217:
        SePlayHeld(0x625, 0);
        break;
    }
}
