#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlEnemiesLeftPtr[];
extern u8 btlChrParamsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01030FD8(s32, s32);

void BtlMod103Move133Proc(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, a0, 0xcc) = 0.033333335f;
            M(s32, a0, 0x248) = M(s32, a0, 0x244);
            M(s32, a0, 0xe4) = 0;
            if (!((M(s32, a0, 0x28) == M(s32, v8, 0x40)) || (M(s32, a0, 0x28) == M(s32, v8, 0x44)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x40);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x78);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
            }
            M(s32, a0, 0x54)++;
        case 1:
        case 2:
            if (*(s32 *)(*(s32 *)btlEnemiesLeftPtr) <= 0) {
                M(Block12, a0, 140) = M(Block12, a0, 128);
                BtlUnitSetState(a0, 131);
                return;
            }
            BtlUnitTurnToTarget(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(f32, a0, 0xc8) <= 0.0f) {
                if (!(!(M(s32, a0, 0x58) < 4) || ((M(s32, a0, 0x1c0)) & 8))) {
                    M(s32, a0, 0xc0) = 1;
                    M(f32, a0, 0xc8) = (((f32)(M(s16, ((s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)btlChrParamsPtr)))[*(s32 *)v8]) - 80), 0x14))) * 0.0001f);
                    BtlUnitSetState(a0, 128);
                    M(Block12, a0, 140) = M(Block12, a0, 128);
                    return;
                }
                M(f32, a0, 0xc8) = M(f32, a0, 0xcc) = 0.0f;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0x100;
            if ((M(s32, a0, 0x64)) & 0x200) {
                if (njSqrt((((M(f32, v4, 0x80) - M(f32, a0, 0x80)) * (M(f32, v4, 0x80) - M(f32, a0, 0x80))) + ((M(f32, v4, 0x88) - M(f32, a0, 0x88)) * (M(f32, v4, 0x88) - M(f32, a0, 0x88))))) > (M(f32, v4, 0x70) + 5e+02f)) {
                    FxAfterimageSnapshot(a0, 0, 1.0f, 1.0f, 1.0f);
                    SePlay(27, (a0 + 128));
                    M(s32, a0, 0xc) = 0;
                    M(s32, a0, 0x4c) = 0;
                }
            }
            M(s32, a0, 0x28) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            FxTraceStopAll(*(s32 *)a0);
            M(f32, a0, 0x108) = M(f32, a0, 0x10c) = 0.0f;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 16) {
                if (M(s32, a0, 0x4c) >= 14) {
                    M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, v4, 0x80) - M(f32, a0, 0x80)), (M(f32, v4, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
                    vC = (njSqrt((((M(f32, v4, 0x80) - M(f32, a0, 0x80)) * (M(f32, v4, 0x80) - M(f32, a0, 0x80))) + ((M(f32, v4, 0x88) - M(f32, a0, 0x88)) * (M(f32, v4, 0x88) - M(f32, a0, 0x88))))) - (M(f32, v4, 0x70) + 5e+02f));
                    njPushMatrixEx();
                    vC = (vC * 0.1f);
                    v10 = 0;
                    while (v10 < 10) {
                        BtlUnitMoveClamped(a0, (njSin(M(s32, a0, 0xa8)) * vC), (njCos(M(s32, a0, 0xa8)) * vC));
                        v10 = (v10 + 1);
                    }
                    njPopMatrixEx();
                    FxAfterimageSnapshot(a0, 0, 1.0f, 1.0f, 1.0f);
                    M(s32, a0, 0x54)++;
                }
            } else {
                if (BtlUnitMoveToward(a0, (v4 + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), (M(f32, v4, 0x70) + 5e+02f), 3)) {
                    M(f32, a0, 0x108) = ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f));
                    if (12.0f < M(f32, a0, 0x108)) {
                        M(f32, a0, 0x108) = 12.0f;
                    }
                    M(f32, a0, 0x10c) = (M(f32, a0, 0x108) * 0.0625f);
                    M(s32, a0, 0x54)++;
                }
                M(s32, a0, 0x6c)--;
                if (M(s32, a0, 0x6c) <= 0) {
                    FxFailLabelShow(a0, (((f32)(M(s16, ((s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)btlChrParamsPtr)))[*(s32 *)v8]) - 80), 0x14))) * 0.0001f));
                }
            }
            break;
        case 2:
            M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 1);
            if (M(s32, a0, 0x244) < 3) {
                M(s32, a0, 0x28) = M(s32, v8, 0x60);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x98);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            } else if (M(s32, a0, 0x244) == 3) {
                M(s32, a0, 0x28) = M(s32, v8, 0x64);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x9c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            } else {
                M(s32, a0, 0x28) = M(s32, v8, 0x68);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0xa0);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            BtlMotionSetTime(a0, M(f32, a0, 0xe4));
            M(s32, a0, 0x54)++;
        case 3:
            if (M(f32, a0, 0xc) < 1.0f) {
                M(f32, a0, 0xc) = (M(f32, a0, 0xc) + 0.0625f);
                if (1.0f < M(f32, a0, 0xc)) {
                    M(f32, a0, 0xc) = 1.0f;
                }
            }
            BtlUnitTurnToTarget(a0);
            BtlUnitMoveDir(a0, M(s32, a0, 0xa8), M(f32, a0, 0x108), 3);
            M(f32, a0, 0x108) = (M(f32, a0, 0x108) - M(f32, a0, 0x10c));
            if (M(f32, a0, 0x108) < 0.0f) {
                M(s32, a0, 0x108) = 0;
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_01030FD8(a0, 0);
                M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffffe);
                M(s32, a0, 0x248)--;
                if (M(s32, a0, 0x248) <= 0) {
                    M(s32, a0, 0xc0) = 1;
                    M(f32, a0, 0xc8) = (((f32)(M(s16, ((s32)((u8 *)&((struct { u8 b[80]; } *)(*(s32 *)(*(s32 *)btlChrParamsPtr)))[*(s32 *)v8]) - 80), 0x14))) * 0.0001f);
                } else {
                    M(f32, a0, 0xe4) = BtlMotionKeyTime(a0, 4, 0);
                }
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x54) = 1;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x248) <= 0) {
            if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) == M(f32, a0, 0x40))) {
                if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                    BtlFindOpenSpots(((u8 *)v20), 1);
                    M(f32, a0, 0x8c) = v20[0];
                    M(f32, a0, 0x94) = v20[1];
                }
                BtlUnitSetState(a0, 128);
            }
        } else {
            BtlUnitTurnToTarget(a0);
            if (!(M(s32, a0, 0x54)) || (M(f32, a0, 0x38) >= M(f32, a0, 0xe4))) {
                if (*(s32 *)(*(s32 *)btlEnemiesLeftPtr) <= 0) {
                    BtlUnitSetState(a0, 128);
                } else {
                    M(s32, a0, 0x50) = 1;
                    M(s32, a0, 0x54) = 2;
                }
            }
        }
        break;
    }
}
