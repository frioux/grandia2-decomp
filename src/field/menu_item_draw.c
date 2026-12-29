/*
 * Drawing the menu's item page.
 */
#include "common.h"
#include "field_draw.h"
#include "field_item.h"
#include "field_member.h"
#include "field_menu_state.h"

/* where the five windows of the item screens go */
typedef struct {
    MenuWindow window[5];
} ItemWindows;

typedef struct {
    u8 v[6];
} Six;

extern ItemWindows gMenuItemWindowPlaces;
extern u16 gMenuPage;
extern NJS_POINT2 gMenuItemTabPosInit;
extern Six gMenuItemIconsInit;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern s32 *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern u32 gMenuRedrawFlags;
extern s32 gMenuFrame;
extern NJS_TEXANIM gMenuItemAnims[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuNumberAnim[];
extern NJS_TEXANIM gMenuItemIconAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern MovingWindow *gMovingWindows;
extern ItemRecord *gItemTable;
extern s32 gMenuEntryListCounts[];
extern s32 gMenuListTop;

void MenuDrawWindow(MenuWindow *window, s32 arg);
void MenuDrawWindowDivider(MenuWindow *window, s32 arg);
void MenuDrawHelpWindow(void);
f32 fabsf(f32 x);
void MenuDrawListedItemDescription(s32 bank, s32 index);
void MenuDrawDescriptionText();
void MenuDrawMemberLevel(s32 member, f32 x, f32 y);
void MenuDrawMemberStat(s32 member, s32 n, f32 x, f32 y);
void MenuDrawMemberAilments(SaveMember *m, f32 x, f32 y);
void MenuDrawItemRow(s32 item, s32 value, f32 x, f32 y);
void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
void MenuDrawArrowScaled(s32 n, f32 x, f32 y, f32 scale);
void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits, f32 pri);

/* draws the windows of the item screen that is open */
void MenuItemDrawWindows(void) {
    ItemWindows places = gMenuItemWindowPlaces;

    switch (gMenuPage) {
    case 0:
        MenuDrawWindow(&places.window[0], 0);
        MenuDrawWindowDivider(&places.window[4], 0);
        break;
    case 0x100:
    case 0x110:
    case 0x120:
        MenuDrawWindow(&places.window[2], 0);
        MenuDrawHelpWindow();
        if (gMenuPage != 0x110) {
            MenuDrawWindow(&places.window[1], 0);
        }
        break;
    case 0x130:
        MenuDrawWindow(&places.window[2], 0);
        MenuDrawWindow(&places.window[1], 0);
        MenuDrawHelpWindow();
        break;
    }
}

/* draws the item page: the list of one kind of item, then the panel of who it is used on */
void MenuItemDrawPage(void) {
    NJS_SPRITE sprite;
    ItemWindows wins = gMenuItemWindowPlaces;
    NJS_POINT2 tabs = gMenuItemTabPosInit;
    s32 i;
    s32 j;
    ItemUseData *use;
    s32 bank;
    s32 index;
    s32 who;
    s32 id;
    s32 state;
    SaveMember *m;
    u8 *items;
    ItemRecord *item;
    MovingWindow *win;
    index = gMenuState.item.row;
    who = gMenuState.item.who;
    bank = gMenuState.item.page;
    m = gMembers;
    item = gItemTable;
    items = (u8 *) gItemTable;
    win = gMovingWindows;
    id = gMenuMembers[who];
    m += id;
    state = gMenuMemberStates[who];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuItemAnims;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (index != -1) {
        s32 kind = gMenuEntryLists[(bank << 8) + index];
        if (kind != 0) {
            item = &item[kind];
            if (item->use != ITEM_NONE) {
                use = (ItemUseData *) (items + item->use);
                MenuDrawSkillKindIcon(use->target, 40.0f, 408.0f);
            } else {
                MenuDrawSkillKindIcon(0, 40.0f, 408.0f);
            }
        }
    }
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuItemAnims;
    switch (gMenuPage) {
    case 0:
        MenuDrawScreenIcon(0, 32.0f, 40.0f);
        MenuDrawTextCell(gMenuItemAnims, 1, 70.0f, 44.0f);
        gMenuItemAnims[3].texid = 0;
        MenuDrawTextCell(gMenuItemAnims, 3, wins.window[0].x + 336.0f, wins.window[0].y);
        MenuDrawCell(gMenuNumberAnim, 0x1E, wins.window[0].x + 360.0f, wins.window[0].y);
        MenuDrawCell(gMenuNumberAnim, 0x1F, wins.window[0].x + 456.0f, wins.window[0].y);
        for (i = 0; i < 6; i++) {
            Six icons = gMenuItemIconsInit;
            MenuDrawCell(gMenuItemAnims, i + 5, tabs.x + (i * 48.0f), tabs.y);
            if (bank == i) {
                MenuDrawCell(gMenuItemIconAnim, icons.v[i], wins.window[0].x + 24.0f, wins.window[0].y);
                gMenuItemAnims[3].texid = 1;
                MenuDrawTextCell(gMenuItemAnims, 3, wins.window[0].x + 48.0f, wins.window[0].y);
            }
        }
        gMenuItemAnims[3].texid = 1;
        MenuDrawTextCell(gMenuItemAnims, 3, wins.window[0].x + 48.0f, wins.window[0].y);
        MenuDrawCell(gMenuArrowAnim, 0,
                     ((tabs.x - 24.0f) + ((bank * 24.0f) * 2.0f)) - fabsf((gMenuFrame % 24) - 12.0f), tabs.y);
        MenuDrawCell(gMenuArrowAnim, 1,
                     ((tabs.x + 24.0f) + ((bank * 24.0f) * 2.0f)) + fabsf((gMenuFrame % 24) - 12.0f), tabs.y);
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuNumberAnim;
        sprite.p.x = wins.window[0].x + 216.0f;
        sprite.p.y = wins.window[0].y;
        if (gMenuEntryListCounts[bank] != 0) {
            MenuDrawNumber(index + 1, &sprite, 1, 3, -16.0f);
        } else {
            MenuDrawNumber(0, &sprite, 1, 3, -16.0f);
        }
        DrawSprite2D(&sprite, 0xC, -16.0f, 0x22);
        sprite.p.x += 12.0f;
        MenuDrawNumber(gMenuEntryListCounts[bank], &sprite, 1, 3, -16.0f);
        if (gMenuEntryListCounts[bank] != 0) {
            gMenuItemAnims[4].texid = 3;
            for (i = 0; i < 8; i++) {
                for (j = 0; (j < 2) && ((gMenuListTop + j + i * 2) < gMenuEntryListCounts[bank]); j++) {
                    MenuDrawItemRow(gMenuEntryLists[(bank << 8) + (s32) (gMenuListTop + j + (i << 1))],
                                    gMenuItemAnims[4].texid, wins.window[0].x + (j * 288.0f),
                                    (wins.window[0].y + 48.0f) + (i * 26.0f));
                    gMenuItemAnims[4].texid++;
                }
            }
            if (gMenuListTop > 0) {
                MenuDrawCell(gMenuArrowAnim, 2, (wins.window[0].x + 8.0f) + 504.0f,
                             (wins.window[0].y - 32.0f) - fabsf((gMenuFrame % 24) - 12.0f));
            }
            if ((gMenuListTop + 0x10) < gMenuEntryListCounts[bank]) {
                MenuDrawCell(gMenuArrowAnim, 3, (wins.window[0].x + 8.0f) + 504.0f,
                             (wins.window[0].y + (wins.window[0].height - 12.0f)) +
                                 fabsf((gMenuFrame % 24) - 12.0f));
            }
            MenuDrawHighlightBar(0x108, 0x18, wins.window[0].x + ((index % 2) * 288.0f),
                                 (wins.window[0].y + 48.0f) + (((index - gMenuListTop) / 2) * 26.0f));
            MenuDrawDescriptionText();
            if (gMenuRedrawFlags & 0x40) {
                gMenuRedrawFlags &= ~0x40;
                MenuDrawListedItemDescription(bank, index);
            } else if (gMenuRedrawFlags & 0x80) {
                gMenuRedrawFlags = (gMenuRedrawFlags & (~0x80)) | 0x40;
            }
        }
        break;
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        MenuDrawScreenIcon(0, wins.window[2].x, wins.window[2].y - 56.0f);
        MenuDrawTextCell(gMenuItemAnims, 1, wins.window[2].x + 48.0f, (wins.window[2].y - 48.0f) - 4.0f);
        MenuDrawItemRow(gMenuEntryLists[(bank << 8) + index], 2, wins.window[2].x, wins.window[2].y);
        if (gMenuPage == 0x130) {
            if ((use->useEffect == 0x3D) || (use->useEffect == 0x4A)) {
                MenuDrawArrowScaled(4, 272.0f, 288.0f, 0.75f);
            }
            if (use->useEffect == 0x3E) {
                MenuDrawArrowScaled(4, 272.0f, 312.0f, 0.75f);
            }
            gMenuItemAnims[3].texid = 1;
            MenuDrawTextCell(gMenuItemAnims, 3, wins.window[1].x + 24.0f, wins.window[1].y);
        } else {
            MenuDrawCell(gMenuMemberMarkAnim, state, win->window.x, win->window.y - 48.0f);
            MenuDrawCell(gMenuMemberLabelAnim, state, win->window.x + 32.0f, win->window.y - 48.0f);
            MenuDrawCell(gMenuArrowAnim, 2, (who * 148.0f) + 40.0f,
                         120.0f - fabsf((gMenuFrame % 24) - 12.0f));
            if (gMenuPage == 0x110) {
                for (i = 0; i < gMenuMemberCount; i++) {
                    if (i != who) {
                        MenuDrawCell(gMenuArrowAnim, 2, (i * 148.0f) + 40.0f, 120.0f);
                    }
                }
            } else {
                gMenuItemAnims[3].texid = 1;
                MenuDrawTextCell(gMenuItemAnims, 3, wins.window[1].x + 24.0f, wins.window[1].y);
            }
            if ((gMenuPage == 0x100) || (gMenuPage == 0x110)) {
                MenuDrawMemberLevel(id, win->window.x + 24.0f, win->window.y);
                MenuDrawMemberAilments(m, win->window.x + 24.0f, win->window.y + 72.0f);
            } else if (gMenuPage == 0x120) {
                MenuDrawMemberStat(id, 0x14, win->window.x, win->window.y + 8.0f);
                MenuDrawMemberAilments(m, win->window.x + 48.0f, win->window.y + 88.0f);
            }
        }
        break;
    }
}
