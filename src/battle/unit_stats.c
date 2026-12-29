/* The fighters' sheets of numbers: what abilities, equipment, skills and level
 * add, and setting up the party at the start of a battle. */
#include "common.h"
#include "btl_actor.h"
#include "btl_handoff.h"
#include "slots.h"
#include "btl_env.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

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
extern s32 btlPartyLeft;
extern s32 btlPartyCountAtStart;
extern s32 btlUnitHeldItem[];
extern void (*btlUnitCallbacks[])();
extern ChrParam *btlChrParams;
extern SpecialSkill *gSkills;
extern SkillLevels *btlSkillLevels;
extern SaveMember *btlChrRecords;
extern MemberData btlParty[];
extern Level *gLevelTables;
extern void *BattleAlloc(s32);

void BtlUnitAbilityApply(Actor *actor, UnitSheet *sheet, s32 ability);
void ActorCalcPartySheet(Actor *actor, UnitSheet *sheet, SaveMember *record);
void PartySheetInit(Actor *actor, MemberData *member);
void ActorLoadStats(Actor *unit, MemberData *source);

void BtlUnitAbilityApply(Actor *actor, UnitSheet *sheet, s32 ability) {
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
        sheet->evadeRate += (ability - 0x46) * 5;
        sheet->evadeRateMoving += (ability - 0x46) * 15;
    } else if (ability < 0x51) {
        sheet->evadeRate += (ability - 0x4B) * 5;
        sheet->evadeRateMoving += (ability - 0x4B) * 15;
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
            sheet->comboLength++;
            break;
        case 0x75:
            sheet->comboLength += 2;
            break;
        case 0x76:
            actor->options |= 0x200;
            break;
        case 0x77:
            sheet->pushScale = 0.0f;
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

void ActorCalcPartySheet(Actor *actor, UnitSheet *sheet, SaveMember *record) {
    Gear *gear;
    SpecialSkill *skill;
    ChrParam *param;
    s32 mult;
    s32 scale;

    actor->options &= 0xFF;
    sheet->maxHp = record->maxHp;
    sheet->maxMp = record->maxMp;
    sheet->maxSp = record->maxSp;
    sheet->attack = record->str;
    sheet->defense = record->sta;
    sheet->agility = record->agi;
    sheet->moveSpeed = record->run;
    sheet->magic = record->mgp;
    sheet->magicDefense = record->mrg;
    sheet->resist[0] = sheet->resist[1] = sheet->resist[2] = sheet->resist[3] = sheet->resist[4] = 0;
    sheet->immunity = 0;
    sheet->elementLevels[0] = sheet->elementLevels[1] = sheet->elementLevels[2] = sheet->elementLevels[3] = sheet->elementLevels[4] = sheet->elementLevels[5] =
        sheet->elementLevels[6] = sheet->elementLevels[7] = 0;
    sheet->comboLength = 2;
    sheet->unkC0 = 0;
    param = &btlChrParams[((MemberData *)actor->data)->character - 1];
    sheet->pushScale = (100 - param->steadiness) / 100.0f;
    sheet->evadeRate = param->evadeRate;
    sheet->evadeRateMoving = param->evadeRateMoving;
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
            if (sheet->equip[i] > 0) {
                gear = (Gear *)(gItems + ((Item *)gItems)[sheet->equip[i]].data);
                sheet->attack += gear->unk150;
                sheet->defense += gear->attack;
                sheet->agility += gear->agility;
                sheet->moveSpeed += gear->moveSpeed;
                if (i > 0) {
                    sheet->resist[0] += gear->elements[0];
                    sheet->resist[1] += gear->elements[1];
                    sheet->resist[2] += gear->elements[2];
                    sheet->resist[3] += gear->elements[3];
                    sheet->resist[4] += gear->elements[4];
                    sheet->immunity |= gear->attributes;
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
                sheet->maxHp += skill->maxHealth * mult;
                scale = (skill->growth * (sheet->skillLevels[i] - 1) + 100) / 100;
                sheet->maxMp += skill->maxPoints * scale;
                sheet->maxSp += skill->maxPoints2 * scale;
                sheet->attack += skill->unk150 * scale;
                sheet->defense += skill->attack * scale;
                sheet->agility += skill->agility * scale;
                sheet->moveSpeed += skill->moveSpeed * scale;
                sheet->magic += skill->unk148 * scale;
                sheet->magicDefense += skill->attackSpeed * scale;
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
                        sheet->evadeRate += sheet->skillLevels[i] * 5;
                        sheet->evadeRateMoving += sheet->skillLevels[i] * 15;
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
                        sheet->unkC0 += sheet->skillLevels[i];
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
    if (sheet->maxHp >= 10000) {
        sheet->maxHp = 9999;
    }
    if (sheet->maxMp >= 1000) {
        sheet->maxMp = 999;
    }
    if (sheet->maxSp >= 1000) {
        sheet->maxSp = 999;
    }
    if (sheet->attack >= 1000) {
        sheet->attack = 999;
    }
    if (sheet->defense >= 1000) {
        sheet->defense = 999;
    }
    if (sheet->agility >= 1000) {
        sheet->agility = 999;
    }
    if (sheet->moveSpeed >= 1000) {
        sheet->moveSpeed = 999;
    }
    if (sheet->magic >= 1000) {
        sheet->magic = 999;
    }
    if (sheet->magicDefense >= 1000) {
        sheet->magicDefense = 999;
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

void PartySheetInit(Actor *actor, MemberData *member) {
    SaveMember *sheet;
    Level *row;
    s32 i;
    s32 exp;
    actor->radius = btlChrParams[member->character - 1].radius;
    if ((((u32)(gSpecialBattle - 0x65)) < 5) || (btlStartMode == 0)) {
        sheet = BattleAlloc(sizeof(SaveMember));
        member->record = sheet;
        if (((u32)(gSpecialBattle - 0x65)) < 5) {
            s32 n;

            n = gSpecialBattle - 0x5E;
            if (gSpecialBattle >= 0x68) {
                n++;
            }
            actor->sheet.experience = btlChrParams[n].experience;
            actor->sheet.equip[0] = btlChrParams[n].equip[0];
            actor->sheet.equip[1] = btlChrParams[n].equip[1];
            actor->sheet.equip[2] = btlChrParams[n].equip[2];
            actor->sheet.equip[3] = btlChrParams[n].equip[3];
            actor->sheet.equip[4] = btlChrParams[n].equip[4];
            actor->sheet.egg = btlChrParams[n].equip[5];
        }
        exp = actor->sheet.experience;
        sheet->level = 0;
        sheet->skillMax = 0;
        sheet->exp = exp;
        sheet->maxHp = 0;
        sheet->maxMp = 0;
        sheet->maxSp = 0;
        sheet->str = 0;
        sheet->sta = 0;
        sheet->agi = 0;
        sheet->run = 0;
        sheet->mgp = 0;
        sheet->mrg = 0;
        row = gLevelTables + (member->character - 1) * 99;
        while (sheet->exp >= row->exp) {
            row++;
            sheet->level++;
        }
        sheet->nextExp = row->exp - sheet->exp;
        row = gLevelTables + (member->character - 1) * 99;
        for (i = sheet->level; i > 0; i--) {
            sheet->maxHp += row->hp;
            sheet->maxMp += row->mp;
            sheet->maxSp += row->sp;
            sheet->str += row->stats[0];
            sheet->sta += row->stats[1];
            sheet->agi += row->stats[2];
            sheet->run += row->stats[3];
            sheet->mgp += row->stats[4];
            sheet->mrg += row->stats[5];
            sheet->skillMax += row->skill;
            row++;
        }
        sheet->hp = sheet->maxHp;
        sheet->mp = sheet->maxMp;
        sheet->sp = sheet->maxSp;
        sheet->status = 0;
        sheet->ai = 0;
    } else {
        member->record = &btlChrRecords[member->character - 1];
    }
}

void ActorLoadStats(Actor *unit, MemberData *source) {
    UnitSheet *stats = &unit->sheet;
    SaveMember *data = source->record;
    ChrParam *kind = &btlChrParams[source->character - 1];
    s32 i;

    stats->hitDelay = kind->hitDelay;
    stats->castHitDelay = kind->castHitDelay;
    stats->patience = kind->patience;
    stats->locks = kind->locks;
    stats->ailmentTime = kind->ailmentTime;
    stats->poisonPeriod = kind->poisonPeriod;
    stats->mpRegenPeriod = kind->mpRegenPeriod;
    stats->hpRegenPeriod = kind->hpRegenPeriod;
    stats->name = data;
    if (btlStartMode != 0 && (u32)(gSpecialBattle - 0x65) >= 5) {
        stats->equip[0] = data->equip[0];
        stats->equip[1] = data->equip[1];
        stats->equip[2] = data->equip[2];
        stats->equip[3] = data->equip[3];
        stats->equip[4] = data->equip[4];
        stats->egg = data->equip[5];
        for (i = 0; i < 6; i++) {
            if (data->skillItem[i] != 0) {
                s32 skill = data->skillItem[i];
                Step *step = &btlSkillLevels[skill - 50].steps[data->skillNo[i]];

                stats->skills[i] = step->skill;
                stats->skillLevels[i] = step->level;
            }
        }
    }
    ActorCalcPartySheet(unit, stats, data);
    stats->level = data->level;
    stats->experience = data->exp;
    stats->hp = data->hp;
    stats->mp = data->mp;
    stats->sp = data->sp;
    stats->status = data->status;
    stats->tactics = data->ai;
    stats->boosts[0] = 0;
    stats->boosts[1] = 0;
    stats->boosts[2] = 0;
    stats->boosts[3] = 0;
    stats->ailmentTimer = 0;
    stats->confusionTimer = 0;
    stats->poisonTimer = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
    stats->unk100 = 0;
    stats->unk104 = 0;
    stats->hpRegenTimer = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
    stats->mpRegenTimer = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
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
            actor->owner = 0;
        }
    }
    count = 0;
    {
        s32 j;

        for (slot = 0; slot < 4; slot++) {
            if (btlStageSetup.party[slot]) {
                Actor *actor = &btlUnits[count];
                MemberData *record = btlParty;

                for (j = 0; j < 4; j++, record++) {
                    if (record->character == btlStageSetup.party[slot]) {
                        break;
                    }
                }
                if (j >= 4) {
                    continue;
                }
                actor->visible = 5;
                actor->data = &btlParty[j];
                PartySheetInit(actor, record);
                actor->model = record->model;
                actor->texture = &record->textures;
                SET_MOTION(actor, record->motions[0], record->events[0], 0.0f);
                actor->speed = 0.5f;
                actor->shape = 0;
                actor->frame = 0.0f;
                actor->last = 0.0f;
                actor->end = 0.0f;
                actor->life = 0x80;
                actor->step = 0;
                actor->state = 0;
                actor->drawState = 0;
                actor->draw = 0;
                record->setState(actor, 0x80);
                actor->state = 1;
                actor->reaction = 0;
                btlUnitCallbacks[actor->index] = 0;
                actor->beforeUpdate = 0;
                actor->afterUpdate = 0;
                actor->beforeDraw = 0;
                actor->afterDraw = 0;
                actor->queued = 0x80;
                actor->nextStep = 0;
                actor->angleZ = 0;
                actor->angleX = 0;
                actor->angle = 0;
                actor->turning = 0;
                actor->scale[0] = actor->scale[1] = actor->scale[2] = 1.0f;
                actor->light[0] = actor->light[1] = actor->light[2] = actor->light[3] = 0.0f;
                actor->fade = 1.0f;
                actor->turnPhase = 0;
                actor->delay = 0.0f;
                actor->delayScale = 1.0f;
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
            if (actor->life > 0 && actor->sheet.hp <= 0) {
                actor->sheet.hp = 0;
                actor->sheet.status = 0x80;
                actor->life = 2;
                actor->step = 0;
                actor->state = 0;
                actor->drawState = 0;
                actor->draw = 0;
                ((MemberData *)actor->data)->setState(actor, 2);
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
            total += ((MemberData *)unit->data)->record->agi;
            order[turn++] = unit->index;
        }
    }
    for (turn = 0; turn < btlPartyLeft; turn++) {
        unit = &btlUnits[order[turn]];
        weight[turn] = (f32)((MemberData *)unit->data)->record->agi / (f32)total * (syRand() * (1.0f / 32768.0f));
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
        unit->gaugePlace = 200.0f - unit->charge * 200.0f;
    }
}

void ActorLoadEnemyStats(Actor *actor, EnemyData *kind) {
    EnemyTemplate *template = &kind->template;
    UnitSheet *sheet = &actor->sheet;
    sheet->name = template;
    sheet->level = template->level;
    sheet->maxHp = (sheet->hp = template->maxHp);
    sheet->maxMp = (sheet->mp = template->maxMp);
    sheet->maxSp = (sheet->sp = template->maxSp);
    sheet->magicDefense = template->magicDefense;
    sheet->defense = template->defense;
    sheet->agility = template->agility;
    sheet->moveSpeed = template->moveSpeed;
    sheet->resist[0] = template->resist[0];
    sheet->resist[1] = template->resist[1];
    sheet->resist[2] = template->resist[2];
    sheet->resist[3] = template->resist[3];
    sheet->resist[4] = template->resist[4];
    sheet->immunity = template->immunity;
    sheet->status = 0;
    sheet->pushScale = (100 - template->steadiness) / 100.0f;
    sheet->hitDelay = template->hitDelay;
    sheet->castHitDelay = template->castHitDelay;
    sheet->evadeRate = template->evadeRate;
    sheet->evadeRateMoving = template->evadeRateMoving;
    sheet->patience = template->patience;
    sheet->locks = template->locks;
    sheet->comboLength = 1;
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
    sheet->ailmentTimer = 0;
    sheet->confusionTimer = 0;
    sheet->poisonTimer = 0;
    sheet->unk100 = 0;
    sheet->unk104 = 0;
    sheet->hpRegenTimer = (s32)((((s32 (*)(void)) * (s32 *)syRandSlot)() * 0.000030517578f) * 100.0f);
    sheet->mpRegenTimer = (s32)((((s32 (*)(void)) * (s32 *)syRandSlot)() * 0.000030517578f) * 100.0f);
    sheet->ailmentTime = template->ailmentTime;
    sheet->poisonPeriod = template->poisonPeriod;
    sheet->mpRegenPeriod = template->mpRegenPeriod;
    sheet->hpRegenPeriod = template->hpRegenPeriod;
    sheet->paceScale = 0.01f;
}
