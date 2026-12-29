/* Skill books and the levels of skills and magic, and what worn items take off
 * their cost. */
#include "common.h"
#include "field_item.h"
#include "field_member.h"
#include "field_save.h"
#include "field_skill.h"

extern ItemRecord *gItemTable;
extern SkillRecord *gSkillTable;
extern SetSkillEffect *gSetSkillTable;
extern f32 gWornCostRate;
extern s32 ScriptVarCompare(s32 a, s32 b, s32 value, s32 op);

/* the ranks in all of the skills an item's book holds; -1 for an item without one */
s32 SkillBookLevelTotal(s32 member) {
    SkillBook *rows = gSkillBookTable;
    u32 item;
    s32 total;
    s32 i;

    {
        ItemRecord *entry;
        u8 *data;
        ItemEquipData *it;

        entry = &gItemTable[member];
        data = (u8 *) gItemTable;
        item = entry->equip;
        if (item == ITEM_NONE) {
            return -1;
        }
        total = 0;
        it = (ItemEquipData *) (data - (-item));
        rows += it->effect;
    }
    for (i = 0; i < 18; i++) {
        SkillBookSlot *slot = &rows->skill[i];

        total += slot->rank;
    }
    return total;
}


/* raise the level of a skill in a skill book, paid for with magic points */
s32 SkillBookLevelUp(s16 id, s16 slot) {
    ItemRecord *items = gItemTable;
    SaveStatus *save = gSaveData;
    SkillBook *books = gSkillBookTable;
    SkillRecord *skills = gSkillTable;
    ItemRecord *item;
    s32 total;
    s32 i;
    s32 level;
    s32 cost;

    item = &items[id];
    cost = item->equip;
    if (cost == 0xFFFFFFFF) {
        return -1;
    }
    books = &books[((ItemEquipData *) ((u8 *) items + cost))->effect];
    skills = &skills[books->skill[slot].skill];
    total = 0;
    for (i = 0; i < 18; i++) {
        total += books->skill[i].rank;
    }
    level = books->skill[slot].rank;
    if (level >= 5) {
        return -1;
    }
    cost = skills->price[level];
    if (save->magicPoints < cost) {
        return -1;
    }
    if (total < books->skill[slot].limit) {
        return -1;
    }
    save->magicPoints -= cost;
    books->skill[slot].rank++;
    return 1;
}

/* the same for an item's book of set skills */
s32 SetSkillBookLevelTotal(s32 member) {
    BookSkillSet *rows = gSetSkillBookTable;
    u32 item;
    s32 total;
    s32 i;

    {
        ItemRecord *entry;
        u8 *data;
        ItemEquipData *it;

        entry = &gItemTable[member];
        data = (u8 *) gItemTable;
        item = entry->equip;
        if (item == ITEM_NONE) {
            return -1;
        }
        total = 0;
        it = (ItemEquipData *) (data - (-item));
        rows += it->effect;
    }
    for (i = 0; i < 6; i++) {
        total += rows->skill[i].rank;
    }
    return total;
}

/* raises a set skill of an item's book, paid for with the points of its kind */
s32 SkillBookLearnMagic(s16 id, s16 slot) {
    ItemRecord *items = gItemTable;
    SaveStatus *pack = gSaveData;
    BookSkillSet *sets;
    SetSkillEffect *skills;
    ItemRecord *item;
    s32 cost;
    s32 total;
    s32 i;

    item = &items[id];
    cost = item->equip;
    sets = gSetSkillBookTable;
    skills = gSetSkillTable;
    if (cost == 0xFFFFFFFF) {
        return -1;
    }
    sets = &sets[((ItemEquipData *) ((u8 *) items + cost))->effect];
    skills = &skills[sets->skill[slot].skill];
    total = 0;
    for (i = 0; i < 6; i++) {
        total += sets->skill[i].rank;
    }
    if (sets->skill[slot].rank >= 5) {
        return -1;
    }
    if (skills->pointKind == 1 && pack->skillPoints < skills->cost[sets->skill[slot].rank]) {
        return -1;
    }
    if (skills->pointKind == 2 && pack->magicPoints < skills->cost[sets->skill[slot].rank]) {
        return -1;
    }
    if (total < sets->skill[slot].limit) {
        return -1;
    }
    if (skills->pointKind == 1) {
        pack->skillPoints -= skills->cost[sets->skill[slot].rank];
    }
    if (skills->pointKind == 2) {
        pack->magicPoints -= skills->cost[sets->skill[slot].rank];
    }
    sets->skill[slot].rank++;
    return 1;
}

/* raise the level of a member's skill */
s32 MemberSkillLevelUp(s16 member, s16 slot) {
    MemberSkillSet *sets = gMemberSkillTable;
    SkillRecord *skills = gSkillTable;
    SaveStatus *pack = gSaveData;
    s32 level;

    sets = &sets[member + 1];
    skills = &skills[sets->skill[slot].skill];
    level = sets->skill[slot].rank;
    if (level >= 5) {
        return -1;
    }
    if (pack->skillPoints < skills->price[level]) {
        return -1;
    }
    if (ScriptVarCompare(1, 8, sets->skill[slot].unlock, 4) != 0) {
        return -1;
    }
    pack->skillPoints -= skills->price[sets->skill[slot].rank];
    sets->skill[slot].rank++;
    if (member == 3) {
        sets = gMemberSkillTable;
        sets += 7;
        sets->skill[slot].rank++;
    }
    return 1;
}

/* what is left of the cost of magic (`magic` 0) or of a special skill once a
 * member's worn things have taken theirs off */
f32 WornItemCostRate(s32 index, s32 magic) {
    SaveMember *member = gMembers;
    ItemRecord *item = gItemTable;
    ItemEquipData *book;
    s32 worn;
    s32 i;

    gWornCostRate = 1.0f;
    member += index;
    for (i = 0; i < 6; i++) {
        switch (i) {
            case 0:
                worn = member->equip[0];
                break;
            case 1:
                worn = member->equip[1];
                break;
            case 2:
                worn = member->equip[2];
                break;
            case 3:
                worn = member->equip[3];
                break;
            case 4:
                worn = member->equip[4];
                break;
            case 5:
                worn = member->equip[5];
                break;
        }
        if (worn != -1) {
            item = gItemTable;
            item += worn;
            book = (ItemEquipData *) ((u8 *) gItemTable + item->equip);
            if (magic == 0) {
                switch (book->effect) {
                    case 0x6A:
                        gWornCostRate -= 0.05f;
                        break;
                    case 0x6B:
                        gWornCostRate -= 0.1f;
                        break;
                    case 0x6C:
                        gWornCostRate -= 0.15f;
                        break;
                    case 0x6D:
                        gWornCostRate -= 0.2f;
                        break;
                    case 0x6E:
                        gWornCostRate -= 0.25f;
                        break;
                }
            } else {
                switch (book->effect) {
                    case 0x65:
                        gWornCostRate -= 0.05f;
                        break;
                    case 0x66:
                        gWornCostRate -= 0.1f;
                        break;
                    case 0x67:
                        gWornCostRate -= 0.15f;
                        break;
                    case 0x68:
                        gWornCostRate -= 0.2f;
                        break;
                    case 0x69:
                        gWornCostRate -= 0.25f;
                        break;
                }
            }
        }
    }
    return gWornCostRate;
}
