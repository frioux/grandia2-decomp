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

extern Set1C9F40 *gMemberSkillTable;
extern Skill1C9F40 *gSkillTable;
extern Pack1C9F40 *gSaveData;
extern s32 ScriptVarCompare(s32 a, s32 b, s32 value, s32 op);

/* raise the level of a member's skill */
s32 MemberSkillLevelUp(s16 member, s16 slot) {
    Set1C9F40 *sets = gMemberSkillTable;
    Skill1C9F40 *skills = gSkillTable;
    Pack1C9F40 *pack = gSaveData;
    s32 level;

    sets = &sets[member + 1];
    skills = &skills[sets->slot[slot].skill];
    level = sets->slot[slot].level;
    if (level >= 5) {
        return -1;
    }
    if (pack->points < skills->cost[level]) {
        return -1;
    }
    if (ScriptVarCompare(1, 8, (u16)sets->slot[slot].need, 4) != 0) {
        return -1;
    }
    pack->points -= skills->cost[sets->slot[slot].level];
    sets->slot[slot].level++;
    if (member == 3) {
        sets = gMemberSkillTable;
        sets += 7;
        sets->slot[slot].level++;
    }
    return 1;
}
