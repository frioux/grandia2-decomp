/* Score 1235: the disc keeps the shared return of -1 in the middle, after the last check. */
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

extern Item1C9D80 *gItemTable;
extern Pack1C9D80 *gSaveData;
extern Set1C9D80 *gSetSkillBookTable;
extern Skill1C9D80 *gSetSkillTable;

/* learn a skill's next level, paid in the skill's currency */
s32 SkillBookLearnMagic(s16 id, s16 slot) {
    Item1C9D80 *items = gItemTable;
    Pack1C9D80 *pack = gSaveData;
    Set1C9D80 *sets;
    Skill1C9D80 *skills;
    Item1C9D80 *item;
    s32 cost;
    s32 total;
    s32 i;
    s32 level;
    u8 currency;

    item = &items[id];
    cost = item->book;
    sets = gSetSkillBookTable;
    skills = gSetSkillTable;
    if (cost == 0xFFFFFFFF) {
        return -1;
    }
    sets = &sets[((Book1C9D80 *) ((u8 *) items + cost))->index];
    skills = &skills[sets->slot[slot].skill];
    total = 0;
    for (i = 0; i < 6; i++) {
        total += sets->slot[i].level;
    }
    level = sets->slot[slot].level;
    if (level < 5) {
        currency = skills->currency;
        if ((s8) currency == 1 && pack->points8 < skills->cost[level]) {
            return -1;
        }
        if ((s8) currency == 2 && pack->pointsC < skills->cost[sets->slot[slot].level]) {
            return -1;
        }
        if (total < sets->slot[slot].need) {
            return -1;
        }
        if ((s8) currency == 1) {
            pack->points8 -= skills->cost[sets->slot[slot].level];
            currency = skills->currency;
        }
        if ((s8) currency == 2) {
            pack->pointsC -= skills->cost[sets->slot[slot].level];
        }
        sets->slot[slot].level++;
        return 1;
    }
    return -1;
}
