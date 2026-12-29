/* Score 2873: 5 instructions shorter than the disc. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    f32 x;
    f32 y;
    u16 name;
    s16 mode;
    s16 mark;
} SkillPlace;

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
    s8 skill;
    s8 rank;
    s8 need;
    s8 unk3;
} Step;

typedef struct {
    Step step[6];
} SkillTree;

typedef struct {
    u8 unk0[0x12];
    s8 color;
    u8 icon;
    u8 unk14[0x20];
    s16 cost[5];
    u8 unk3E[0x2A];
} Skill;

typedef struct {
    u8 unk0[0x44];
    s32 tree;
    u8 unk48[8];
} Item;

extern Item *gItemTable;
extern SkillTree *gSetSkillBookTable;
extern Skill *gSetSkillTable;
extern NJS_TEXANIM gMenuItemNameAnim[];
extern NJS_TEXANIM D_00240E40;
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuSetSkillIconAnim[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);

void MenuDrawSetSkillRow(SkillPlace *place, s32 id, s32 level) {
    NJS_SPRITE sprite;
    Number number;
    Item *items;
    Item *item;
    SkillTree *tree;
    Skill *skill;
    NJS_TEXANIM bar;
    s32 total;
    s32 i;
    number.wide = 1;
    item = &items[id];
    items = gItemTable;
    number.padding = 1;
    number.suffix = 0;
    skill = gSetSkillTable;
    number.pri = -16.0f;
    tree = gSetSkillBookTable;
    if (item->tree != (-1)) {
        tree = &gSetSkillBookTable[(((u8 *) items) + item->tree)[0x1A]];
        do {
        }
        while (0);
        total = 0;
        for (i = 0; i < 6; i++) {
            total += tree->step[i].rank;
        }
        skill = &gSetSkillTable[tree->step[level].skill];
    }
    gMenuItemNameAnim[1].texid = place->name;
    sprite.p.y = place->y;
    sprite.sy = 1.0f;
    sprite.p.x = place->x + 24.0f;
    sprite.tlist = &gMenuTextTexList;
    sprite.p.z = 0.0f;
    sprite.sx = 1.0f;
    sprite.ang = 0;
    sprite.tanim = gMenuItemNameAnim;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    do {
        if (item->tree == (-1)) {
            return;
        }
    }
    while (0);
    sprite.tlist = &gMenuTexList;
    if (total < tree->step[level].need) {
        if (place->mode == 2) {
            sprite.p.x = place->x + 216.0f;
            sprite.p.y = place->y + 24.0f;
            bar = D_00240E40;
            do {
            }
            while (0);
            sprite.tlist = &gMsgTexList;
            sprite.tanim = &bar;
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
    if (tree->step[level].rank != 0) {
        sprite.p.x = place->x + 24.0f;
        sprite.p.y = place->y + 24.0f;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        sprite.p.x = place->x + 72.0f;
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
    if ((place->mode != 0) && (place->mark != (-1))) {
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuMemberMarkAnim;
        sprite.p.x = (place->x + 240.0f) - 12.0f;
        sprite.p.y = place->y;
        DrawSprite2D(&sprite, place->mark, -16.0f, 0x22);
    }
    if ((place->mode == 2) && (tree->step[level].rank != 5)) {
        sprite.p.x = place->x + 216.0f;
        sprite.p.y = place->y + 24.0f;
        number.value = skill->cost[tree->step[level].rank];
        number.digits = 4;
        if (skill->color == 1) {
            number.color = skill->color;
        } else
            if (skill->color == 2) {
            number.color = skill->color;
        }
        MenuDrawNumberEx(&sprite, &number);
    }
}
