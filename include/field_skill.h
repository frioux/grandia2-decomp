/*
 * The skills a member or a skill book can raise, six to a set.
 */
#ifndef FIELD_SKILL_H
#define FIELD_SKILL_H

#include "common.h"

#define SKILL_SET_COUNT 6

/* a skill a member knows or can learn */
typedef struct {
    s8 skill;
    s8 rank;
    u16 unlock; /* shown as locked while script variable 8 compares below this */
} MemberSkill;

typedef struct {
    MemberSkill skill[SKILL_SET_COUNT];
} MemberSkillSet;

/* a skill of a set skill book */
typedef struct {
    s8 skill;
    s8 rank;
    s8 limit; /* ranks the set needs in all before this one can be raised */
    u8 pad3;
} BookSkill;

typedef struct {
    BookSkill skill[SKILL_SET_COUNT];
} BookSkillSet;

/* the skills an item's book holds, by the item's equipment data */
#define SKILL_BOOK_COUNT 18

/* as BookSkill, but its readers take the limit as 16 bits */
typedef struct {
    s8 skill;
    s8 rank;
    s16 limit;
} SkillBookSlot;

typedef struct {
    SkillBookSlot skill[SKILL_BOOK_COUNT];
} SkillBook;

extern SkillBook *gSkillBookTable;

/* by member, after a header of one set */
extern MemberSkillSet *gMemberSkillTable;
extern BookSkillSet *gSetSkillBookTable;

#endif
