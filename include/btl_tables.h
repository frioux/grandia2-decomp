/* The battle's tables: the data files in memory, and what equipment and
 * skills change about each unit (ActorCalcPartySheet, ActorLoadEnemyStats). */
#ifndef BTL_TABLES_H
#define BTL_TABLES_H

#include "btl_data.h"

extern ItemRecord *gItems;
extern PartyMove *gPartyMoves;
extern ChrParam *btlChrParams;

/* an item's data, by offset from the table's start */
#define ITEM_EQUIP(item) ((ItemEquipData *)((u8 *)gItems + gItems[item].equip))
#define ITEM_USE(item) ((ItemUseData *)((u8 *)gItems + gItems[item].use))

/* by unit */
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

/* damage left to do to each unit when the action ends */
extern s32 btlHitStoredDamage[];

#endif
