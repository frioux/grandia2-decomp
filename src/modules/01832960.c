#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlEnemiesLeftPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlRewardPtr[];
extern s32 func_01832808(s32);

void func_01832960(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x118) = BattleAlloc(12);
            v8 = M(s32, a0, 0x118);
            SePlay(21, (a0 + 128));
            BtlSchedActStart(a0);
            *(s32 *)(*(s32 *)btlActingUnitPtr) = *(s32 *)a0;
            CameraStart(2, 64, a0, 0);
            SoundSetVolume(126, 128, 240);
            IpGaugeSetShown(0);
            M(s32, a0, 0x28) = M(s32, v4, 0x38);
            M(s32, a0, 0x2c) = M(s32, v4, 0x4c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x60);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x3c) = 0;
            M(s32, v8, 0x8) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_01832808(a0);
            if (!((M(s32, a0, 0x4c) < 33) || M(s32, v8, 0x8))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v8;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(f32, a0, 0x3c) = 0.5f;
            M(f32, a0, 0x68) = 2e+01f;
            BtlEnemyDrop(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)btlRewardPtr, 0x4) = ((M(s32, *(s32 *)btlRewardPtr, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)btlRewardPtr) = ((*(s32 *)(*(s32 *)btlRewardPtr)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)btlRewardPtr, 0x8) = ((M(s32, *(s32 *)btlRewardPtr, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)btlRewardPtr, 0xc) = ((M(s32, *(s32 *)btlRewardPtr, 0xc)) + (M(s32, v4, 0xb4)));
            M(s32, a0, 0x54)++;
            break;
        case 1:
            if (0.0f < M(f32, a0, 0x68)) {
                if (((M(s32, a0, 0x60)) & 2)) {
                    M(f32, a0, 0x68) = (M(f32, a0, 0x68) - 0.25f);
                } else {
                    M(f32, a0, 0x68) = (M(f32, a0, 0x68) - 3.0f);
                }
                BtlUnitMoveDir(a0, ((M(s32, a0, 0xa8)) + 0x8000), M(f32, a0, 0x68), 3);
            }
            if (BtlMotionEventFind(a0, 2, 0)) {
                M(s32, a0, 0x3c) = 0;
            }
            if (M(f32, a0, 0x3c) <= 0.0f) {
                if (!((*(s32 *)(*(s32 *)btlEnemiesLeftPtr) <= 0) || (*(s32 *)(*(s32 *)btlActingUnitPtr) != 12))) {
                    CameraStart(1, 128, 0, 0);
                }
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                BtlSchedActFinish(*(s32 *)a0);
                return;
            }
            break;
        }
        break;
    }
}
