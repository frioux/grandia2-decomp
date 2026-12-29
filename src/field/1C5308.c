#include "common.h"
#include "field_draw.h"
#include "field_shop.h"

extern s32 *gMenuItemLists;
extern MovingWindow *gMovingWindows;
extern s32 gShopListTop;
extern s32 gMenuFrame;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gShopTextAnim[];
extern NJS_TEXANIM gMenuArrowAnim;
extern f32 fabsf(f32 x);
extern void MenuDrawHighlightBar(s32 w, s32 h, f32 x, f32 y);
extern void ShopDrawPriceLine(void);
extern void ShopDrawItemRow(NJS_POINT2 pos, u16 category, s16 index, s16 row);

/* the six visible lines of a scrolling list, its marker and arrows */
void ShopDrawSellList(s32 unused, s16 focus) {
    NJS_SPRITE sprite;
    NJS_POINT2 pos;
    s32 i;
    s32 limit;
    s32 row;
    s32 selected;
    s32 category;
    MovingWindow *panel;
    s32 end;

    category = gShopCursor.sellCategory;
    selected = gShopCursor.sellSelected;
    panel = gMovingWindows;
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (category != 5) {
        pos.x = panel[1].window.x;
        limit = gShopListTop + 6;
        pos.y = panel[1].window.y;
        end = gMenuItemListCounts[category];
        if (!(end < gShopListTop + 6)) {
            end = limit;
        }
        for (i = gShopListTop, row = 0; i < end; i++, row++) {
            ShopDrawItemRow(pos, 0x80, gMenuItemLists[(category << 8) + i], row + 3);
            pos.y += 24.0f;
        }
    }
    if (focus != 0) {
        MenuDrawHighlightBar(0x150, 0x18, panel[1].window.x, panel[1].window.y + (selected - gShopListTop) * 24);
        sprite.p.x = panel[1].window.x + 365.0f;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = &gMenuArrowAnim;
        if (gShopListTop > 0) {
            sprite.p.y = panel[1].window.y - 32.0f - fabsf(gMenuFrame % 24 - 12.0f);
            DrawSprite2D(&sprite, 2, -16.0f, 0x22);
        }
        if (gShopListTop + 6 < gMenuItemListCounts[category]) {
            sprite.p.y = panel[1].window.y + panel[1].window.height + fabsf(gMenuFrame % 24 - 12.0f);
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
        }
        ShopDrawPriceLine();
    }
}
