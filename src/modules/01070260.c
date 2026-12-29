#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct {
    s32 w[3];
} Block12;
typedef struct {
    s32 w[13];
} Block52;
extern u8 gPartyMovesPtr[];
extern u8 btlUnitsPtr[];
extern u8 btlEnemiesLeftPtr[];
extern u8 btlUnitMpCostRatePtr[];
extern u8 btlUnitCastBonusPtr[];
extern s32 func_010715E0(s32);
extern s32 BtlMod107Move160Draw();

void BtlMod107Move160Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    s32 v18;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32) ((u8 *) (&((struct {
        u8 b[0x254];
    } *) (*((s32 *) btlUnitsPtr)))[M(s32, a0, 0x58)]));
    switch (M(s32, a0, 0x50)) {
        case 0:
            if ((*((s32 *) (*((s32 *) btlEnemiesLeftPtr)))) <= 0) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlUnitSetState(a0, 131);
            break;
        }
            if (!M(s32, a0, 0x54)) {
            v10 = (s32) ((u8 *) (&((struct {
                u8 b[108];
            } *) (*((s32 *) (*((s32 *) gPartyMovesPtr)))))[M(s32, a0, 0x78)]));
            if (M(s32, a0, 0x78) < 5) {
                v14 = ((f32) (5 - M(s32, a0, 0x1c4))) * 0.08f;
            } else
                if (M(s32, a0, 0x78) < 10) {
                v14 = ((f32) (5 - M(s32, a0, 0x1c8))) * 0.08f;
            } else
                if (M(s32, a0, 0x78) < 16) {
                v14 = ((f32) (5 - M(s32, a0, 0x1d8))) * 0.08f;
            } else
                if (M(s32, a0, 0x78) < 21) {
                v14 = ((f32) (5 - M(s32, a0, 0x1cc))) * 0.08f;
            } else
                if (M(s32, a0, 0x78) < 25) {
                v14 = ((f32) (5 - M(s32, a0, 0x1dc))) * 0.08f;
            } else
                if (M(s32, a0, 0x78) < 30) {
                v14 = ((f32) (5 - M(s32, a0, 0x1d0))) * 0.08f;
            } else
                if (M(s32, a0, 0x78) < 36) {
                v14 = ((f32) (5 - M(s32, a0, 0x1e0))) * 0.08f;
            } else {
                v14 = ((f32) (5 - M(s32, a0, 0x1d4))) * 0.08f;
            }
            if (!((!(v14 < (-0.39f))) || (M(s32, a0, 0x7c) < 5))) {
                M(s32, a0, 0xc8) = 0;
                M(f32, a0, 0xd4) = 1.0f;
            } else {
                if (v14 < 0.0f) {
                    v14 = 0.0f;
                }
                v14 = v14 + (((f32) (5 - M(s32, a0, 0x7c))) * 0.15f);
                M(f32, a0, 0xcc) = 1.0f / ((((f32) (M(s16, v10, 0x1e) - M(s16, v10, 0x20))) * v14) + ((f32) M(s16, v10, 0x20)));
            }
            M(s32, a0, 0x28) = M(s32, v8, 0x48);
            M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v8, 0x80));
            M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
            M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
            UnitEffectSetState(*((s32 *) a0), 1);
            M(s32, a0, 0x54)++;
        } else
            if (!((!(M(f32, a0, 0x38) == M(f32, a0, 0x40))) || (M(s32, a0, 0x28) != M(s32, v8, 0x48)))) {
            M(s32, a0, 0x28) = M(s32, v8, 0x4c);
            M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v8, 0x84));
            M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
            M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
        }
            if (M(f32, a0, 0xc8) <= 0.0f) {
            v10 = (s32) ((u8 *) (&((struct {
                u8 b[108];
            } *) (*((s32 *) (*((s32 *) gPartyMovesPtr)))))[M(s32, a0, 0x78)]));
            M(f32, a0, 0xc8) = (M(f32, a0, 0xcc) = 0.0f);
            if (((((s32) floorf((((f32) M(s16, v10, 0x14)) * (*((f32 *) ((u8 *) (&((struct {
                u8 b[4];
            } *) (*((s32 *) btlUnitMpCostRatePtr)))[*((s32 *) a0)]))))) + 0.001f)) > M(s32, a0, 0x13c)) || (M(s32, a0, 0x1c0) & 32)) || (!(((!((M(u8, v10, 0x30) & 128) & 255)) || (M(s8, v10, 0x17) != 1)) || (M(s32, vC, 0x1c0) & 128)))) {
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32) M(s16, v10, 0x22)) * 0.0001f) - (*((f32 *) ((u8 *) (&((struct {
                    u8 b[4];
                } *) (*((s32 *) btlUnitCastBonusPtr)))[*((s32 *) a0)]))));
                M(Block12, a0, 140) = M(Block12, a0, 128);
                BtlUnitSetState(a0, 128);
                break;
            }
            BtlSchedActStart(a0);
            MessageShow(((s32) ((u8 *) (&((struct {
                u8 b[108];
            } *) (*((s32 *) (*((s32 *) gPartyMovesPtr)))))[M(s32, a0, 0x78)]))) + 2, 18, 180);
            SoundSetVolume(126, 224, 245);
            UnitEffectSetState(*((s32 *) a0), 2);
            M(s32, a0, 0x13c) = M(s32, a0, 0x13c) - ((s32) floorf((((f32) M(s16, v10, 0x14)) * (*((f32 *) ((u8 *) (&((struct {
                u8 b[4];
            } *) (*((s32 *) btlUnitMpCostRatePtr)))[*((s32 *) a0)]))))) + 0.001f));
            if (M(s32, a0, 0x13c) < 0) {
                M(s32, a0, 0x13c) = 0;
            } else
                if (M(s32, a0, 0x13c) > M(s32, a0, 0x138)) {
                M(s32, a0, 0x13c) = M(s32, a0, 0x138);
            }
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
        }
            break;
        case 1:
            BtlUnitTurnToTarget(a0);
            if (!((!(M(f32, a0, 0x38) == M(f32, a0, 0x40))) || (M(s32, a0, 0x28) != M(s32, v8, 0x48)))) {
            M(s32, a0, 0x28) = M(s32, v8, 0x4c);
            M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v8, 0x84));
            M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
            M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
        }
            break;
        case 2:
            switch (M(s32, a0, 0x54)) {
            case 0:
                M(s32, a0, 0x118) = BattleAlloc(88);
                v4 = M(s32, a0, 0x118);
                M(s32, v4, 0x54) = 1;
                M(s32, a0, 0x54)++;
            case 1:
                BtlUnitTurnToTarget(a0);
                func_010715E0(a0);
                if (!((!(M(f32, a0, 0x38) == M(f32, a0, 0x40))) || (M(s32, a0, 0x28) != M(s32, v8, 0x48)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x4c);
                M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v8, 0x84));
                M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
                M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
            }
                if (!(M(s32, v4, 0x54) || (M(s32, a0, 0x28) != M(s32, v8, 0x4c)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
                break;
        }
            break;
        case 3:
            switch (M(s32, a0, 0x54)) {
            case 0:
                v10 = M(s32, a0, 0x30);
                M(s32, a0, 0x30) = M(s32, v4, 0x4);
                v14 = BtlMotionKeyTime(a0, 3, 0);
                M(s32, a0, 0x30) = v10;
                EffectLoad(M(s8, ((s32) ((u8 *) (&((struct {
                u8 b[108];
            } *) (*((s32 *) (*((s32 *) gPartyMovesPtr)))))[M(s32, a0, 0x78)]))), 0x24), a0, v14);
                M(s32, a0, 0x54)++;
        }
            BtlUnitTurnToTarget(a0);
            break;
        case 4:
            switch (M(s32, a0, 0x54)) {
            case 0:
                if (M(s32, a0, 0x58) != (*((s32 *) a0))) {
                M(s32, a0, 0xa8) = (s32) ((((double) atan2f(M(f32, vC, 0x80) - M(f32, a0, 0x80), M(f32, vC, 0x88) - M(f32, a0, 0x88))) * 65536.0) / 6.283184);
            }
                VoicePlayStored();
                M(s32, a0, 0x28) = *((s32 *) v4);
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v4, 0x4));
                M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
                M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x54)++;
            case 1:
                if (BtlMotionEventFind(a0, 1, 0)) {
                v10 = M(s32, a0, 0x120);
                v18 = M(s32, v10, 0x28);
                M(Block52, v4, 8) = *((Block52 *) ModelNodeGet(M(s32, a0, 0x20), (u8 *) (&v18)));
                M(s32, v4, 0x38) = 0;
                M(s32, v4, 0x8) = M(s32, v4, 0x8) & 0xfffffff8;
                M(f32, v4, 0x10) = (M(f32, v4, 0x14) = (M(f32, v4, 0x18) = 0.0f));
                M(s32, v4, 0x1c) = (M(s32, v4, 0x20) = (M(s32, v4, 0x24) = 0));
                M(f32, v4, 0x3c) = (M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * 1e+02f)) + (njSin(M(s32, a0, 0xa8) - 0x4000) * 1e+01f);
                M(f32, v4, 0x40) = 1.6e+02f;
                M(f32, v4, 0x44) = (M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * 1e+02f)) + (njCos(M(s32, a0, 0xa8) - 0x4000) * 1e+01f);
                M(s32, v4, 0x4c) = M(s32, a0, 0xa8) + 0x4000;
                M(s32, v4, 0x50) = 0x900;
                M(s32, v4, 0x48) = 0x7a00;
                M(s32, a0, 0x104) = BtlMod107Move160Draw;
            }
                if (BtlMotionEventFind(a0, 3, 0)) {
                EffectAdvanceStep();
                M(s32, a0, 0x54)++;
            }
                break;
            case 2:
                if (BtlMotionEventFind(a0, 1, 0)) {
                M(s32, a0, 0x104) = 0;
            }
                break;
        }
            break;
        case 5:
            switch (M(s32, a0, 0x54)) {
            case 0:
                UnitEffectSetState(*((s32 *) a0), 4);
                M(s32, a0, 0x54)++;
            case 1:
                if (BtlMotionEventFind(a0, 1, 0)) {
                M(s32, a0, 0x104) = 0;
            }
                break;
        }
            break;
        case 6:
            BattleFree(*((s32 *) v4));
            BattleFree(M(s32, v4, 0x4));
            BattleFree(M(s32, a0, 0x118));
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = (M(s32, a0, 0x34) = M(s32, v8, 0x70));
            M(f32, a0, 0x38) = (M(f32, a0, 0x40) = 0.0f);
            M(f32, a0, 0x44) = ((f32) ((u32) M(s32, M(s32, a0, 0x28), 0x4))) - 1.0f;
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32) M(s16, ((s32) ((u8 *) (&((struct {
            u8 b[108];
        } *) (*((s32 *) (*((s32 *) gPartyMovesPtr)))))[M(s32, a0, 0x78)]))), 0x22)) * 0.0001f) - (*((f32 *) ((u8 *) (&((struct {
            u8 b[4];
        } *) (*((s32 *) btlUnitCastBonusPtr)))[*((s32 *) a0)]))));
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlUnitSetState(a0, 128);
            BtlSchedActFinish(*((s32 *) a0));
            SoundSetVolume(126, 255, 245);
            break;
    }
}
