#include "common.h"

typedef struct {
    u8 pad0[0x1E];
    u16 hp;
    u8 pad20[2];
    u16 stat22;
    u8 pad24[2];
    u16 stat26;
    u8 pad28[0x18];
    u16 stat40[6];
    u8 pad4C[0x1B];
    s8 state;
    u8 special;
} Member0010A540;
typedef struct {
    s32 id;
    u8 pad4[0xC];
    Member0010A540 *member;
} Kind0010A540;
typedef struct {
    u8 pad0[0x10];
    u16 hp;
    u8 pad12[6];
    u16 stat22;
    u8 pad1A[6];
    u16 stat26;
    u8 pad22[0x1A];
    u16 stat160;
    u8 a[2];
    u16 stat164;
    u8 b[2];
    u16 stat168;
    u8 c[2];
    u16 stat16C;
    u8 d[2];
    u16 stat170;
    u8 e[2];
    u16 stat174;
    u8 f[0x4A];
    s8 status;
    u8 z[3];
    u8 g[0x24];
    u8 special;
    u8 h[0x6B];
} Stats0010A540;
typedef struct {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[0xD4];
    Kind0010A540 *kind;
    Stats0010A540 stats;
} Unit0010A540;
typedef struct {
    s32 id;
    s32 left;
    u8 pad8[0x18];
} Quota0010A540;
typedef struct {
    s32 pad0[9];
    s8 items[0x100];
    s32 pad124[0x14E];
    f32 gauge;
    s32 pad660[6];
} Save0010A540;
typedef struct {
    u8 pad0[0x34];
    s32 quotaCount;
    Quota0010A540 quota[14];
    u8 pad1F8[0x10];
    Save0010A540 *save;
} Party0010A540;
typedef struct {
    s32 count;
    s32 item;
} Drop0010A540;
typedef struct {
    u8 pad0[0x10];
    Drop0010A540 drops[8];
} Spoils0010A540;
typedef struct {
    f32 gauge;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Gauge0010A540;
extern Unit0010A540 btlUnits[];
extern Party0010A540 *btlHandoff;
extern s32 btlUnitHeldItem[4];
extern s32 btlPhase;
extern Spoils0010A540 btlReward;
extern Gauge0010A540 btlChar3Gauge;
extern s32 btlRageDisabled;
extern Save0010A540 btlOptions;

extern void BtlPartyLevelUp(void);

/* Writes the party back to the save data after a battle: health, items won,
   the experience gauge. */
void BtlResultsStore(void) {
    Unit0010A540 *unit;
    Member0010A540 *member;
    Stats0010A540 *stats;
    s32 id;
    s32 i;
    s32 j;
    s32 k;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->state > 0) {
            stats = &unit->stats;
            member = unit->kind->member;
            member->hp = stats->hp;
            member->stat22 = stats->stat22;
            member->stat26 = stats->stat26;
            member->stat40[0] = stats->stat160;
            member->stat40[1] = stats->stat164;
            member->stat40[2] = stats->stat168;
            member->stat40[3] = stats->stat16C;
            member->stat40[4] = stats->stat170;
            member->stat40[5] = stats->stat174;
            member->state = stats->status & ~0xE;
            member->special = stats->special;
        }
    }
    for (i = 4, unit = &btlUnits[4]; i < 12; i++, unit++) {
        if (unit->state == 1) {
            id = unit->kind->id;
            for (j = 0; j < btlHandoff->quotaCount; j++) {
                if ((id == btlHandoff->quota[j].id) && (btlHandoff->quota[j].left > 0)) {
                    break;
                }
            }
            if (j < btlHandoff->quotaCount) {
                btlHandoff->quota[j].left--;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (btlUnitHeldItem[i] > 0) {

            btlOptions.items[btlUnitHeldItem[i]] += 1;
            if (btlOptions.items[btlUnitHeldItem[i]] < 0) {
                btlOptions.items[btlUnitHeldItem[i]] = 0;
            } else if (btlOptions.items[btlUnitHeldItem[i]] > 99) {
                btlOptions.items[btlUnitHeldItem[i]] = 99;
            }
            btlUnitHeldItem[i] = 0;
        }
    }
    if (btlPhase == 2) {
        for (k = 0; (k < 8) && (btlReward.drops[k].count != 0); k++) {
            do {
            } while (0); /* matching quirk */
            btlOptions.items[btlReward.drops[k].item] += btlReward.drops[k].count;
            if (btlOptions.items[btlReward.drops[k].item] < 0) {
                btlOptions.items[btlReward.drops[k].item] = 0;
            } else if (btlOptions.items[btlReward.drops[k].item] > 99) {
                btlOptions.items[btlReward.drops[k].item] = 99;
            }
        }
    }
    if ((btlChar3Gauge.unk8 > 0) || (btlRageDisabled != 0)) {
        btlOptions.gauge = 0;
    } else {
        btlOptions.gauge = btlChar3Gauge.gauge;
    }
    *btlHandoff->save = btlOptions;
    if (btlPhase == 2) {
        BtlPartyLevelUp();
    }
}
