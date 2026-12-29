#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 func_019D4CB0(s32);
extern s32 func_019D5070(s32);
extern s32 BtlMod19DAttack2Draw();
extern s32 func_019D6578(s32);
extern s32 func_019D6628(s32);
extern s32 func_019D6840(s32);
extern s32 func_019D6B90(s32);
extern s32 BtlMod19DCameraShot();
extern s32 BtlMod19DCameraShot2();

void func_019D51B0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            CameraStart(0, 64, a0, BtlMod19DCameraShot);
            M(s32, a0, 0x118) = BattleAlloc(176);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x24) = 0;
            M(s32, v4, 0x38) = 0;
            M(s32, v4, 0x20) = 0;
            v10 = 0;
            while (v10 < 4) {
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x48) >= 64) {
                    ((struct { u8 pad[140]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 1;
                    ((struct { u8 pad[156]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0;
                } else {
                    ((struct { u8 pad[140]; struct { s32 a; } e[1]; } *)v4)->e[v10].a = 0;
                }
                v10 = (v10 + 1);
            }
            M(s32, v4, 0xac) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_019D4CB0(a0);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0xac))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v4, 0x18);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x1c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                SePlayHeld(0x165, 0);
                func_019D6840(a0);
                M(s32, a0, 0x104) = BtlMod19DAttack2Draw;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) == 128) {
                func_019D6578(a0);
            } else if (M(s32, a0, 0x4c) == 208) {
                M(s32, v4, 0x24)++;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) == 32) {
                CameraStart(0, 64, a0, BtlMod19DCameraShot2);
                M(f32, a0, 0x3c) = 0.5f;
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, v4, 0x20)++;
                if (M(s32, v4, 0x20) >= 5) {
                    BtlMotionSetTime(a0, (M(f32, a0, 0x44) + 0.5f));
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                    M(f32, a0, 0x40) = M(f32, a0, 0x44);
                    M(s32, a0, 0x34) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                BtlUnitHitAreaTargets(a0, 0);
                M(s32, v4, 0x24)++;
                M(s32, v4, 0x38)++;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        if (M(s32, a0, 0x50) == 2) {
            v14 = *(s32 *)btlUnitsPtr;
            v10 = 0;
            for (; v10 < 4; v10 = (v10 + 1), v14 = (v14 + 0x254)) {
                if (((struct { u8 pad[140]; struct { s32 a; } e[1]; } *)v4)->e[v10].a <= 0) continue;
                if (((struct { u8 pad[140]; struct { s32 a; } e[1]; } *)v4)->e[v10].a == 1) {
                    v18 = ((s32)((((double)(atan2f((-(M(f32, v14, 0x80))), (-(M(f32, v14, 0x88)))))) * 65536.0) / 6.283184));
                    v1C = njSqrt(((M(f32, v14, 0x80) * M(f32, v14, 0x80)) + (M(f32, v14, 0x88) * M(f32, v14, 0x88))));
                    if (4.2e+02f < v1C) {
                        if (((struct { u8 pad[156]; struct { f32 a; } e[1]; } *)v4)->e[v10].a < 3.0f) {
                            ((struct { u8 pad[156]; struct { f32 a; } e[1]; } *)v4)->e[v10].a = (((struct { u8 pad[156]; struct { f32 a; } e[1]; } *)v4)->e[v10].a + 0.1f);
                        }
                    } else if (-3.0f < ((struct { u8 pad[156]; struct { f32 a; } e[1]; } *)v4)->e[v10].a) {
                        ((struct { u8 pad[156]; struct { f32 a; } e[1]; } *)v4)->e[v10].a = (((struct { u8 pad[156]; struct { f32 a; } e[1]; } *)v4)->e[v10].a - 0.1f);
                    }
                    M(f32, v14, 0x80) = (M(f32, v14, 0x80) + (njSin(v18) * ((struct { u8 pad[156]; struct { f32 a; } e[1]; } *)v4)->e[v10].a));
                    M(f32, v14, 0x88) = (M(f32, v14, 0x88) + (njCos(v18) * ((struct { u8 pad[156]; struct { f32 a; } e[1]; } *)v4)->e[v10].a));
                    if (!(((M(s32, a0, 0x54) <= 0) || !(415.0f < v1C)) || !(v1C < 425.0f))) {
                        UnitHitReaction(v14, ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), 0.0f, 2);
                        ((struct { u8 pad[140]; struct { s32 a; } e[1]; } *)v4)->e[v10].a++;
                    }
                } else if (!(((M(s32, a0, 0x4c)) & 3) || ((((M(s32, a0, 0x4c)) / 4) & 3) != v10))) {
                    UnitHitReaction(v14, ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), 0.0f, 2);
                }
            }
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(M(s32, v4, 0x38))) {
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 4:
        if (M(s32, a0, 0x4c) >= 4) {
            BtlEnemyStartRecovery(a0);
            func_019D5070(a0);
        }
        return;
    }
    func_019D6628(a0);
    func_019D6B90(a0);
}
