/* Shop: drawing its pages. */
#include "common.h"
#include "field_draw.h"
#include "field_shop.h"
#include "field_menu.h"
#include "field_item.h"
#include "field_member.h"
#include "field_save.h"
#include "slots.h"

#define sysMemcpy (((void *(**)(void *, void *, s32))memcpySlot)[0])


extern s32 *gMenuItemLists; /* five lists of 0x100 item numbers */
extern s32 gShopScreen;
/* the drawing code reads the low byte, which says which page of buying or selling */
#define SHOP_SCREEN_LOW (*(u8 *) &gShopScreen)
extern u8 *gShopData;
extern void MenuDrawItemName(s32 handle, s32 n);
extern MovingWindow *gMovingWindows;
extern s32 gShopSelling;
extern NJS_TEXLIST gMenuTexList;
/* matching quirk: gcse's tables hash symbols by name, so the label changes the registers */
extern NJS_TEXLIST gMenuTextTexList __asm__("gMenuTextTexList");
extern NJS_TEXANIM gShopTextAnim[];
extern NJS_TEXANIM gMenuNumberAnim[];
extern void FadeGet(f32 *a, f32 *b);
extern void MenuMovingWindowDraw(MovingWindow *window, s32 style);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern NJS_TEXANIM gMenuArrowAnim;
extern ItemRecord *gItemTable;
extern void MenuDrawItemLine(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
extern NJS_TEXANIM gMenuItemIconAnim;
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, MenuNumber *number);
extern void ShopDrawMemberCards(void);
extern s32 gShopListTop;
extern s32 gMenuFrame;
extern f32 fabsf(f32 x);
extern void MenuDrawHighlightBar(s32 w, s32 h, f32 x, f32 y);
extern s32 gShopBuyMenuLine;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawRainbowCursor(s32 width, s32 height, f32 x, f32 y);
extern s32 ItemCanMemberUse(s32 member, s32 item);
extern s32 MemberEquip(SaveMember *chara, s32 slot, s32 item, s32 arg3);
extern void MemberRecalcStats(SaveMember *chara, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void ShopDrawItemNames(s32 first, s32 group) {
    s32 i;
    s32 end;
    s32 n;

    if (group != 5) {
        end = gMenuItemListCounts[group];
        if (end >= first + 6) {
            end = first + 6;
        }
        n = 0;
        for (i = first; i < end; i++) {
            MenuDrawItemName(gMenuItemLists[group * 0x100 + i], 3 + n++);
        }
    }
}

void ShopDrawTotals(void) {
    NJS_SPRITE sprite;
    f32 a;
    f32 b;
    SaveStatus *save;
    s32 selling;
    MovingWindow *window;
    s32 i;

    save = gSaveData;
    sprite.tlist = &gMenuTexList;
    selling = gShopSelling;
    sprite.tanim = gShopTextAnim;
    window = gMovingWindows;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    FadeGet(&a, &b);
    for (i = 4; i >= 0; i--, window++) {
        MenuMovingWindowDraw(window, 0);
    }
    MenuMovingWindowDrawDivider(window, 0);
    window = gMovingWindows;
    if ((window->frames == 0) && (b == 0.0f)) {
        sprite.p.x = 32.0f;
        sprite.p.y = 40.0f;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        sprite.tlist = &gMenuTextTexList;
        sprite.p.x = 70.0f;
        sprite.p.y = 44.0f;
        sprite.tanim = gShopTextAnim;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
        gShopTextAnim[2].texid = 13;
        sprite.p.x = window[1].window.x + 120.0f;
        if (SHOP_SCREEN_LOW != 0x30) {
            sprite.p.y = window[1].window.y - 48.0f;
        } else {
            sprite.p.y = window[2].window.y - 48.0f;
        }

        DrawSprite2D(&sprite, 2, -16.0f, 0x22);
        sprite.p.x += 108.0f;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuNumberAnim;
        MenuDrawNumber(save->gold, &sprite, -16.0f, 1, 7);
        DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    }
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    if ((SHOP_SCREEN_LOW == 0) || (selling != 0)) {
            sprite.p.x = window[2].window.x + 48.0f;
            sprite.p.y = window[2].window.y;
    } else {
        sprite.p.x = window[2].window.x + 96.0f;
        sprite.p.y = window[2].window.y + 24.0f;
    }
    if (selling == 0) {
        DrawSprite2D(&sprite, 8, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    }
}

void ShopDrawMenuChoices(s32 line) {
    NJS_SPRITE sprite;
    MovingWindow *panel = gMovingWindows;
    s32 i;

    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    gShopTextAnim[6].texid = 15;
    for (i = 0; i < 6; i++) {
        sprite.p.x = panel->window.x + 24.0f;
        sprite.p.y = panel->window.y + i * 24;
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
        gShopTextAnim[6].texid++;
    }
    sprite.sx = 0.75f;
    sprite.sy = 0.75f;
    sprite.p.x = panel->window.x;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuArrowAnim;
    sprite.p.y = panel->window.y + line * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}

void ShopDrawConfirm(s32 line) {
    NJS_SPRITE sprite;
    f32 x;
    f32 y;

    x = gMovingWindows[3].window.x;
    y = gMovingWindows[3].window.y;
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.p.y = y;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x + 24.0f;
    gShopTextAnim[9].texid = 25;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, 9, -16.0f, 0x22);
    gShopTextAnim[9].texid++;
    sprite.p.y = y + 24.0f;
    DrawSprite2D(&sprite, 9, -16.0f, 0x22);
    sprite.sx = 0.75f;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuArrowAnim;
    sprite.sy = 0.75f;
    sprite.p.x = x;
    sprite.p.y = y + line * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}

/* the chosen item of the shop: its name, what it costs or fetches, its text */
void ShopDrawPriceLine(void) {
    NJS_SPRITE sprite;
    s32 busy = gShopCursor.busy;
    s32 category = gShopCursor.category;
    s32 selected = gShopCursor.selected;
    s32 multiple = gShopCursor.multiple;
    s32 sellCategory = gShopCursor.sellCategory;
    s32 sellSelected = gShopCursor.sellSelected;
    s32 stack = gShopCursor.stack;
    SaveStatus *save = gSaveData;
    ItemRecord *item = gItemTable;
    MovingWindow *panel = gMovingWindows;
    u32 price;
    s32 id;
    f32 x;
    f32 y;

    if (busy != 0) {
        return;
    }
    if ((gShopScreen & 0xF00) == 0x100) {
        id = gMenuItemLists[(category << 8) + selected];
    } else {
        id = gMenuItemLists[(sellCategory << 8) + sellSelected];
    }
    item = &item[id];
    if ((gShopScreen & 0xF00) == 0x100) {
        if ((u32)category < 2) {
            price = item->gold;
        } else if (multiple != 0) {
            price = item->gold * 5;
        } else {
            price = item->gold;
        }
    } else {
        if (stack != 0) {
            price = (u32)(item->gold * save->itemCount[id]) >> 1;
        } else {
            price = (u32)item->gold >> 1;
        }
    }
    x = panel[2].window.x;
    y = panel[2].window.y;
    MenuDrawItemLine(id, 9, x + 48.0f, y);
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.x = x + 336.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, 10, -16.0f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuNumberAnim;
    sprite.p.x = x + 384.0f + 12.0f;
    MenuDrawNumber(price, &sprite, -16.0f, 1, 7);
    DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    if (item->use != 0xFFFFFFFF) {
        MenuDrawSkillKindIcon(*((s8 *)gItemTable + item->use + 1), x, y + 24.0f);
    } else {
        MenuDrawSkillKindIcon(0, x, y + 24.0f);
    }
}

/* one line of the shop's list: icon, name, price and how many are held */
void ShopDrawItemRow(NJS_POINT2 pos, u16 category, s16 index, s16 row) {
    NJS_SPRITE sprite;
    MenuNumber number;
    SaveStatus *save = gSaveData;
    ItemRecord *items = gItemTable;
    ShopStock *shop = gShopData;
    s8 *held = FieldHeapAlloc(0x400);
    s8 *count;

    sysMemcpy(held, save->itemCount, 0x400);
    if (category & 0x80) {
        count = &held[index];
        items = &items[index];
    } else {
        s32 id = shop->stock[category & 0xF][index] & 0x7FF;

        items = &items[id];
        count = &held[id];
    }
    sprite.ang = 0;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuItemIconAnim;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.x = pos.x;
    sprite.p.y = pos.y;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, (u8) items->kind, -16.0f, 0x22);
    sprite.p.x = pos.x + 24.0f;
    sprite.tanim = gShopTextAnim;
    gShopTextAnim[7].texid = row;
    sprite.tlist = &gMenuTextTexList;
    sprite.p.y = pos.y;
    DrawSprite2D(&sprite, 7, -16.0f, 0x22);
    sprite.p.x = pos.x + 216.0f + 12.0f;
    if (SHOP_SCREEN_LOW == 0) {
        number.color = 4;
    } else {
        number.color = 0;
    }
    number.padding = 1;
    number.pri = -16.0f;
    number.wide = 0;
    number.suffix = 0;
    if (category & 0x80) {
        number.value = (u32)items->gold >> 1;
    } else {
        number.value = items->gold;
    }
    number.digits = 7;
    MenuDrawNumberEx(&sprite, &number);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuNumberAnim;
    DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    sprite.p.x += 48.0f;
    number.value = *count;
    number.digits = 2;
    number.suffix = 3;
    MenuDrawNumberEx(&sprite, &number);
    FieldHeapFree(held);
}

void ShopDrawTopPage(void) {
    NJS_SPRITE sprite;
    MovingWindow *panel = gMovingWindows;
    s32 i;

    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    ShopDrawTotals();
    ShopDrawMemberCards();
    gShopTextAnim[6].texid = 15;
    for (i = 0; i < 3; i++) {
        sprite.p.x = panel->window.x + 24.0f;
        sprite.p.y = panel->window.y + i * 24;
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
        gShopTextAnim[6].texid++;
    }
    sprite.sx = 0.75f;
    sprite.sy = 0.75f;
    sprite.p.x = panel->window.x;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuArrowAnim;
    sprite.p.y = panel->window.y + gShopCursor.line * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}

/* the six visible lines of a scrolling list, its marker and arrows */
void ShopDrawBuyList(s32 unused, s16 focus) {
    NJS_SPRITE sprite;
    NJS_POINT2 pos;
    s32 i;
    s32 limit;
    s32 row;
    s32 selected;
    s32 category;
    MovingWindow *panel;
    s32 end;

    category = gShopCursor.category;
    selected = gShopCursor.selected;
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
            ShopDrawItemRow(pos, category, i, row + 3);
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
        if (gShopListTop + 6 < gMenuItemListCounts[gShopCursor.category]) {
            sprite.p.y = panel[1].window.y + panel[1].window.height + fabsf(gMenuFrame % 24 - 12.0f);
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
        }
        ShopDrawPriceLine();
    }
}

void ShopDrawBuyPage(s32 arg0) {
    u8 sp[32];
    s32 temp_s0;
    temp_s0 = gShopBuyMenuLine;
    ShopDrawTotals();
    ShopDrawMenuChoices(temp_s0);
    ShopDrawMemberCards();
    if (arg0 != 0) {
        ShopDrawBuyList(sp, 1);
        return;
    }
    ShopDrawBuyList(sp, 0);
}

s32 ShopDrawBuyAmountPage(void) {
    s32 *new_var;
    u8 sp[32];
    s32 temp_s0;
    s32 temp_s1;
    new_var = &gShopCursor;
    temp_s1 = ((u8 *) new_var) + 0x10;
    temp_s0 = *((s32 *) temp_s1);
    temp_s1 = *((s32 *) (((u8 *) new_var) + 0x18));
    ShopDrawTotals();
    ShopDrawMemberCards();
    ShopDrawBuyList(sp, 1);
    ShopDrawMenuChoices(temp_s0);
    if (((!temp_s1) && (!temp_s1)) && (!temp_s1)) {
    }
    ShopDrawConfirm(temp_s1);
    ShopDrawPriceLine();
    NO_TAIL_CALL();
}

void ShopDrawBuyEquipPage(void) {
    NJS_SPRITE sprite;
    SaveMember chara[2];
    MenuNumber number;
    MovingWindow *window = gMovingWindows;
    s32 category = gShopCursor.category;
    s32 selected = gShopCursor.selected;
    s32 multiple = gShopCursor.multiple;
    s32 unk1C = gShopCursor.who;
    s32 i;
    s32 k;
    s32 member;
    s32 change;
    s32 next;
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    ShopDrawTotals();
    ShopDrawPriceLine();
    ShopDrawConfirm(multiple);
    MenuDrawTextCell(gShopTextAnim, 11, window[4].window.x + 24.0f, window[4].window.y + 120.0f);
    MenuDrawTextCell(gShopTextAnim, 13, window[4].window.x + 384.0f, window[4].window.y + 120.0f);
    MenuDrawCell(gMenuNumberAnim, 32, window[4].window.x + 408.0f, window[4].window.y + 120.0f);
    gShopTextAnim[6].texid = 15;
    for (i = 0; i < 4; i++) {
        sprite.p.x = window[4].window.x;
        sprite.p.y = window[4].window.y + (i * 24);
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
        gShopTextAnim[6].texid++;
    }
    for (i = 0; i < gMenuMemberCount; i++) {
        member = gMenuMembers[i];
        if (ItemCanMemberUse(member, gMenuItemLists[(category << 8) + selected]) != 0) {
            SaveMember *source;
            next = i + 1; /* matching quirk: used as next - 1 */
            source = &gMembers[member];
            k = 0;
            (*(s32 (**)(void *, void *, s32))memcpySlot)(&chara[0], source, 0x6C);
            (*(s32 (**)(void *, void *, s32))memcpySlot)(&chara[1], source, 0x6C);
            MemberRecalcStats(&chara[0], 0, 0, 0, 3);
            MemberRecalcStats(&chara[1], 0, 0, 0, 3);
            MemberEquip(&chara[0], -1, 0, 3);
            MemberEquip(&chara[1], -1, *((s16 *) (&gMenuItemLists[(category << 8) + selected])), 0);
            number.padding = 1;
            number.pri = -16.0f;
            number.digits = 3;
            number.wide = 0;
            for (; k < 4; k++) {
                s64 lower = 2; /* matching quirk: 64 bits wide */

                sprite.tlist = &gMenuTexList;
                sprite.tanim = gMenuNumberAnim;
                sprite.p.x = (window[4].window.x + 120.0f) + ((next - 1) * 120);
                sprite.p.y = (window[4].window.y + (k * 24)) + 4.0f;
                switch (k) {
                    case 0:
                        MenuDrawNumber(chara[0].ofe, &sprite, -16.0f, 1, 3);
                        break;
                    case 1:
                        MenuDrawNumber(chara[0].def, &sprite, -16.0f, 1, 3);
                        break;
                    case 2:
                        MenuDrawNumber(chara[0].act, &sprite, -16.0f, 1, 3);
                        break;
                    case 3:
                        MenuDrawNumber(chara[0].mov, &sprite, -16.0f, 1, 3);
                        break;
                }
                sprite.p.x = ((window[4].window.x + 120.0f) + ((next - 1) * 120)) + 36.0f;
                switch (k) {
                    case 0:
                        number.value = chara[1].ofe;
                        change = number.value - chara[0].ofe;
                        break;
                    case 1:
                        number.value = chara[1].def;
                        change = number.value - chara[0].def;
                        break;
                    case 2:
                        number.value = chara[1].act;
                        change = number.value - chara[0].act;
                        break;
                    case 3:
                        number.value = chara[1].mov;
                        change = number.value - chara[0].mov;
                        break;
                }
                if (change != 0) {
                    sprite.tlist = &gMenuTextTexList;
                    sprite.tanim = gShopTextAnim;
                    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
                    sprite.p.x += 24.0f;
                    number.color = 0;
                    number.suffix = 0;
                    if (change > 0) {
                        number.color = 3;
                    } else
                        if (change < 0) {
                        number.color = lower;
                    }
                    MenuDrawNumberEx(&sprite, &number);
                }
            }
        }
    }
    MenuDrawRainbowCursor(104, 104, ((window[2].window.x + 120.0f) + (unk1C * 120)) - 4.0f, (window[2].window.y + 72.0f) - 4.0f);
    ShopDrawMemberCards();
}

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
