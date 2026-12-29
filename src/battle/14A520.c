#include "common.h"

typedef struct {
    s32 index;
    u8 unk4[0x60];
    s32 flags;
    u8 unk68[0xB8];
    struct {
        s32 kind;
    } *data;
} Actor;

typedef struct {
    u8 unk0[0xC];
    s32 hp;
    u8 unk10[4];
    s32 mp;
    u8 unk18[4];
    s32 sp;
    u8 unk20[4];
    s32 stat24;
    s32 stat28;
    s32 stat2C;
    s32 stat30;
    s32 stat34;
    s32 stat38;
    s32 items[5];
    u8 unk50[4];
    s32 skills[6];
    s32 levels[6];
    s32 elements[5];
    s32 attributes;
    u8 unk9C[4];
    s32 status[8];
    s32 unkC0;
    u8 unkC4[4];
    f32 evade;
    u8 unkCC[8];
    s32 unkD4;
    s32 unkD8;
    u8 unkDC[0x44];
    s32 unk120;
} Sheet;

typedef struct {
    u8 unk0[0x1C];
    s16 hp;
    u8 unk1E[2];
    s16 mp;
    u8 unk22[2];
    s16 sp;
    u8 unk26[2];
    s16 stat2C;
    s16 stat30;
    s16 stat34;
    s16 stat38;
    s16 stat24;
    s16 stat28;
} Level;

typedef struct {
    u8 unk0[2];
    s16 stat2C;
    s16 stat30;
    s16 stat34;
    s16 stat38;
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

typedef struct {
    u8 unk0[0x14];
    s16 hp;
    s16 mp;
    s16 sp;
    s16 stat2C;
    s16 stat30;
    s16 stat34;
    s16 stat38;
    s16 stat24;
    s16 stat28;
    s8 elements[5];
    s8 status[8];
    u8 effect;
    u8 unk34[0xA];
    s16 growth;
    u8 unk40[0x28];
} Skill;

typedef struct {
    u8 unk0[0x2F];
    u8 unk2F;
    u8 unk30;
    u8 evade;
    u8 unk32[0x1E];
} Kind;

extern Kind *btlChrParams;
extern Skill *gSkills;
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
extern s32 btlUnitPendingReflect[];
extern f32 btlUnitMpRegen[];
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
extern void BtlUnitAbilityApply(Actor *, Sheet *, s32);

void ActorCalcPartySheet(Actor *actor, Sheet *sheet, Level *level) {
    Gear *gear;
    Skill *skill;
    Kind *kind;
    s32 mult;
    s32 scale;

    actor->flags &= 0xFF;
    sheet->hp = level->hp;
    sheet->mp = level->mp;
    sheet->sp = level->sp;
    sheet->stat2C = level->stat2C;
    sheet->stat30 = level->stat30;
    sheet->stat34 = level->stat34;
    sheet->stat38 = level->stat38;
    sheet->stat24 = level->stat24;
    sheet->stat28 = level->stat28;
    sheet->elements[0] = sheet->elements[1] = sheet->elements[2] = sheet->elements[3] = sheet->elements[4] = 0;
    sheet->attributes = 0;
    sheet->status[0] = sheet->status[1] = sheet->status[2] = sheet->status[3] = sheet->status[4] = sheet->status[5] =
        sheet->status[6] = sheet->status[7] = 0;
    sheet->unk120 = 2;
    sheet->unkC0 = 0;
    kind = &btlChrParams[actor->data->kind - 1];
    sheet->evade = (100 - kind->evade) / 100.0f;
    sheet->unkD4 = kind->unk2F;
    sheet->unkD8 = kind->unk30;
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
            if (sheet->items[i] > 0) {
                gear = (Gear *)(gItems + ((Item *)gItems)[sheet->items[i]].data);
                sheet->stat2C += gear->stat2C;
                sheet->stat30 += gear->stat30;
                sheet->stat34 += gear->stat34;
                sheet->stat38 += gear->stat38;
                if (i > 0) {
                    sheet->elements[0] += gear->elements[0];
                    sheet->elements[1] += gear->elements[1];
                    sheet->elements[2] += gear->elements[2];
                    sheet->elements[3] += gear->elements[3];
                    sheet->elements[4] += gear->elements[4];
                    sheet->attributes |= gear->attributes;
                }
                sheet->status[0] += gear->status[0];
                sheet->status[1] += gear->status[1];
                sheet->status[2] += gear->status[2];
                sheet->status[3] += gear->status[3];
                sheet->status[4] += gear->status[4];
                sheet->status[5] += gear->status[5];
                sheet->status[6] += gear->status[6];
                sheet->status[7] += gear->status[7];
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
            if (sheet->levels[i] > 0) {
                skill = &gSkills[sheet->skills[i]];
                mult = 1;
                for (j = sheet->levels[i] - 1; j > 0; j--) {
                    mult <<= 1;
                }
                sheet->hp += skill->hp * mult;
                scale = (skill->growth * (sheet->levels[i] - 1) + 100) / 100;
                sheet->mp += skill->mp * scale;
                sheet->sp += skill->sp * scale;
                sheet->stat2C += skill->stat2C * scale;
                sheet->stat30 += skill->stat30 * scale;
                sheet->stat34 += skill->stat34 * scale;
                sheet->stat38 += skill->stat38 * scale;
                sheet->stat24 += skill->stat24 * scale;
                sheet->stat28 += skill->stat28 * scale;
                sheet->elements[0] += skill->elements[0] * scale;
                sheet->elements[1] += skill->elements[1] * scale;
                sheet->elements[2] += skill->elements[2] * scale;
                sheet->elements[3] += skill->elements[3] * scale;
                sheet->elements[4] += skill->elements[4] * scale;
                sheet->status[0] += skill->status[0] * scale;
                sheet->status[1] += skill->status[1] * scale;
                sheet->status[2] += skill->status[2] * scale;
                sheet->status[3] += skill->status[3] * scale;
                sheet->status[4] += skill->status[4] * scale;
                sheet->status[5] += skill->status[5] * scale;
                sheet->status[6] += skill->status[6] * scale;
                sheet->status[7] += skill->status[7] * scale;
                if (skill->effect != 0) {
                    switch (skill->effect) {
                    case 11:
                        sheet->unkD4 += sheet->levels[i] * 5;
                        sheet->unkD8 += sheet->levels[i] * 15;
                        break;
                    case 12:
                        btlUnitEvadeCounterChance[actor->index] += sheet->levels[i] * 0.2f;
                        break;
                    case 13:
                        btlUnitKnockbackScale[actor->index] -= sheet->levels[i] * 0.1f;
                        if (btlUnitKnockbackScale[actor->index] < 0.0f) {
                            btlUnitKnockbackScale[actor->index] = 0.0f;
                        }
                        break;
                    case 14:
                        btlUnitSpTakeBonus[actor->index] += sheet->levels[i];
                        break;
                    case 15:
                        btlUnitTargetDraw[actor->index] += sheet->levels[i] * 0.2f;
                        break;
                    case 16:
                        btlUnitMpAbsorb[actor->index] += sheet->levels[i] * 0.01f;
                        break;
                    case 17:
                        btlUnitCastBonus[actor->index] += sheet->levels[i] * 0.05f;
                        break;
                    case 18:
                        btlUnitRecoveryBonus[actor->index] += sheet->levels[i] * 0.05f;
                        break;
                    case 19:
                        btlUnitItemRecoveryCut[actor->index] += sheet->levels[i] * 0.1f;
                        break;
                    case 20:
                        sheet->unkC0 += sheet->levels[i];
                        break;
                    case 21:
                        btlUnitDropBonus[actor->index] += sheet->levels[i] * 2;
                        break;
                    case 22:
                        btlUnitHeavyHitBonus[actor->index] += sheet->levels[i] * 1000;
                        break;
                    case 23:
                        btlUnitSchool4StunBonus[actor->index] += sheet->levels[i] * 1000;
                        break;
                    }
                }
            }
        }
    }
    if (sheet->hp >= 10000) {
        sheet->hp = 9999;
    }
    if (sheet->mp >= 1000) {
        sheet->mp = 999;
    }
    if (sheet->sp >= 1000) {
        sheet->sp = 999;
    }
    if (sheet->stat2C >= 1000) {
        sheet->stat2C = 999;
    }
    if (sheet->stat30 >= 1000) {
        sheet->stat30 = 999;
    }
    if (sheet->stat34 >= 1000) {
        sheet->stat34 = 999;
    }
    if (sheet->stat38 >= 1000) {
        sheet->stat38 = 999;
    }
    if (sheet->stat24 >= 1000) {
        sheet->stat24 = 999;
    }
    if (sheet->stat28 >= 1000) {
        sheet->stat28 = 999;
    }
    {
        s32 i;

        for (i = 0; i < 5; i++) {
            if (sheet->elements[i] > 10) {
                sheet->elements[i] = 10;
            } else if (sheet->elements[i] < -10) {
                sheet->elements[i] = -10;
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 8; i++) {
            if (sheet->status[i] > 10) {
                sheet->status[i] = 10;
            }
        }
    }
}
