/* Score 50: the registers of the skill table and the running total are swapped. */
#include "common.h"

typedef struct {
    u8 pad0[0x44];
    u32 book;
    u8 pad48[8];
} Item1C9C00;

typedef struct {
    u8 pad0[0x1A];
    u8 index;
} Book1C9C00;

typedef struct {
    s8 skill;
    s8 level;
    s16 need;
} Slot1C9C00;

typedef struct {
    Slot1C9C00 slot[18];
} Set1C9C00;

typedef struct {
    u8 pad0[0x38];
    s16 cost[0x1A];
} Skill1C9C00;

typedef struct {
    u8 pad0[0xC];
    s32 points;
} Pack1C9C00;

extern Item1C9C00 *D_0023A368;
extern Pack1C9C00 *D_0023A358;
extern Set1C9C00 *D_0023A374;
extern Skill1C9C00 *D_0023A37C;

/* raise the level of a skill in a skill book */
s32 func_001C9C00(s16 id, s16 slot) {
    Item1C9C00 *items = D_0023A368;
    Pack1C9C00 *pack = D_0023A358;
    Set1C9C00 *sets = D_0023A374;
    Skill1C9C00 *skills = D_0023A37C;
    Set1C9C00 *set;
    Skill1C9C00 *skill;
    s32 total;
    s32 i;
    s32 level;
    s32 cost;
    cost = items[id].book;
    if (cost == 0xFFFFFFFF) {
        return -1;
    }
    set = &sets[((Book1C9C00 *) (((u8 *) items) + cost))->index];
    skill = &skills[set->slot[slot].skill];
    total = 0;
    for (i = 0; i < 18; i++) {
        total += set->slot[i].level;
    }
    level = set->slot[slot].level;
    if (level >= 5) {
        return -1;
    }
    cost = skill->cost[level];
    if (pack->points < cost) {
        return -1;
    }
    if (total < set->slot[slot].need) {
        return -1;
    }
    pack->points -= cost;
    set->slot[slot].level++;
    return 1;
}
