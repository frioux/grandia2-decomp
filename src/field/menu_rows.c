/* The rows of the menu's lists: items, skills, slots and equipment. */
#include "common.h"
#include "field_save.h"
#include "field_item.h"
#include "field_menu.h"
#include "field_draw.h"
#include "field_skill.h"
#include "slots.h"
#include "field_member.h"

typedef struct {
    NJS_TEXANIM anim[2];
} Bars;

extern ItemRecord *gItemTable;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gMenuItemNameAnim[];
extern NJS_TEXANIM gMenuItemIconAnim;
extern u16 gMenuPage;
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, MenuNumber *number);
extern SkillRecord *gSkillTable;
extern NJS_TEXANIM gMenuNumberAnim[] __asm__("gMenuNumberAnim"); /* matching quirk: the label */
extern NJS_TEXANIM gMenuSkillIconAnim[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
extern f32 WornItemCostRate(s32 member, s32 arg);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern SetSkillEffect *gSetSkillTable;
extern NJS_TEXANIM gMenuSetSkillIconAnim[];
extern NJS_TEXANIM gMenuSetSkillBarAnim;
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXLIST gMsgTexList;
extern Bars gMenuBookSkillBarAnims;

/* an item's icon and name */
void MenuDrawItemLine(s32 item, s32 count, f32 x, f32 y) {
    NJS_SPRITE sprite;
    ItemRecord *items = gItemTable;
    s32 index = item;

    if (index != 0) {
        sprite.tlist = &gMenuTexList;
        sprite.tanim = &gMenuItemIconAnim;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        items = &items[item];
        sprite.p.z = 0.0f;
        sprite.p.x = x;
        sprite.p.y = y;
        DrawSprite2D(&sprite, (u8) items->kind, -16.0f, 0x22);
        sprite.p.x = x + 32.0f;
        gMenuItemNameAnim[1].texid = count;
        sprite.tlist = &gMenuTextTexList;
        sprite.p.y = y;
        sprite.tanim = gMenuItemNameAnim;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    }
}

/* one line of the item list: icon, how many are held, the count of a stack */
void MenuDrawItemRow(s32 item, s32 value, f32 x, f32 y) {
    NJS_SPRITE sprite;
    MenuNumber number;
    SaveStatus *save = gSaveData;
    ItemRecord *items = gItemTable;
    s8 *count;
    ItemRecord *entry;

    if (item != 0) {
        count = save->itemCount;
        number.value = count[item];
        number.digits = 2;
        number.pri = -16.0f;
        number.padding = 1;
        number.wide = 0;
        number.suffix = 3;
        entry = &items[item];
        if (gMenuPage == 0) {
            if (items[item].use != 0xFFFFFFFF) {
                if (items[item].type == 1) {
                    number.color = 0;
                } else if (3 == items[item].type || items[item].type == 0xD) {
                    number.color = 0;
                } else {
                    number.color = 4;
                }
            } else {
                number.color = 4;
            }
        } else {
            number.color = 0;
        }
        sprite.tlist = &gMenuTexList;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0.0f;
        MenuDrawCell(&gMenuItemIconAnim, (u8) entry->kind, x, y);
        if (save->itemCount[item] >= 2) {
            sprite.p.y = y;
            sprite.p.x = x + 216.0f + 12.0f;
            MenuDrawNumberEx(&sprite, &number);
        }
        gMenuItemNameAnim[1].texid = value;
        MenuDrawTextCell(gMenuItemNameAnim, 1, x + 24.0f, y);
    }
}

/* the same, without the test for no item */
void MenuDrawItemIconName(s32 item, s32 count, f32 x, f32 y) {
    NJS_SPRITE sprite;
    ItemRecord *items = gItemTable;

    sprite.tlist = &gMenuTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.tanim = &gMenuItemIconAnim;
    items = &items[item];
    sprite.p.x = x;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, (u8) items->kind, -16.0f, 0x22);
    sprite.p.x = x + 32.0f;
    sprite.tlist = &gMenuTextTexList;
    gMenuItemNameAnim[1].texid = count;
    sprite.p.y = y;
    sprite.tanim = gMenuItemNameAnim;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
}

/* one of a member's skills: name, icon, level, cost and what the next level costs */
void MenuDrawMemberSkillRow(MenuPlace *pos, s32 member, s32 slot) {
    NJS_SPRITE sprite;
    MenuNumber number;
    MemberSkillSet *row = gMemberSkillTable;
    SkillRecord *info = gSkillTable;
    s32 i;

    row += member + 1;
    number.padding = 1;
    number.wide = 1;
    number.pri = -16.0f;
    number.color = 0;
    number.suffix = 0;
    if (row->skill[slot].skill == 0) {
        return;
    }
    if (ScriptVarCompare(1, 8, row->skill[slot].unlock, 4) != 0) {
        return;
    }
    info += row->skill[slot].skill;
    sprite.ang = 0;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.tlist = &gMenuTextTexList;
    sprite.p.x = pos->x + 24.0f;
    sprite.tanim = gMenuItemNameAnim;
    sprite.p.y = pos->y;
    gMenuItemNameAnim[1].texid = pos->name;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuSkillIconAnim;
    sprite.p.x = pos->x;
    sprite.p.y = pos->y;
    DrawSprite2D(&sprite, info->icon, -16.0f, 0x22);
    sprite.tanim = gMenuSmallLabelAnim;
    if (row->skill[slot].rank != 0) {
        sprite.p.x = pos->x + 24.0f;
        sprite.p.y = pos->y + 24.0f;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        sprite.p.x = (pos->x + 24.0f) + 48.0f;
        sprite.p.y = pos->y + 24.0f;
        if (row->skill[slot].rank != 5) {
            for (i = 0; i < row->skill[slot].rank; i++) {
                DrawSprite2D(&sprite, 1, -16.0f, 0x22);
                sprite.p.x += 16.0f;
            }
        } else {
            DrawSprite2D(&sprite, 2, -16.0f, 0x22);
        }
    }
    sprite.tanim = gMenuNumberAnim;
    sprite.p.x = pos->x + 240.0f;
    sprite.p.y = pos->y;
    if ((gMenuPage & 0xF000) != 0x4000) {
        MenuDrawNumber((s32) floorf((info->cost * WornItemCostRate(member, 1)) + 0.001f), &sprite, -16.0f, 1, 2);
    } else {
        MenuDrawNumber(info->cost, &sprite, -16.0f, 1, 2);
    }
    if (row->skill[slot].rank != 5) {
        sprite.p.x = pos->x + 216.0f;
        sprite.p.y = pos->y + 24.0f;
        number.value = info->price[row->skill[slot].rank];
        number.digits = 4;
        number.color = 1;
        MenuDrawNumberEx(&sprite, &number);
    }
}

/* one line of a member's skills: the frame, and the effect's icon if there is
 * one */
void MenuDrawMemberSlotRow(MenuPlace *row, s32 member, s32 slot) {
    NJS_SPRITE sprite;
    SaveMember *m = gMembers;
    ItemRecord *items = gItemTable;
    BookSkillSet *tables = gSetSkillBookTable;
    SetSkillEffect *effect = gSetSkillTable;
    u8 *data = (u8 *) items;
    m += member;
    items = &items[m->skillItem[slot]];
    if (items->equip != 0xFFFFFFFF) {
        ItemEquipData *skill = (ItemEquipData *) (data + items->equip);
        tables = &tables[skill->effect];
        effect = &effect[tables->skill[m->skillNo[slot]].skill];
    }
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.tlist = &gMenuTextTexList;
    sprite.p.x = row->x + 24.0f;
    sprite.p.y = row->y;
    sprite.p.z = 0.0f;
    sprite.tanim = gMenuItemNameAnim;
    gMenuItemNameAnim[1].texid = row->name;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    if (items->equip != 0xFFFFFFFF) {
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuSetSkillIconAnim;
        sprite.p.x = row->x;
        sprite.p.y = row->y;
        DrawSprite2D(&sprite, effect->icon, -16.0f, 0x22);
    }
}

/* one skill of a set book: name, icon, rank and what the next rank costs */
void MenuDrawSetSkillRow(MenuPlace *place, s32 id, s32 level) {
    NJS_SPRITE sprite;
    MenuNumber number;
    ItemRecord *item = gItemTable;
    BookSkillSet *tree = gSetSkillBookTable;
    SetSkillEffect *skill = gSetSkillTable;
    s32 total;
    s32 i;

    number.pri = -16.0f;
    number.padding = 1;
    number.wide = 1;
    number.suffix = 0;
    item += id;
    if (item->equip != 0xFFFFFFFF) {
        tree += ((u8 *) gItemTable + item->equip)[0x1A];
        total = 0;
        for (i = 0; i < 6; i++) {
            total += tree->skill[i].rank;
        }
        skill += tree->skill[level].skill;
    }
    sprite.ang = 0;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.tlist = &gMenuTextTexList;
    sprite.p.x = place->x + 24.0f;
    sprite.tanim = gMenuItemNameAnim;
    sprite.p.y = place->y;
    gMenuItemNameAnim[1].texid = place->name;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    if (item->equip == 0xFFFFFFFF) {
        return;
    }
    sprite.tlist = &gMenuTexList;
    if (total < tree->skill[level].limit) {
        if (place->mode == 2) {
            NJS_TEXANIM bar = gMenuSetSkillBarAnim;

            sprite.tlist = &gMsgTexList;
            sprite.tanim = &bar;
            sprite.p.x = place->x + 216.0f;
            sprite.p.y = place->y + 24.0f;
            for (i = 0; i < 4; i++) {
                DrawSprite2D(&sprite, 0, -16.0f, 0x22);
                sprite.p.x += 12.0f;
            }
        }
        return;
    }
    sprite.tanim = gMenuSetSkillIconAnim;
    sprite.p.x = place->x;
    sprite.p.y = place->y;
    DrawSprite2D(&sprite, skill->icon, -16.0f, 0x22);
    sprite.tanim = gMenuSmallLabelAnim;
    if (tree->skill[level].rank != 0) {
        sprite.p.x = place->x + 24.0f;
        sprite.p.y = place->y + 24.0f;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        sprite.p.x = place->x + 72.0f;
        sprite.p.y = place->y + 24.0f;
        if (tree->skill[level].rank != 5) {
            for (i = 0; i < tree->skill[level].rank; i++) {
                DrawSprite2D(&sprite, 1, -16.0f, 0x22);
                sprite.p.x += 16.0f;
            }
        } else {
            DrawSprite2D(&sprite, 2, -16.0f, 0x22);
        }
    }
    if ((place->mode != 0) && (place->mark != (-1))) {
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuMemberMarkAnim;
        sprite.p.x = (place->x + 240.0f) - 12.0f;
        sprite.p.y = place->y;
        DrawSprite2D(&sprite, place->mark, -16.0f, 0x22);
    }
    if ((place->mode == 2) && (tree->skill[level].rank != 5)) {
        sprite.p.x = place->x + 216.0f;
        sprite.p.y = place->y + 24.0f;
        number.value = skill->cost[tree->skill[level].rank];
        number.digits = 4;
        if (skill->pointKind == 1) {
            number.color = skill->pointKind;
        } else
            if (skill->pointKind == 2) {
            number.color = skill->pointKind;
        }
        MenuDrawNumberEx(&sprite, &number);
    }
}

/* one skill of a skill book: name, icon, rank, cost and what the next rank costs */
void MenuDrawBookSkillRow(MenuPlace *place, s32 id, s32 level, s32 member) {
    NJS_SPRITE sprite;
    MenuNumber number;
    ItemRecord *item = gItemTable;
    SkillBook *tree = gSkillBookTable;
    SkillRecord *spell = gSkillTable;
    s32 total;
    s32 i;

    number.pri = -16.0f;
    number.padding = 1;
    number.wide = 1;
    number.color = 0;
    number.suffix = 0;
    item += id;
    if (item->equip != 0xFFFFFFFF) {
        tree += ((u8 *) gItemTable + item->equip)[0x1A];
        total = 0;
        for (i = 0; i < 18; i++) {
            total += tree->skill[i].rank;
        }
        spell += tree->skill[level].skill;
        sprite.ang = 0;
        sprite.sy = sprite.sx = 1.0f;
        sprite.p.z = 0.0f;
        sprite.tlist = &gMenuTextTexList;
        sprite.p.x = place->x + 24.0f;
        sprite.tanim = gMenuItemNameAnim;
        sprite.p.y = place->y;
        gMenuItemNameAnim[1].texid = place->name;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
        sprite.tlist = &gMenuTexList;
        if (total < tree->skill[level].limit) {
            Bars bars = gMenuBookSkillBarAnims;

            sprite.p.x = place->x + 240.0f;
            sprite.tlist = &gMsgTexList;
            sprite.tanim = bars.anim;
            sprite.p.y = place->y;
            for (i = 0; i < 2; i++) {
                DrawSprite2D(&sprite, 0, -16.0f, 0x22);
                sprite.p.x += 12.0f;
            }
            sprite.p.x = place->x + 216.0f;
            sprite.p.y = place->y + 24.0f;
            for (i = 0; i < 4; i++) {
                DrawSprite2D(&sprite, 1, -16.0f, 0x22);
                sprite.p.x += 12.0f;
            }
        } else {
            sprite.tanim = gMenuSkillIconAnim;
            sprite.p.x = place->x;
            sprite.p.y = place->y;
            DrawSprite2D(&sprite, spell->icon, -16.0f, 0x22);
            sprite.tanim = gMenuSmallLabelAnim;
            if (tree->skill[level].rank != 0) {
                sprite.p.x = place->x + 24.0f;
                sprite.p.y = place->y + 24.0f;
                DrawSprite2D(&sprite, 0, -16.0f, 0x22);
                sprite.p.x = (place->x + 24.0f) + 48.0f;
                sprite.p.y = place->y + 24.0f;
                if (tree->skill[level].rank != 5) {
                    for (i = 0; i < tree->skill[level].rank; i++) {
                        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
                        sprite.p.x += 16.0f;
                    }
                } else {
                    DrawSprite2D(&sprite, 2, -16.0f, 0x22);
                }
            }
            sprite.tanim = gMenuNumberAnim;
            sprite.p.x = place->x + 240.0f;
            sprite.p.y = place->y;
            if ((gMenuPage & 0xF000) != 0x4000) {
                MenuDrawNumber(floorf((spell->cost * WornItemCostRate(member, 0)) + 0.001f), &sprite, -16.0f, 1, 2);
            } else {
                MenuDrawNumber(spell->cost, &sprite, -16.0f, 1, 2);
            }
            if (tree->skill[level].rank != 5) {
                sprite.p.x = place->x + 216.0f;
                sprite.p.y = place->y + 24.0f;
                number.value = spell->price[tree->skill[level].rank];
                number.digits = 4;
                number.color = 2;
                MenuDrawNumberEx(&sprite, &number);
            }
        }
    }
}

/* the same with less room between, for what is worn */
void MenuDrawEquipRow(s32 item, s32 value, f32 x, f32 y) {
    NJS_SPRITE sprite;
    ItemRecord *items = gItemTable;
    s32 index = item;
    NJS_TEXLIST *list;

    if (index != 0) {
        sprite.tlist = &gMenuTexList;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.tanim = &gMenuItemIconAnim;
        items = &items[item];
        sprite.p.x = x;
        sprite.p.z = 0.0f;
        sprite.p.y = y;
        DrawSprite2D(&sprite, (u8) items->kind, -16.0f, 0x22);
        list = &gMenuTextTexList;
        sprite.p.x += 24.0f;
        gMenuItemNameAnim[1].texid = value;
        sprite.tlist = list;
        sprite.tanim = gMenuItemNameAnim;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    }
}
