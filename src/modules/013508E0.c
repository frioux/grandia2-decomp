#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01350180(s32);
extern s32 func_01350750(s32);
extern s32 BtlMod135MoveDraw();
extern s32 func_013515E8(s32);
extern s32 func_01351CC8(s32);
extern s32 BtlMod135CameraShot();

void func_013508E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30;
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
            CameraStart(0, 64, a0, BtlMod135CameraShot);
            M(s32, a0, 0x118) = BattleAlloc(212);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0xd0) = 0;
            v10 = 0;
            while (v10 < 5) {
                ((struct { u8 pad[72]; struct { s32 a; u8 p[4]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, v4, 0x44) = 0;
            M(s32, v4, 0xac) = -1;
            M(s32, v4, 0xa4) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_01350180(a0);
            BtlUnitTurnToTarget(a0);
            if (!(M(s32, v4, 0xa4))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if ((BtlMotionKeyTime(a0, 3, 0) <= (M(f32, a0, 0x38) + 0.5f))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, v4, 0xd0) = 1.0f;
            v20[0] = v20[1] = v20[2] = 0.0f;
            *(s32 *)&v20[3] = 19;
            BtlUnitCalcModelPoints(a0, ((u8 *)v20), 1);
            M(Block12, v4, 180) = *(Block12 *)((u8 *)v20);
            M(s32, v4, 0xc0) = 0;
            v30 = (njSqrt((((M(f32, vC, 0x80) - M(f32, v4, 0xb4)) * (M(f32, vC, 0x80) - M(f32, v4, 0xb4))) + ((M(f32, vC, 0x88) - M(f32, v4, 0xbc)) * (M(f32, vC, 0x88) - M(f32, v4, 0xbc))))) / 2e+01f);
            M(f32, v4, 0xc4) = ((M(f32, vC, 0x80) - M(f32, v4, 0xb4)) / v30);
            M(f32, v4, 0xc8) = (((0.0f - M(f32, v4, 0xb8)) / v30) - ((v30 / 2.0f) * -1.0f));
            M(f32, v4, 0xcc) = ((M(f32, vC, 0x88) - M(f32, v4, 0xbc)) / v30);
            M(s32, v4, 0xa8) = FxTrailCreate((v4 + 180), (v4 + 208), 16, 8, (M(f32, M(s32, M(s32, v4, 0x8), 0x4), 0x14) * 0.5f), 0.0f);
            PointTrailSetColors(M(s32, v4, 0xa8), 0xff806000, 0x806000);
            M(s32, a0, 0x104) = BtlMod135MoveDraw;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, v4, 0x44) >= 5) {
                BtlCamShakeStart(40, 5.0f, 0.0f, 2.0f, 0.0f, 0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 64) {
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v40), 1);
                M(f32, a0, 0x8c) = v40[0];
                M(f32, a0, 0x94) = v40[1];
            }
            BtlEnemyStartRecovery(a0);
            func_01350750(a0);
        }
        return;
    }
    func_013515E8(a0);
    func_01351CC8(a0);
}
