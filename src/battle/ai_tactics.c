/* The tactics a party member acting on their own follows. */
#include "common.h"
#include "btl_actor.h"
#include "slots.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    u8 unk0[0x22];
    s16 time;
    u8 unk24[0x2C];
} Record;

typedef struct {
    u8 unk0[0x17];
    s8 kind;
    u8 unk18[0x54];
} Move;

typedef struct {
    s32 choice[6];
} Plan;


typedef struct {
    s8 move;
    s8 level;
    u8 unk2[0x2];
} Choice;

typedef struct {
    Choice choices[2];
    Choice last;
    u8 unkC[0xC];
} Counter;

extern Actor btlUnits[];
extern Actor btlEnemyUnits[];
extern void BtlUnitSetState(Actor *, s32);
extern s32 AiPickTarget(Actor *, s32, s32);
extern s32 AiTryHeal(Actor *, s32, f32);
extern s32 btlPartyLeft;
extern s32 AiTryRevive(Actor *);
extern s32 AiBuffShortfall(s32, s32);
extern s32 AiSelectSpell(Actor *, s32);
extern s32 AiPickBuffTarget(s32);
extern s32 AiTrySkill(Actor *, s32, s32);
extern s32 AiTryRandomSkill();
extern s32 AiUseSupportSpell(Actor *, s32);
extern Record *btlChrParams;
extern s32 gSpecialBattle;
extern s32 AiFindAilingAlly(s32);
extern s32 AiFindWoundedAlly(f32);
extern s32 AiFindMostAiling(void);
extern s32 AiTryOffenseSpell(Actor *, s32);
extern void BtlFindOpenSpots(f32 *, s32);
extern Plan aiSkillUse[];
extern Move *gPartyMoves;
extern s32 btlEnemiesLeft;
extern f32 AiMeanParamChange(s32);
extern s32 btlRageTimer[];
extern Counter *btlChrSkills;

void AiCriticalNearestToAct(Actor *object) {
    Actor *actors = btlEnemyUnits;
    s32 i;
    f32 best = 9999.9f;
    f32 position;

    for (i = 4; i < 12; i++) {
        if (actors[i - 4].life >= 0x40) {
            position = actors[i - 4].charge;
            if (actors[i - 4].unkC0 == 2) {
                position = 1.0f - position;
            }
            if (position < best) {
                object->target = i;
                best = position;
            }
        }
    }
    BtlUnitSetState(object, 0x86);
}

s32 AiTryDefend(Actor *object) {
    if ((f32)object->health / (f32)object->maxHealth <= 0.1f) {
        object->target = AiPickTarget(object, 0, 4);
        BtlUnitSetState(object, 0x84);
        return 1;
    }
    return 0;
}

void AiTacticBasic(Actor *object) {
    if (AiTryHeal(object, 0, 0.3f) == 0 && AiTryDefend(object) == 0) {
        if (syRand() * (1.0f / 32768) < 0.2f) {
            AiCriticalNearestToAct(object);
        } else {
            object->target = AiPickTarget(object, 0, 4);
            BtlUnitSetState(object, 0x85);
        }
    }
}

void AiTacticSupport(Actor *actor) {
    f32 score[4];
    s32 best;
    s32 found;
    s32 i;

    if (AiTryRevive(actor) != 0) {
        return;
    }
    if (AiTryHeal(actor, 0, 0.3f) != 0) {
        return;
    }
    if (AiTryDefend(actor) != 0) {
        return;
    }
    best = 0;
    score[0] = Random() * 0.5f + AiBuffShortfall(1, 0);
    score[1] = Random() * 0.5f + AiBuffShortfall(2, 0);
    score[2] = Random() * 0.5f + AiBuffShortfall(4, 0);
    score[3] = Random() * 0.5f + AiBuffShortfall(8, 0);
    if (score[best] < score[1]) {
        best = 1;
    }
    if (score[best] < score[2]) {
        best = 2;
    }
    if (score[best] < score[3]) {
        best = 3;
    }
    if (score[best] >= 1.0f) {
        found = 0;
        switch (best) {
        case 0:
            if (AiSelectSpell(actor, 0x18) != 0) {
                found = AiPickBuffTarget(1);
            }
            break;
        case 1:
            if (AiSelectSpell(actor, 0x12) != 0) {
                found = AiPickBuffTarget(2);
            }
            break;
        case 2:
            if (AiSelectSpell(actor, 0x1F) != 0) {
                found = AiPickBuffTarget(4);
            }
            break;
        case 3:
            if (AiSelectSpell(actor, 8) != 0) {
                found = AiPickBuffTarget(8);
            }
            break;
        }
        if (found != 0) {
            actor->target = found & 0xF;
            BtlUnitSetState(actor, 0xA0);
            return;
        }
    }
    if (!(actor->boosts[0] < 2 && AiBuffShortfall(0xF, 5) > btlPartyLeft * 15)) {
        f32 roll = Random();

        if (roll < 0.6f) {
            if (roll < 0.1f) {
                if (AiTryRandomSkill(actor, 0) != 0) {
                    return;
                }
            }
            actor->target = AiPickTarget(actor, 0, 4);
            BtlUnitSetState(actor, 0x85);
            return;
        }
    } else {
        if ((u32)(*((s32 *)actor->data) - 5) < 2 && AiTrySkill(actor, 3, actor->index) != 0) {
            return;
        }
    }
    if (actor->boosts[1] == 0) {
        for (i = 0; i < 4; i++) {
            if (btlUnits[i].life == 0xA0 && btlUnits[i].command == 0x12) {
                break;
            }
        }
        if (i >= 4 && AiSelectSpell(actor, 0x12) != 0) {
            actor->target = actor->index;
            BtlUnitSetState(actor, 0xA0);
            return;
        }
    }
    if (AiUseSupportSpell(actor, 0) == 0) {
        actor->target = AiPickTarget(actor, 0, 4);
        BtlUnitSetState(actor, 0x85);
    }
}

void AiTacticHealer(Actor *actor) {
    f32 spot[4];
    f32 roll;
    s32 mask;

    if (AiTryRevive(actor) != 0) {
        return;
    }
    if (AiTryHeal(actor, 1, 0.6f) != 0) {
        return;
    }
    if (*((s32 *)actor->data) == 2) {
        if (AiFindAilingAlly(0x80) + AiFindWoundedAlly(0.3f) >= 0x200) {
            if (AiTrySkill(actor, 2, actor->index) != 0) {
                return;
            }
        }
    } else if (*((s32 *)actor->data) == 4 || *((s32 *)actor->data) == 7) {
        if (AiFindAilingAlly(0x7F) >= 0x200) {
            if (AiTrySkill(actor, 3, actor->index) != 0) {
                return;
            }
        }
    }
    mask = AiFindMostAiling();
    if (mask >= 0 && AiSelectSpell(actor, 0x23) != 0) {
        actor->target = mask;
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    mask = AiFindAilingAlly(0x1A);
    if (mask != 0 && AiSelectSpell(actor, 0x23) != 0) {
        actor->target = mask & 0xF;
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    mask = AiFindAilingAlly(5);
    if (mask != 0 && AiSelectSpell(actor, 0x21) != 0) {
        actor->target = mask & 0xF;
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    mask = AiFindAilingAlly(0x60);
    if (mask != 0 && AiSelectSpell(actor, 0x22) != 0) {
        actor->target = mask & 0xF;
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    if ((f32)actor->health / actor->maxHealth <= 0.3f) {
        if (Random() < 0.7f) {
            goto defend;
        }
        goto wait;
    }
    roll = Random();
    if (roll < 0.1f) {
        if (AiTryOffenseSpell(actor, 0) != 0) {
            return;
        }
    } else if (roll < 0.2f) {
        if (AiSelectSpell(actor, 0xA) != 0) {
            actor->target = AiPickTarget(actor, 0, 7);
            BtlUnitSetState(actor, 0xA0);
            return;
        }
    } else if (roll < 0.4f) {
    defend:
        actor->target = AiPickTarget(actor, 0, 4);
        BtlUnitSetState(actor, 0x84);
        return;
    } else if (roll < 0.5f) {
    wait:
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
    actor->target = AiPickTarget(actor, 0, 4);
    BtlUnitSetState(actor, 0x85);
}

void AiTacticAllOut(Actor *actor) {
    s32 i;
    s32 rank;

    if (Random() < 0.6f) {
        s32 *choice = aiSkillUse[*((s32 *)actor->data)].choice;

        for (rank = 6; rank > 0; rank--) {
            for (i = 0; i < 6; i++, choice++) {
                if ((*choice & 0xF) == rank && AiTrySkill(actor, i, 0) != 0) {
                    if (gPartyMoves[actor->command].kind == 5) {
                        actor->target = AiPickTarget(actor, 0, 7);
                    } else {
                        actor->target = AiPickTarget(actor, 0, 4);
                    }
                    return;
                }
            }
            choice -= 6;
        }
    }
    if ((Random() < 0.6f && AiTryOffenseSpell(actor, 1) != 0) || (Random() < 0.6f && AiTryOffenseSpell(actor, 2) != 0) || AiTryOffenseSpell(actor, 3) != 0 || AiTryOffenseSpell(actor, 4) != 0) {
        return;
    }
    if (Random() < 0.7f) {
        AiCriticalNearestToAct(actor);
        return;
    }
    actor->target = AiPickTarget(actor, 0, 4);
    BtlUnitSetState(actor, 0x85);
}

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

/* A creature's choice when its turn comes: guard at random, or start a move. */
void AiTacticSaving(Actor *actor) {
    f32 spot[4];

    if (AiTryRevive(actor) != 0) {
        return;
    }
    if ((f32)syRand() * 3.0517578125e-05f < 0.7f) {
        actor->target = AiPickTarget(actor, 0, 4);
        BtlUnitSetState(actor, 0x84);
        return;
    }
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

void AiTacticScripted(Actor *actor) {
    f32 roll;

    actor->target = AiPickTarget(actor, 0, 1);
    actor->command = 0;
    if (btlRageTimer[0] == 0x4B0) {
        roll = Random();
        if (roll < 0.5f) {
            AiTrySkill(actor, 2, actor->target);
        } else if (roll < 0.65f) {
            AiTrySkill(actor, 3, actor->target);
        } else if (roll < 0.8f) {
            AiTrySkill(actor, 4, actor->target);
        } else if (roll < 0.95f) {
            AiTrySkill(actor, 5, actor->target);
        }
        if (actor->command == 0) {
            actor->command = 0x65;
            actor->level = 1;
            actor->target = actor->index;
            BtlUnitSetState(actor, 0xA1);
        }
        actor->charge = 0;
        return;
    }
    roll = Random();
    if (roll < 0.45f) {
        AiTrySkill(actor, 5, actor->target);
        if (actor->command != 0) {
            return;
        }
        AiTrySkill(actor, 4, actor->target);
        if (actor->command != 0) {
            return;
        }
        AiTrySkill(actor, 3, actor->target);
        if (actor->command != 0) {
            return;
        }
    } else if (roll < 0.7f) {
        AiSelectSpell(actor, 0x1C);
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x1A);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x1B);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x19);
        }
    } else if (roll < 0.95f) {
        AiSelectSpell(actor, 0x16);
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x11);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x17);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x10);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x15);
        }
    }
    if (actor->command != 0) {
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    AiSelectSpell(actor, 7);
    if (actor->command == 0) {
        AiSelectSpell(actor, 0x25);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 6);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 0x24);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 5);
    }
    if (actor->command != 0) {
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    AiTrySkill(actor, 2, actor->target);
    if (actor->command != 0) {
        return;
    }
    AiTrySkill(actor, 1, actor->target);
    if (actor->command != 0) {
        return;
    }
    AiTrySkill(actor, 0, actor->target);
    if (actor->command != 0) {
        return;
    }
    AiSelectSpell(actor, 4);
    if (actor->command == 0) {
        AiSelectSpell(actor, 3);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 2);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 1);
    }
    if (actor->command != 0) {
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    if (Random() < 0.3f && !(actor->status & 0x40) && actor->points2 > 0) {
        Choice *choice = &btlChrSkills[*((s32 *)actor->data)].last;

        if (choice->level > 0) {
            actor->command = choice->move;
            actor->level = choice->level;
            BtlUnitSetState(actor, 0xA1);
            return;
        }
    }
    actor->command = 0x65;
    actor->level = 1;
    actor->target = actor->index;
    BtlUnitSetState(actor, 0xA1);
}
