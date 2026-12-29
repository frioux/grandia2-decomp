#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01160F28(s32);
extern s32 func_011610E0(s32);

void BtlMod116Move1Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    s32 v30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
    f32 v40[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x118) = BattleAlloc(72);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x44) = 1;
            CameraStart(5, 64, a0, 0);
            M(s32, a0, 0x54)++;
        case 1:
            func_01160F28(a0);
            BtlUnitTurnToTarget(a0);
            if (((M(s32, a0, 0x4c) >= 65) && !(M(s32, v4, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 2e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v4, 0x3c);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x40);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            *(f32 *)v4 = njSqrt((((M(f32, a0, 0x80) - M(f32, vC, 0x80)) * (M(f32, a0, 0x80) - M(f32, vC, 0x80))) + ((M(f32, a0, 0x88) - M(f32, vC, 0x88)) * (M(f32, a0, 0x88) - M(f32, vC, 0x88)))));
            M(s32, v4, 0x4) = ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88))))) * 65536.0) / 6.283184));
            M(s32, v4, 0x8) = 0;
            v10 = 0;
            while (v10 < 12) {
                ((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, a0, 0x54)++;
        case 1:
            if (0.0f < M(f32, a0, 0x40)) {
                M(s32, v4, 0x8) = ((M(s32, v4, 0x8)) + 0x100);
                if (0x10000 < M(s32, v4, 0x8)) {
                    M(s32, v4, 0x8) = 0x10000;
                }
                M(f32, a0, 0x80) = (M(f32, vC, 0x80) + ((njSin(((M(s32, v4, 0x4)) - (M(s32, v4, 0x8)))) * *(f32 *)v4) * (((njSin(((M(s32, v4, 0x8)) * 3)) * njSin(M(s32, v4, 0x8))) * 0.25f) + 1.0f)));
                M(f32, a0, 0x88) = (M(f32, vC, 0x88) + ((njCos(((M(s32, v4, 0x4)) - (M(s32, v4, 0x8)))) * *(f32 *)v4) * (((njSin(((M(s32, v4, 0x8)) * 3)) * njSin(M(s32, v4, 0x8))) * 0.25f) + 1.0f)));
                if (!((M(s32, a0, 0x4c)) & 7)) {
                    PtclBtlDustSpawn(1, M(f32, a0, 0x80), M(f32, a0, 0x88), 0);
                }
            }
            v14 = *(s32 *)btlUnitsPtr;
            if (*(s32 *)v8 == 14) {
                v30 = UnitPartPosition(*(s32 *)a0, 17);
            } else {
                v30 = UnitPartPosition(*(s32 *)a0, 12);
            }
            v20[0] = M(f32, a0, 0x80);
            v20[1] = M(f32, a0, 0x88);
            v20[2] = (*(f32 *)v30 + (njSin(((s32)((((double)(atan2f((*(f32 *)v30 - M(f32, a0, 0x80)), (M(f32, v30, 0x8) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184))) * M(f32, v30, 0xc)));
            v20[3] = (M(f32, v30, 0x8) + (njCos(((s32)((((double)(atan2f((*(f32 *)v30 - M(f32, a0, 0x80)), (M(f32, v30, 0x8) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184))) * M(f32, v30, 0xc)));
            v10 = 0;
            for (; v10 < 12; v10 = (v10 + 1), v14 = (v14 + 0x254)) {
                if (((M(s32, v14, 0x48) >= 64) && ((M(s32, v14, 0x8)) & 16))) {
                    if (*(s32 *)v14 == *(s32 *)a0) continue;
                    v40[0] = M(f32, v14, 0x80);
                    v40[1] = M(f32, v14, 0x88);
                    v40[2] = M(f32, v14, 0x70);
                    if (BtlCircleSegIntersect(0, ((u8 *)v40), ((u8 *)v20))) {
                        if (!(((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[v10].a)) {
                            v30 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
                            if (M(s8, v30, 0x33) > 0) {
                                UnitHitReaction(v14, M(s32, v14, 0xa8), 0.0f, ((((M(s8, v30, 0x32)) + 1) << 8) + 3));
                            } else {
                                UnitHitReaction(v14, M(s32, v14, 0xa8), 0.0f, 3);
                            }
                        }
                        ((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 1;
                    } else {
                        ((struct { u8 pad[12]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0;
                    }
                }
            }
            if (((M(f32, a0, 0x38) == M(f32, a0, 0x40)) && (0xffff < M(s32, v4, 0x8)))) {
                BtlUnitHitAreaTargets(a0, 0);
                BtlMotionSetTime(a0, (M(f32, a0, 0x44) + 0.5f));
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
        }
        break;
    case 4:
        CameraStart(1, 64, 0, 0);
        M(s32, a0, 0x28) = M(s32, v8, 0x2c);
        M(s32, a0, 0x2c) = M(s32, v8, 0x40);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
            BtlFindOpenSpots(((u8 *)v40), 1);
            M(f32, a0, 0x8c) = v40[0];
            M(f32, a0, 0x94) = v40[1];
        }
        BtlEnemyStartRecovery(a0);
        func_011610E0(a0);
        break;
    }
}
