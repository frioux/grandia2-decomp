/* Score 3416, 20 bytes short: control flow and calls match; the prologue's order and the register for the list's address differ. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    f32 x;
    f32 y;
    u16 name; /* texture of the skill's name */
    s16 mode; /* 1: with the mark; 2: with the mark and the next cost */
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
    s8 need; /* ranks taken before this one opens */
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
    s32 tree; /* -1: none */
    u8 unk48[8];
} Item;

extern Item *D_0023A368;
extern SkillTree *D_0023A378;
extern Skill *D_0023A384;
extern NJS_TEXANIM D_00237A60[];
extern NJS_TEXANIM D_00240E40;
extern NJS_TEXANIM D_00241D60[];
extern NJS_TEXANIM D_00242178[];
extern NJS_TEXANIM D_002414A8[];
extern NJS_TEXLIST D_002397C0;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern void func_001BE838(NJS_SPRITE *sprite, Number *number);

/* one skill's row: its name, its ranks and what the next one costs */
void func_001BA9B8(SkillPlace *place, s32 id, s32 level) {
    NJS_SPRITE sprite;
    Number number;
    Item *items;
    Item *item;
    SkillTree *tree;
    Skill *skill;
    NJS_TEXANIM bar;
    s32 total;
    s32 i;

    item = &items[id];
    items = D_0023A368;
    number.padding = 1;
    number.wide = 1;
    number.suffix = 0;
    skill = D_0023A384;
    number.pri = -16.0f;
    tree = D_0023A378;
    if (item->tree != -1) {
        tree = &D_0023A378[((u8 *)items + item->tree)[0x1A]];
        total = 0;
        for (i = 0; i < 6; i++) {
            total += tree->step[i].rank;
        }
        skill = &D_0023A384[tree->step[level].skill];
    }
    D_00237A60[1].texid = place->name;
    sprite.sy = 1.0f;
    sprite.p.x = place->x + 24.0f;
    sprite.p.y = place->y;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.tlist = &D_002397D8;
    sprite.tanim = D_00237A60;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    if (item->tree == -1) {
        return;
    }
    sprite.tlist = &D_002397D0;
    if (total < tree->step[level].need) {
        if (place->mode == 2) {
            sprite.p.y = place->y + 24.0f;
            sprite.p.x = place->x + 216.0f;
            bar = D_00240E40;
            sprite.tlist = &D_002397C0;
            sprite.tanim = &bar;
            for (i = 0; i < 4; i++) {
                DrawSprite2D(&sprite, 0, -16.0f, 0x22);
                sprite.p.x += 12.0f;
            }
        }
        return;
    }
    sprite.p.x = place->x;
    sprite.p.y = place->y;
    sprite.tanim = D_00242178;
    DrawSprite2D(&sprite, skill->icon, -16.0f, 0x22);
    sprite.tanim = D_002414A8;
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
    if (place->mode != 0 && place->mark != -1) {
        sprite.tlist = &D_002397D0;
        sprite.tanim = D_00241D60;
        sprite.p.x = place->x + 240.0f - 12.0f;
        sprite.p.y = place->y;
        DrawSprite2D(&sprite, place->mark, -16.0f, 0x22);
    }
    if (place->mode == 2 && tree->step[level].rank != 5) {
        sprite.p.x = place->x + 216.0f;
        sprite.p.y = place->y + 24.0f;
        number.value = skill->cost[tree->step[level].rank];
        number.digits = 4;
        if (skill->color == 1) {
            number.color = skill->color;
        } else if (skill->color == 2) {
            number.color = skill->color;
        }
        func_001BE838(&sprite, &number);
    }
}
