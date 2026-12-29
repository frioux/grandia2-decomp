#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlFlareStrengthPtr[];

void FxMod146MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    switch (M(s32, v14, 0x14)) {
    case 0:
        break;
    case 1:
        if (a1 >= 68) {
            M(s32, v14, 0x14)++;
            M(s32, v14, 0x20) = 0;
            BtlUnitsSetSpeed(M(s32, v10, 0x18), 7, 0.0f);
            *(s32 *)(*(s32 *)btlFlareStrengthPtr) = 0;
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
        }
        break;
    case 2:
        if (a1 >= 210) {
            M(s32, v14, 0x14)++;
            M(s32, v10, 0xc) = 0;
        }
        break;
    case 3:
        switch (a1) {
        case 231:
        case 239:
        case 244:
        case 248:
        case 253:
        case 0x101:
            BtlCamShakeStart(20, 5.0f, 0.0f, 5.0f, 0.0f, 1);
            UnitHitReaction((((M(s32, M(s32, v10, 0x18), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), 0.0f, 0x103);
            break;
        }
        if (a1 >= 0x101) {
            M(s32, v14, 0x14)++;
        }
        break;
    case 4:
        switch (a1) {
        case 0x105:
        case 0x109:
        case 0x10d:
        case 0x111:
        case 0x115:
        case 0x117:
        case 0x119:
        case 0x11c:
        case 0x11f:
        case 0x120:
        case 0x123:
        case 0x125:
        case 0x127:
        case 0x12a:
            BtlCamShakeStart(15, 1e+01f, 0.0f, 1e+01f, 0.0f, 1);
            if (((((f32)(syRand())) / 32768.0f) < 0.9f)) {
                UnitHitReaction((((M(s32, M(s32, v10, 0x18), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), 0.0f, 0x103);
            }
            break;
        }
        if (a1 >= 0x12a) {
            M(s32, v14, 0x28) = 0;
            BtlCamShakeStart(28, 0.5f, 0.0f, 0.5f, 0.0f, 1);
            M(s32, v14, 0x14)++;
        }
        break;
    case 5:
        if (a1 >= 0x136) {
            M(s32, v14, 0x14)++;
            BtlCamShakeStart(52, 15.0f, 0.0f, 15.0f, 0.0f, 1);
            BtlUnitHitAreaTargets(M(s32, v10, 0x18), 0);
        }
        break;
    }
}
