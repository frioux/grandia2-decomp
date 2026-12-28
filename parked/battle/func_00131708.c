#include "common.h"

/* Parked: score 420. The spoils roll: registers in the backward search and in the float product. */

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

extern Unit00131708 D_00161B18_[] asm("D_00161B18");
extern void *D_16F528_[] asm("D_16F528");
extern Spoils00131708 D_00165680;
extern s32 D_00165DA8[];
extern s32 D_00165DC8;
extern s32 D_00161800;
extern Given00131708 *D_00161804;
extern Tiers00131708 D_16F660;
extern s32 D_00166178[];
extern u8 D_00164F74[];
extern Item00131708 *gItems;
extern s32 gSpecialBattle;

//{
#define RandF() ((f32) (*(s32 (**)(void)) 0x101970)() * 0.000030517578125f)
//|
#define RandF() ((*(s32 (**)(void)) 0x101970)() * 0.000030517578125f)
//|
#define RandF() ((f32) (*(s32 (**)(void)) 0x101970)() / 32768.0f)
//}

void func_00131708(void) {
    f32 rate[2];
    Unit00131708 *unit;
    Stats00131708 *stats;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 bonus;
    s32 base;
    f32 r;

    {
        void **slot = D_16F528_;

        for (k = 7; k >= 0; k--) {
            *slot++ = NULL;
        }
    }
    for (m = 0; m < 8; m++) {
        D_00165680.items[m].item = 0;
        D_00165DA8[m] = 0;
    }
    D_00165680.gold = 0;
    D_00165DC8 = 0;
    D_00165680.exp = 0;
    D_00165680.unk8 = 0;
    D_00165680.unkC = 0;
    if (D_00161800 == 0) {
        D_16F660.low = 100;
        D_16F660.high = 500;
    } else {
        D_16F660.low = D_00161804->low;
        D_16F660.high = D_00161804->high;
    }
    bonus = 0;
    for (i = 0, unit = D_00161B18_; i < 4; i++, unit++) {
        if (unit->state >= 0x40) {
            bonus += D_00166178[i];
        }
    }
    base = bonus - 120;
//{
    for (i = 4, unit = &D_00161B18_[4]; i < 12; i++, unit++) {
//|
    for (i = 4; i < 12; i++) {
        unit = &D_00161B18_[i];
//}
        unit->drop = 0;
        if (unit->state > 0) {
            stats = unit->stats;
            if (stats->chance[1] == 120) {
                for (j = i - 1; j >= 4; j--) {
                    if ((u16) D_00161B18_[j].drop == stats->item[1]) {
                        break;
                    }
                }
                if (j >= 4 || (s8) D_00164F74[stats->item[1]] > 0) {
                    stats->item[1] = 0;
                } else {
                    for (j = 0; j < 4; j++) {
                        if (D_00161B18_[j].gear[0] == stats->item[1] || D_00161B18_[j].gear[1] == stats->item[1] ||
                            D_00161B18_[j].gear[2] == stats->item[1] || D_00161B18_[j].gear[3] == stats->item[1] ||
                            D_00161B18_[j].gear[4] == stats->item[1] || D_00161B18_[j].gear[5] == stats->item[1]) {
                            break;
                        }
                    }
                    if (j < 4) {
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
                if (j >= 4 || (s8) D_00164F74[stats->item[0]] > 0) {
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
//{
            if (stats->item[1] != 0 && RandF() * 99.9f < rate[1]) {
//|
            if (stats->item[1] != 0 && rate[1] > RandF() * 99.9f) {
//|
            if (stats->item[1] != 0 && RandF() * 99.9f <= rate[1] - 0.0f) {
//}
                unit->drop = stats->item[1];
//{
            } else if (stats->item[0] != 0 && RandF() * 99.9f < rate[0]) {
//|
            } else if (stats->item[0] != 0 && rate[0] > RandF() * 99.9f) {
//}
                unit->drop = stats->item[0];
            } else {
                if (stats->money >= D_16F660.high) {
                    unit->drop = 2;
                } else if (stats->money >= D_16F660.low) {
                    unit->drop = 1;
                }
                if (stats->money > 0) {
//{
                    r = RandF();
                    if (r < 0.01f) {
//|
                    f32 r2 = RandF();
                    r = r2;
                    if (r < 0.01f) {
//}
                        unit->drop += 0x20000;
                    } else if (r < 0.05f) {
                        unit->drop += 0x10000;
                    }
                } else {
                    unit->drop = 3;
                }
            }
            if (unit->drop >= 3) {
                r = RandF();
                if (gSpecialBattle == 0x69) {
                    unit->drop += 0x20000;
                } else {
                    switch (gItems[unit->drop].type) {
                    case 3:
                        if (r < 0.95f) {
                            unit->drop += 0x30000;
                        } else if (r < 0.99f) {
                            unit->drop += 0x20000;
                        } else {
                            unit->drop += 0x10000;
                        }
                        break;
                    case 2:
                        if (r < 0.05f) {
                            unit->drop += 0x30000;
                        } else if (r < 0.65f) {
                            unit->drop += 0x20000;
                        } else if (r < 0.9f) {
                            unit->drop += 0x10000;
                        }
                        break;
                    case 1:
                        if (r < 0.02f) {
                            unit->drop += 0x30000;
                        } else if (r < 0.12f) {
                            unit->drop += 0x20000;
                        } else if (r < 0.8f) {
                            unit->drop += 0x10000;
                        }
                        break;
                    case 0:
                        if (r < 0.01f) {
                            unit->drop += 0x30000;
                        } else if (r < 0.05f) {
                            unit->drop += 0x20000;
                        } else if (r < 0.4f) {
                            unit->drop += 0x10000;
                        }
                        break;
                    }
                }
            }
        }
    }
}
