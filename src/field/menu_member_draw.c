/*
 * Drawing a member's equipment, skills and set skills.
 */
#include "common.h"
#include "njs_tex.h"
#include "field_member.h"
#include "field_item.h"
#include "field_save.h"
#include "field_text.h"
#include "field_skill.h"

/* a record of the skill table */
typedef struct {
    u8 pad0[2];
    u8 name[0x12];
    s16 level; /* the magic points it takes to learn */
    s8 kind;
    u8 pad17[0x38 - 0x17];
    s16 need[SKILL_SET_COUNT]; /* the points each rank takes */
    u8 help[0x28];             /* the line about it */
} SkillRecord;

/* a record of the set skill table */
typedef struct {
    u8 name[0x12];
    s8 kind;
    u8 pad13[0x34 - 0x13];
    s16 need[SKILL_SET_COUNT];
    u8 help[0x28];
} SetSkillRecord;

extern struct NJS_TEXLIST gMenuTextTexList;
extern ItemRecord *gItemTable;
extern SkillRecord *gSkillTable;
extern u16 gMenuPage;
extern u8 gMsgTextColor;
extern s32 gMenuEmptySkillTexts[];
extern s32 gMenuNoHelpText;
extern s32 gMenuLockedSkillHelpText;
extern struct NJS_TEXLIST gMenuHeadingTexList;
extern SetSkillRecord *gSetSkillTable;

void TextDrawSjisProportional(u8 *text, void *texture, s32 page, s32 width);
void MenuDrawItemName(s16 item, s32 row);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);

void MenuDrawSlotEntry(s32 id, s32 index, s32 line, s32 member);
void MenuDrawSetSkill(s32 item, s32 index, s32 row);

void MenuDrawMemberName(s32 member, s32 line) {
    TextDrawSjisProportional(gMembers[member].name, &gMenuTextTexList, line, 0x100);
}

void MenuDrawSlotEntry(s32 id, s32 index, s32 line, s32 member) {
    SaveStatus *save = gSaveData;
    SaveMember *m = gMembers;
    SkillBook *set = gSkillBookTable;
    SkillRecord *entry = gSkillTable;
    ItemRecord *item = gItemTable;
    u8 *base = (u8 *) gItemTable;
    s32 total;
    s32 i;

    if (member != -1) {
        m += member;
    }
    if (id != -1) {
        item += id;
        if (item->equip == ITEM_NONE) {
            return;
        }
        set += ((ItemEquipData *) ((u8 *) base + item->equip))->effect;
        entry += set->skill[index].skill;
        total = 0;
        for (i = 0; i < 18; i++) {
            total += set->skill[i].rank;
        }
    } else if (index != -1 && index != 0) {
        entry += index;
    }
    if (gMenuPage == 0x1100) {
        if (id != -1 && m->mp >= entry->level) {
            switch (entry->kind) {
            case 1:
            case 8:
                gMsgTextColor = 0xF;
                break;
            default:
                gMsgTextColor = 0xE;
                break;
            }
        } else {
            gMsgTextColor = 0xE;
        }
    } else if (gMenuPage == 0x4210) {
        s32 rank = set->skill[index].rank;

        if (save->magicPoints < entry->need[rank]) {
            gMsgTextColor = 0xE;
        } else if (total < set->skill[index].limit) {
            gMsgTextColor = 0xE;
        } else if (rank >= 5) {
            gMsgTextColor = 0xE;
        } else {
            gMsgTextColor = 0xF;
        }
    }
    if (id != -1 || index != id) {
        if (id != -1 && set->skill[index].rank == 0) {
            if (gMenuPage == 0x1100) {
                gMsgTextColor = 0xE;
            }
            TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line, 0x100);
        } else {
            TextRender r;
    
            r.texture = &gMenuTextTexList;
            r.page = line;
            r.width = 0xD8;
            r.height = 0x18;
            r.x = 0;
            r.y = 0;
            r.stride = 0x100;
            r.text = entry->name;
            TextRenderSjisString(&r, 0x12);
        }
    } else {
        TextDrawSjisProportional(gMenuEmptySkillTexts[1], &gMenuTextTexList, line, 0x100);
    }
    gMsgTextColor = 0xF;
}

void MenuDrawSlotSkillHelp(s32 id, s32 index)
{
  ItemRecord *item = gItemTable;
  SkillBook *set = gSkillBookTable;
  SkillRecord *entry = gSkillTable;
  u8 *base = (u8 *) item;
  ItemEquipData *next;
  s32 total;
  s32 i;
  if (id != (-1))
  {
    item += id;
    if (item->equip != ITEM_NONE)
    {
      next = (ItemEquipData *) ((u8 *) gItemTable + item->equip);
    }
    set += next->effect;
    total = 0;
    for (i = 0; i < 18; i++)
    {
      total += set->skill[i].rank;
    }

    entry += set->skill[index].skill;
  }
  else
    if (index != id)
  {
    entry += index;
  }
  if ((id != (-1)) || (index != id))
  {
    if ((id != (-1)) && (total < set->skill[index].limit))
    {
      TextDrawSjisProportional(gMenuLockedSkillHelpText, &gMenuHeadingTexList, 0, 0x200);
    }
    else
    {
      TextRender r;
      r.texture = &gMenuHeadingTexList;
      r.page = 0;
      r.width = 0x1E0;
      r.height = 0x18;
      r.x = 0;
      r.y = 0;
      r.stride = 0x200;
      r.text = entry->help;
      TextRenderSjisString(&r, 0x28);
    }
  }
  else
  {
    TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
  }
}

void MenuDrawSlotColumn(s32 id, s32 member, s32 line, s32 other) {
    s32 i;

    for (i = 0; i < 6; i++) {
        MenuDrawSlotEntry(id, i + member * 6, line + i, other);
    }
}

/* draws the names of the six things `member` wears */
void MenuDrawEquipment(s32 member, s32 row) {
    SaveMember *m = &gMembers[member];

    MenuDrawItemName(m->equip[0], row++);
    MenuDrawItemName(m->equip[1], row++);
    MenuDrawItemName(m->equip[2], row++);
    MenuDrawItemName(m->equip[3], row++);
    MenuDrawItemName(m->equip[4], row++);
    MenuDrawItemName(m->equip[5], row);
}

/* Draws the name of entry `index`, or a placeholder while variable 8 does not
 * pass the comparison with `value`. */
void MenuDrawSkillName(s32 index, u16 value) {
    SkillRecord *entry = gSkillTable;

    entry += index;
    if (ScriptVarCompare(1, 8, value, 4) != 0) {
        TextDrawSjisProportional(gMenuLockedSkillHelpText, &gMenuHeadingTexList, 0, 0x200);
    } else {
        TextRender r;

        r.texture = &gMenuHeadingTexList;
        r.page = 0;
        r.width = 0x1E0;
        r.height = 0x18;
        r.x = 0;
        r.y = 0;
        r.stride = 0x200;
        r.text = entry->help;
        TextRenderSjisString(&r, 0x28);
    }
}

/* Lists the six skills of `member` from text line `line` on, greying the ones
 * whose next rank costs more than the points held. */
void MenuDrawSkills(s32 member, s32 line) {
    MemberSkillSet *row = gMemberSkillTable;
    SaveStatus *save = gSaveData;
    s32 i;

    row += member + 1;
    for (i = 0; i < 6; i++) {
        SkillRecord *entry = gSkillTable;

        entry += row->skill[i].skill;
        if (gMenuPage == 0x4010) {
            s32 rank = row->skill[i].rank;

            if (save->skillPoints < entry->need[rank]) {
                gMsgTextColor = 0xE;
            } else if (rank < 5) {
                gMsgTextColor = 0xF;
            } else {
                gMsgTextColor = 0xE;
            }
        } else {
            gMsgTextColor = 0xE;
        }
        if (row->skill[i].skill == 0 || ScriptVarCompare(1, 8, row->skill[i].unlock, 4) != 0) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[1], &gMenuTextTexList, line++, 0x100);
        } else if (row->skill[i].rank == 0) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line++, 0x100);
        } else {
            MenuDrawSlotEntry(-1, row->skill[i].skill, line++, member);
        }
    }
    gMsgTextColor = 0xF;
}

/* draws the name of a skill of set `id`'s book, greyed when it cannot be raised */
void MenuDrawSetSkill(s32 id, s32 index, s32 line) {
    SaveStatus *save = gSaveData;
    ItemRecord *item = gItemTable;
    BookSkillSet *set = gSetSkillBookTable;
    SetSkillRecord *entry = gSetSkillTable;
    s32 total;
    s32 i;

    if (id != -1) {
        item += id;
        if (item->equip == ITEM_NONE) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line, 0x100);
        }
        set += ((ItemEquipData *) ((u8 *) gItemTable + item->equip))->effect;
        total = 0;
        for (i = 0; i < 6; i++) {
            total += set->skill[i].rank;
        }
        entry += set->skill[index].skill;
    } else if (index != id) {
        entry += index;
    }
    if (gMenuPage == 0x4110) {
        gMsgTextColor = 0xF;
        if (total < set->skill[index].limit) {
            gMsgTextColor = 0xE;
        }
        if (entry->kind == 1) {
            if (save->skillPoints < entry->need[set->skill[index].rank]) {
                gMsgTextColor = 0xE;
            }
        }
        if (entry->kind == 2) {
            if (save->magicPoints < entry->need[set->skill[index].rank]) {
                gMsgTextColor = 0xE;
            }
        }
        if (set->skill[index].rank >= 5) {
            gMsgTextColor = 0xE;
        }
    }
    if (gMenuPage == 0x5200 && set->skill[index].rank == 0) {
        gMsgTextColor = 0xE;
    }
    if (id != -1 || index != id) {
        if (id != -1 && set->skill[index].rank == 0) {
            TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line, 0x100);
        } else {
            TextRender r;
    
            r.texture = &gMenuTextTexList;
            r.page = line;
            r.width = 0xD8;
            r.height = 0x18;
            r.x = 0;
            r.y = 0;
            r.stride = 0x100;
            r.text = entry->name;
            TextRenderSjisString(&r, 0x12);
        }
    } else {
        TextDrawSjisProportional(gMenuEmptySkillTexts[0], &gMenuTextTexList, line, 0x100);
    }
    gMsgTextColor = 0xF;
}

/* Draws the name of the skill in slot `index` of skill `id`'s set (or entry
 * `index` when `id` is -1), or a placeholder while the set's points are short. */
void MenuDrawSetSkillName(s32 id, s32 index) {
    ItemRecord *item = gItemTable;
    BookSkillSet *set = gSetSkillBookTable;
    SetSkillRecord *entry = gSetSkillTable;
    u8 *base = (u8 *) item;
    s32 total;
    s32 i;

    if (id != -1) {
        item += id;
        if (item->equip == 0xFFFFFFFF) {
            return;
        }
        set += ((ItemEquipData *) (base + item->equip))->effect;
        total = 0;
        for (i = 0; i < 6; i++) {
            total += set->skill[i].rank;
        }
        entry += set->skill[index].skill;
    } else {
        if (index == id) {
            return;
        }
        entry += index;
    }
    if (id != -1 || index != id) {
        if (total < set->skill[index].limit) {
            TextDrawSjisProportional(gMenuLockedSkillHelpText, &gMenuHeadingTexList, 0, 0x200);
        } else {
            TextRender r;

            r.texture = &gMenuHeadingTexList;
            r.page = 0;
            r.width = 0x1E0;
            r.height = 0x18;
            r.x = 0;
            r.y = 0;
            r.stride = 0x200;
            r.text = entry->help;
            TextRenderSjisString(&r, 0x28);
        }
    } else {
        TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
    }
}

/* draws the set skills a member has put into their first `count` slots */
void MenuDrawMemberSets(s32 member, s32 row, s32 count) {
    s32 i;
    s32 n;
    SaveMember *m = &gMembers[member];

    /* the two arms are the same and emit nothing; the disc's registers need
     * them (found by the permuter) */
    if (member) {
        n = count;
    } else {
        n = count;
    }
    for (i = 0; i < n; i++) {
        SaveMember *p = m;
        MenuDrawSetSkill(m->skillItem[i], p->skillNo[i], row++);
    }
}
