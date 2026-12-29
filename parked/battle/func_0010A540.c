/* Parked: score 1000. The first loop walks from another base and the drop loop takes other registers. */
#include "common.h"

typedef struct  {
    u8 pad0[0x1E];
    u16 hp;
    u8 pad20[2];
    u16 stat22;
    u8 pad24[2];
    u16 stat26;
    u8 pad28[0x18];
    u16 stat40[6];
    u8 pad4C[0x1B];
    u8 state;
    u8 special;
} Member0010A540;
typedef struct  {
    s32 id;
    u8 pad4[0xC];
    Member0010A540 *member;
} Kind0010A540;
typedef struct  {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[0xD4];
    Kind0010A540 *kind;
    u8 pad124[0x10];
    u16 hp;
    u8 pad136[6];
    u16 stat22;
    u8 pad13E[6];
    u16 stat26;
    u8 pad146[0x1A];
    u16 stat160;
    u8 pad162[2];
    u16 stat164;
    u8 pad166[2];
    u16 stat168;
    u8 pad16A[2];
    u16 stat16C;
    u8 pad16E[2];
    u16 stat170;
    u8 pad172[2];
    u16 stat174;
    u8 pad176[0x4A];
    u32 status;
    u8 pad1C4[0x24];
    u8 special;
    u8 pad1E9[0x6B];
} Unit0010A540;
typedef struct  {
    s32 id;
    s32 left;
    u8 pad8[0x18];
} Quota0010A540;
typedef struct  {
    s32 pad0[9];
    s8 items[0x100];
    s32 pad124[0x14E];
    f32 gauge;
    s32 pad660[6];
} Save0010A540;
typedef struct  {
    u8 pad0[0x34];
    s32 quotaCount;
    Quota0010A540 quota[14];
    u8 pad1F8[0x10];
    Save0010A540 *save;
} Party0010A540;
typedef struct  {
    s32 count;
    s32 item;
} Drop0010A540;
typedef struct  {
    u8 pad0[0x10];
    Drop0010A540 drops[8];
} Spoils0010A540;
typedef struct  {
    f32 gauge;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Gauge0010A540;
extern Unit0010A540 btlUnits[];
extern Party0010A540 *btlHandoff;
extern s8 btlItemCounts[];
extern s32 btlUnitHeldItem[4];
extern s32 btlPhase;
extern Spoils0010A540 btlReward;
extern Gauge0010A540 btlChar3Gauge;
extern Save0010A540 btlOptions;
extern void func_0010A8F0(void);

void BtlResultsStore(void) {
    Unit0010A540 *unit;
    Member0010A540 *member;
    s32 id;
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        if (btlUnits[i].state > 0) {
            member = btlUnits[i].kind->member;
            member->hp = btlUnits[i].hp;
            member->stat22 = btlUnits[i].stat22;
            member->stat26 = btlUnits[i].stat26;
            member->stat40[0] = btlUnits[i].stat160;
            member->stat40[1] = btlUnits[i].stat164;
            member->stat40[2] = btlUnits[i].stat168;
            member->stat40[3] = btlUnits[i].stat16C;
            member->stat40[4] = btlUnits[i].stat170;
            member->stat40[5] = btlUnits[i].stat174;
            member->state = btlUnits[i].status & (~0xE);
            member->special = btlUnits[i].special;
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
            *(&btlItemCounts[btlUnitHeldItem[i]]) += 1;
            if ((*(&btlItemCounts[btlUnitHeldItem[i]])) < 0) {
                *(&btlItemCounts[btlUnitHeldItem[i]]) = 0;
            } else
                if ((*(&btlItemCounts[btlUnitHeldItem[i]])) > 99) {
                *(&btlItemCounts[btlUnitHeldItem[i]]) = 99;
            }
            ;
            btlUnitHeldItem[i] = 0;
        }
    }
    if (btlPhase == 2) {
        for (i = 0; (i < 8) && (btlReward.drops[i].count != 0); i++) {
            do {
            }
            while (0);
            *(&btlOptions.items[btlReward.drops[i].item]) += btlReward.drops[i].count;
            if ((*(&btlOptions.items[btlReward.drops[i].item])) < 0) {
                *(&btlOptions.items[btlReward.drops[i].item]) = 0;
            } else
                if ((*(&btlOptions.items[btlReward.drops[i].item])) > 99) {
                *(&btlOptions.items[btlReward.drops[i].item]) = 99;
            }
            ;
        }
    }
    if ((btlChar3Gauge.unk8 > 0) || (btlChar3Gauge.unkC != 0)) {
        do {
            btlOptions.gauge = 0;
        }
        while (0);
    } else {
        btlOptions.gauge = btlChar3Gauge.gauge;
    }
    *btlHandoff->save = btlOptions;
    if (btlPhase == 2) {
        func_0010A8F0();
    }
}
