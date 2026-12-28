/* Score 70: right length; registers, operands or order differ. */
#include "common.h"

typedef struct {
    s8 skill;
    s8 level;
    s16 need;
} Slot1C9F40;

typedef struct {
    Slot1C9F40 slot[6];
} Set1C9F40;

typedef struct {
    u8 pad0[0x38];
    s16 cost[0x1A];
} Skill1C9F40;

typedef struct {
    u8 pad0[8];
    s32 points;
} Pack1C9F40;

extern Set1C9F40 *D_0023A380;
extern Skill1C9F40 *D_0023A37C;
extern Pack1C9F40 *D_0023A358;
extern s32 ScriptVarCompare(s32 a, s32 b, s32 value, s32 op);

/* raise the level of a member's skill */
s32 func_001C9F40(s16 member, s16 slot) {
    unsigned short new_var;
    Set1C9F40 *set = &D_0023A380[member + 1];
    Skill1C9F40 *skill = &D_0023A37C[set->slot[slot].skill];
    int new_var2;
    Pack1C9F40 *pack = D_0023A358;
    s32 level = set->slot[slot].level;
    s16 *cost;
    if (level >= 5) {
        return -1;
    }
    ;
    if (pack->points < skill->cost[level]) {
        new_var2 = -1;
        return new_var2;
    }
    if (ScriptVarCompare(1, 8, (u16) set->slot[slot].need, 4) != 0) {
        return -1;
    }
    new_var = 3;
    pack->points -= skill->cost[set->slot[slot].level];
    set->slot[slot].level++;
    if (member == new_var) {
        D_0023A380[7].slot[slot].level++;
    }
    return 1;
}
