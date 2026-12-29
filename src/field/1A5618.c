#include "common.h"

typedef struct {
    s8 who;
    s8 count;
    s8 limit;
    s8 unk3;
} Skill;

typedef struct {
    Skill skill[6];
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
    u8 pad0[0x40];
    u8 name[0x68 - 0x40];
} Entry;

typedef struct {
    void *texture;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
    u8 *text;
} TextRender;

extern Item *gItemTable;
extern Entry *gSetSkillTable;
extern Set *gSetSkillBookTable;
extern s32 gMenuNoHelpText;
extern s32 gMenuLockedSkillHelpText;
extern s32 gMenuHeadingTexList;

void TextRenderSjisString(TextRender *render, s32 length);
void TextDrawSjisProportional(s32 file, void *slot, s32 offset, s32 size);

/* Draws the name of the skill in slot `index` of skill `id`'s set (or entry
 * `index` when `id` is -1), or a placeholder while the set's points are short. */
void MenuDrawSetSkillName(s32 id, s32 index) {
    Item *item = gItemTable;
    Set *set = gSetSkillBookTable;
    Entry *entry = gSetSkillTable;
    u8 *base = (u8 *) item;
    s32 total;
    s32 i;

    if (id != -1) {
        item += id;
        if (item->link == 0xFFFFFFFF) {
            return;
        }
        set += ((Link *) (base + item->link))->set;
        total = 0;
        for (i = 0; i < 6; i++) {
            total += set->skill[i].count;
        }
        entry += set->skill[index].who;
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
            r.text = entry->name;
            TextRenderSjisString(&r, 0x28);
        }
    } else {
        TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
    }
}
