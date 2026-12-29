#include "common.h"
#include "field_text.h"

typedef struct {
    s8 entry;
    s8 rank;
    s16 limit;
} Skill;

typedef struct {
    Skill skill[18];
} Set;

typedef struct {
    u8 pad0[0x1A];
    u8 set;
} Link;

typedef struct {
    u8 pad0[0x44];
    u32 link;
    u8 pad48[8];
} Item;

typedef struct {
    u8 pad0[0x22];
    s16 level;
    u8 pad24[0x48];
} Member;

typedef struct {
    u8 pad0[2];
    u8 name[0x12];
    s16 level;
    s8 kind;
    u8 pad17[0x38 - 0x17];
    s16 need[0x1A];
} Entry;

typedef struct {
    u8 pad0[0xC];
    s32 points;
} Save;

extern Item *gItemTable;
extern Member *gMembers;
extern Entry *gSkillTable;
extern Set *gSkillBookTable;
extern Save *gSaveData;
extern u16 gMenuPage;
extern u8 gMsgTextColor;
extern s32 gMenuEmptySkillTexts[];
extern s32 gMenuTextTexList;

void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);

void MenuDrawSlotEntry(s32 id, s32 index, s32 line, s32 member) {
    Save *save = gSaveData;
    Member *m = gMembers;
    Set *set = gSkillBookTable;
    Entry *entry = gSkillTable;
    Item *item = gItemTable;
    u8 *base = (u8 *) gItemTable;
    s32 total;
    s32 i;

    if (member != -1) {
        m += member;
    }
    if (id != -1) {
        item += id;
        if (item->link == 0xFFFFFFFF) {
            return;
        }
        set += ((Link *) ((u8 *) base + item->link))->set;
        entry += set->skill[index].entry;
        total = 0;
        for (i = 0; i < 18; i++) {
            total += set->skill[i].rank;
        }
    } else if (index != -1 && index != 0) {
        entry += index;
    }
    if (gMenuPage == 0x1100) {
        if (id != -1 && m->level >= entry->level) {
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

        if (save->points < entry->need[rank]) {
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

extern s32 gMenuNoHelpText;
extern s32 gMenuLockedSkillHelpText;
extern s32 gMenuHeadingTexList;

void MenuDrawSlotSkillHelp(s32 id, s32 index)
{
  Item *item = gItemTable;
  Set *set = gSkillBookTable;
  Entry *entry = gSkillTable;
  u8 *base = (u8 *) item;
  Link *next;
  s32 total;
  s32 i;
  if (id != (-1))
  {
    item += id;
    if (item->link != 0xFFFFFFFF)
    {
      next = (Link *) ((u8 *) gItemTable + item->link);
    }
    set += next->set;
    total = 0;
    for (i = 0; i < 18; i++)
    {
      total += set->skill[i].rank;
    }

    entry += set->skill[index].entry;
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
      r.text = (u8 *) entry + 0x44;
      TextRenderSjisString(&r, 0x28);
    }
  }
  else
  {
    TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
  }
}
