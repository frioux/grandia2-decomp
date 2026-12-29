#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern s32 BtlMod19FMovePay(s32);
extern s32 BtlMod19FMoveRelease(s32);
extern s32 func_019F4FD0(s32);
extern s32 func_019F5330(s32);
extern s32 BtlMod19FUnit6AttackOtherDraw();
extern s32 BtlMod19FCameraShot();

void func_019F4640(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[*(s32 *)(M(s32, a0, 0x11c))]);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]);
    M(Block12, v8, 140) = M(Block12, v8, 128);
    M(Block12, v8, 128) = M(Block12, a0, 128);
    if (!((M(s32, a0, 0x50) <= 0) || (M(s32, v8, 0x50) == M(s32, v4, 0xc)))) {
        M(s32, a0, 0x50)++;
        M(s32, a0, 0x54) = 0;
        M(s32, v4, 0xc) = M(s32, v8, 0x50);
    }
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod19FMovePay(a0))) break;
            CameraStart(0, 0, a0, BtlMod19FCameraShot);
            M(s32, a0, 0x118) = BattleAlloc(20);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x8) = 1;
            M(s32, v4, 0xc) = M(s32, v8, 0x50);
            M(s32, v4, 0x10) = 0;
            M(s32, v8, 0xa8) = M(s32, a0, 0xa8);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, v8, 0x58) < 4) {
                BtlUnitTurnToTarget(v8);
                M(s32, a0, 0xa8) = M(s32, v8, 0xa8);
            }
            func_019F4FD0(a0);
            if (!(M(s32, v4, 0x8) || (M(s32, a0, 0x4c) < 64))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x104) = BtlMod19FUnit6AttackOtherDraw;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                VoicePlayStored();
                EffectLoad(M(s32, v8, 0x78), v8, 1e+01f);
                if (!((M(s32, v8, 0x58) == *(s32 *)v8) || (M(s32, v8, 0x58) == *(s32 *)a0))) {
                    M(s32, a0, 0xa8) = M(s32, v8, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
                }
                M(s32, a0, 0x3c) = 0;
                M(s32, a0, 0x54)++;
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) + 0.0625f);
            }
            break;
        case 2:
            if (M(f32, v4, 0x10) < 1.0f) {
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) + 0.0625f);
                if (1.0f <= M(f32, v4, 0x10)) {
                    M(f32, v4, 0x10) = 1.0f;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 3:
            if (0.0f < M(f32, v4, 0x10)) {
                M(f32, v4, 0x10) = (M(f32, v4, 0x10) - 0.03125f);
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) >= 10) {
                M(f32, a0, 0x3c) = 0.5f;
                EffectAdvanceStep();
                M(s32, a0, 0x54)++;
            }
            break;
        }
        if (0.0f < M(f32, v4, 0x10)) {
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) - 0.03125f);
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            BtlMotionSetTime(a0, (M(f32, a0, 0x44) + 0.5f));
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x104) = 0;
            M(s32, a0, 0x54)++;
        }
        break;
    case 4:
        if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
            v10 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v10, 0x28);
            M(s32, a0, 0x2c) = M(s32, v10, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v10, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            v10 = M(s32, v8, 0x120);
            M(s32, v8, 0xc0) = 1;
            M(f32, v8, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v10)->e[M(s32, v8, 0x74)].a)) * 0.0001f);
            SoundSetVolume(126, 255, 245);
            BtlSchedActFinish(*(s32 *)a0);
            BtlMod19FMoveRelease(a0);
            func_019F5330(a0);
        }
        break;
    }
    M(Block12, v8, 128) = M(Block12, v8, 140);
}
