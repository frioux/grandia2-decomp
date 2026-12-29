#include "common.h"

typedef struct {
    u8 unk0[0xC8];
    f32 evade;
    u8 unkCC[8];
    s32 unkD4;
    s32 unkD8;
    u8 unkDC[0x44];
    s32 unk120;
} Sheet;

typedef struct {
    s32 index;
    u8 unk4[0x60];
    s32 flags;
} Actor;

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

void BtlUnitAbilityApply(Actor *actor, Sheet *sheet, s32 ability) {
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
        actor->flags |= 0x100;
        sheet->unkD4 += (ability - 0x46) * 5;
        sheet->unkD8 += (ability - 0x46) * 15;
    } else if (ability < 0x51) {
        sheet->unkD4 += (ability - 0x4B) * 5;
        sheet->unkD8 += (ability - 0x4B) * 15;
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
            sheet->unk120++;
            break;
        case 0x75:
            sheet->unk120 += 2;
            break;
        case 0x76:
            actor->flags |= 0x200;
            break;
        case 0x77:
            sheet->evade = 0.0f;
            break;
        case 0x79:
            actor->flags |= 0x400;
            break;
        case 0x7A:
            actor->flags |= 0x800;
            break;
        }
    }
}
