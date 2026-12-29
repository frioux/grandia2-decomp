#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlChrParamsPtr[];
extern u8 btlUnitBlendPtr[];
extern u8 btlUnitEvadeCounterChancePtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01030FD8(s32, s32);

void BtlMod103Move68Proc(s32 a0) {
    s32 v4;
    f32 v8;
    f32 vC;
    f32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    s32 v30;
    s32 v34;
    v4 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            vC = ((njSin(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+02f) + M(f32, a0, 0x80));
            vC = (vC * vC);
            v8 = ((njCos(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+02f) + M(f32, a0, 0x88));
            vC = (vC + (v8 * v8));
            v10 = ((njSin(((M(s32, a0, 0xa8)) - 0x4000)) * 1e+02f) + M(f32, a0, 0x80));
            v10 = (v10 * v10);
            v8 = ((njCos(((M(s32, a0, 0xa8)) - 0x4000)) * 1e+02f) + M(f32, a0, 0x88));
            v10 = (v10 + (v8 * v8));
            if (vC < v10) {
                M(f32, a0, 0x114) = 2e+01f;
            } else {
                M(f32, a0, 0x114) = -2e+01f;
            }
            ((Block12 *)a0)[22] = M(Block12, a0, 128);
            BtlHudLabelMarkShow(a0);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x28) = M(s32, v4, 0x44);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x7c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if ((M(s32, a0, 0x64)) & 0x100) {
                FxAfterimageSnapshot(a0, 0, 1.0f, 1.0f, 1.0f);
                SePlay(27, (a0 + 128));
                M(s32, a0, 0xc) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                return;
            }
            SePlay(26, (a0 + 128));
            if (0.0f < *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitEvadeCounterChancePtr))[*(s32 *)a0])) {
                if ((((f32)syRand()) / 32768.0f) <= *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitEvadeCounterChancePtr))[*(s32 *)a0])) {
                    M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffff7);
                    M(s32, a0, 0x28) = M(s32, v4, 0x60);
                    M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x98);
                    M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                    M(f32, a0, 0x40) = M(f32, a0, 0x44);
                    M(s32, a0, 0x34) = 0;
                }
            }
            M(s32, a0, 0x54)++;
        case 1:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            if (M(s32, a0, 0x4c) < 16) {
                if (!(!(M(s32, a0, 0x4c) < 6) || ((M(s32, a0, 0x4c)) & 1))) {
                    PtclBtlDustSpawn(2, M(f32, a0, 0x80), M(f32, a0, 0x88), 0);
                }
                BtlUnitMoveDir(a0, ((M(s32, a0, 0xa8)) + 0x4000), (M(f32, a0, 0x114) * (1.0f - njSin(((M(s32, a0, 0x4c)) * 0x400)))), 3);
                if (M(s32, a0, 0x4c) < 4) {
                    *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitBlendPtr))[*(s32 *)a0]) = (((f32)(4 - (M(s32, a0, 0x4c)))) * 0.25f);
                    if (M(s32, a0, 0x4c) == 1) {
                        *(Block12 *)((u8 *)v20) = M(Block12, a0, 128);
                        M(Block12, a0, 128) = ((Block12 *)a0)[22];
                        FxAfterimageSnapshot(a0, 0, 0.0f, 0.2f, 0.5f);
                        M(Block12, a0, 128) = *(Block12 *)((u8 *)v20);
                    }
                }
            }
            if (M(s32, a0, 0x28) != M(s32, v4, 0x44)) {
                if (BtlMotionEventFind(a0, 1, 0) || BtlMotionEventFind(a0, 3, 0)) {
                v30 = M(s32, a0, 0x48);
                M(s32, a0, 0x48) = 133;
                M(s32, a0, 0x58) = M(s32, a0, 0x5c);
                func_01030FD8(a0, 1);
                M(s32, a0, 0x48) = v30;
                M(s32, a0, 0x54)++;
                }
            } else if (M(s32, a0, 0x4c) >= 32) {
                BtlUnitStateResume(a0);
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 4, 0)) {
                BtlUnitStateResume(a0);
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) >= 15) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (0.0f < *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitEvadeCounterChancePtr))[*(s32 *)a0])) {
                if ((((f32)syRand()) / 32768.0f) <= *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)btlUnitEvadeCounterChancePtr))[*(s32 *)a0])) {
                    M(s32, a0, 0x28) = M(s32, v4, 0x6c);
                    M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0xa4);
                    M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                    M(f32, a0, 0x40) = M(f32, a0, 0x44);
                    M(s32, a0, 0x34) = 0;
                    M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
                    v10 = njSqrt((((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80))) + ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))));
                    v30 = ((*(s32 *)(*(s32 *)btlChrParamsPtr)) + 0xffffffb0 + ((*(s32 *)v4) * 80));
                    v10 = (v10 + ((((f32)(M(s16, v30, 0x40))) + M(f32, a0, 0x70)) + M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x70)));
                    njPushMatrixEx();
                    v10 = (v10 * 0.05f);
                    v34 = 0;
                    while (v34 < 20) {
                        BtlUnitMoveClamped(a0, (njSin(M(s32, a0, 0xa8)) * v10), (njCos(M(s32, a0, 0xa8)) * v10));
                        v34 = (v34 + 1);
                    }
                    njPopMatrixEx();
                    goto L923;
                }
            }
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            M(f32, a0, 0x80) = M(f32, a0, 0x8c);
            M(f32, a0, 0x88) = M(f32, a0, 0x94);
            L923:;
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) >= 2) {
                if (M(s32, a0, 0x28) != M(s32, v4, 0x44)) {
                    BtlMotionSetTime(a0, 8.0f);
                }
                FxAfterimageSnapshot(a0, 0, 1.0f, 1.0f, 1.0f);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            BtlUnitMoveDir(a0, 0, 0.0f, 3);
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(f32, a0, 0xc) = (M(f32, a0, 0xc) + 0.0625f);
            if (1.0f < M(f32, a0, 0xc)) {
                M(f32, a0, 0xc) = 1.0f;
                if (M(s32, a0, 0x28) != M(s32, v4, 0x44)) {
                    M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffff7);
                    M(s32, a0, 0x54)++;
                } else {
                    BtlUnitStateResume(a0);
                }
            }
            break;
        case 4:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            if (!BtlMotionEventFind(a0, 1, 0)) {
                if (!BtlMotionEventFind(a0, 3, 0)) goto L1206;
            }
            v34 = M(s32, a0, 0x48);
            M(s32, a0, 0x48) = 134;
            M(s32, a0, 0x58) = M(s32, a0, 0x5c);
            func_01030FD8(a0, 1);
            M(s32, a0, 0x48) = v34;
            M(s32, a0, 0x54)++;
            L1206:;
            break;
        case 5:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                BtlUnitStateResume(a0);
            }
            break;
        }
        break;
    }
}
