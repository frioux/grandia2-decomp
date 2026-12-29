#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlPartyLeftPtr[];
extern u8 btlAverageSpeedPtr[];
extern u8 btlActingUnitPtr[];

void BtlMod113IdleProc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x120);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, a0, 0xcc) = ((((f32)(M(s32, a0, 0x158))) / *(f32 *)(*(s32 *)btlAverageSpeedPtr)) / ((((f32)(*(s32 *)(*(s32 *)btlPartyLeftPtr))) * 6e+01f) + 2.4e+02f));
            if (!(M(s32, a0, 0x58) < 4) || (M(s32, v8, 0x48) < 64)) {
                M(s32, a0, 0x58) = AiPickTarget(a0, 0, 0x1004);
                v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            }
            if ((njSqrt((((M(f32, a0, 0x80) - M(f32, a0, 0x8c)) * (M(f32, a0, 0x80) - M(f32, a0, 0x8c))) + ((M(f32, a0, 0x88) - M(f32, a0, 0x94)) * (M(f32, a0, 0x88) - M(f32, a0, 0x94))))) < 1e+01f)) {
                M(s32, a0, 0x74) = 5;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                return;
            }
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x108) = 1.0f;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, ((u8 *)&vC))) {
                vC = (vC + 2);
                if (!(*(s16 *)vC)) {
                    M(s32, a0, 0x108) = 0;
                } else {
                    M(f32, a0, 0x108) = 1.0f;
                }
            }
            if (0.0f < M(f32, a0, 0x108)) {
                M(s32, a0, 0x6c)--;
            }
            if (!((M(f32, a0, 0xc8) <= 0.0f) || (M(s32, a0, 0x6c) <= 0))) {
                if (!(BtlUnitMoveToward(a0, (a0 + 140), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 1e+01f, 3))) goto L318;
            }
            M(s32, a0, 0x74) = 5;
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, v8, 0x80) - M(f32, a0, 0x80)), (M(f32, v8, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            goto L320;
            L318:;
            return;
            L320:;
            break;
        }
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v4, 0x28);
            M(s32, a0, 0x2c) = M(s32, v4, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            BtlMotionSetTime(a0, floorf(((((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 2.0f) * (((f32)(syRand())) / 32768.0f))));
            M(f32, a0, 0xcc) = ((((f32)(M(s32, a0, 0x158))) / *(f32 *)(*(s32 *)btlAverageSpeedPtr)) / ((((f32)(*(s32 *)(*(s32 *)btlPartyLeftPtr))) * 6e+01f) + 2.4e+02f));
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitMoveDir(a0, 0, 0.0f, 3);
            }
            vC = M(s32, a0, 0xa8);
            BtlUnitTurnToTarget(a0);
            if (M(s32, a0, 0xa8) != vC) {
                if (M(s32, a0, 0x28) != M(s32, v4, 0x2c)) {
                    M(s32, a0, 0x28) = M(s32, v4, 0x2c);
                    M(s32, a0, 0x2c) = M(s32, v4, 0x40);
                    M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
                    M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                }
            } else if (M(s32, a0, 0x28) != M(s32, v4, 0x28)) {
                M(s32, a0, 0x28) = M(s32, v4, 0x28);
                M(s32, a0, 0x2c) = M(s32, v4, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(f32, a0, 0xc8) <= 0.5f) {
                if (M(s32, a0, 0x74) >= 5) {
                    AiEnemyChooseCommand(a0, 0);
                }
                if (M(f32, a0, 0xc8) <= 0.0f) {
                    M(Block12, a0, 140) = M(Block12, a0, 128);
                    M(s32, a0, 0x6c) = M(s32, a0, 0x200);
                    M(s32, a0, 0xc0) = 2;
                    M(f32, a0, 0xc8) = 1.0f;
                    M(s32, a0, 0xcc) = 0;
                    vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)]);
                    if (!(((M(s16, vC, 0x12) <= 0) || !((M(s16, vC, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, vC, 0x14) <= 0) || !((M(s16, vC, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64))))) {
                        M(s32, a0, 0x74) = 0;
                        vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)]);
                        for (;;) {
                            M(s32, a0, 0x58) = AiPickTarget(a0, 2, 1);
                            if (M(s32, a0, 0x58) != *(s32 *)a0) break;
                        }
                    }
                    if (!((M(s32, a0, 0x1c0)) & 8)) {
                        switch (((s8)((M(u8, vC, 0x1e)) - 1))) {
                        case 7:
                        case 9:
                        case 11:
                            M(s32, a0, 0x58) = *(s32 *)a0;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 10:
                            if (M(s32, a0, 0x58) < 4) {
                                M(s32, a0, 0x58) = AiPickTarget(a0, 1, M(s8, vC, 0x16));
                            }
                            break;
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        case 8:
                        default:
                            if (M(s32, a0, 0x58) >= 4) {
                                M(s32, a0, 0x58) = AiPickTarget(a0, 0, M(s8, vC, 0x16));
                            }
                            break;
                        }
                    }
                    BtlUnitSetState(a0, 164);
                }
            }
            break;
        }
        break;
    }
}
