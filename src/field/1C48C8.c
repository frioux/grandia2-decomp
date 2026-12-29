#include "common.h"
#include "field_draw.h"
#include "field_shop.h"

extern MovingWindow *gMovingWindows;
extern NJS_TEXANIM D_00238370[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM D_00241DF0;
extern void func_001C3E78(void);
extern void func_001C39D8(void);

extern s32 (*gMenuItemLists)[0x100];
extern s32 D_00238268;
extern s32 gMenuFrame;
extern f32 fabsf(f32 x);
extern void func_001BBEA8(s32 w, s32 h, f32 x, f32 y);
extern void func_001C43D8(void);
extern void func_001C4630(NJS_POINT2 pos, u16 category, s16 index, s16 row);

void func_001C48C8(void) {
    NJS_SPRITE sprite;
    MovingWindow *panel = gMovingWindows;
    s32 i;

    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = D_00238370;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    func_001C3E78();
    func_001C39D8();
    D_00238370[6].texid = 15;
    for (i = 0; i < 3; i++) {
        sprite.p.x = panel->window.x + 24.0f;
        sprite.p.y = panel->window.y + i * 24;
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
        D_00238370[6].texid++;
    }
    sprite.sx = 0.75f;
    sprite.sy = 0.75f;
    sprite.p.x = panel->window.x;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &D_00241DF0;
    sprite.p.y = panel->window.y + D_00246BC8.line * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}

/* the six visible lines of a scrolling list, its marker and arrows */
void func_001C4A28(s32 unused, s16 focus) {
    NJS_SPRITE sprite;
    NJS_POINT2 pos;
    s32 i;
    s32 limit;
    s32 row;
    s32 selected;
    s32 category;
    MovingWindow *panel;
    s32 end;

    category = D_00246BC8.category;
    selected = D_00246BC8.selected;
    panel = gMovingWindows;
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = D_00238370;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (category != 5) {
        pos.x = panel[1].window.x;
        limit = D_00238268 + 6;
        pos.y = panel[1].window.y;
        end = gMenuItemListCounts[category];
        if (!(end < D_00238268 + 6)) {
            end = limit;
        }
        for (i = D_00238268, row = 0; i < end; i++, row++) {
            func_001C4630(pos, category, i, row + 3);
            pos.y += 24.0f;
        }
    }
    if (focus != 0) {
        func_001BBEA8(0x150, 0x18, panel[1].window.x, panel[1].window.y + (selected - D_00238268) * 24);
        sprite.p.x = panel[1].window.x + 365.0f;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = &D_00241DF0;
        if (D_00238268 > 0) {
            sprite.p.y = panel[1].window.y - 32.0f - fabsf(gMenuFrame % 24 - 12.0f);
            DrawSprite2D(&sprite, 2, -16.0f, 0x22);
        }
        if (D_00238268 + 6 < gMenuItemListCounts[D_00246BC8.category]) {
            sprite.p.y = panel[1].window.y + panel[1].window.height + fabsf(gMenuFrame % 24 - 12.0f);
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
        }
        func_001C43D8();
    }
}
