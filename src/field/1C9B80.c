#include "common.h"

typedef struct {
    u8 pad0[0x1A];
    u8 kind;
} Item001C9B80;

typedef struct {
    u8 pad0[0x44];
    u32 item; /* offset from the start of the block, -1 for none */
    u8 pad48[8];
} Member001C9B80;

typedef struct {
    struct Slot001C9B80 {
        s8 unk0;
        s8 value;
        s8 unk2[2];
    } slots[18];
} Row001C9B80;

extern Member001C9B80 *gItemTable;
extern Row001C9B80 *gSkillBookTable;

s32 SkillBookLevelTotal(s32 member) {
    Row001C9B80 *rows = gSkillBookTable;
    u32 item;
    s32 total;
    s32 i;

    {
        Member001C9B80 *entry;
        u8 *data;
        Item001C9B80 *it;

        entry = &gItemTable[member];
        data = (u8 *)gItemTable;
        item = entry->item;
        if (item == 0xFFFFFFFF) {
            return -1;
        }
        total = 0;
        it = (Item001C9B80 *)(data - (-item));
        rows += it->kind;
    }
    for (i = 0; i < 18; i++) {
        struct Slot001C9B80 *slot = &rows->slots[i];

        total += slot->value;
    }
    return total;
}

typedef struct {
    s8 skill;
    s8 level;
    s16 need;
} SkillSlot001C9C00;

typedef struct {
    SkillSlot001C9C00 slot[18];
} SkillBook001C9C00;

typedef struct {
    u8 pad0[0x38];
    s16 cost[0x1A];
} Skill001C9C00;

typedef struct {
    u8 pad0[0xC];
    s32 points;
} SaveData001C9C00;

extern SaveData001C9C00 *gSaveData;
extern Skill001C9C00 *gSkillTable;

/* raise the level of a skill in a skill book, paid for with skill points */
s32 SkillBookLevelUp(s16 id, s16 slot) {
    Member001C9B80 *items = gItemTable;
    SaveData001C9C00 *save = gSaveData;
    SkillBook001C9C00 *books = (SkillBook001C9C00 *) gSkillBookTable;
    Skill001C9C00 *skills = gSkillTable;
    Member001C9B80 *item;
    s32 total;
    s32 i;
    s32 level;
    s32 cost;

    item = &items[id];
    cost = item->item;
    if (cost == 0xFFFFFFFF) {
        return -1;
    }
    books = &books[((Item001C9B80 *) ((u8 *) items + cost))->kind];
    skills = &skills[books->slot[slot].skill];
    total = 0;
    for (i = 0; i < 18; i++) {
        total += books->slot[i].level;
    }
    level = books->slot[slot].level;
    if (level >= 5) {
        return -1;
    }
    cost = skills->cost[level];
    if (save->points < cost) {
        return -1;
    }
    if (total < books->slot[slot].need) {
        return -1;
    }
    save->points -= cost;
    books->slot[slot].level++;
    return 1;
}
