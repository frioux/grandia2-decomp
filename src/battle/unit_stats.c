/* The fighters' sheets of numbers: what abilities, equipment, skills and level
 * add, and setting up the party at the start of a battle. */
#include "common.h"
#include "btl_actor.h"
#include "btl_handoff.h"
#include "slots.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    s32 unk0;
    u32 frames;
} PartyMotion;

/* a party member's record, btlParty[] */
typedef struct {
    s32 id;
    u8 unk4[4];
    s32 unk8;
    u8 unkC[4];
    PartyRecord *sheet;     /* +0x10 */
    void (*setup)(Actor *actor, s32 command);
    u8 unk18[8];
    u8 sound[0x18];
    PartyMotion *motion;    /* +0x38 */
    u8 unk3C[0x34];
    s32 motionFlags;
    u8 unk74[0x6C];
} PartyMember;

/* one level's gain, gLevelTables[(id - 1) * 99 + level] */
typedef struct {
    s32 exp;
    u16 hp;
    u16 mp;
    u16 sp;
    u16 stats[6];
    u8 skill;
    u8 unk17;
} Level;

/* what a piece of equipment adds */
typedef struct {
    u8 unk0[2];
    s16 unk150;
    s16 attack;
    s16 agility;
    s16 moveSpeed;
    u8 unkA;
    s8 elements[5];
    s8 attributes;
    u8 unk11;
    s8 status[8];
    u8 ability;
} Gear;

typedef struct {
    u8 unk0[0x44];
    s32 data;
    u8 unk48[8];
} Item;

/* what a special skill adds at its first level */
typedef struct {
    u8 unk0[0x14];
    s16 maxHealth;
    s16 maxPoints;
    s16 maxPoints2;
    s16 unk150;
    s16 attack;
    s16 agility;
    s16 moveSpeed;
    s16 unk148;
    s16 attackSpeed;
    s8 elements[5];
    s8 status[8];
    u8 effect;
    u8 unk34[0xA];
    s16 growth;             /* +0x3E: percent more per level */
    u8 unk40[0x28];
} SpecialSkill;

/* what a crystal gives at each of its levels */
typedef struct {
    s8 skill;               /* an index in gSkills */
    s8 level;
    s8 unk2[2];
} Step;

typedef struct {
    Step steps[6];
} SkillLevels;

typedef struct {
    f32 x;
    f32 z;
} Point;

typedef struct {
    Point enemies[8];
    Point party[4];
} Formation;

typedef struct {
    u8 unk0[0x10];
    u8 party[4];
} Encounter;

extern f32 btlUnitKnockbackScale[];
extern s32 btlUnitSpTakeBonus[];
extern f32 btlUnitHpDrainRate[];
extern f32 btlUnitMpDrainRate[];
extern s32 btlUnitSpAttackBonus[];
extern s32 btlUnitSpecialPowerBonus[];
extern s32 btlUnitHitAttackDown[];
extern s32 btlUnitHitDefenseDown[];
extern s32 btlUnitDamageIgnore[];
extern f32 btlUnitHpRegen[];
extern f32 btlUnitSpCostRate[];
extern f32 btlUnitMpCostRate[];
extern f32 btlUnitCounterChance[];
extern f32 btlUnitMpRegen[];
extern s32 btlUnitPendingReflect[];
extern f32 btlUnitEvadeCounterChance[];
extern f32 btlUnitTargetDraw[];
extern f32 btlUnitMpAbsorb[];
extern f32 btlUnitCastBonus[];
extern f32 btlUnitRecoveryBonus[];
extern f32 btlUnitItemRecoveryCut[];
extern s32 btlUnitDropBonus[];
extern s32 btlUnitHeavyHitBonus[];
extern s32 btlUnitSchool4StunBonus[];
extern u8 *gItems;
extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern Encounter btlStageSetup;
extern Actor btlUnits[];
extern s32 btlPartyLeft;
extern s32 btlPartyCountAtStart;
extern s32 btlUnitHeldItem[];
extern s32 btlUnitCallbacks[];
extern ChrParam *btlChrParams;
extern SpecialSkill *gSkills;
extern SkillLevels *btlSkillLevels;
extern PartyRecord *btlChrRecords;
extern PartyMember btlParty[];
extern Level *gLevelTables;
extern void *BattleAlloc(s32);

void BtlUnitAbilityApply(Actor *actor, ActorSheet *sheet, s32 ability);
void ActorCalcPartySheet(Actor *actor, ActorSheet *sheet, PartyRecord *record);
void PartySheetInit(Actor *actor, PartyMember *member);
void ActorLoadStats(Actor *unit, PartyMember *source);

void BtlUnitAbilityApply(Actor *actor, ActorSheet *sheet, s32 ability) {
    if (ability < 0x1F) {
        return;
    }
    if (ability < 0x29) {
        btlUnitHpDrainRate[actor->index] += (ability - 0x1E) * 0.1f;
    } else if (ability < 0x33) {
        btlUnitMpDrainRate[actor->index] += (ability - 0x28) * 0.1f;
    } else if (ability < 0x38) {
        btlUnitSpAttackBonus[actor->index] += ability - 0x32;
    } else if (ability < 0x3D) {
        btlUnitSpecialPowerBonus[actor->index] += (ability - 0x37) * 20;
    } else if (ability < 0x47) {
        switch (ability) {
        case 0x3D:
            btlUnitHitAttackDown[actor->index]++;
            break;
        case 0x3E:
            btlUnitHitDefenseDown[actor->index]++;
            break;
        }
    } else if (ability < 0x4C) {
        actor->options |= 0x100;
        sheet->unk1F8 += (ability - 0x46) * 5;
        sheet->unk1FC += (ability - 0x46) * 15;
    } else if (ability < 0x51) {
        sheet->unk1F8 += (ability - 0x4B) * 5;
        sheet->unk1FC += (ability - 0x4B) * 15;
    } else if (ability < 0x56) {
        btlUnitKnockbackScale[actor->index] -= (ability - 0x50) * 0.2f;
        if (btlUnitKnockbackScale[actor->index] < 0.0f) {
            btlUnitKnockbackScale[actor->index] = 0.0f;
        }
    } else if (ability < 0x5B) {
        btlUnitSpTakeBonus[actor->index] += ability - 0x55;
    } else if (ability < 0x60) {
        btlUnitDamageIgnore[actor->index] += (ability - 0x5A) * 50;
    } else if (ability < 0x65) {
        btlUnitHpRegen[actor->index] += (ability - 0x5F) * 0.01f;
    } else if (ability < 0x6A) {
        btlUnitSpCostRate[actor->index] -= (ability - 0x64) * 0.05f;
        if (btlUnitSpCostRate[actor->index] < 0.0f) {
            btlUnitSpCostRate[actor->index] = 0.0f;
        }
    } else if (ability < 0x6F) {
        btlUnitMpCostRate[actor->index] -= (ability - 0x69) * 0.05f;
        if (btlUnitMpCostRate[actor->index] < 0.0f) {
            btlUnitMpCostRate[actor->index] = 0.0f;
        }
    } else if (ability < 0x74) {
        btlUnitCounterChance[actor->index] += (ability - 0x6E) * 0.1f;
    } else if ((u32)(ability - 0x7E) < 5) {
        btlUnitMpRegen[actor->index] += (ability - 0x7D) * 0.01f;
    } else {
        switch (ability) {
        case 0x74:
            sheet->combo++;
            break;
        case 0x75:
            sheet->combo += 2;
            break;
        case 0x76:
            actor->options |= 0x200;
            break;
        case 0x77:
            sheet->evade = 0.0f;
            break;
        case 0x79:
            actor->options |= 0x400;
            break;
        case 0x7A:
            actor->options |= 0x800;
            break;
        }
    }
}

void ActorCalcPartySheet(Actor *actor, ActorSheet *sheet, PartyRecord *record) {
    Gear *gear;
    SpecialSkill *skill;
    ChrParam *param;
    s32 mult;
    s32 scale;

    actor->options &= 0xFF;
    sheet->maxHealth = record->maxHp;
    sheet->maxPoints = record->stat20;
    sheet->maxPoints2 = record->stat24;
    sheet->unk150 = record->stat28;
    sheet->attack = record->stat2A;
    sheet->agility = record->stat2C;
    sheet->moveSpeed = record->stat2E;
    sheet->unk148 = record->stat30;
    sheet->attackSpeed = record->stat32;
    sheet->resist[0] = sheet->resist[1] = sheet->resist[2] = sheet->resist[3] = sheet->resist[4] = 0;
    sheet->ailmentResist = 0;
    sheet->elementLevels[0] = sheet->elementLevels[1] = sheet->elementLevels[2] = sheet->elementLevels[3] = sheet->elementLevels[4] = sheet->elementLevels[5] =
        sheet->elementLevels[6] = sheet->elementLevels[7] = 0;
    sheet->combo = 2;
    sheet->sheetLevel = 0;
    param = &btlChrParams[((MemberData *)actor->data)->character - 1];
    sheet->evade = (100 - param->evade) / 100.0f;
    sheet->unk1F8 = param->unk2F;
    sheet->unk1FC = param->unk30;
    btlUnitKnockbackScale[actor->index] = 1.0f;
    btlUnitSpTakeBonus[actor->index] = 0;
    btlUnitHpDrainRate[actor->index] = 0.0f;
    btlUnitMpDrainRate[actor->index] = 0.0f;
    btlUnitSpAttackBonus[actor->index] = 0;
    btlUnitSpecialPowerBonus[actor->index] = 0;
    btlUnitHitAttackDown[actor->index] = 0;
    btlUnitHitDefenseDown[actor->index] = 0;
    btlUnitDamageIgnore[actor->index] = 0;
    btlUnitHpRegen[actor->index] = 0.0f;
    btlUnitSpCostRate[actor->index] = 1.0f;
    btlUnitMpCostRate[actor->index] = 1.0f;
    btlUnitCounterChance[actor->index] = 0.0f;
    btlUnitPendingReflect[actor->index] = 0;
    btlUnitMpRegen[actor->index] = 0.0f;
    btlUnitEvadeCounterChance[actor->index] = 0.0f;
    btlUnitTargetDraw[actor->index] = 0.0f;
    btlUnitMpAbsorb[actor->index] = 0.0f;
    btlUnitCastBonus[actor->index] = 0.0f;
    btlUnitRecoveryBonus[actor->index] = 0.0f;
    btlUnitItemRecoveryCut[actor->index] = 0.0f;
    btlUnitDropBonus[actor->index] = 0;
    btlUnitHeavyHitBonus[actor->index] = 0;
    btlUnitSchool4StunBonus[actor->index] = 0;
    {
        s32 i;

        for (i = 0; i < 5; i++) {
            if (sheet->held[i] > 0) {
                gear = (Gear *)(gItems + ((Item *)gItems)[sheet->held[i]].data);
                sheet->unk150 += gear->unk150;
                sheet->attack += gear->attack;
                sheet->agility += gear->agility;
                sheet->moveSpeed += gear->moveSpeed;
                if (i > 0) {
                    sheet->resist[0] += gear->elements[0];
                    sheet->resist[1] += gear->elements[1];
                    sheet->resist[2] += gear->elements[2];
                    sheet->resist[3] += gear->elements[3];
                    sheet->resist[4] += gear->elements[4];
                    sheet->ailmentResist |= gear->attributes;
                }
                sheet->elementLevels[0] += gear->status[0];
                sheet->elementLevels[1] += gear->status[1];
                sheet->elementLevels[2] += gear->status[2];
                sheet->elementLevels[3] += gear->status[3];
                sheet->elementLevels[4] += gear->status[4];
                sheet->elementLevels[5] += gear->status[5];
                sheet->elementLevels[6] += gear->status[6];
                sheet->elementLevels[7] += gear->status[7];
                if (gear->ability != 0) {
                    BtlUnitAbilityApply(actor, sheet, gear->ability);
                }
            }
        }
    }
    {
        s32 i;
        s32 j;

        for (i = 0; i < 6; i++) {
            if (sheet->skillLevels[i] > 0) {
                skill = &gSkills[sheet->skills[i]];
                mult = 1;
                for (j = sheet->skillLevels[i] - 1; j > 0; j--) {
                    mult <<= 1;
                }
                sheet->maxHealth += skill->maxHealth * mult;
                scale = (skill->growth * (sheet->skillLevels[i] - 1) + 100) / 100;
                sheet->maxPoints += skill->maxPoints * scale;
                sheet->maxPoints2 += skill->maxPoints2 * scale;
                sheet->unk150 += skill->unk150 * scale;
                sheet->attack += skill->attack * scale;
                sheet->agility += skill->agility * scale;
                sheet->moveSpeed += skill->moveSpeed * scale;
                sheet->unk148 += skill->unk148 * scale;
                sheet->attackSpeed += skill->attackSpeed * scale;
                sheet->resist[0] += skill->elements[0] * scale;
                sheet->resist[1] += skill->elements[1] * scale;
                sheet->resist[2] += skill->elements[2] * scale;
                sheet->resist[3] += skill->elements[3] * scale;
                sheet->resist[4] += skill->elements[4] * scale;
                sheet->elementLevels[0] += skill->status[0] * scale;
                sheet->elementLevels[1] += skill->status[1] * scale;
                sheet->elementLevels[2] += skill->status[2] * scale;
                sheet->elementLevels[3] += skill->status[3] * scale;
                sheet->elementLevels[4] += skill->status[4] * scale;
                sheet->elementLevels[5] += skill->status[5] * scale;
                sheet->elementLevels[6] += skill->status[6] * scale;
                sheet->elementLevels[7] += skill->status[7] * scale;
                if (skill->effect != 0) {
                    switch (skill->effect) {
                    case 11:
                        sheet->unk1F8 += sheet->skillLevels[i] * 5;
                        sheet->unk1FC += sheet->skillLevels[i] * 15;
                        break;
                    case 12:
                        btlUnitEvadeCounterChance[actor->index] += sheet->skillLevels[i] * 0.2f;
                        break;
                    case 13:
                        btlUnitKnockbackScale[actor->index] -= sheet->skillLevels[i] * 0.1f;
                        if (btlUnitKnockbackScale[actor->index] < 0.0f) {
                            btlUnitKnockbackScale[actor->index] = 0.0f;
                        }
                        break;
                    case 14:
                        btlUnitSpTakeBonus[actor->index] += sheet->skillLevels[i];
                        break;
                    case 15:
                        btlUnitTargetDraw[actor->index] += sheet->skillLevels[i] * 0.2f;
                        break;
                    case 16:
                        btlUnitMpAbsorb[actor->index] += sheet->skillLevels[i] * 0.01f;
                        break;
                    case 17:
                        btlUnitCastBonus[actor->index] += sheet->skillLevels[i] * 0.05f;
                        break;
                    case 18:
                        btlUnitRecoveryBonus[actor->index] += sheet->skillLevels[i] * 0.05f;
                        break;
                    case 19:
                        btlUnitItemRecoveryCut[actor->index] += sheet->skillLevels[i] * 0.1f;
                        break;
                    case 20:
                        sheet->sheetLevel += sheet->skillLevels[i];
                        break;
                    case 21:
                        btlUnitDropBonus[actor->index] += sheet->skillLevels[i] * 2;
                        break;
                    case 22:
                        btlUnitHeavyHitBonus[actor->index] += sheet->skillLevels[i] * 1000;
                        break;
                    case 23:
                        btlUnitSchool4StunBonus[actor->index] += sheet->skillLevels[i] * 1000;
                        break;
                    }
                }
            }
        }
    }
    if (sheet->maxHealth >= 10000) {
        sheet->maxHealth = 9999;
    }
    if (sheet->maxPoints >= 1000) {
        sheet->maxPoints = 999;
    }
    if (sheet->maxPoints2 >= 1000) {
        sheet->maxPoints2 = 999;
    }
    if (sheet->unk150 >= 1000) {
        sheet->unk150 = 999;
    }
    if (sheet->attack >= 1000) {
        sheet->attack = 999;
    }
    if (sheet->agility >= 1000) {
        sheet->agility = 999;
    }
    if (sheet->moveSpeed >= 1000) {
        sheet->moveSpeed = 999;
    }
    if (sheet->unk148 >= 1000) {
        sheet->unk148 = 999;
    }
    if (sheet->attackSpeed >= 1000) {
        sheet->attackSpeed = 999;
    }
    {
        s32 i;

        for (i = 0; i < 5; i++) {
            if (sheet->resist[i] > 10) {
                sheet->resist[i] = 10;
            } else if (sheet->resist[i] < -10) {
                sheet->resist[i] = -10;
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 8; i++) {
            if (sheet->elementLevels[i] > 10) {
                sheet->elementLevels[i] = 10;
            }
        }
    }
}

void PartySheetInit(Actor *actor, PartyMember *member) {
    PartyRecord *sheet;
    Level *row;
    s32 i;
    s32 exp;
    actor->radius = btlChrParams[member->id - 1].radius;
    if ((((u32)(gSpecialBattle - 0x65)) < 5) || (btlStartMode == 0)) {
        sheet = BattleAlloc(sizeof(PartyRecord));
        member->sheet = sheet;
        if (((u32)(gSpecialBattle - 0x65)) < 5) {
            s32 n;

            n = gSpecialBattle - 0x5E;
            if (gSpecialBattle >= 0x68) {
                n++;
            }
            actor->unk12C = btlChrParams[n].experience;
            actor->held[0] = btlChrParams[n].gains[0];
            actor->held[1] = btlChrParams[n].gains[1];
            actor->held[2] = btlChrParams[n].gains[2];
            actor->held[3] = btlChrParams[n].gains[3];
            actor->item = btlChrParams[n].gains[4];
            actor->egg = btlChrParams[n].gains[5];
        }
        exp = actor->unk12C;
        sheet->level = 0;
        sheet->unk4C = 0;
        sheet->experience = exp;
        sheet->maxHp = 0;
        sheet->stat20 = 0;
        sheet->stat24 = 0;
        sheet->stat28 = 0;
        sheet->stat2A = 0;
        sheet->stat2C = 0;
        sheet->stat2E = 0;
        sheet->stat30 = 0;
        sheet->stat32 = 0;
        row = gLevelTables + (member->id - 1) * 99;
        while (sheet->experience >= row->exp) {
            row++;
            sheet->level++;
        }
        sheet->toNext = row->exp - sheet->experience;
        row = gLevelTables + (member->id - 1) * 99;
        for (i = sheet->level; i > 0; i--) {
            sheet->maxHp += row->hp;
            sheet->stat20 += row->mp;
            sheet->stat24 += row->sp;
            sheet->stat28 += row->stats[0];
            sheet->stat2A += row->stats[1];
            sheet->stat2C += row->stats[2];
            sheet->stat2E += row->stats[3];
            sheet->stat30 += row->stats[4];
            sheet->stat32 += row->stats[5];
            sheet->unk4C += row->skill;
            row++;
        }
        sheet->hp = sheet->maxHp;
        sheet->stat22 = sheet->stat20;
        sheet->stat26 = sheet->stat24;
        sheet->state = 0;
        sheet->tactics = 0;
    } else {
        member->sheet = &btlChrRecords[member->id - 1];
    }
}

void ActorLoadStats(Actor *unit, PartyMember *source) {
    ActorSheet *stats = (ActorSheet *)&unit->name;
    PartyRecord *data = source->sheet;
    ChrParam *kind = &btlChrParams[source->id - 1];
    s32 i;

    stats->unk1F0 = kind->unk26;
    stats->unk1F4 = kind->unk28;
    stats->patience = kind->patience;
    stats->unk204 = kind->unk32;
    stats->drops[0] = kind->drops[0];
    stats->drops[1] = kind->drops[1];
    stats->drops[2] = kind->drops[2];
    stats->drops[3] = kind->drops[3];
    stats->name = data;
    if (btlStartMode != 0 && (u32)(gSpecialBattle - 0x65) >= 5) {
        stats->held[0] = data->stat40[0];
        stats->held[1] = data->stat40[1];
        stats->held[2] = data->stat40[2];
        stats->held[3] = data->stat40[3];
        stats->item = data->stat40[4];
        stats->egg = data->stat40[5];
        for (i = 0; i < 6; i++) {
            if (data->skills[i] != 0) {
                s32 skill = data->skills[i];
                Step *step = &btlSkillLevels[skill - 50].steps[data->skillLevels[i]];

                stats->skills[i] = step->skill;
                stats->skillLevels[i] = step->level;
            }
        }
    }
    ActorCalcPartySheet(unit, stats, data);
    stats->unk128 = data->level;
    stats->unk12C = data->experience;
    stats->health = data->hp;
    stats->points = data->stat22;
    stats->points2 = data->stat26;
    stats->status = data->state;
    stats->tactics = data->tactics;
    stats->boosts[0] = 0;
    stats->boosts[1] = 0;
    stats->boosts[2] = 0;
    stats->boosts[3] = 0;
    stats->turns = 0;
    stats->unk21C = 0;
    stats->unk220 = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
    stats->unk224 = 0;
    stats->unk228 = 0;
    stats->roll1 = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
    stats->roll2 = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
    stats->paceScale = 0.01f;
}

/* Creates the party's combatants, places them and orders their turns. */
void BtlPartyCreate(Formation *formation) {
    s32 order[4];
    f32 weight[4];
    Actor *unit;
    s32 turn;
    s32 place;
    s32 slot;
    s32 count;
    s32 total;

    {
        Actor *actor;

        for (slot = 0, actor = btlUnits; slot < 12; slot++, actor++) {
            actor->index = slot;
            actor->life = 0;
            actor->unk4 = 0;
        }
    }
    count = 0;
    {
        s32 j;

        for (slot = 0; slot < 4; slot++) {
            if (btlStageSetup.party[slot]) {
                Actor *actor = &btlUnits[count];
                PartyMember *record = btlParty;

                for (j = 0; j < 4; j++, record++) {
                    if (record->id == btlStageSetup.party[slot]) {
                        break;
                    }
                }
                if (j >= 4) {
                    continue;
                }
                actor->visible = 5;
                actor->data = &btlParty[j];
                PartySheetInit(actor, record);
                {
                    PartyMotion *motion = record->motion;
                    s32 flags = record->motionFlags;
                    u8 *sound = record->sound;
                    s32 a = record->unk8;
                    u32 frames = motion->frames;

                    actor->keys = a;
                    ((u8 *)actor->texture) = sound;
                    actor->nextEvents = flags;
                    actor->events = flags;
                    actor->motion = motion;
                    actor->frame = actor->last = 0.0f;
                    actor->end = (f32)frames - 1.0f;
                }
                actor->speed = 0.5f;
                actor->shape = 0;
                actor->frame = 0.0f;
                actor->last = 0.0f;
                actor->end = 0.0f;
                actor->life = 0x80;
                actor->step = 0;
                actor->state = 0;
                actor->unk100 = 0;
                actor->draw = 0;
                record->setup(actor, 0x80);
                actor->state = 1;
                actor->unkEC = 0;
                btlUnitCallbacks[actor->index] = 0;
                actor->unkF0 = 0;
                actor->unkF4 = 0;
                actor->unkF8 = 0;
                actor->unkFC = 0;
                actor->queued = 0x80;
                actor->nextStep = 0;
                actor->unkAC = 0;
                actor->unkA4 = 0;
                actor->angle = 0;
                actor->turning = 0;
                actor->scale[0] = actor->scale[1] = actor->scale[2] = 1.0f;
                actor->offset.x = actor->offset.y = actor->offset.z = actor->unk1C = 0.0f;
                actor->fade = 1.0f;
                actor->unkC0 = 0;
                actor->unkD0 = 0.0f;
                actor->unkD4 = 1.0f;
                actor->halted = 0;
                actor->time = 0;
                actor->flags = 0;
                actor->options = 0;
                actor->timer = 0;
                ActorLoadStats(actor, record);
                count++;
            }
            btlUnitHeldItem[slot] = 0;
        }
    }
    btlPartyCountAtStart = count;
    btlPartyLeft = count;
    {
        Actor *actor;
        s32 i;

        for (i = 0, actor = btlUnits; i < 4; i++, actor++) {
            if (actor->life > 0 && actor->health <= 0) {
                actor->health = 0;
                actor->status = 0x80;
                actor->life = 2;
                actor->step = 0;
                actor->state = 0;
                actor->unk100 = 0;
                actor->draw = 0;
                ((PartyMember *)actor->data)->setup(actor, 2);
                actor->state = 2;
                actor->charge = 1.0f;
                actor->angle = (s32)(syRand() * (1.0f / 32768.0f) * 65536.0f);
                btlPartyLeft--;
            }
        }
    }
    for (place = 0; place < btlPartyCountAtStart; place++) {
        order[place] = place;
    }
    {
        s32 j;

        for (place = 0; place < btlPartyCountAtStart; place++) {
            for (j = place + 1; j < btlPartyLeft; j++) {
                if (syRand() * (1.0f / 32768.0f) < 0.5f) {
                    s32 swap = order[place];

                    order[place] = order[j];
                    order[j] = swap;
                }
            }
        }
    }
    {
        Actor *actor;

        for (place = 0, actor = btlUnits; place < btlPartyCountAtStart; place++, actor++) {
            actor->goal.x = actor->position.x = formation->party[order[place]].x;
            actor->goal.y = actor->position.y = 0.0f;
            actor->goal.z = actor->position.z = formation->party[order[place]].z;
        }
    }
    total = 0;
    for (turn = 0, unit = btlUnits; turn < btlPartyLeft; unit++) {
        if (unit->life >= 0x40) {
            total += ((PartyMember *)unit->data)->sheet->stat2C;
            order[turn++] = unit->index;
        }
    }
    for (turn = 0; turn < btlPartyLeft; turn++) {
        unit = &btlUnits[order[turn]];
        weight[turn] = (f32)((PartyMember *)unit->data)->sheet->stat2C / (f32)total * (syRand() * (1.0f / 32768.0f));
    }
    {
        s32 j;

        for (turn = 0; turn < btlPartyLeft - 1; turn++) {
            for (j = turn + 1; j < btlPartyLeft; j++) {
                if (weight[order[turn]] < weight[order[j]]) {
                    s32 first = order[turn];

                    order[turn] = order[j];
                    order[j] = first;
                }
            }
        }
    }
    for (turn = 0; turn < btlPartyLeft; turn++) {
        unit = &btlUnits[order[turn]];
        unit->charge = (turn + 0.5f) * 0.25f;
        unit->unkC4 = 200.0f - unit->charge * 200.0f;
    }
}

void ActorLoadEnemyStats(Actor *actor, EnemyData *kind) {
    EnemyTemplate *template = &kind->stats;
    ActorSheet *sheet = (ActorSheet *)&actor->name;
    sheet->name = template;
    sheet->unk128 = template->element;
    sheet->maxHealth = (sheet->health = template->health);
    sheet->maxPoints = (sheet->points = template->points);
    sheet->maxPoints2 = (sheet->points2 = template->points2);
    sheet->attackSpeed = template->attackSpeed;
    sheet->attack = template->attack;
    sheet->agility = template->agility;
    sheet->moveSpeed = template->moveSpeed;
    sheet->resist[0] = template->resist[0];
    sheet->resist[1] = template->resist[1];
    sheet->resist[2] = template->resist[2];
    sheet->resist[3] = template->resist[3];
    sheet->resist[4] = template->resist[4];
    sheet->ailmentResist = template->ailmentResist;
    sheet->status = 0;
    sheet->evade = (100 - template->evade) / 100.0f;
    sheet->unk1F0 = template->unk2A;
    sheet->unk1F4 = template->unk2C;
    sheet->unk1F8 = template->unk2E;
    sheet->unk1FC = template->unk2F;
    sheet->patience = template->patience;
    sheet->unk204 = template->unk37;
    sheet->combo = 1;
    btlUnitKnockbackScale[actor->index] = 1.0f;
    btlUnitSpTakeBonus[actor->index] = 0;
    btlUnitHpDrainRate[actor->index] = 0.0f;
    btlUnitMpDrainRate[actor->index] = 0.0f;
    btlUnitSpAttackBonus[actor->index] = 0;
    btlUnitSpecialPowerBonus[actor->index] = 0;
    btlUnitHitAttackDown[actor->index] = 0;
    btlUnitHitDefenseDown[actor->index] = 0;
    btlUnitDamageIgnore[actor->index] = 0;
    btlUnitHpRegen[actor->index] = 0.0f;
    btlUnitSpCostRate[actor->index] = 1.0f;
    btlUnitMpCostRate[actor->index] = 1.0f;
    btlUnitCounterChance[actor->index] = 0.0f;
    btlUnitPendingReflect[actor->index] = 0;
    btlUnitMpRegen[actor->index] = 0.0f;
    if (template->ability != 0) {
        BtlUnitAbilityApply(actor, sheet, template->ability);
    }
    sheet->boosts[0] = 0;
    sheet->boosts[1] = 0;
    sheet->boosts[2] = 0;
    sheet->boosts[3] = 0;
    sheet->turns = 0;
    sheet->unk21C = 0;
    sheet->unk220 = 0;
    sheet->unk224 = 0;
    sheet->unk228 = 0;
    sheet->roll1 = (s32)((((s32 (*)(void)) * (s32 *)syRandSlot)() * 0.000030517578f) * 100.0f);
    sheet->roll2 = (s32)((((s32 (*)(void)) * (s32 *)syRandSlot)() * 0.000030517578f) * 100.0f);
    sheet->drops[0] = template->drops[0];
    sheet->drops[1] = template->drops[1];
    sheet->drops[2] = template->drops[2];
    sheet->drops[3] = template->drops[3];
    sheet->paceScale = 0.01f;
}
