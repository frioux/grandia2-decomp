/* The window of skills, spells or items a party member picks from
 * (src/battle/list_window.c, list_draw.c). */
#ifndef BTL_LIST_H
#define BTL_LIST_H

#include "common.h"
#include "btl_actor.h"
#include "btl_panel.h"

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} ListTexName;

typedef struct {
    ListTexName *names;
    u32 count;
} ListTexList;

/* 0x10 up it is on screen; 0xFF closes it. As a union its stores keep their
 * place among the others. */
typedef union {
    s32 value;
    u8 bytes[4];
} ListState;

typedef struct {
    ListState state;        /* +0x0 */
    s32 total;              /* +0x4 pages that have entries */
    s32 time;
    f32 slide;              /* +0xC */
    Actor *actor;           /* +0x10 */
    s32 unk14;
    s32 bank;               /* +0x18 */
    f32 open;               /* +0x1C */
    s32 age;                /* +0x20 */
    s32 counts[5];          /* +0x24 entries on each page */
    ListTexList nameList;   /* +0x38 */
    ListTexList iconList;
    ListTexList markList;
    ListTexName names[2];   /* +0x50 */
    ListTexName icons[4];
    ListTexName marks[12];
    Panel name;             /* +0x128 what the cursor is on */
    Panel list;             /* +0x154 */
    s32 items[200];         /* +0x180 the entries of the open page */
    s32 flags[200];         /* +0x4A0 0x100: cannot be used */
    s32 delay;              /* +0x7C0 */
    s32 markWidth;
    s32 titleWidth;
} ListWindow;

/* what was open and where its cursor was, kept from turn to turn */
typedef struct {
    s32 kind;               /* 0 items, 1 skills and spells */
    s32 page;               /* below 0: start at the top */
    s32 top[5];
    s32 cursor[5];
} ListMemory;

/* a skill or spell of gPartyMoves (0x6C bytes), as the window shows it */
typedef struct {
    u8 unk0;
    s8 type;
    u8 name[0x12];
    s16 cost;               /* +0x14 */
    u8 unk16;
    s8 icon;
    u8 unk18[0x2C];
    u8 text[0x28];          /* +0x44 */
} PartyMove;

/* an item of gItems (0x50 bytes) */
typedef struct {
    u8 name[0x12];
    u8 text[0x28];
    u8 kind;                /* +0x3A */
    u8 unk3B[3];
    s8 icon;
    u8 unk3F[5];
    s32 users;              /* +0x44: index of a byte with a bit per character */
    u32 effect;             /* all ones: not usable in battle */
    u8 unk4C[4];
} ListItem;

/* a spell learned */
typedef struct {
    s8 id;
    s8 count;               /* free uses */
    u16 cost;
} ListSpell;

/* a member's skills */
typedef struct {
    ListSpell moves[6];
} SkillSet;

/* the spells of an egg, three pages of six */
typedef struct {
    ListSpell spells[18];
} EggSpells;

/* btlOptions, as far as the window reads it */
typedef struct {
    u8 unk0[0x24];
    s8 counts[0x400];       /* +0x24: how many of each item are held */
    u8 unk424[8];
    u8 points[2];           /* +0x42C */
} PartyStock;

extern ListItem *gItems;
extern PartyMove *gPartyMoves;
extern SkillSet *btlChrSkills;
extern EggSpells *btlEggSpells;
extern PartyStock btlOptions;

extern ListWindow *btlUnitInfo;
extern ListMemory btlSelectMenuMemory;

#endif
