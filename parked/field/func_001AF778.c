/* Score 610: the equipment screen. Real code; a few argument loads are in
 * another order. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    MenuWindow window[10];
} Windows;

typedef struct {
    MovingWindow members;
    MovingWindow skills;
    MovingWindow list;
    MovingWindow item;
    MovingWindow items;
} Screen;

typedef struct {
    u8 pad0[0x40];
    s16 element[6];
    u8 pad4C[0x20];
} Member;

typedef struct {
    u8 pad0[0x48];
    u32 text;
    u8 pad4C[4];
} Item;

extern Windows D_00240300;
extern s32 gMenuState[];
extern s32 *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u32 gMenuRedrawFlags;
extern volatile s32 gMenuFrame;
extern Member *gMembers;
extern Item *gItemTable;
extern Screen *gMovingWindows;
extern u16 gMenuPage;
extern s32 gMenuItemListTop;
extern s32 gMenuEntryListCounts[];
extern NJS_TEXANIM D_00237BE8[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern void MenuDrawItemDescription(s32 item, s32 page);
extern void MenuDrawListedItemDescription(s32 bank, s32 index);
extern void MenuDrawEquipment(s32 member, s32 row);
extern void MenuDrawDescriptionText(void);
extern void MenuDrawItemLine(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawItemRow(s32 item, s32 value, f32 x, f32 y);
extern void MenuDrawEquipRow(s32 value, s32 name, f32 x, f32 y);
extern void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

void MenuEquipDrawPage(void) {
    NJS_SPRITE sprite;
    Windows windows = D_00240300;
    s32 who;
    s32 slot;
    s32 entry;
    s32 page;
    s32 id;
    s32 state;
    Member *m = gMembers;
    Screen *screen;
    s32 value;
    s32 i;
    Item *item;
    who = gMenuState[0x30 / 4];
    slot = gMenuState[0x34 / 4];
    entry = gMenuState[0x38 / 4];
    page = gMenuState[0x3C / 4];
    screen = gMovingWindows;
    id = gMenuMembers[who];
    state = gMenuMemberStates[who];
    m += id;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = D_00237BE8;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    switch (gMenuPage) {
        case 0x2000:
            sprite.p.x = windows.window[0].x;
            sprite.p.y = windows.window[0].y - 56.0f;
            DrawSprite2D(&sprite, 0, -16.0f, 0x22);
            sprite.p.y = (windows.window[0].y - 48.0f) - 4.0f;
            sprite.p.x = windows.window[0].x + 48.0f;
            sprite.tlist = &gMenuTextTexList;
            sprite.tanim = D_00237BE8;
            DrawSprite2D(&sprite, 1, -16.0f, 0x22);
            sprite.p.x = windows.window[0].x + 24.0f;
            sprite.p.y = windows.window[0].y;
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
            MenuDrawCell(gMenuMemberMarkAnim, state, screen->members.window.x, screen->members.window.y - 48.0f);
            MenuDrawCell(gMenuMemberLabelAnim, state, screen->members.window.x + 32.0f, screen->members.window.y - 48.0f);
            if (!(gMenuRedrawFlags & 0x30)) {
            if (screen->members.frames < 6) {
                for (i = 0; i < 6; i++) {
                    switch (i) {
                        case 0:
                            value = m->element[0];
                            break;
                        case 1:
                            value = m->element[1];
                            break;
                        case 2:
                            value = m->element[2];
                            break;
                        case 3:
                            value = m->element[3];
                            break;
                        case 4:
                            value = m->element[4];
                            break;
                        case 5:
                            value = m->element[5];
                            break;
                    }
                    if (value != (-1)) {
                        MenuDrawEquipRow(value, i + 14, screen->members.window.x + 24.0f, screen->members.window.y + (i * 24.0f));
                    }
                }
            }
        } else
            if (gMenuRedrawFlags & 0x20) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x20)) | 0x10;
        } else
            if (gMenuRedrawFlags & 0x10) {
            MenuDrawEquipment(id, 14);
            gMenuRedrawFlags &= ~0x10;
        }
            MenuDrawCell(gMenuArrowAnim, 2, (who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f));
            break;
        case 0x2100:
        case 0x2200:
            if (gMenuPage == 0x2100) {
            sprite.tanim = gMenuArrowAnim;
            if (gMenuMemberCount > 1) {
                sprite.p.x = (screen->skills.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen->skills.window.y - 56.0f;
                DrawSprite2D(&sprite, 0, -15.0f, 0x22);
                sprite.p.x = (screen->skills.window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen->skills.window.y - 56.0f;
                DrawSprite2D(&sprite, 1, -15.0f, 0x22);
            }
            sprite.p.x = screen->list.window.x + 48.0f;
            sprite.tlist = &gMenuTextTexList;
            sprite.tanim = D_00237BE8;
            sprite.p.y = screen->list.window.y + 1.0f;
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
            MenuDrawHighlightBar(0x48, 0x18, (screen->list.window.x + (page * 84.0f)) + 48.0f, screen->list.window.y + 1.0f);
            if (!(gMenuRedrawFlags & 0x30)) {
                D_00237BE8[5].texid = 8;
                for (i = 0; i < 6; i++) {
                    sprite.p.x = screen->list.window.x;
                    sprite.p.y = ((screen->list.window.y + 24.0f) + (i * 48)) + 16.0f;
                    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
                    D_00237BE8[5].texid++;
                }
                D_00237BE8[6].texid = 14;
                for (i = 0; i < 6; i++) {
                    switch (i) {
                        case 0:
                            value = m->element[0];
                            break;
                        case 1:
                            value = m->element[1];
                            break;
                        case 2:
                            value = m->element[2];
                            break;
                        case 3:
                            value = m->element[3];
                            break;
                        case 4:
                            value = m->element[4];
                            break;
                        case 5:
                            value = m->element[5];
                            break;
                    }
                    MenuDrawEquipRow(value, D_00237BE8[6].texid, screen->list.window.x, ((screen->list.window.y + 48.0f) + (i * 48)) + 16.0f);
                    D_00237BE8[6].texid++;
                }
            } else
                if (gMenuRedrawFlags & 0x20) {
                gMenuRedrawFlags = (gMenuRedrawFlags & (~0x20)) | 0x10;
            } else
                if (gMenuRedrawFlags & 0x10) {
                MenuDrawEquipment(id, 14);
                gMenuRedrawFlags &= ~0x10;
            }
            MenuDrawHighlightBar(screen->list.window.width, 0x18, screen->list.window.x, ((screen->list.window.y + 48.0f) + (slot * 48.0f)) + 16.0f);
        } else {
            sprite.p.x = screen->items.window.x;
            D_00237BE8[5].texid = slot + 8;
            sprite.tlist = &gMenuTextTexList;
            sprite.tanim = D_00237BE8;
            sprite.p.y = screen->items.window.y;
            DrawSprite2D(&sprite, 5, -16.0f, 0x22);
            sprite.p.x = (screen->items.window.x + 168.0f) + 12.0f;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuDigitAnim;
            sprite.p.y = screen->items.window.y;
            MenuDrawNumber(entry + 1, &sprite, -16.0f, 1, 3);
            DrawSprite2D(&sprite, 12, -16.0f, 0x22);
            sprite.p.x += 12.0f;
            MenuDrawNumber(gMenuEntryListCounts[slot], &sprite, -16.0f, 1, 3);
            for (i = 0; (i < 8) && ((gMenuItemListTop + i) < gMenuEntryListCounts[slot]); i++) {
                MenuDrawItemRow(gMenuEntryLists[(slot << 8) + (gMenuItemListTop + i)], i + 14, screen->items.window.x, (screen->items.window.y + 48.0f) + (i * 28.0f));
            }
            switch (slot) {
                case 0:
                    value = m->element[0];
                    break;
                case 1:
                    value = m->element[1];
                    break;
                case 2:
                    value = m->element[2];
                    break;
                case 3:
                    value = m->element[3];
                    break;
                case 4:
                    value = m->element[4];
                    break;
                case 5:
                    value = m->element[5];
                    break;
            }
            MenuDrawItemLine(value, 7, screen->item.window.x, screen->item.window.y);
            MenuDrawHighlightBar(screen->items.window.width, 0x18, screen->items.window.x, (screen->items.window.y + 48.0f) + ((entry - gMenuItemListTop) * 28));
            sprite.p.x = screen->items.window.x + 240.0f;
            sprite.tanim = gMenuArrowAnim;
            if (gMenuItemListTop > 0) {
                sprite.p.y = (screen->items.window.y - 32.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                DrawSprite2D(&sprite, 2, -15.0f, 0x22);
            }
            if ((gMenuItemListTop + 8) < gMenuEntryListCounts[slot]) {
                sprite.p.y = ((screen->items.window.y + screen->items.window.height) - 12.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                DrawSprite2D(&sprite, 3, -15.0f, 0x22);
            }
        }
            break;
    }
    if (gMenuPage != 0x2000) {
        MenuDrawDescriptionText();
        if (gMenuRedrawFlags & 0x40) {
            gMenuRedrawFlags &= ~0x40;
            if (gMenuPage == 0x2100) {
                switch (slot) {
                    case 0:
                        value = m->element[0];
                        break;
                    case 1:
                        value = m->element[1];
                        break;
                    case 2:
                        value = m->element[2];
                        break;
                    case 3:
                        value = m->element[3];
                        break;
                    case 4:
                        value = m->element[4];
                        break;
                    case 5:
                        value = m->element[5];
                        break;
                }
                MenuDrawItemDescription(value, 0);
            } else
                if (gMenuPage == 0x2200) {
                MenuDrawListedItemDescription(slot, entry);
            }
        } else
            if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x80)) | 0x40;
        }
        if (gMenuPage != 0x2000) {
            item = gItemTable;
            if (gMenuPage == 0x2100) {
                switch (slot) {
                    case 0:
                        value = m->element[0];
                        break;
                    case 1:
                        value = m->element[1];
                        break;
                    case 2:
                        value = m->element[2];
                        break;
                    case 3:
                        value = m->element[3];
                        break;
                    case 4:
                        value = m->element[4];
                        break;
                    case 5:
                        value = m->element[5];
                        break;
                }
                if (value == 0) {
                    return;
                }
                item += value;
            } else
                if (gMenuPage == 0x2200) {
                item += gMenuEntryLists[(slot << 8) + entry];
            }
            if (item->text != 0xFFFFFFFF) {
                MenuDrawSkillKindIcon((((s8 *) gItemTable) + item->text)[1], 40.0f, 408.0f);
            } else {
                MenuDrawSkillKindIcon(0, 40.0f, 408.0f);
            }
        }
    }
}
