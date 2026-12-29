#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 BtlMod19AMovePay(s32);
extern s32 BtlMod19AMoveRelease(s32);

void func_019A23E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    s32 v20;
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x11c);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod19AMovePay(a0))) return;
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (__builtin_fabsf(((f32)BtlUnitTurnToTargetAt(a0, 32, 0x200))) < 4096.0f) {
                M(s32, a0, 0x54)++;
            }
            M(s32, a0, 0x6c)--;
            if (M(s32, a0, 0x6c) <= 0) {
                FxFailLabelShow(a0, (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a)) * 0.0001f));
                BtlMod19AMoveRelease(a0);
            }
            break;
        case 2:
            M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 1);
            M(s32, a0, 0x28) = M(s32, v4, 0x34);
            M(s32, a0, 0x2c) = M(s32, v4, 0x48);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x5c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            vC = 0;
            while (vC < 4) {
                ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v8)->e[vC].a = 1;
                vC = (vC + 1);
            }
            M(s32, a0, 0x54)++;
        case 3:
            if (BtlUnitMoveToward(a0, ((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]) + 128), (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * 2.0f), M(f32, a0, 0x70), 1)) {
                M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffffe);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
                M(s32, a0, 0x54) = 1;
                M(s32, a0, 0x4c) = 0;
                if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                    BtlFindOpenSpots(((u8 *)v10), 1);
                    M(f32, a0, 0x8c) = v10[0];
                    M(f32, a0, 0x94) = v10[1];
                }
                if (njSqrt((((M(f32, a0, 0x80) - M(f32, a0, 0x8c)) * (M(f32, a0, 0x80) - M(f32, a0, 0x8c))) + ((M(f32, a0, 0x88) - M(f32, a0, 0x94)) * (M(f32, a0, 0x88) - M(f32, a0, 0x94))))) < 1e+01f) {
                    M(s32, a0, 0x6c) = 32;
                } else {
                    M(s32, a0, 0x28) = M(s32, v4, 0x2c);
                    M(s32, a0, 0x2c) = M(s32, v4, 0x40);
                    M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
                    M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                }
            } else {
                M(s32, a0, 0x6c)--;
                if (M(s32, a0, 0x6c) <= 0) {
                    FxFailLabelShow(a0, (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)].a)) * 0.0001f));
                    BtlMod19AMoveRelease(a0);
                    return;
                }
            }
            vC = *(s32 *)btlUnitsPtr;
            v20 = 0;
            for (; v20 < 4; v20 = (v20 + 1), vC = (vC + 0x254)) {
                if ((M(s32, vC, 0x48) < 64) || !(((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v8)->e[v20].a)) {
                } else {
                    if (njSqrt((((M(f32, vC, 0x80) - M(f32, a0, 0x80)) * (M(f32, vC, 0x80) - M(f32, a0, 0x80))) + ((M(f32, vC, 0x88) - M(f32, a0, 0x88)) * (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) > (M(f32, a0, 0x70) + M(f32, vC, 0x70))) continue;
                    BtlHitResolve(a0, vC, ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88)))) * 65536.0) / 6.283184)));
                    ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v8)->e[v20].a = 0;
                }
            }
            break;
        }
        break;
    case 1:
        if (!(M(s32, a0, 0x54))) {
            BtlMod19AMoveRelease(a0);
            break;
        }
        if (M(s32, a0, 0x4c) < 32) {
            BtlUnitMoveDir(a0, M(s32, a0, 0xa8), (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * ((((f32)(32 - (M(s32, a0, 0x4c)))) * 0.03125f) + 1.0f)), 1);
        } else if (BtlUnitMoveToward(a0, (a0 + 140), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 1e+01f, 3)) {
            M(s32, a0, 0x6c) = 1;
        }
        M(s32, a0, 0x6c)--;
        if (M(s32, a0, 0x6c) <= 0) {
            BtlMod19AMoveRelease(a0);
        }
        break;
    }
}
