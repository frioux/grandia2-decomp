#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlAbortStatusPtr[];
extern u8 fxStatusIconAlphaPtr[];
extern s32 BtlMod193MovePay(s32);
extern s32 BtlMod193MoveRelease(s32);
extern s32 BtlMod193MoveFinish(s32);
extern s32 func_0193D8E0(s32);
extern s32 func_0193DBE8(s32);
extern s32 BtlMod193Unit4Attack2Draw();
extern s32 BtlMod193Unit4Attack2Reaction();
extern s32 BtlMod193Unit4Attack2Reaction2();
extern s32 BtlMod193CameraShot10();
extern s32 BtlMod193CameraShot11();
extern s32 BtlMod193CameraShot12();
extern s32 BtlMod193CameraShot13();
extern s32 BtlMod193CameraShot14();
extern s32 BtlMod193CameraShot15();

void func_0193DD28(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x48) < 64) {
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
                BtlMod193MoveRelease(a0);
                return;
            }
            if (!(BtlMod193MovePay(a0))) return;
            CameraStart(0, 64, a0, BtlMod193CameraShot10);
            M(s32, a0, 0x118) = BattleAlloc(60);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x30) = 0;
            M(s32, v4, 0x34) = 0;
            M(s32, v4, 0x28) = 0;
            M(s32, a0, 0x28) = M(s32, v8, 0x30);
            M(s32, a0, 0x2c) = M(s32, v8, 0x44);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x58);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            SePlay(0x711, (a0 + 128));
            M(s32, v4, 0x38) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            func_0193D8E0(a0);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)fxStatusIconAlphaPtr))[*(s32 *)a0]) = (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            } else if (!(M(s32, v4, 0x38) || (M(s32, a0, 0x4c) < 113))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) | 2);
            if (M(s32, a0, 0x58) != *(s32 *)a0) {
                M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            }
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x14);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
            break;
        case 1:
            if (0.0f < M(f32, a0, 0x40)) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            BtlUnitMoveDir(a0, M(s32, a0, 0xa8), 2e+01f, 0);
            if (M(s32, a0, 0x4c) >= 9) {
                CameraStart(0, 0, a0, BtlMod193CameraShot11);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            BtlUnitsSetSpeed(a0, 2, 1.0f);
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f(M(f32, vC, 0x80), M(f32, vC, 0x88)))) * 65536.0) / 6.283184));
            M(f32, a0, 0x80) = (M(f32, vC, 0x80) - ((njSin(M(s32, a0, 0xa8)) * 2e+01f) * 9.0f));
            M(f32, a0, 0x88) = (M(f32, vC, 0x88) - ((njCos(M(s32, a0, 0xa8)) * 2e+01f) * 9.0f));
            M(s32, a0, 0x28) = M(s32, v4, 0x4);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x18);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitMoveDir(a0, M(s32, a0, 0xa8), 2e+01f, 0);
            if (M(s32, a0, 0x4c) >= 8) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 1, 0)) {
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                CameraStart(0, 96, a0, BtlMod193CameraShot12);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) >= 41) {
                M(f32, a0, 0xc) = (M(f32, a0, 0xc) - 0.0625f);
                if (M(f32, a0, 0xc) <= 0.0f) {
                    M(s32, a0, 0xc) = 0;
                }
                if (M(s32, a0, 0x4c) >= 72) {
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, v4, 0x2c) = 0;
            M(s32, v4, 0x30) = 1;
            M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) & (-5));
            M(s32, a0, 0x104) = BtlMod193Unit4Attack2Draw;
            M(f32, a0, 0x80) = M(f32, vC, 0x80);
            M(f32, a0, 0x88) = M(f32, vC, 0x88);
            M(s32, a0, 0x28) = M(s32, v4, 0x8);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x1c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(f32, a0, 0xc) < 1.0f) {
                M(f32, a0, 0xc) = (M(f32, a0, 0xc) + 0.0625f);
                if (1.0f < M(f32, v4, 0x2c)) {
                    M(f32, v4, 0x2c) = 1.0f;
                }
                M(f32, v4, 0x2c) = M(f32, a0, 0xc);
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                CameraStart(0, 96, a0, BtlMod193CameraShot13);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 41) {
                M(f32, a0, 0xc) = (M(f32, a0, 0xc) - 0.0625f);
                if (M(f32, a0, 0xc) <= 0.0f) {
                    M(s32, a0, 0xc) = 0;
                }
                M(f32, v4, 0x2c) = M(f32, a0, 0xc);
                if (M(s32, a0, 0x4c) >= 72) {
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
            break;
        }
        break;
    case 4:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, v4, 0x30) = 2;
            M(s32, a0, 0x28) = M(s32, v4, 0xc);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x20);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(f32, a0, 0xc) < 1.0f) {
                M(f32, a0, 0xc) = (M(f32, a0, 0xc) + 0.0625f);
                if (1.0f < M(f32, v4, 0x2c)) {
                    M(f32, v4, 0x2c) = 1.0f;
                }
                M(f32, v4, 0x2c) = M(f32, a0, 0xc);
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                if (((M(s32, vC, 0x60)) & 4)) {
                    M(f32, a0, 0x108) = 1.0f;
                } else {
                    M(s32, a0, 0x108) = 0;
                }
                M(s32, vC, 0x60) = ((M(s32, vC, 0x60)) & 0xfffffffb);
                BtlUnitSetReactionHandler(vC, BtlMod193Unit4Attack2Reaction);
                CameraStart(0, 48, a0, BtlMod193CameraShot14);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 9) {
                M(f32, a0, 0xc) = (M(f32, a0, 0xc) - 0.0625f);
                if (M(f32, a0, 0xc) <= 0.0f) {
                    M(s32, a0, 0xc) = 0;
                }
                M(f32, v4, 0x2c) = M(f32, a0, 0xc);
                if (M(s32, a0, 0x4c) >= 64) {
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
            break;
        }
        break;
    case 5:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, v4, 0x30) = 3;
            M(s32, a0, 0xa8) = (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff);
            M(s32, a0, 0x8) = ((M(s32, a0, 0x8)) | 4);
            M(s32, a0, 0x28) = M(s32, v4, 0x10);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x24);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(f32, a0, 0xc) < 1.0f) {
                M(f32, a0, 0xc) = (M(f32, a0, 0xc) + 0.0625f);
                if (1.0f < M(f32, v4, 0x2c)) {
                    M(f32, v4, 0x2c) = 1.0f;
                }
                M(f32, v4, 0x2c) = M(f32, a0, 0xc);
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 2);
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                BtlUnitSetReactionHandler(vC, BtlMod193Unit4Attack2Reaction2);
                CameraStart(0, 48, a0, BtlMod193CameraShot15);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            v10 = M(s32, a0, 0x11c);
            if (M(s32, v10, 0x14) == 1) {
                if (M(s32, a0, 0x4c) == 48) {
                    SoundSetVolume(126, 0, 230);
                    (*(s32 (**)(s32, s32, s32, s32))BtlFadeStartSlot)(1, 0, -0x1000000, 120);
                } else if (M(s32, a0, 0x4c) == 176) {
                    *(s32 *)(*(s32 *)btlAbortStatusPtr) = 1;
                    M(s32, a0, 0x104) = 0;
                    func_0193DBE8(a0);
                    M(s32, a0, 0x50) = 16;
                    return;
                }
            }
            if (M(s32, a0, 0x4c) >= 5) {
                M(f32, v4, 0x2c) = (M(f32, v4, 0x2c) - 0.0625f);
                if (M(f32, v4, 0x2c) <= 0.0f) {
                    M(s32, v4, 0x2c) = 0;
                }
            }
            if (!(M(s32, v4, 0x34))) {
                if (M(f32, vC, 0x84) <= 0.0f) {
                    v10 = M(s32, a0, 0x11c);
                    if (M(s32, v10, 0x14) == 1) {
                        UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                        BtlUnitSetState(vC, 66);
                    } else {
                        if (0.0f < M(f32, a0, 0x108)) {
                            M(s32, vC, 0x60) = ((M(s32, vC, 0x60)) | 4);
                        }
                        BtlHitResolve(a0, vC, ((M(s32, a0, 0xa8)) + 0x8000));
                    }
                    BtlCamShakeStart(30, 5.0f, 0.0f, 5.0f, 0.0f, 0);
                    M(s32, v4, 0x34) = 1;
                }
            } else if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffffd);
                CameraStart(1, 64, a0, 0);
                v10 = UnitPartPosition(*(s32 *)a0, 1);
                M(f32, a0, 0x80) = *(f32 *)v10;
                M(f32, a0, 0x88) = M(f32, v10, 0x8);
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            if (M(s32, v4, 0x28) >= 0) {
                if (!(M(s32, v4, 0x28))) {
                    if (BtlMotionEventFind(a0, 3, 0)) {
                        M(s32, v4, 0x28) = 30;
                        M(s32, a0, 0x3c) = 0;
                    }
                } else {
                    M(s32, v4, 0x28)--;
                    if (M(s32, v4, 0x28) <= 0) {
                        M(s32, v4, 0x28) = -1;
                        M(f32, a0, 0x3c) = 0.5f;
                    }
                }
            }
            break;
        }
        break;
    case 6:
        if (M(s32, a0, 0x4c) < 32) {
            BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            BtlUnitsSetSpeed(a0, 3, 1.0f);
            *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)fxStatusIconAlphaPtr))[*(s32 *)a0]) = (((f32)(M(s32, a0, 0x4c))) / 32.0f);
        } else {
            M(s32, a0, 0x104) = 0;
            BtlUnitsSetSpeed(0, 7, 1.0f);
            *(f32 *)((u8 *)&((struct { u8 b[4]; } *)(*(s32 *)fxStatusIconAlphaPtr))[*(s32 *)a0]) = 1.0f;
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            M(s32, a0, 0x4c) = 0;
        }
        break;
    case 7:
        if (M(s32, a0, 0x4c) >= 4) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            BtlMod193MoveFinish(a0);
            BtlMod193MoveRelease(a0);
            func_0193DBE8(a0);
        }
        return;
    case 16:
        return;
    }
    M(f32, a0, 0x10) = (1.0f - M(f32, a0, 0xc));
}
