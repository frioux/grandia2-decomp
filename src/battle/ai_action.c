/* Which of its actions an enemy takes: the pattern sets in its data. */
#include "common.h"
#include "btl_actor.h"

extern Actor btlUnits[];
extern Actor btlEnemyUnits[];
extern s32 btlPartyLeft;
extern s32 btlEnemiesLeft;
extern s32 btlPartyCountAtStart;
extern s32 btlEnemyCountAtStart;
extern s32 btlPhase;
extern s32 dbgAiActionSet;
extern s32 dbgAiSkill;
extern s32 AiPickTarget(Actor *, s32, s32);

ActionSet *AiEnemySelectActionSet(Actor *actor) {
    ActionSet *pattern;
    s32 i;

    for (i = 0, pattern = &((EnemyData *)actor->data)->template.patterns[3]; i < 3; i++, pattern--) {
        actor->level = 3 - i;
        switch ((s8)pattern->condition) {
        case 1:
            return pattern;
        case 2: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlEnemyUnits; j < 8; j++, other++) {
                if (other->life >= 0x40 && other->sheet.hp < other->sheet.maxHp / 2) {
                    return pattern;
                }
            }
            break;
        }
        case 3:
            if (btlEnemiesLeft < btlEnemyCountAtStart) {
                return pattern;
            }
            break;
        case 4: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlEnemyUnits; j < 8; j++, other++) {
                if (other->life >= 0x40 && other->sheet.status & ~0x80) {
                    return pattern;
                }
            }
            break;
        }
        case 5: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlEnemyUnits; j < 8; j++, other++) {
                if (other->life >= 0x40 && (other->sheet.boosts[0] < 0 || other->sheet.boosts[1] < 0 || other->sheet.boosts[2] < 0 || other->sheet.boosts[3] < 0)) {
                    return pattern;
                }
            }
            break;
        }
        case 6:
            if (actor->sheet.hp < actor->sheet.maxHp / 2) {
                return pattern;
            }
            break;
        case 7:
            if (actor->sheet.status & ~0x80) {
                return pattern;
            }
            break;
        case 8:
            if (actor->sheet.boosts[0] < 0 || actor->sheet.boosts[1] < 0 || actor->sheet.boosts[2] < 0 || actor->sheet.boosts[3] < 0) {
                return pattern;
            }
            break;
        case 9:
            if (actor->sheet.boosts[0] > 0 || actor->sheet.boosts[1] > 0 || actor->sheet.boosts[2] > 0 || actor->sheet.boosts[3] > 0) {
                return pattern;
            }
            break;
        case 10: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->life >= 3 && other->sheet.hp < other->sheet.maxHp / 2) {
                    return pattern;
                }
            }
            break;
        }
        case 11:
            if (btlPartyLeft < btlPartyCountAtStart) {
                return pattern;
            }
            break;
        case 12: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->life >= 3 && other->sheet.status & ~0x80) {
                    return pattern;
                }
            }
            break;
        }
        case 13: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->life >= 3 && (other->sheet.boosts[0] < 0 || other->sheet.boosts[1] < 0 || other->sheet.boosts[2] < 0 || other->sheet.boosts[3] < 0)) {
                    return pattern;
                }
            }
            break;
        }
        case 14: {
            Actor *other;
            s32 j;

            for (j = 0, other = btlUnits; j < 4; j++, other++) {
                if (other->life >= 3 && (other->sheet.boosts[0] > 0 || other->sheet.boosts[1] > 0 || other->sheet.boosts[2] > 0 || other->sheet.boosts[3] > 0)) {
                    return pattern;
                }
            }
            break;
        }
        }
    }
    actor->level = 0;
    return pattern;
}

void AiEnemyChooseCommand(Actor *actor, s32 opening) {
    ActionSet *pattern;
    EnemySkill *skill;
    f32 roll;
    s32 total;
    s32 i;
    if (btlPhase != 0x80) {
        return;
    }
    if (dbgAiActionSet < 4) {
        actor->level = dbgAiActionSet;
        pattern = &((EnemyData *)actor->data)->template.patterns[dbgAiActionSet];
    } else
        if (opening == 1) {
        actor->level = 3;
        pattern = &((EnemyData *)actor->data)->template.patterns[3];
        if (pattern->condition != 0xF) {
            actor->level = 0;
            pattern = &((EnemyData *)actor->data)->template.patterns[0];
        }
    } else {
        pattern = AiEnemySelectActionSet(actor);
    }
    if (dbgAiSkill < 5) {
        actor->skill = dbgAiSkill;
    } else {
        s8 *weight = pattern->weight;
        total = 0;
        roll = ((s32 (*)(void)) (*((s32 *) 0x101970)))() * 0.000030517578f;
        for (i = 4; i >= 0; i--) {
            total += *(weight++);
        }
        weight -= 5;
        for (i = 0; i < 5; i++, weight++) {
            roll -= ((f32) (*weight)) / total;
            if (((*weight) == 100) || (roll <= 0.0f)) {
                break;
            }
        }
        actor->skill = i;
    }
    skill = &((EnemyData *)actor->data)->skills[actor->skill];
    if ((((skill->cost > 0) && ((actor->sheet.mp < skill->cost) || (actor->sheet.status & 0x20))) || ((skill->cost2 > 0) && ((actor->sheet.sp < skill->cost2) || (actor->sheet.status & 0x40)))) || (actor->skill >= 5)) {
        actor->skill = 0;
        skill = &((EnemyData *)actor->data)->skills[0];
    }
    actor->command = skill->move;
    if (actor->sheet.status & 8) {
        do {
            actor->target = AiPickTarget(actor, 2, 1);
        }
        while (actor->target == actor->index);
        return;
    }
    switch (skill->area) {
        case 8:
        case 10:
        case 12:
            actor->target = actor->index;
            break;
        case 1:
        case 2:
        case 3:
        case 11:
            actor->target = AiPickTarget(actor, 1, skill->targets);
            break;
        default:
            actor->target = AiPickTarget(actor, 0, skill->targets);
            break;
    }
}
