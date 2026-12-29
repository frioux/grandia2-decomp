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

/* what one set skill does to its wearer; the last ones scale a figure's change
 * with the skill's rank */
typedef struct {
    u8 name[0x12];
    s8 pointKind; /* which of the two point totals its ranks are bought with */
    u8 icon;
    s16 hp;
    s16 mp;
    s16 sp;
    s16 stat[6];  /* str, sta, agi, run, mgp, mrg */
    s8 resist[5]; /* fire, wind, earth, thunder, ice */
    s8 boost[8];  /* what it adds to each kind of skill's strength */
    u8 unk33;
    s16 cost[5]; /* what each next rank costs */
    s16 rankPercent;
    u8 help[0x28];  /* the line about it */
} SetSkillEffect;

/* by kind of skill, what the worn set skills add to its strength */
typedef struct {
    s32 v[8];
} SkillBonus;

/* a record of the skill file, the magic and special skills */
typedef struct {
    u8 unk0;
    s8 icon;
    u8 name[0x12];
    s16 cost;    /* what using it takes */
    s8 pointKind; /* which of the two point totals its ranks are bought with */
    s8 kind;
    s16 power;
    s16 base;
    u8 unk1C[0x14];
    u8 status;    /* a bit for each ailment it cures */
    u8 unk31[5];
    u8 effect;
    u8 unk37;
    s16 price[5]; /* what each next rank costs */
    s16 spread;
    u8 help[0x28]; /* the line about it */
} SkillRecord; /* 0x6C */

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
