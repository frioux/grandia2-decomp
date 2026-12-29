/* Score 1947: 1 instructions shorter than the disc. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    u16 name;
} SpellPlace;

typedef struct {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;

typedef struct {
    s8 spell;
    s8 rank;
    s16 need;
} Step;

typedef struct {
    Step step[18];
} SpellTree;

typedef struct {
    u8 unk0;
    s8 icon;
    u8 unk2[0x12];
    s16 points;
    u8 unk16[0x22];
    s16 cost[5];
    u8 unk42[0x2A];
} Spell;

typedef struct {
    u8 unk0[0x44];
    s32 tree;
    u8 unk48[8];
} Item;

typedef struct {
    NJS_TEXANIM anim[2];
} Bars;

extern Item *gItemTable;
extern SpellTree *gSkillBookTable;
extern Spell *gSkillTable;
extern NJS_TEXANIM gMenuItemNameAnim[];
extern Bars D_00240E58;
extern NJS_TEXANIM D_00241FA8[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern u16 gMenuPage;
extern f32 WornItemCostRate();
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);

void func_001BAE50(SpellPlace *place, s32 id, s32 level, s32 member) {
    NJS_SPRITE sprite;
    Number number;
    Item *items;
    Item *item = &items[id];
    SpellTree *tree = gSkillBookTable;
    Spell *spell = gSkillTable;
    Bars bars;
    s32 total;
    s32 i;
    items = gItemTable;
    number.color = 0;
    number.padding = 1;
    number.wide = 1;
    tree = gSkillBookTable;
    number.suffix = 0;
    spell = gSkillTable;
    number.pri = -16.0f;
    if (item->tree != (-1)) {
        tree = &gSkillBookTable[(((u8 *) items) + item->tree)[0x1A]];
        total = 0;
        for (i = 0; i < 18; i++) {
            total += tree->step[i].rank;
        }
        gMenuItemNameAnim[1].texid = place->name;
        do {
        }
        while (0);
        sprite.tlist = &gMenuTextTexList;
        do {
        }
        while (0);
        spell += tree->step[level].spell;
        sprite.p.y = place->y;
        sprite.tanim = gMenuItemNameAnim;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0.0f;
        sprite.p.x = place->x + 24.0f;
        sprite.ang = 0;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
        sprite.tlist = &gMenuTexList;
        if (total < tree->step[level].need) {
            bars = D_00240E58;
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
            sprite.tanim = D_00241FA8;
            sprite.p.x = place->x;
            sprite.p.y = place->y;
            DrawSprite2D(&sprite, spell->icon, -16.0f, 0x22);
            sprite.tanim = gMenuSmallLabelAnim;
            if (tree->step[level].rank != 0) {
                sprite.p.x = place->x + 24.0f;
                sprite.p.y = place->y + 24.0f;
                DrawSprite2D(&sprite, 0, -16.0f, 0x22);
                sprite.p.x = (place->x + 24.0f) + 48.0f;
                sprite.p.y = place->y + 24.0f;
                if (tree->step[level].rank != 5) {
                    for (i = 0; i < tree->step[level].rank; i++) {
                        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
                        sprite.p.x += 16.0f;
                    }
                } else {
                    DrawSprite2D(&sprite, 2, -16.0f, 0x22);
                }
            }
            sprite.tanim = gMenuDigitAnim;
            sprite.p.x = place->x + 240.0f;
            sprite.p.y = place->y;
            if ((gMenuPage & 0xF000) != 0x4000) {
                MenuDrawNumber(floorf((spell->points * WornItemCostRate(member, 0, spell)) + 0.001f), &sprite, -16.0f, 1, 2);
            } else {
                MenuDrawNumber(spell->points, &sprite, -16.0f, 1, 2);
            }
            if (tree->step[level].rank != 5) {
                sprite.p.x = place->x + 216.0f;
                sprite.p.y = place->y + 24.0f;
                number.value = spell->cost[tree->step[level].rank];
                number.digits = 4;
                number.color = 2;
                MenuDrawNumberEx(&sprite, &number);
            }
        }
    }
}
