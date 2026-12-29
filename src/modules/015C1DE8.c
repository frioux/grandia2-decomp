#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlUnitMaskPtr[];

void FxMod15CMovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    M(s32, v14, 0x2c) = a1;
    switch (M(s32, v14, 0x14)) {
    case 0:
    case 1:
        if (a1 >= 94) {
            M(s32, v14, 0x14)++;
            movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
        }
        break;
    case 2:
        if (a1 >= 105) {
            M(s32, v14, 0x14)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    case 3:
        if (a1 >= 165) {
            M(s32, v14, 0x14)++;
            BtlCamShakeStart(128, 0.0f, 1.0f, 0.0f, 0.0f, 1);
            BtlCamShakeSetMoviePos(-21.333313f, -16.0f);
        }
        break;
    case 4:
        if (a1 >= 197) {
            M(s32, v14, 0x14)++;
            BtlCamShakeStart(92, 16.0f, 0.0f, 0.0f, 0.0f, 1);
            v1C = 0x1000;
            v20 = *(s32 *)btlUnitsPtr;
            v18 = 1;
            while (((u32)v18 < v1C)) {
                if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v18)) {
                    UnitHitReaction(v20, ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), 0.0f, 1);
                }
                v20 = (v20 + 0x254);
                v18 = (v18 + v18);
            }
        }
        break;
    case 5:
        if (a1 >= 210) {
            M(s32, v14, 0x14)++;
            (*(s32 (**)(s32, s32, s32, s32))BtlFadeStartSlot)(1, 0x7fffe0ff, 0xffe0ff, 96);
        }
        break;
    case 6:
        if (a1 >= 218) {
            M(s32, v14, 0x14)++;
            (*(s32 (**)(s32, s32, s32, s32))BtlFadeStartSlot)(1, 0x55ffe0ff, 0xffe0ff, 64);
            EnvLightFree(M(s32, v14, 0x24));
            EnvLightFree(M(s32, v14, 0x28));
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    case 7:
        if (a1 >= 220) {
            M(s32, v14, 0x14)++;
            BtlUnitHitAreaTargets(M(s32, v10, 0x18), 0);
        }
        break;
    }
    switch (a1) {
    case 17:
        SePlayHeld(0x61a, 0);
        break;
    case 36:
        SePlayHeld(0x61b, 0);
        break;
    case 95:
        SePlayHeld(0x61c, 0);
        break;
    case 100:
        M(s32, v14, 0x30) = SePlayEx(0x61d, 1, 38, 0);
        break;
    case 102:
        M(s32, v14, 0x34) = SePlayEx(0x61d, 1, 196, 0);
        break;
    case 105:
        M(s32, v14, 0x38) = SePlayHeld(0x61d, 0);
        break;
    case 107:
        M(s32, v14, 0x3c) = SePlayEx(0x61d, 1, 54, 0);
        break;
    case 110:
        M(s32, v14, 0x40) = SePlayHeld(0x61d, 0);
        break;
    case 111:
        M(s32, v14, 0x44) = SePlayEx(0x61d, 1, 224, 0);
        break;
    case 154:
        SePlayHeld(0x61e, 0);
        break;
    case 166:
        SePlayHeld(0x61f, 0);
        break;
    case 189:
        SePlayHeld(0x620, 0);
        break;
    case 210:
        v20 = 0;
        while (((u32)v20 < 6)) {
            sdStop(((struct { u8 pad[48]; struct { s32 a; } e[1]; } *)v14)->e[v20].a);
            v20 = (v20 + 1);
        }
        break;
    }
}
