#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s16 power;
    u8 pad1A[0x28];
    s16 bonus;
    u8 pad44[0x28];
} Move11CD30;

typedef struct {
    u8 pad0[0xF6];
    s16 damage;
} Spell11CD30;

typedef struct {
    s32 id;
    u8 pad4[0x44];
    s32 state;
    u8 pad4C[0x14];
    u32 flags;
    u8 pad64[0x10];
    s32 spell;
    s32 move;
    s32 level;
    u8 pad80[0x28];
    s32 facing;
    u8 padAC[0x74];
    u8 *spells;
} Unit11CD30;

extern Move11CD30 *gPartyMoves;
extern s32 btlHitStoredDamage[];
extern void BtlUnitHitReact(Unit11CD30 *, s32, s32, f32);

/* Notes the damage an attacker's action does to a target, then makes it react. */
void BtlHitStoreActionDamage(Unit11CD30 *attacker, Unit11CD30 *target) {
    if (attacker->id < 4) {
        if (attacker->state < 0xA3) {
            if (attacker->state >= 0xA0) {
            Move11CD30 *move = &gPartyMoves[attacker->move];
            f32 power = move->power;

            btlHitStoredDamage[target->id] = (s32)((f32)(move->bonus * attacker->level) * 0.01f * power + power);
            }
        }
    } else {
        btlHitStoredDamage[target->id] = ((Spell11CD30 *)(attacker->spell * 0x3C + attacker->spells))->damage;
    }
    target->flags &= ~4;
    BtlUnitHitReact(target, target->facing, 0x41, 0.0f);
}
