#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0xB8];
    s32 money;                  /* +0xB8 */
    s16 item[2];                /* +0xBC */
    s8 chance[2];               /* +0xC0 */
} Stats00131708;

typedef struct {
    u8 pad0[0x48];
    s32 state;                  /* +0x48 */
    u8 pad4C[0xD4];
    Stats00131708 *stats;       /* +0x120 */
    u8 pad124[0x3C];
    s32 gear[6];                /* +0x160 */
    u8 pad178[0xD8];
    s32 drop;                   /* +0x250 */
} Unit00131708;

typedef struct {
    u8 pad0[0x3B];
    s8 type;                    /* +0x3B */
    u8 pad3C[0x14];
} Item00131708;

typedef struct {
    s32 gold;
    s32 exp;
    s32 unk8;
    s32 unkC;
    struct {
        s32 item;
        s32 count;
    } items[8];
} Spoils00131708;

typedef struct {
    s32 low;
    s32 high;
} Tiers00131708;

typedef struct {
    u8 pad0[0x214];
    s32 high;                   /* +0x214 */
    s32 low;                    /* +0x218 */
} Given00131708;

extern Unit00131708 D_00161B18_[] asm("btlUnits");
extern void *btlDropObjs[] ;
extern Spoils00131708 btlReward;
extern s32 btlDropPurses[];
extern s32 btlDropPurseCount;
extern s32 btlStartMode;
extern Given00131708 *btlHandoff;
extern Tiers00131708 btlDropMoneyTiers;
extern s32 btlUnitDropBonus[];
extern u8 btlSaveItemCounts[];
extern Item00131708 *gItems;
extern s32 gSpecialBattle;

#define RandF() ((f32) syRand() * 0.000030517578125f)

/* Decides what each beaten enemy drops: one of its two items, or a purse by
   its money, and how good a find it is. */
void BtlSpoilsRoll(void) {
    f32 rate[2];
    Unit00131708 *unit;
    Stats00131708 *stats;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    s32 bonus;
    s32 base;
    f32 r;
    f32 roll;

    {
        void **slot;

        for (k = 0, slot = btlDropObjs; k < 8; k++, slot++) {
            *slot = NULL;
        }
    }
    for (m = 0; m < 8; m++) {
        btlReward.items[m].item = 0;
        btlDropPurses[m] = 0;
    }
    btlReward.gold = 0;
    btlDropPurseCount = 0;
    btlReward.exp = 0;
    btlReward.unk8 = 0;
    btlReward.unkC = 0;
    if (btlStartMode == 0) {
        btlDropMoneyTiers.low = 100;
        btlDropMoneyTiers.high = 500;
    } else {
        btlDropMoneyTiers.low = btlHandoff->low;
        btlDropMoneyTiers.high = btlHandoff->high;
    }
    bonus = 0;
    for (i = 0, unit = D_00161B18_; i < 4; i++, unit++) {
        if (unit->state >= 0x40) {
            bonus += btlUnitDropBonus[i];
        }
    }
    unit = &D_00161B18_[4];
    base = bonus - 120;
    for (i = 4; i < 12; i++, unit++) {
        unit->drop = 0;
        if (unit->state > 0) {
            stats = unit->stats;
            if (stats->chance[1] == 120) {
                for (n = i - 1; n >= 4; n--) {
                    if ((u16) D_00161B18_[n].drop == stats->item[1]) {
                        break;
                    }
                }
                if (n >= 4 || (s8) btlSaveItemCounts[stats->item[1]] > 0) {
                    stats->item[1] = 0;
                } else {
                    for (n = 0; n < 4; n++) {
                        if (D_00161B18_[n].gear[0] == stats->item[1] || D_00161B18_[n].gear[1] == stats->item[1] ||
                            D_00161B18_[n].gear[2] == stats->item[1] || D_00161B18_[n].gear[3] == stats->item[1] ||
                            D_00161B18_[n].gear[4] == stats->item[1] || D_00161B18_[n].gear[5] == stats->item[1]) {
                            break;
                        }
                    }
                    if (n < 4) {
                        stats->item[1] = 0;
                    }
                }
            }
            if (stats->chance[0] == 120) {
                for (j = i - 1; j >= 4; j--) {
                    if ((u16) D_00161B18_[j].drop == stats->item[0]) {
                        break;
                    }
                }
                if (j >= 4 || (s8) btlSaveItemCounts[stats->item[0]] > 0) {
                    stats->item[0] = 0;
                } else {
                    for (j = 0; j < 4; j++) {
                        if (D_00161B18_[j].gear[0] == stats->item[0] || D_00161B18_[j].gear[1] == stats->item[0] ||
                            D_00161B18_[j].gear[2] == stats->item[0] || D_00161B18_[j].gear[3] == stats->item[0] ||
                            D_00161B18_[j].gear[4] == stats->item[0] || D_00161B18_[j].gear[5] == stats->item[0]) {
                            break;
                        }
                    }
                    if (j < 4) {
                        stats->item[0] = 0;
                    }
                }
            }
            if (stats->chance[1] > 120) {
                rate[1] = (stats->chance[1] + base) * 0.1f;
            } else {
                rate[1] = stats->chance[1] + bonus;
            }
            if (stats->chance[0] > 120) {
                rate[0] = (stats->chance[0] + base) * 0.1f;
            } else {
                rate[0] = stats->chance[0] + bonus;
            }
            if (stats->item[1] != 0 && RandF() * 99.9f < rate[1]) {
                unit->drop = stats->item[1];
            } else if (stats->item[0] != 0 && RandF() * 99.9f < rate[0]) {
                unit->drop = stats->item[0];
            } else {
                if (stats->money >= btlDropMoneyTiers.high) {
                    unit->drop = 2;
                } else if (stats->money >= btlDropMoneyTiers.low) {
                    unit->drop = 1;
                }
                if (stats->money > 0) {
                    r = RandF();
                    if (r < 0.01f) {
                        unit->drop += 0x20000;
                    } else if (r < 0.05f) {
                        unit->drop += 0x10000;
                    }
                } else {
                    unit->drop = 3;
                }
            }
            if (unit->drop >= 3) {
                roll = RandF();
                if (gSpecialBattle == 0x69) {
                    unit->drop += 0x20000;
                } else {
                    switch (gItems[unit->drop].type) {
                    case 3:
                        if (roll < 0.95f) {
                            unit->drop += 0x30000;
                        } else if (roll < 0.99f) {
                            unit->drop += 0x20000;
                        } else {
                            unit->drop += 0x10000;
                        }
                        break;
                    case 2:
                        if (roll < 0.05f) {
                            unit->drop += 0x30000;
                        } else if (roll < 0.65f) {
                            unit->drop += 0x20000;
                        } else if (roll < 0.9f) {
                            unit->drop += 0x10000;
                        }
                        break;
                    case 1:
                        if (roll < 0.02f) {
                            unit->drop += 0x30000;
                        } else if (roll < 0.12f) {
                            unit->drop += 0x20000;
                        } else if (roll < 0.8f) {
                            unit->drop += 0x10000;
                        }
                        break;
                    case 0:
                        if (roll < 0.01f) {
                            unit->drop += 0x30000;
                        } else if (roll < 0.05f) {
                            unit->drop += 0x20000;
                        } else if (roll < 0.4f) {
                            unit->drop += 0x10000;
                        }
                        break;
                    }
                }
            }
        }
    }
}
