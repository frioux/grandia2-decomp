/*
 * The menu's item lists: drawing entries and help, and building and sorting
 * the lists.
 */
#include "common.h"
#include "field_text.h"
#include "field_item.h"
#include "slots.h"
#include "field_party.h"
#include "field_member.h"
#include "field_msg.h"
#include "field_save.h"
#include "njs_tex.h"

#define LIST_ITEMS 8
#define LIST_SKILLS 10
#define ITEM_EGG 9
#define ITEM_SET_SKILL 12

typedef struct {
    s32 v[8];
} Ranks;


extern struct NJS_TEXLIST gMenuHeadingTexList;
extern s32 gMenuNoHelpText;
extern ItemRecord *gItemTable;
extern u16 gMenuPage;
extern s32 gShopScreen;
extern struct NJS_TEXLIST gMenuTextTexList;
extern u8 gMsgTextColor; /* text colour */
extern s32 gMenuEntryListCounts[];
extern s32 *gMenuEntryLists;
extern u8 gFieldMenuOpen;
extern s32 gMenuLabelTexts[];
extern s32 gMenuMemberCount; /* entries in the list */
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern Ranks gMenuSortRankTable;
extern s32 gMenuListedItemCount;
extern s32 gMenuListedItemIds[LIST_ITEMS];
extern s32 gMenuListedItemMembers[LIST_ITEMS]; /* who has each of them on; -1: nobody */
extern s32 gOwnedSetSkillCount;
extern s32 gOwnedSetSkillIds[LIST_SKILLS];
extern s32 gMenuSetSkillMarks[LIST_SKILLS][8]; /* by set skill and slot: the member that has it there */

void TextDrawSjisProportional(s32 text, void *texture, s32 page, s32 width);
s32 ScriptVarRead(s32 kind, s32 index);

/* draws an item's help line by its row in the table */
void MenuDrawItemDescription(s32 item, s32 page);
void MenuSortInts(s32 count, s32 *list);

/* draws the help line of a list entry, or the "nothing" line for an empty one */
void MenuDrawEntryName(u8 *entry) {
    TextRender r;

    r.texture = &gMenuHeadingTexList;
    r.page = 0;
    r.width = 0x200;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    r.text = entry + 0xC;
    if (entry[0xC] != 0) {
        TextRenderSjisString(&r, 0x20);
    } else {
        TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
    }
}

/* draws an item's name into text line `page`, greyed where it cannot be used */
void MenuDrawItemName(s32 item, s32 page) {
    TextRender r;
    ItemRecord *e = gItemTable;

    e += item;
    if (gMenuPage == 0) {
        if (e->use != ITEM_NONE && (e->type == 1 || e->type == 3 || e->type == 0xD)) {
            gMsgTextColor = 0xF;
        } else {
            gMsgTextColor = 0xE;
        }
    }
    if (gShopScreen != -1 && (gShopScreen & 0xFF) == 0) {
        gMsgTextColor = 0xE;
    }
    r.texture = &gMenuTextTexList;
    r.page = page;
    r.width = 0xD8;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x100;
    r.text = e->name;
    TextRenderSjisString(&r, 0x12);
    gMsgTextColor = 0xF;
}

/* draws the names of `count` items of list `page` from `start` on */
void MenuDrawItemList(s32 start, s32 count, s32 page, s32 row) {
    s32 max;
    s32 first;
    s32 i;
    s32 end;

    end = start + count;
    first = start;
    max = gMenuEntryListCounts[page];
    max = max < end ? max : end;
    for (i = 0; first < max; first++, i++) {
        MenuDrawItemName(gMenuEntryLists[page * 0x100 + first], row + i);
    }
}

void MenuDrawItemDescription(s32 row, s32 page) {
    TextRender r;
    ItemRecord *entry = gItemTable;

    entry += row;
    if (gFieldMenuOpen != 0 && page == 0) {
        r.texture = &gMenuHeadingTexList;
    } else {
        r.texture = &gMenuTextTexList;
    }
    r.page = page;
    r.width = 0x1E0;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    r.text = entry->help;
    TextRenderSjisString(&r, 0x28);
}

/* the same for entry `index` of list `bank` */
void MenuDrawListedItemDescription(s32 bank, s32 index) {
    MenuDrawItemDescription(gMenuEntryLists[bank * 256 + index], 0);
}

/* draws an item's help line */
void MenuDrawItemHelp(s32 row, s32 page) {
    TextRender r;
    ItemRecord *entry = gItemTable;

    entry += row;
    if (gFieldMenuOpen != 0 && page == 0) {
        r.texture = &gMenuHeadingTexList;
    } else {
        r.texture = &gMenuTextTexList;
    }
    r.page = page;
    r.width = 0x1E0;
    r.height = 0x18;
    r.x = 0;
    r.y = 0;
    r.stride = 0x200;
    r.text = entry->help;
    TextRenderProportionalString(&r, 0x28);
}

/* draws one of the menu's fixed words */
void MenuDrawLabel(s32 label, s32 line) {
    TextDrawSjisProportional(gMenuLabelTexts[label], &gMenuTextTexList, line, 0x100);
}

/* lists the items held, by kind; or those member `flag` - 1 can equip, by slot */
void MenuBuildItemLists(s32 flag) {
    SaveStatus *save = gSaveData;
    ItemRecord *item = gItemTable;
    s8 *held;
    s32 i;
    gMenuEntryListCounts[0] = (gMenuEntryListCounts[1] = (gMenuEntryListCounts[2] = (gMenuEntryListCounts[3] = (gMenuEntryListCounts[4] = (gMenuEntryListCounts[5] = 0)))));
((s32 (*)(void *, s32, s32)) *(s32 *)memsetSlot)(gMenuEntryLists, 0, 0x1800);
    held = save->itemCount;
    for (i = 1; i < 0x320; i++) {
        item++;
        if (held[i] != 0) {
            if (flag == 0) {
                if (i >= 0x65) {
                    if (i >= 0xC9) {
                        if (i >= 0x12D) {
                            if (i >= 0x1F5) {
                                if (i < 0x2BD) {
                                    gMenuEntryLists[(gMenuEntryListCounts[3]++) + 0x300] = i;
                                } else {
                                    gMenuEntryLists[(gMenuEntryListCounts[4]++) + 0x400] = i;
                                }
                            } else {
                                gMenuEntryLists[(gMenuEntryListCounts[2]++) + 0x200] = i;
                            }
                        } else {
                            gMenuEntryLists[(gMenuEntryListCounts[1]++) + 0x100] = i;
                        }
                    } else {
                        gMenuEntryLists[gMenuEntryListCounts[0]++] = i;
                    }
                } else {
                    gMenuEntryLists[(gMenuEntryListCounts[5]++) + 0x500] = i;
                }
            } else {
                u32 equip = item->equip;
                if ((equip != ITEM_NONE) && ((((ItemEquipData *) ((u8 *) gItemTable + equip))->users >> (flag - 1)) & 1)) {
                    switch ((s8) ((u8)item->type - 4)) {
                        case 0:
                            gMenuEntryLists[gMenuEntryListCounts[0]++] = i;
                            break;
                        case 1:
                            gMenuEntryLists[(gMenuEntryListCounts[1]++) + 0x100] = i;
                            break;
                        case 2:
                            gMenuEntryLists[(gMenuEntryListCounts[2]++) + 0x200] = i;
                            break;
                        case 3:
                            gMenuEntryLists[(gMenuEntryListCounts[3]++) + 0x300] = i;
                            break;
                        case 4:
                            gMenuEntryLists[(gMenuEntryListCounts[4]++) + 0x400] = i;
                            break;
                        case 5:
                            gMenuEntryLists[(gMenuEntryListCounts[5]++) + 0x500] = i;
                            break;
                    }
                }
            }
        }
    }
}

/* lists the members the menu shows: the party, or the one a shop is for */
void MenuBuildPartyOrder(void) {
    s32 i;
    s32 seen;
    FieldActor *member;

    gMenuMemberCount = 0;
    if (EvtScnrFlagGet(0x8DF)) {
        gMenuMembers[gMenuMemberCount] = ScriptVarRead(0, 0x11C) + 6;
        gMenuMemberStates[gMenuMemberCount] = 0;
        gMenuMemberCount++;
        return;
    }
    seen = 0;
    for (i = 0; seen < gParty.count; i++) {
        member = PartyMemberGet(i);
        if (member != NULL) {
            seen++;
            if (!EvtScnrFlagGet((u16)(member->chrNo + 0x84F))) {
                gMenuMembers[gMenuMemberCount] = member->chrNo - 1;
                if (member->chrNo == 7) {
                    gMenuMemberStates[gMenuMemberCount] = 3;
                } else {
                    gMenuMemberStates[gMenuMemberCount] = member->chrNo - 1;
                }
                gMenuMemberCount++;
            }
        }
    }
}

/* bubble sorts `values` upwards */
void MenuSortInts(s32 count, s32 *values) {
    s32 last;
    s32 i;
    s32 n;
    s32 *p;

    n = count - 1;
    last = -1;
    if (n >= 0) {
        do {
            i = 1;
            if (n > 0) {
                p = values;
                do {
                    s32 a = p[0];
                    s32 b = p[1];

                    if (b < a) {
                        p[0] = b;
                        last = i - 1;
                        p[1] = a;
                    }
                    i++;
                    p++;
                } while (n >= i);
            }
            n = last;
            last = -1;
        } while (n >= 0);
    }
}

/* Bubble sorts `order` by the rank of each value. */
void MenuSortByRank(s32 count, s32 *order) {
    Ranks rank = gMenuSortRankTable;
    s32 n = count - 1;
    s32 last = -1;
    s32 i;
    s32 *p;
    s32 first;

    while (n >= 0) {
        first = 0;
        for (p = order, i = 1; n >= i; i++, p++) {
            s32 a = p[first];
            s32 b = p[1];

            if (rank.v[b] < rank.v[a]) {
                last = b; /* this and `first` fix the disc's registers */
                p[*&first] = last;
                last = i - 1;
                p[1] = a;
            }
        }
        n = last;
        last = -1;
    }
}

/* Lists the weapons and the set skills the party has, and who uses them. */
void MenuBuildOwnedSetSkills(void) {
    s32 *egg;
    s32 *skill;
    SaveStatus *save;
    ItemRecord *item;
    SaveMember *member;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    gOwnedSetSkillCount = 0;
    gMenuListedItemCount = 0;
    skill = gOwnedSetSkillIds;
    egg = gMenuListedItemIds;
    save = gSaveData;
    item = gItemTable;
    member = gMembers;
    sysMemset(gMenuListedItemIds, 0, sizeof(gMenuListedItemIds));
    sysMemset(gMenuListedItemMembers, -1, sizeof(gMenuListedItemMembers));
    sysMemset(gOwnedSetSkillIds, 0, sizeof(gOwnedSetSkillIds));
    sysMemset(gMenuSetSkillMarks, -1, sizeof(gMenuSetSkillMarks));
    for (i = 0; i < 800; i++, item++) {
        if (save->itemCount[i] != 0) {
            if (item->type == ITEM_EGG && gMenuListedItemCount < LIST_ITEMS) {
                *egg++ = i;
                gMenuListedItemCount++;
            }
            if (item->type == ITEM_SET_SKILL && gOwnedSetSkillCount < LIST_ITEMS && item->equip != ITEM_NONE) {
                *skill++ = i;
                gOwnedSetSkillCount++;
            }
        }
    }
    for (i = 0, n = 0; i < gMenuMemberCount; i++, n++) {
        s32 id;

        member = gMembers;
        member += gMenuMembers[n];
        id = member->equip[5];
        if (id != 0 && gMenuListedItemCount < LIST_ITEMS) {
            *egg++ = id;
            gMenuListedItemCount++;
        }
    }
    member = gMembers;
    for (i = 0; i < 7; i++, member++) {
        for (j = 0; j < MEMBER_SKILL_SLOTS; j++) {
            for (k = 0; k < LIST_SKILLS; k++) {
                if (member->skillItem[j] == gOwnedSetSkillIds[k] && member->skillItem[j] != 0) {
                    gMenuSetSkillMarks[k][member->skillNo[j]] = i;
                }
            }
        }
    }
    MenuSortInts(gMenuListedItemCount, gMenuListedItemIds);
    MenuSortInts(gOwnedSetSkillCount, gOwnedSetSkillIds);
    for (i = 0, n = 0; i < gMenuMemberCount; i++, n++) {
        member = gMembers;
        member += gMenuMembers[n];
        if (member->equip[5] != 0) {
            for (j = 0; j < gMenuListedItemCount; j++) {
                if (gMenuListedItemIds[j] == member->equip[5]) {
                    gMenuListedItemMembers[j] = gMenuMembers[n];
                }
            }
        }
    }
}
