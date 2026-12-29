#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_011E0148(s32);
extern s32 func_011E0430(s32);
extern s32 BtlMod11EDraw();
extern s32 func_011E1550(s32);

void func_011E04F8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!BtlEnemyMoveBegin(a0)) return;
            M(s32, a0, 0x118) = BattleAlloc(0x28c);
            v4 = M(s32, a0, 0x118);
            BtlLightFadeStart(0, 1, 32, 0.25f);
            v10 = 0;
            while (v10 < 12) {
                ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            v10 = (M(s32, a0, 0x58) >= 4 ? 4 : 0);
            while (!(v10 >= (M(s32, a0, 0x58) < 4 ? 4 : 12))) {
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x48) >= 64) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8)) | 16);
                    ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 1;
                }
                v10 = (v10 + 1);
            }
            M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 16);
            ((struct { u8 pad[24]; struct { s32 a; } e[1]; } *)v4)->e[*(s32 *)a0].a = 0;
            if (*(s32 *)v8 == 22) {
                M(s32, v4, 0x48) = 0xfff0d0a0;
                M(s32, v4, 0x4c) = 0xf00000;
            } else {
                M(s32, v4, 0x48) = 0xffb090f0;
                M(s32, v4, 0x4c) = 240;
            }
            M(s32, v4, 0x10) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_011E0148(a0);
            if (!(M(s32, v4, 0x10))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            v14 = (v4 + 80);
            v20[0] = ((M(f32, vC, 0x80) + M(f32, M(s32, M(s32, vC, 0x20), 0x2c), 0x8)) - (M(f32, a0, 0x80) + M(f32, M(s32, M(s32, a0, 0x20), 0x2c), 0x8)));
            v20[1] = ((M(f32, vC, 0x84) + M(f32, M(s32, M(s32, vC, 0x20), 0x2c), 0xc)) - (M(f32, a0, 0x84) + M(f32, M(s32, M(s32, a0, 0x20), 0x2c), 0xc)));
            v20[2] = ((M(f32, vC, 0x88) + M(f32, M(s32, M(s32, vC, 0x20), 0x2c), 0x10)) - (M(f32, a0, 0x88) + M(f32, M(s32, M(s32, a0, 0x20), 0x2c), 0x10)));
            njUnitVector(((u8 *)v20));
            v20[0] = (v20[0] * 4e+01f);
            v20[1] = (v20[1] * 4e+01f);
            v20[2] = (v20[2] * 4e+01f);
            njPushMatrixEx();
            njUnitMatrix(0);
            njRotateY(0, 0x1400);
            v10 = 0;
            while (v10 < 11) {
                M(s32, v14, 0xc) = 0;
                M(s32, v14, 0x30) = 0;
                njCalcVector(0, ((u8 *)v20), (v14 + 16));
                *(f32 *)v14 = ((M(f32, a0, 0x80) + M(f32, M(s32, M(s32, a0, 0x20), 0x2c), 0x8)) + (M(f32, v14, 0x10) * 3.0f));
                M(f32, v14, 0x4) = ((M(f32, a0, 0x84) + M(f32, M(s32, M(s32, a0, 0x20), 0x2c), 0xc)) + (M(f32, v14, 0x14) * 3.0f));
                M(f32, v14, 0x8) = ((M(f32, a0, 0x88) + M(f32, M(s32, M(s32, a0, 0x20), 0x2c), 0x10)) + (M(f32, v14, 0x18) * 3.0f));
                njRotateY(0, -0x400);
                M(s32, v14, 0x1c) = ((s32)((((double)atan2f(M(f32, v14, 0x10), M(f32, v14, 0x18))) * 65536.0) / 6.283184));
                v10 = (v10 + 1);
                v14 = (v14 + 52);
            }
            njPopMatrixEx();
            M(s32, a0, 0x104) = BtlMod11EDraw;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                SePlayHeld(0x594, (a0 + 128));
                M(s32, v4, 0x14) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (!((M(s32, a0, 0x4c)) & 1)) {
                v14 = (s32)((u8 *)&((struct { u8 pad[80]; struct { u8 b[52]; } e[1]; } *)v4)->e[M(s32, v4, 0x14)]);
                M(s32, v14, 0xc)++;
                M(s32, v4, 0x14)++;
                if (!((M(s32, v4, 0x14)) & 1)) {
                    SePlayHeld(0x5a9, (a0 + 128));
                }
                if (M(s32, v4, 0x14) >= 11) {
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
            func_011E1550(a0);
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_011E1550(a0);
            if (M(s32, a0, 0x4c) >= 96) {
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v30), 1);
                M(f32, a0, 0x8c) = v30[0];
                M(f32, a0, 0x94) = v30[1];
            }
            BtlEnemyStartRecovery(a0);
            func_011E0430(a0);
        }
        break;
    }
}
