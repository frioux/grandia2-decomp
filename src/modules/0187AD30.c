#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern s32 BtlMod187MovePay(s32);
extern s32 BtlMod187MoveRelease(s32);
extern s32 BtlMod187MoveFinish(s32);
extern s32 func_0187ABE0(s32);
extern s32 BtlMod187Unit7Attack0Reaction();
extern s32 BtlMod187Unit7Attack0Reaction2();
extern s32 BtlMod187Unit7Attack0Reaction3();
extern s32 BtlMod187Unit7Attack0Reaction4();
extern s32 BtlMod187CameraShot4();
extern s32 BtlMod187CameraShot5();

void func_0187AD30(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    f32 v1C;
    f32 v20;
    v4 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[*(s32 *)(M(s32, a0, 0x11c))]);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x58)]);
    vC = M(s32, a0, 0x118);
    M(Block12, v4, 140) = M(Block12, v4, 128);
    M(Block12, v4, 128) = M(Block12, a0, 128);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if ((M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x48) < 64) || (M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x48) < 64)) {
                v10 = M(s32, v4, 0x120);
                M(s32, v4, 0xc0) = 1;
                M(f32, v4, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v10)->e[M(s32, v4, 0x74)].a)) * 0.0001f);
                BtlMod187MoveRelease(a0);
                break;
            }
            if (!(BtlMod187MovePay(a0))) break;
            M(s32, a0, 0x118) = BattleAlloc(12);
            vC = M(s32, a0, 0x118);
            v10 = M(s32, a0, 0x120);
            v14 = ((s32)((((double)atan2f((M(f32, v8, 0x80) - M(f32, a0, 0x80)), (M(f32, v8, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            if (0x7fff >= ((((s32)((((double)atan2f(M(f32, v8, 0x80), M(f32, v8, 0x88))) * 65536.0) / 6.283184)) - v14) & 0xffff)) {
                M(s32, a0, 0x28) = M(s32, v10, 0x2c);
                M(s32, a0, 0x2c) = M(s32, v10, 0x40);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x54);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            } else {
                M(s32, a0, 0x28) = M(s32, v10, 0x30);
                M(s32, a0, 0x2c) = M(s32, v10, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x58);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            M(s32, v4, 0xa8) = M(s32, a0, 0xa8);
            M(s32, a0, 0x54)++;
        case 1:
            v14 = M(s32, v4, 0x120);
            v20 = njSqrt(((M(f32, v8, 0x80) * M(f32, v8, 0x80)) + (M(f32, v8, 0x88) * M(f32, v8, 0x88))));
            if (v20 < 1.0f) {
                v18 = 0;
                v1C = -6e+02f;
            } else {
                v18 = (M(f32, v8, 0x80) - (M(f32, v8, 0x80) * (6e+02f / v20)));
                v1C = (M(f32, v8, 0x88) - (M(f32, v8, 0x88) * (6e+02f / v20)));
            }
            BtlUnitMoveDir(a0, ((s32)((((double)atan2f((v18 - M(f32, a0, 0x80)), (v1C - M(f32, a0, 0x88)))) * 65536.0) / 6.283184)), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 0);
            if (njSqrt((((v18 - M(f32, a0, 0x80)) * (v18 - M(f32, a0, 0x80))) + ((v1C - M(f32, a0, 0x88)) * (v1C - M(f32, a0, 0x88))))) <= 5e+01f) {
                M(s32, a0, 0x54)++;
            }
        case 2:
            if (!(!(__builtin_fabsf(((f32)BtlUnitTurnToTargetAt(v4, 32, 0x100))) < 4096.0f) || (M(s32, a0, 0x54) != 2))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            CameraStart(0, 128, v4, BtlMod187CameraShot4);
            M(s32, a0, 0x4c) = 0;
            M(s32, vC, 0x8) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_0187ABE0(a0);
            BtlUnitTurnToTargetAt(v4, 32, 0x100);
            M(s32, a0, 0xa8) = M(s32, v4, 0xa8);
            if (!(M(s32, vC, 0x8))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)vC;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, vC, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                if ((M(s32, v8, 0x60)) & 4) {
                    M(f32, a0, 0x10c) = 1.0f;
                } else {
                    M(s32, a0, 0x10c) = 0;
                }
                M(s32, v8, 0x60) = ((M(s32, v8, 0x60)) & 0xfffffffb);
                UnitHitReaction(v8, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                BtlUnitSetReactionHandler(v8, BtlMod187Unit7Attack0Reaction);
                M(f32, a0, 0x108) = 6.0f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                if (M(f32, a0, 0x108) == 6.0f) {
                    UnitHitReaction(v8, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 0);
                    BtlUnitSetReactionHandler(v8, BtlMod187Unit7Attack0Reaction2);
                } else {
                    UnitHitReaction(v8, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                    if (1.0f < M(f32, a0, 0x108)) {
                        if (M(f32, a0, 0x108) == 2.0f) {
                            BtlUnitSetReactionHandler(v8, BtlMod187Unit7Attack0Reaction2);
                        } else {
                            BtlUnitSetReactionHandler(v8, BtlMod187Unit7Attack0Reaction3);
                        }
                    } else {
                        BtlUnitSetReactionHandler(v8, BtlMod187Unit7Attack0Reaction4);
                    }
                }
                M(f32, a0, 0x108)--;
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                CameraStart(0, 0, v4, BtlMod187CameraShot5);
                if (M(f32, a0, 0x10c) != 0.0f) {
                    M(s32, v8, 0x60) = ((M(s32, v8, 0x60)) | 4);
                }
                BtlUnitSetState(v8, 64);
                BtlHitResolve(v4, v8, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        CameraStart(1, 64, 0, 0);
        v14 = M(s32, a0, 0x120);
        M(s32, a0, 0x28) = M(s32, v14, 0x28);
        M(s32, a0, 0x2c) = M(s32, v14, 0x3c);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v14, 0x50);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        v14 = M(s32, v4, 0x120);
        M(s32, v4, 0xc0) = 1;
        M(f32, v4, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v14)->e[M(s32, v4, 0x74)].a)) * 0.0001f);
        BtlMod187MoveFinish(a0);
        BtlMod187MoveRelease(a0);
        BattleFree(*(s32 *)vC);
        BattleFree(M(s32, vC, 0x4));
        BattleFree(M(s32, a0, 0x118));
        break;
    }
    M(Block12, v4, 128) = M(Block12, v4, 140);
}
