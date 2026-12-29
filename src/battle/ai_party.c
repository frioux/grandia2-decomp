/* How a party member acting on their own picks skills, spells and items. */
#include "common.h"
#include "btl_actor.h"
#include "slots.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    u8 unk0[0x23];
    u8 options;
} Flags;

/* a skill or spell of gPartyMoves, as the AI reads it (btl_list.h has the
 * window's view) */
typedef struct {
    u8 unk0[0x14];
    s16 cost;
    s8 type;
    s8 kind;
    u8 unk18[0x2];
    s16 weight;
    u8 unk1C[0x14];
    u8 status;
    u8 unk31[0x3B];
} Move;

/* An actor as the choice of a move sees it. */
typedef struct {
    s8 move;
    s8 level;
    u8 unk2[2];
} Choice;

typedef struct {
    s32 flags[6];
} Usable;


extern Flags btlSaveStatus;
extern s32 btlRageTimer[];
extern void AiTacticScripted(Actor *);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlSchedActStart(Actor *);
extern s32 AiAnyEnemyOutranks(Actor *);
extern void AiTacticSupport(Actor *);
extern void AiTacticSaving(Actor *);
extern void AiTacticAllOut(Actor *);
extern void AiTacticHealer(Actor *);
extern void AiTacticOffense(Actor *);
extern void AiTacticBasic(Actor *);
extern Move *gPartyMoves;
extern Actor btlUnits[];
extern Actor btlEnemyUnits[];
extern Choice *btlEggSpells;
extern f32 btlUnitMpCostRate[];
extern Choice (*btlChrSkills)[6];
extern Usable aiSkillUse[];
extern f32 btlUnitSpCostRate[];

void AiPartyChooseCommand(Actor *actor) {
    s32 mode;
    s32 low;

    if (btlRageTimer[0] > 0 && *((s32 *)actor->data) == 3) {
        AiTacticScripted(actor);
        return;
    }
    if (actor->sheet.status & 8) {
        do {
            actor->target = AiPickTarget(actor, 2, 1);
        } while (actor->target == actor->index);
        if (Random() < 0.5f) {
            BtlUnitSetState(actor, 0x85);
        } else {
            BtlUnitSetState(actor, 0x86);
        }
        return;
    }
    if (!(btlSaveStatus.options & 0x10)) {
        BtlSchedActStart(actor);
        BtlUnitSetState(actor, 0x81);
        return;
    }
    low = btlSaveStatus.options & 0xF;
    if (low == 0) {
        if (actor->sheet.tactics == 0) {
            BtlSchedActStart(actor);
            BtlUnitSetState(actor, 0x81);
            return;
        }
        mode = actor->sheet.tactics;
    } else {
        mode = low;
    }
    if (mode == 7) {
        switch (*((s32 *)actor->data)) {
        case 1:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 4 : 1;
            break;
        case 2:
            mode = 5;
            break;
        case 3:
            mode = 4;
            break;
        case 4:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 5 : 6;
            break;
        case 5:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 6 : 5;
            break;
        case 6:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 2 : 1;
            break;
        case 7:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 6 : 1;
            break;
        }
    }
    switch (mode) {
    case 2:
        AiTacticSupport(actor);
        break;
    case 3:
        AiTacticSaving(actor);
        break;
    case 4:
        AiTacticAllOut(actor);
        break;
    case 5:
        AiTacticHealer(actor);
        break;
    case 6:
        AiTacticOffense(actor);
        break;
    default:
        AiTacticBasic(actor);
        break;
    }
}

s32 AiFindWoundedAlly(f32 ratio) {
    s32 taken[4];
    Actor *unit = btlUnits;
    s32 found = 0;
    s32 best = 0;
    s32 lowest = 99999;
    s32 i;

    for (i = 3; i >= 0; i--) {
        taken[i] = 0;
    }
    for (i = 0; i < 4; i++, unit++) {
        do {
        } while (0);
        if (unit->life == 0xA0) {
            Move *move = &gPartyMoves[unit->command];

            if (move->type == 1 && unit->target < 4) {
                if (move->kind == 3) {
                    return 0;
                }
                taken[unit->target] = move->type;
            }
        }
    }
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life >= 0x40 && (f32)unit->sheet.hp / unit->sheet.maxHp <= ratio && taken[i] == 0) {
            if (unit->sheet.hp < lowest) {
                lowest = unit->sheet.hp;
                best = i;
            }
            found++;
        }
    }
    return (found << 8) + best;
}

s32 AiFindAilingAlly(s32 mask) {
    s32 covered[4];
    s32 count = 0;
    s32 pick = 0;
    s32 i;
    Actor *actor;
    actor = btlUnits;
    for (i = 3; i >= 0; i--) {
        covered[i] = 0;
    }
    for (i = 0; i < 4; i++, actor++) {
        if ((actor->life == 0xA0) && (actor->target < 4)) {
            Move *move = &gPartyMoves[actor->command];
            if (((move->type < 5) || (move->type == 8)) && (move->status & mask)) {
                if (move->kind == 3) {
                    return 0;
                }
                if (move) {
                    covered[actor->target] = 1;
                } else {
                    covered[actor->target] = 1;
                }
            }
        }
    }
    for (i = 0, actor = btlUnits; i < 4; i++, actor++) {
        if (((actor->life != 0) && (actor->sheet.status & mask)) && (covered[i] == 0)) {
            count++;
            if ((((f32) syRand()) * 0.000030517578125f) <= (1.0f / count)) {
                pick = i;
            }
        }
    }
    return (count << 8) + pick;
}

s32 AiFindMostAiling(void) {
    f32 score[4];
    f32 best;
    s32 pick;
    s32 i;
    s32 j;
    s32 bit;
    Actor *actor;

    for (i = 0; i < 4; i++) {
        score[i] = 0.0f;
        if (btlUnits[i].life >= 0x40) {

            for (bit = 1; bit < 0x80; bit *= 2) {
                if (btlUnits[i].sheet.status & bit) {
                    actor = btlUnits;
                    for (j = 0; j < 4; j++, actor++) {
                        if (actor->life == 0xA0 && actor->target < 4) {
                            Move *move = &gPartyMoves[actor->command];
                            if ((move->type < 5 || move->type == 8) && (move->status & bit) &&
                                (actor->target == i || move->kind == 3)) {
                                break;
                            }
                        }
                    }
                    if (j >= 4) {
                        score[i] += 1.0f;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        score[i] += ((s32 (*)(void)) * (s32 *)syRandSlot)() * 0.000030517578f * 0.5f;
    }
    best = 2.0f;
    pick = 4;
    for (i = 0; i < 4; i++) {
        if (best <= score[i]) {
            best = score[i];
            pick = i;
        }
    }
    return pick < 4 ? pick : -1;
}

s32 AiPickBuffTarget(s32 which) {
    s32 bonus[4];
    s32 pick;
    s32 count;
    f32 best;
    f32 value;
    Actor *unit;
    s32 i;

    bonus[0] = bonus[1] = bonus[2] = bonus[3] = 0;
    pick = 0;
    count = 0;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life == 0xA0 && unit->target < 4) {
            if (which & 1 && unit->command == 0x18) {
                bonus[unit->target] += 2;
            } else if (which & 2 && unit->command == 0x12) {
                bonus[0]++;
            } else if (which & 4 && unit->command == 0x1F) {
                bonus[unit->target] += 2;
            } else if (which & 8 && unit->command == 8) {
                bonus[0]++;
            }
        }
    }
    if (which & 0xA) {
        bonus[1] = bonus[2] = bonus[3] = bonus[0];
    }
    best = which & 0x10 ? -20.0f : 20.0f;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life >= 0x40) {
            value = Random() * 0.5f + bonus[i];
            if (which & 1) {
                value += unit->sheet.boosts[0];
            } else if (which & 2) {
                value += unit->sheet.boosts[1];
            } else if (which & 4) {
                value += unit->sheet.boosts[2];
            } else if (which & 8) {
                value += unit->sheet.boosts[3];
            }
            if (which & 0x10 ? best < value : value < best) {
                pick = i;
                best = value;
                count++;
            }
        }
    }
    return (count << 8) + pick;
}

s32 AiBuffShortfall(s32 which, s32 limit) {
    s32 bonus[4][4];
    s32 short_of = 0;
    s32 i;
    Actor *unit;
    s32 *p;

    for (i = 0, p = bonus[0]; i < 16; i++) {
        *p++ = 0;
    }
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life == 0xA0 && unit->target < 4) {
            if (which & 1 && unit->command == 0x18) {
                bonus[0][unit->target] += 2;
            }
            if (which & 2 && unit->command == 0x12) {
                bonus[1][0]++;
            }
            if (which & 4 && unit->command == 0x1F) {
                bonus[2][unit->target] += 2;
            }
            if (which & 8 && unit->command == 8) {
                bonus[3][0]++;
            }
        }
    }
    bonus[1][1] = bonus[1][2] = bonus[1][3] = bonus[1][0];
    bonus[3][1] = bonus[3][2] = bonus[3][3] = bonus[3][0];
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life >= 0x40) {
            if (which & 1) {
                s32 left = unit->sheet.boosts[0] + bonus[0][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 2) {
                s32 left = unit->sheet.boosts[1] + bonus[1][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 4) {
                s32 left = unit->sheet.boosts[2] + bonus[2][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 8) {
                s32 left = unit->sheet.boosts[3] + bonus[3][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
        }
    }
    return short_of;
}

/* The mean of the stat changes, those in `mask`, over the enemies still up. */
f32 AiMeanParamChange(s32 mask) {
    f32 total = 0.0f;
    Actor *enemy = btlEnemyUnits;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 12; i++, enemy++) {
        if (enemy->life >= 0x40) {
            count++;
            if (mask & 1) {
                total += enemy->sheet.boosts[0];
            }
            if (mask & 2) {
                total += enemy->sheet.boosts[1];
            }
            if (mask & 4) {
                total += enemy->sheet.boosts[2];
            }
            if (mask & 8) {
                total += enemy->sheet.boosts[3];
            }
        }
    }
    if (count == 0) {
        return 0.0f;
    }
    return total / (f32)count;
}

s32 AiPickHealSpell(Actor *actor, s32 type) {
    Choice *choices;
    Move *move;
    s32 best;
    s32 chosen;
    s32 level;
    s32 i;

    if (!(actor->sheet.status & 0x20) && actor->sheet.egg >= 700 && !(actor->options & 0x800)) {
        choices = btlEggSpells + (actor->sheet.egg * 18 - 700 * 18);
        best = 0;
        chosen = 0;
        for (i = 0; i < 18; i++) {
            if (choices[i].level > 0) {
                move = &gPartyMoves[choices[i].move];
                if (move->type == 1 &&
                    actor->sheet.mp >= (s32)floorf(move->cost * btlUnitMpCostRate[actor->index] + 0.001f) &&
                    (type != 0 || move->kind == 1) && (type != 1 || move->kind != type) && best < move->weight) {
                    chosen = choices[i].move;
                    best = move->weight;
                    level = choices[i].level;
                }
            }
        }
        if (chosen != 0) {
            actor->command = chosen;
            actor->level = level;
            return 1;
        }
    }
    return 0;
}

s32 AiSelectSpell(Actor *actor, s32 move) {
    Choice *choices;
    s32 i;

    if (!(actor->sheet.status & 0x20) && actor->sheet.egg >= 700 && !(actor->options & 0x800)) {
        choices = btlEggSpells + (actor->sheet.egg * 18 - 700 * 18);
        for (i = 0; i < 18; i++) {
            if (choices[i].move == move && choices[i].level > 0 &&
                actor->sheet.mp >= (s32)floorf(gPartyMoves[choices[i].move].cost * btlUnitMpCostRate[actor->index] + 0.001f)) {
                actor->command = choices[i].move;
                actor->level = choices[i].level;
                return 1;
            }
        }
    }
    return 0;
}

s32 AiTryRandomSkill(Actor *actor) {
    s32 i;

    actor->command = 0;
    if (!(actor->sheet.status & 0x40)) {
        Choice *choices = btlChrSkills[*((s32 *)actor->data)];
        s32 *usable = aiSkillUse[*((s32 *)actor->data)].flags;
        s32 count = 0;

        for (i = 0; i < 6; i++, choices++, usable++) {
            if ((*usable & 0x10) && choices->level > 0) {
                if (actor->sheet.sp >= (s32)floorf(gPartyMoves[choices->move].cost * btlUnitSpCostRate[actor->index] + 0.001f)) {
                    count++;
                    if ((f32)syRand() * 0.000030517578125f <= 1.0f / count) {
                        actor->command = choices->move;
                        actor->level = choices->level;
                    }
                }
            }
        }
    }
    if (actor->command != 0) {
        if (gPartyMoves[actor->command].kind == 5) {
            actor->target = AiPickTarget(actor, 0, 7);
        } else {
            actor->target = AiPickTarget(actor, 0, 4);
        }
        BtlUnitSetState(actor, 0xA1);
        return 1;
    }
    return 0;
}

s32 AiTrySkill(Actor *actor, s32 slot, s32 target) {
    Choice *choice = &btlChrSkills[*((s32 *)actor->data)][slot];

    if (!(actor->sheet.status & 0x40) && choice->level > 0) {
        if (actor->sheet.sp >= (s32)floorf(gPartyMoves[choice->move].cost * btlUnitSpCostRate[actor->index] + 0.001f)) {
            actor->command = choice->move;
            actor->level = choice->level;
            actor->target = target;
            BtlUnitSetState(actor, 0xA1);
            return 1;
        }
    }
    return 0;
}

s32 AiTryHeal(Actor *object, s32 stronger, f32 ratio) {
    s32 found = AiFindWoundedAlly(ratio);
    if (found == 0) {
        return 0;
    }
    if ((((stronger != 0) && (found >= 0x200)) && (AiPickHealSpell(object, 1) != 0)) || (AiPickHealSpell(object, 0) != 0)) {
        object->target = found & 0xF;
        BtlUnitSetState(object, 0xA0);
        return 1;
    }
    return 0;
}

s32 AiTryRevive(void *arg0) {
    s32 temp_v0;

    temp_v0 = AiFindAilingAlly(0x80);
    if ((temp_v0 != 0) && (AiSelectSpell(arg0, 0xF) != 0)) {
        *(s32 *)((u8 *)(arg0) + 0x58) = (s32) (temp_v0 & 0xF);
        BtlUnitSetState(arg0, 0xA0);
        return 1;
    }
    return 0;
}

s32 AiTryOffenseSpell(Actor *actor, s32 category) {
    s32 ids[8];
    f32 best = 1.0f;
    s32 move = 0;
    s32 level = 0;
    s32 i;

    if (!(actor->sheet.status & 0x20) && actor->sheet.egg >= 700 && !(actor->options & 0x800)) {
        switch (category) {
        case 1:
            ids[0] = 0x1B;
            ids[1] = 0x1C;
            ids[2] = 0x25;
            ids[3] = 0x17;
            ids[4] = 0x16;
            i = 4;
            break;
        case 2:
            ids[0] = 3;
            ids[1] = 4;
            ids[2] = 7;
            ids[3] = 0x11;
            ids[4] = 0x1A;
            i = 4;
            break;
        case 3:
            ids[0] = 2;
            ids[1] = 6;
            ids[2] = 0x10;
            ids[3] = 0x24;
            ids[4] = 0x19;
            ids[5] = 0x15;
            i = 5;
            break;
        case 4:
            ids[0] = 1;
            ids[1] = 5;
            ids[2] = 0x1E;
            i = 2;
            break;
        default:
            ids[0] = 1;
            ids[1] = 2;
            ids[2] = 5;
            ids[3] = 6;
            ids[4] = 0x10;
            i = 4;
            break;
        }
        for (; i >= 0; i--) {
            s32 ok = AiSelectSpell(actor, ids[i]);
            f32 score = ok + SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 0.5f;

            if (best <= score) {
                move = actor->command;
                best = score;
                level = actor->level;
            }
        }
        if (level > 0) {
            actor->level = level;
            actor->command = move;
            if (gPartyMoves[move].kind == 5) {
                actor->target = AiPickTarget(actor, 0, 7);
            } else {
                actor->target = AiPickTarget(actor, 0, 4);
            }
            BtlUnitSetState(actor, 0xA0);
            return 1;
        }
    }
    return 0;
}

s32 AiUseSupportSpell(Actor *actor, s32 category) {
    f32 roll;
    s32 count;
    s32 i;
    if (((actor->sheet.status & 0x20) || (actor->sheet.egg < 700)) || (actor->options & 0x800)) {
        return 0;
    }
    {
        s32 ids[8];
        f32 weight[8];
        f32 total;
        switch (category) {
        case 1:
            ids[0] = 0x1E;
            weight[0] = 3.0f;
            ids[1] = 0x20;
            weight[1] = 4.0f;
            ids[2] = 9;
            weight[2] = 2.0f;
            ids[3] = 0x28;
            weight[3] = 2.0f;
            ids[4] = 2;
            weight[4] = 1.0f;
            ids[5] = 5;
            weight[5] = 1.0f;
            ids[6] = 0x10;
            weight[6] = 1.0f;
            count = 6;
            break;
        case 2:
            ids[0] = 0x1D;
            weight[0] = 1.0f;
            ids[1] = 0x13;
            weight[1] = 2.0f;
            ids[2] = 0x26;
            weight[2] = 1.0f;
            ids[3] = 0x27;
            weight[3] = 2.0f;
            count = 3;
            break;
        default:
            ids[0] = 0x18;
            weight[0] = 3.0f;
            ids[1] = 0x12;
            weight[1] = 3.0f;
            ids[2] = 0x1F;
            weight[2] = 1.0f;
            ids[3] = 8;
            weight[3] = 2.0f;
            count = 3;
            break;
        }
        total = 0.0f;
        for (i = count; i >= 0; i--) {
            if (AiSelectSpell(actor, ids[i]) != 0) {
                total += weight[i];
            } else {
                weight[i] = 0.0f;
            }
        }
        if (total <= 0.0f) {
            return 0;
        }
        total *= ((s32 (*)(void))(*((s32 *)0x101970)))() * 0.000030517578f;
        for (i = count; i > 0; i--) {
            total -= weight[i];
            if (total <= 0.0f) {
                break;
            }
        }
        if (AiSelectSpell(actor, ids[i]) == 0) {
            return 0;
        }
    }
    switch (category) {
    case 1: {
        actor->target = AiPickTarget(actor, 0, 7);
        if (gPartyMoves[actor->command].status & btlUnits[actor->target].sheet.immunity) {
            return;
        }
        break;
    }
    case 2:
        actor->target = AiPickTarget(actor, 0, 4);
        switch (actor->command) {
        case 0x1D:
            if (btlUnits[actor->target].sheet.boosts[0] < (-4)) {
                return 0;
            }
            break;
        case 0x13:
            if (btlUnits[actor->target].sheet.boosts[1] < (-4)) {
                return 0;
            }
            break;
        case 0x26:
            if (btlUnits[actor->target].sheet.boosts[2] < (-4)) {
                return 0;
            }
            break;
        case 0x27:
            if (btlUnits[actor->target].sheet.boosts[3] < (-4)) {
                return 0;
            }
            break;
        }
        break;
    default:
        if (actor->command == 0x12) {
            if (btlUnits[actor->index].sheet.boosts[1] >= 5) {
                return 0;
            }
            actor->target = actor->index;
        } else if (actor->command == 8) {
            if (btlUnits[actor->index].sheet.boosts[3] >= 5) {
                return 0;
            }
            actor->target = actor->index;
        } else {
            f32 chance[7];
            s32 j;
            roll = 0.0f;
            if (actor->command == 0x18) {
                chance[0] = 3.0f;
                chance[1] = 1.0f;
                chance[2] = 1.0f;
                chance[3] = 2.0f;
                chance[4] = 2.0f;
                chance[5] = 3.0f;
                chance[6] = 2.0f;
            } else {
                chance[0] = 1.0f;
                chance[1] = 2.0f;
                chance[2] = 2.0f;
                chance[3] = 1.0f;
                chance[4] = 3.0f;
                chance[5] = 1.0f;
                chance[6] = 1.0f;
            }
            for (j = 3; j >= 0; j--) {
                if (btlUnits[j].life >= 0x40) {
                    roll += chance[*((s32 *)btlUnits[j].data)];
                } else {
                    chance[*((s32 *)btlUnits[j].data)] = 0.0f;
                }
            }
            roll *= ((s32 (*)(void))(*((s32 *)0x101970)))() * 0.000030517578f;
            for (j = 3; j > 0; j--) {
                roll -= chance[*((s32 *)btlUnits[j].data)];
                if (roll <= 0.0f) {
                    break;
                }
            }
            actor->target = j;
            if (actor->command == 0x18) {
                if (btlUnits[j].sheet.boosts[0] >= 5) {
                    return 0;
                }
            } else if (btlUnits[j].sheet.boosts[2] >= 5) {
                return 0;
            }
        }
        break;
    }
    BtlUnitSetState(actor, 0xA0);
    return 1;
}
