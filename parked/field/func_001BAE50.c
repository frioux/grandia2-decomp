/* Score 1967: 1 instructions shorter than the disc. */
/* Score about 2200, 4 bytes short: control flow and calls match; the prologue's order and registers differ. */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
typedef struct  {
    f32 x;
    f32 y;
    u16 name;
} SpellPlace;
typedef struct  {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;
typedef struct  {
    s8 spell;
    s8 rank;
    s16 need;
} Step;
typedef struct  {
    Step step[18];
} SpellTree;
typedef struct  {
    u8 unk0;
    s8 icon;
    u8 unk2[0x12];
    s16 points;
    u8 unk16[0x22];
    s16 cost[5];
    u8 unk42[0x2A];
} Spell;
typedef struct  {
    u8 unk0[0x44];
    s32 tree;
    u8 unk48[8];
} Item;
typedef struct  {
    NJS_TEXANIM anim[2];
} Bars;
extern Item *mapModelTable;
extern SpellTree *D_0023A374;
extern Spell *D_0023A37C;
extern NJS_TEXANIM D_00237A60[];
extern Bars D_00240E58;
extern NJS_TEXANIM D_00241FA8[];
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXANIM D_002414A8[];
extern NJS_TEXLIST D_002397C0;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern u16 gMenuPage;
extern f32 func_001CA070();
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void func_001BE838(NJS_SPRITE *sprite, Number *number);

void func_001BAE50(SpellPlace *place, s32 id, s32 level, s32 member) {
    NJS_SPRITE sprite;
    Number number;
    Item *items;
    Item *item = &items[id];
    SpellTree *tree;
    Spell *spell;
    Bars bars;
    s32 total;
    s32 i;

    items = mapModelTable;
    number.padding = 1;
    number.wide = 1;
    tree = D_0023A374;
    number.color = 0;
    number.suffix = 0;
    spell = D_0023A37C;
    number.pri = -16.0f;
    if (item->tree != (-1)) {
        tree = &D_0023A374[(((u8 *) items) + item->tree)[0x1A]];
        total = 0;
        for (i = 0; i < 18; i++) {
            total += tree->step[i].rank;
        }
        D_00237A60[1].texid = place->name;
        sprite.tlist = &gMenuTextTexList;
        do {
        }
        while (0);
        spell = &D_0023A37C[tree->step[level].spell];
        sprite.p.y = place->y;
        sprite.sy = 1.0f;
        sprite.p.x = place->x + 24.0f;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.p.z = 0.0f;
        sprite.tanim = D_00237A60;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
        sprite.tlist = &gMenuTexList;
        if (total < tree->step[level].need) {
            bars = D_00240E58;
            sprite.p.x = place->x + 240.0f;
            sprite.tlist = &D_002397C0;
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
            sprite.tanim = D_002414A8;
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
            sprite.tanim = D_002410E0;
            sprite.p.x = place->x + 240.0f;
            sprite.p.y = place->y;
            if ((gMenuPage & 0xF000) != 0x4000) {
                func_001BE7E0(floorf((spell->points * func_001CA070(member, 0, spell)) + 0.001f), &sprite, -16.0f, 1, 2);
            } else {
                func_001BE7E0(spell->points, &sprite, -16.0f, 1, 2);
            }
            if (tree->step[level].rank != 5) {
                sprite.p.x = place->x + 216.0f;
                sprite.p.y = place->y + 24.0f;
                number.value = spell->cost[tree->step[level].rank];
                number.digits = 4;
                number.color = 2;
                func_001BE838(&sprite, &number);
            }
        }
    }
}
