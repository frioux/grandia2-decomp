/* Score 1680: the currency code is sign-extended at each use in the disc. */
#include "common.h"

typedef struct {
    u8 pad0[0x44];
    u32 book;
    u8 pad48[8];
} Item1C9D80;

typedef struct {
    u8 pad0[0x1A];
    u8 index;
} Book1C9D80;

typedef struct {
    s8 skill;
    s8 level;
    s8 need;
    u8 pad3;
} Slot1C9D80;

typedef struct {
    Slot1C9D80 slot[6];
} Set1C9D80;

typedef struct {
    u8 pad0[0x12];
    u8 currency;
    u8 pad13[0x21];
    s16 cost[0x1A];
} Skill1C9D80;

typedef struct {
    u8 pad0[8];
    s32 points8;
    s32 pointsC;
} Pack1C9D80;

extern Item1C9D80 *mapModelTable;
extern Pack1C9D80 *gSaveData;
extern Set1C9D80 *D_0023A378;
extern Skill1C9D80 *D_0023A384;

s32 SkillBookLearnMagic(s16 id, s16 slot) {
    Item1C9D80 *items = mapModelTable;
    Pack1C9D80 *pack;
    Set1C9D80 *sets = D_0023A378;
    Skill1C9D80 *skills;
    Set1C9D80 *set;
    Skill1C9D80 *skill;
    s32 total;
    s32 i;
    s32 level;
    u8 currency;
    pack = gSaveData;
    skills = D_0023A384;
    if (items[id].book == 0xFFFFFFFF) {
        goto fail;
    }
    set = &sets[((Book1C9D80 *) (((u8 *) items) + items[id].book))->index];
    skill = &skills[set->slot[slot].skill];
    total = 0;
    for (i = 0; i < 6; i++) {
        total += set->slot[i].level;
    }
    do {
        do {
            level = set->slot[slot].level;
        }
        while (0);
    }
    while (0);
    if (level >= 5) {
        goto fail;
    }
    do {
        currency = skill->currency;
    }
    while (0);
    do {
        if ((((s8) currency) == 1) && (pack->points8 < skill->cost[level])) {
            goto fail;
        }
    }
    while (0);
    if ((((s8) currency) == 2) && (pack->pointsC < skill->cost[set->slot[slot].level])) {
        goto fail;
    }
    if (total < set->slot[slot].need) {
        fail:
        return -1;
    }
    if (((s8) currency) == 1) {
        pack->points8 -= skill->cost[set->slot[slot].level];
        currency = skill->currency;
    }
    if (((s8) currency) == 2) {
        pack->pointsC -= skill->cost[set->slot[slot].level];
    }
    set->slot[slot].level++;
    return 1;
}
