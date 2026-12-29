#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern s32 func_01852490(s32);
extern s32 func_01852870(s32);
extern s32 BtlMod185Attack1Draw();
extern s32 func_01853A58(s32);
extern s32 func_01853C50(s32);
extern s32 func_01854C78(s32);
extern s32 BtlMod185CameraShot();

void func_01852958(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!BtlEnemyMoveBegin(a0)) return;
            CameraStart(0, 64, a0, BtlMod185CameraShot);
            M(s32, a0, 0x118) = BattleAlloc(0x894);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x24) = 0;
            vC = 1;
            v10 = 0;
            while (v10 < 12) {
                if ((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & vC) {
                    v14 = (((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184)) - ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184)));
                    ((struct { u8 pad[92]; struct { f32 a; } e[1]; } *)v4)->e[v10].a = (njSqrt((((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x80) - M(f32, a0, 0x80)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x80) - M(f32, a0, 0x80))) + ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x88) - M(f32, a0, 0x88)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x88) - M(f32, a0, 0x88))))) * njCos((v14 & 0xffff)));
                } else {
                    ((struct { u8 pad[92]; struct { f32 a; } e[1]; } *)v4)->e[v10].a = -1.0f;
                }
                v10 = (v10 + 1);
                vC = (vC << 1);
            }
            v10 = (v4 + 144);
            v14 = 0;
            while (v14 < 64) {
                *(s32 *)v10 = 0;
                v14 = (v14 + 1);
                v10 = (v10 + 32);
            }
            M(s32, v4, 0x890) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01852490(a0);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0x890))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlayHeld(0x37a, 0);
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            func_01853A58(a0);
            M(s32, a0, 0x104) = BtlMod185Attack1Draw;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (!(M(s32, v4, 0x24))) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (BtlMotionEventFind(a0, 3, 0)) {
                BtlUnitPartDispSet(a0, 25, 1);
                M(s32, a0, 0x54)++;
            }
        case 5:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 6:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else {
                M(s32, a0, 0x104) = 0;
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            M(s32, a0, 0x28) = M(s32, v8, 0x28);
            M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlEnemyStartRecovery(a0);
            func_01852870(a0);
            return;
        }
    }
    func_01853C50(a0);
    func_01854C78(a0);
}
