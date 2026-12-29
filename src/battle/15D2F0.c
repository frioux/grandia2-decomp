#include "common.h"
#include "btl_actor.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    u8 pad0[0x22];
    s16 time;
    u8 pad24[0x2C];
} Record;

extern Record *btlChrParams;
extern Actor btlUnits[];
extern Actor btlEnemyUnits[];
extern s32 gSpecialBattle;
extern s32 btlEnemiesLeft;
extern s32 AiTryHeal(Actor *, s32, f32);
extern f32 AiMeanParamChange(s32);
extern s32 AiTrySkill(Actor *, s32, s32);
extern s32 AiSelectSpell(Actor *, s32);
extern s32 AiTryRandomSkill();
extern s32 AiTryOffenseSpell(Actor *, s32);
extern s32 AiUseSupportSpell(Actor *, s32);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlFindOpenSpots(f32 *, s32);

void AiTacticOffense(Actor *actor) {
    f32 best;
    f32 roll;
    s32 i;
    s32 count;
    f32 spot[4];
    Actor *enemy;

    if (AiTryHeal(actor, 1, 0.3f) != 0) {
        return;
    }
    if ((f32)actor->health / actor->maxHealth <= 0.1f) {
        if (gSpecialBattle < 101) {
            BtlFindOpenSpots(spot, 1);
            actor->goal.x = spot[0];
            actor->goal.z = spot[1];
        }
        actor->unkC0 = 1;
        actor->charge = btlChrParams[*((s32 *)actor->data) - 1].time * 0.0001f;
        actor->flags |= 0x10;
        BtlUnitSetState(actor, 0x80);
        return;
    }
    if (*((s32 *)actor->data) == 3 && AiMeanParamChange(0xF) == 0.0f) {
        actor->command = 0;
        AiTrySkill(actor, 1, 0);
        if (actor->command == 0 || Random() < 0.5f) {
            AiTrySkill(actor, 4, 0);
        }
        if (actor->command > 0) {
            best = 0.0f;
            for (i = 4, enemy = btlEnemyUnits; i < 12; i++, enemy++) {
                if (enemy->life >= 0x40) {
                    f32 value = enemy->unk128 + Random() * 0.5f;

                    if (best <= value) {
                        actor->target = i;
                        best = value;
                    }
                }
            }
            return;
        }
    }
    if (AiMeanParamChange(8) <= -3.0f) {
        f32 *at;
        Actor *other;
        s32 j;

        actor->target = AiPickTarget(actor, 0, 0x1007);
        count = 0;
        at = &btlUnits[actor->target].position.x;
        for (j = 7, other = &btlUnits[4]; j >= 0; j--, other++) {
            if (other->life >= 0x40) {
                f32 dx = at[0] - other->position.x;
                f32 dz = at[2] - other->position.z;

                if (SLOT(f32 (*)(f32), 0x100A4C)(dx * dx + dz * dz) < 400.0f) {
                    count++;
                }
            }
        }
        if (count < btlEnemiesLeft * 0.5f) {
            actor->target += 0x10;
        }
        if (actor->target >= 0x10) {
            actor->target -= 0x10;
            if (AiSelectSpell(actor, 0x14) != 0) {
                BtlUnitSetState(actor, 0xA0);
                return;
            }
        }
        if (AiUseSupportSpell(actor, 1) != 0) {
            return;
        }
    }
    if (AiMeanParamChange(0xF) <= -5.0f && (roll = Random(), roll < 0.6f)) {
        if (roll < 0.1f) {
            if (AiTryRandomSkill(actor, 0) != 0) {
                return;
            }
        } else if (roll < 0.2f) {
            if (AiTryOffenseSpell(actor, 0) != 0) {
                return;
            }
        }
        actor->target = AiPickTarget(actor, 0, 4);
        BtlUnitSetState(actor, 0x85);
        return;
    } else {
        roll = Random();
        if (roll < 0.8f) {
            if (AiUseSupportSpell(actor, 2) != 0) {
                return;
            }
        } else if (roll < 0.9f) {
            actor->target = AiPickTarget(actor, 0, 4);
            BtlUnitSetState(actor, 0x84);
            return;
        } else {
            if (gSpecialBattle < 101) {
                BtlFindOpenSpots(spot, 1);
                actor->goal.x = spot[0];
                actor->goal.z = spot[1];
            }
            actor->unkC0 = 1;
            actor->charge = btlChrParams[*((s32 *)actor->data) - 1].time * 0.0001f;
            actor->flags |= 0x10;
            BtlUnitSetState(actor, 0x80);
        }
    }
    actor->target = AiPickTarget(actor, 0, 4);
    BtlUnitSetState(actor, 0x85);
}
