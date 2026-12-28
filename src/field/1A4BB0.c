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

extern Item *D_0023A368;
extern Member *D_0023A360;
extern Entry *D_0023A37C;
extern Set *D_0023A374;
extern Save *D_0023A358;
extern u16 D_002397EC;
extern u8 D_00236DF9;
extern s32 D_002388E0[];
extern s32 D_002397D8;

void func_0019FE38(TextRender *render, s32 length);
void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);

void MenuDrawSlotEntry(s32 id, s32 index, s32 line, s32 member) {
    Save *save = D_0023A358;
    Member *m = D_0023A360;
    Set *set = D_0023A374;
    Entry *entry = D_0023A37C;
    Item *item = D_0023A368;
    u8 *base = (u8 *) D_0023A368;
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
    if (D_002397EC == 0x1100) {
        if (id != -1 && m->level >= entry->level) {
            switch (entry->kind) {
            case 1:
            case 8:
                D_00236DF9 = 0xF;
                break;
            default:
                D_00236DF9 = 0xE;
                break;
            }
        } else {
            D_00236DF9 = 0xE;
        }
    } else if (D_002397EC == 0x4210) {
        s32 rank = set->skill[index].rank;

        if (save->points < entry->need[rank]) {
            D_00236DF9 = 0xE;
        } else if (total < set->skill[index].limit) {
            D_00236DF9 = 0xE;
        } else if (rank >= 5) {
            D_00236DF9 = 0xE;
        } else {
            D_00236DF9 = 0xF;
        }
    }
    if (id != -1 || index != id) {
        if (id != -1 && set->skill[index].rank == 0) {
            if (D_002397EC == 0x1100) {
                D_00236DF9 = 0xE;
            }
            TextDrawSjisProportional(D_002388E0[0], &D_002397D8, line, 0x100);
        } else {
            TextRender r;
    
            r.texture = &D_002397D8;
            r.page = line;
            r.width = 0xD8;
            r.height = 0x18;
            r.x = 0;
            r.y = 0;
            r.stride = 0x100;
            r.text = entry->name;
            func_0019FE38(&r, 0x12);
        }
    } else {
        TextDrawSjisProportional(D_002388E0[1], &D_002397D8, line, 0x100);
    }
    D_00236DF9 = 0xF;
}

extern s32 D_002388E4;
extern s32 D_002388EC;
extern s32 D_002397E0;

void func_001A4E50(s32 id, s32 index)
{
  Item *item = D_0023A368;
  Set *set = D_0023A374;
  Entry *entry = D_0023A37C;
  u8 *base = (u8 *) item;
  Link *next;
  s32 total;
  s32 i;
  if (id != (-1))
  {
    item += id;
    if (item->link != 0xFFFFFFFF)
    {
      next = (Link *) ((u8 *) D_0023A368 + item->link);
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
      TextDrawSjisProportional(D_002388EC, &D_002397E0, 0, 0x200);
    }
    else
    {
      TextRender r;
      r.texture = &D_002397E0;
      r.page = 0;
      r.width = 0x1E0;
      r.height = 0x18;
      r.x = 0;
      r.y = 0;
      r.stride = 0x200;
      r.text = (u8 *) entry + 0x44;
      func_0019FE38(&r, 0x28);
    }
  }
  else
  {
    TextDrawSjisProportional(D_002388E4, &D_002397E0, 0, 0x200);
  }
}
