/* Menu: the equipment page. */
#include "common.h"
#include "field_menu_state.h"
#include "field_item.h"
#include "field_member.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    MenuWindow window[10];
} EquipPageWindows;

typedef struct {
    f32 x;
    f32 y;
    s16 unk8;
    s16 side;
} MemberPlace;

typedef struct {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;

extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern EquipPageWindows gMenuEquipWindowPlaces;
extern MovingWindow *gMovingWindows;
extern s32 *gMenuEntryLists; /* 256 to a kind of equipment */
extern ItemRecord *gItemTable;
extern u16 gMenuPage;
extern NJS_TEXANIM gMenuEquipTextAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern void MenuDrawHelpWindow(void);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawMemberFace(MemberPlace *place, s32 state, s32 member, s32 level);
extern s32 MemberRecalcStats(SaveMember *member, s16 slot, s32 item, s32 arg3, s32 mode);
extern void MemberEquip(SaveMember *member, s8 slot, s32 item, s32 mode);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);
extern void MenuDrawMemberElements(SaveMember *member, f32 x, f32 y);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);
extern s32 gMenuMemberCount;
extern u32 gMenuRedrawFlags;
extern volatile s32 gMenuFrame;
extern s32 gMenuItemListTop;
extern s32 gMenuEntryListCounts[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern void MenuDrawItemDescription(s32 item, s32 page);
extern void MenuDrawListedItemDescription(s32 bank, s32 index);
extern void MenuDrawEquipment(s32 member, s32 row);
extern void MenuDrawDescriptionText(void);
extern void MenuDrawItemLine(f32 x, f32 y, s32 item, s32 count);
extern void MenuDrawItemRow(f32 x, f32 y, s32 item, s32 value);
extern void MenuDrawEquipRow(f32 x, f32 y, s32 value, s32 name);
extern void MenuDrawSkillKindIcon(f32 x, f32 y, s32 n);
extern void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);

/* the windows of the equipment page, with the figures a change would give */
void MenuEquipDrawWindows(void) {
    EquipPageWindows windows = gMenuEquipWindowPlaces;
    MovingWindow *screen;
    NJS_SPRITE sprite;
    MemberPlace place;
    SaveMember buf[2];
    Number number;
    MovingWindow w;
    s32 who;
    s32 slot;
    s32 row;
    SaveMember *m = gMembers;
    s32 state;
    s32 i;
    s32 diff;
    f32 step;

    who = gMenuState.equip.who;
    slot = gMenuState.equip.slot;
    row = gMenuState.equip.row;
    screen = gMovingWindows;
    m += gMenuMembers[who];
    state = gMenuMemberStates[who];
    switch (gMenuPage) {
        case 0x2000:
            MenuDrawHelpWindow();
            MenuDrawWindow(windows.window, 0);
            break;
        case 0x2100:
        case 0x2200:
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuEquipTextAnim;
            sprite.ang = 0;
            sprite.sx = 1.0f;
            sprite.sy = 1.0f;
            sprite.p.z = 0.0f;
            MenuDrawScreenIcon(2, 32.0f, 40.0f);
            MenuDrawTextCell(gMenuEquipTextAnim, 1, 70.0f, 44.0f);
            place.x = screen[1].window.x;
            place.y = screen[1].window.y;
            place.side = 0;
            MenuDrawMemberFace(&place, state, who, m->level);
            memcpy(&buf[0], m, sizeof(SaveMember));
            MemberRecalcStats(&buf[0], 0, 0, 0, 3);
            MemberEquip(&buf[0], -1, 0, 3);
            if (gMenuPage == 0x2200) {
                (*(s32 (**)(void *, void *, s32))memcpySlot)(&buf[1], m, sizeof(SaveMember));
                MemberRecalcStats(&buf[1], 0, 0, 0, 3);
                MemberEquip(&buf[1], slot, (s16)gMenuEntryLists[(slot << 8) + row], 0);
            }
            gMenuEquipTextAnim[2].texid = 1;
            for (i = 0; i < 4; i++) {
                MenuDrawTextCell(gMenuEquipTextAnim, 2, screen[1].window.x + 120.0f, screen[1].window.y + (i * 0x18));
                sprite.p.x = screen[1].window.x + 120.0f;
                sprite.tlist = &gMenuTexList;
                sprite.tanim = gMenuDigitAnim;
                sprite.p.y = screen[1].window.y + (i * 0x18);
                sprite.p.x += 60.0f;
                gMenuEquipTextAnim[2].texid++;
                switch (i) {
                    case 0:
                        MenuDrawNumber(buf[0].ofe, &sprite, -16.0f, 1, 3);
                        break;
                    case 1:
                        MenuDrawNumber(buf[0].def, &sprite, -16.0f, 1, 3);
                        break;
                    case 2:
                        MenuDrawNumber(buf[0].act, &sprite, -16.0f, 1, 3);
                        break;
                    case 3:
                        MenuDrawNumber(buf[0].mov, &sprite, -16.0f, 1, 3);
                        break;
                }
                if (gMenuPage == 0x2200) {
                    switch (i) {
                        case 0:
                            number.value = buf[1].ofe;
                            diff = number.value - buf[0].ofe;
                            break;
                        case 1:
                            number.value = buf[1].def;
                            diff = number.value - buf[0].def;
                            break;
                        case 2:
                            number.value = buf[1].act;
                            diff = number.value - buf[0].act;
                            break;
                        case 3:
                            number.value = buf[1].mov;
                            diff = number.value - buf[0].mov;
                            break;
                    }
                    number.padding = 1;
                    number.wide = 0;
                    number.pri = -16.0f;
                    number.digits = 3;
                    if (diff != 0) {
                        sprite.tlist = &gMenuTextTexList;
                        sprite.tanim = gMenuEquipTextAnim;
                        DrawSprite2D(&sprite, 7, -16.0f, 0x22);
                        step = 12.0f;
                        number.color = 0;
                        number.suffix = 0;
                        sprite.p.x = (sprite.p.x + step) + step;
                        if (diff > 0) {
                            number.color = 3;
                        } else if (diff <= -1) {
                            number.color = 2;
                        }
                        MenuDrawNumberEx(&sprite, &number);
                    }
                }
            }
            if (gMenuPage == 0x2200) {
                MenuDrawMemberElements(&buf[1], screen[1].window.x, (windows.window[2].y + 120.0f) - 4.0f);
            } else {
                MenuDrawMemberElements(&buf[0], screen[1].window.x, (windows.window[2].y + 120.0f) - 4.0f);
            }
            if (gMenuPage == 0x2100) {
                memcpy(&w, &screen[2], sizeof(MovingWindow));
                w.window.height = 0;
                w.window.y += 40.0f;
                MenuMovingWindowDrawDivider(&w, 0);
            }
            memcpy(&w, &screen[1], sizeof(MovingWindow));
            w.window.height = 0;
            w.window.y += 112.0f;
            MenuMovingWindowDrawDivider(&w, 0);
            memcpy(&w, &screen[4], sizeof(MovingWindow));
            w.window.height = 0;
            w.window.y += 40.0f;
            MenuMovingWindowDrawDivider(&w, 0);
            break;
    }
}

/* the equipment page: who, which piece of equipment, and what to put there */
void MenuEquipDrawPage(void) {
    NJS_SPRITE sprite;
    EquipPageWindows windows = gMenuEquipWindowPlaces;
    s32 who;
    s32 slot;
    s32 entry;
    s32 page;
    s32 id;
    s32 state;
    SaveMember *m = gMembers;
    MovingWindow *screen;
    s32 value;
    s32 i;
    ItemRecord *item = gItemTable;
    who = gMenuState.equip.who;
    slot = gMenuState.equip.slot;
    entry = gMenuState.equip.row;
    page = gMenuState.equip.command;
    screen = gMovingWindows;
    id = gMenuMembers[who];
    state = gMenuMemberStates[who];
    m += id;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuEquipTextAnim;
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
            sprite.tanim = gMenuEquipTextAnim;
            DrawSprite2D(&sprite, 1, -16.0f, 0x22);
            sprite.p.x = windows.window[0].x + 24.0f;
            sprite.p.y = windows.window[0].y;
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
            MenuDrawCell(screen[0].window.x, screen[0].window.y - 48.0f, gMenuMemberMarkAnim, state);
            MenuDrawCell(screen[0].window.x + 32.0f, screen[0].window.y - 48.0f, gMenuMemberLabelAnim, state);
            if (!(gMenuRedrawFlags & 0x30)) {
            if (screen[0].frames < 6) {
                for (i = 0; i < 6; i++) {
                    switch (i) {
                        case 0:
                            value = m->equip[0];
                            break;
                        case 1:
                            value = m->equip[1];
                            break;
                        case 2:
                            value = m->equip[2];
                            break;
                        case 3:
                            value = m->equip[3];
                            break;
                        case 4:
                            value = m->equip[4];
                            break;
                        case 5:
                            value = m->equip[5];
                            break;
                    }
                    if (value != (-1)) {
                        MenuDrawEquipRow(screen[0].window.x + 24.0f, screen[0].window.y + (i * 24.0f), value, i + 14);
                    }
                }
            }
        } else if (gMenuRedrawFlags & 0x20) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x20)) | 0x10;
        } else if (gMenuRedrawFlags & 0x10) {
            MenuDrawEquipment(id, 14);
            gMenuRedrawFlags &= ~0x10;
        }
            MenuDrawCell((who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f), gMenuArrowAnim, 2);
            break;
        case 0x2100:
        case 0x2200:
            if (gMenuPage == 0x2100) {
            sprite.tanim = gMenuArrowAnim;
            if (gMenuMemberCount > 1) {
                sprite.p.x = (screen[1].window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen[1].window.y - 56.0f;
                DrawSprite2D(&sprite, 0, -15.0f, 0x22);
                sprite.p.x = (screen[1].window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen[1].window.y - 56.0f;
                DrawSprite2D(&sprite, 1, -15.0f, 0x22);
            }
            sprite.p.x = screen[2].window.x + 48.0f;
            sprite.tlist = &gMenuTextTexList;
            sprite.tanim = gMenuEquipTextAnim;
            sprite.p.y = screen[2].window.y + 1.0f;
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
            MenuDrawHighlightBar((screen[2].window.x + (page * 84.0f)) + 48.0f, screen[2].window.y + 1.0f, 0x48, 0x18);
            if (!(gMenuRedrawFlags & 0x30)) {
                gMenuEquipTextAnim[5].texid = 8;
                for (i = 0; i < 6; i++) {
                    sprite.p.x = screen[2].window.x;
                    sprite.p.y = ((screen[2].window.y + 24.0f) + (i * 48)) + 16.0f;
                    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
                    gMenuEquipTextAnim[5].texid++;
                }
                gMenuEquipTextAnim[6].texid = 14;
                for (i = 0; i < 6; i++) {
                    switch (i) {
                        case 0:
                            value = m->equip[0];
                            break;
                        case 1:
                            value = m->equip[1];
                            break;
                        case 2:
                            value = m->equip[2];
                            break;
                        case 3:
                            value = m->equip[3];
                            break;
                        case 4:
                            value = m->equip[4];
                            break;
                        case 5:
                            value = m->equip[5];
                            break;
                    }
                    MenuDrawEquipRow(screen[2].window.x, ((screen[2].window.y + 48.0f) + (i * 48)) + 16.0f, value, gMenuEquipTextAnim[6].texid);
                    gMenuEquipTextAnim[6].texid++;
                }
            } else
                if (gMenuRedrawFlags & 0x20) {
                gMenuRedrawFlags = (gMenuRedrawFlags & (~0x20)) | 0x10;
            } else
                if (gMenuRedrawFlags & 0x10) {
                MenuDrawEquipment(id, 14);
                gMenuRedrawFlags &= ~0x10;
            }
            MenuDrawHighlightBar(screen[2].window.x, ((screen[2].window.y + 48.0f) + (slot * 48.0f)) + 16.0f, screen[2].window.width, 0x18);
        } else {
            sprite.p.x = screen[4].window.x;
            gMenuEquipTextAnim[5].texid = slot + 8;
            sprite.tlist = &gMenuTextTexList;
            sprite.tanim = gMenuEquipTextAnim;
            sprite.p.y = screen[4].window.y;
            DrawSprite2D(&sprite, 5, -16.0f, 0x22);
            sprite.p.x = (screen[4].window.x + 168.0f) + 12.0f;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuDigitAnim;
            sprite.p.y = screen[4].window.y;
            MenuDrawNumber(entry + 1, &sprite, -16.0f, 1, 3);
            DrawSprite2D(&sprite, 12, -16.0f, 0x22);
            sprite.p.x += 12.0f;
            MenuDrawNumber(gMenuEntryListCounts[slot], &sprite, -16.0f, 1, 3);
            for (i = 0; (i < 8) && ((gMenuItemListTop + i) < gMenuEntryListCounts[slot]); i++) {
                MenuDrawItemRow(screen[4].window.x, (screen[4].window.y + 48.0f) + (i * 28.0f), gMenuEntryLists[(slot << 8) + (gMenuItemListTop + i)], i + 14);
            }
            switch (slot) {
                case 0:
                    value = m->equip[0];
                    break;
                case 1:
                    value = m->equip[1];
                    break;
                case 2:
                    value = m->equip[2];
                    break;
                case 3:
                    value = m->equip[3];
                    break;
                case 4:
                    value = m->equip[4];
                    break;
                case 5:
                    value = m->equip[5];
                    break;
            }
            MenuDrawItemLine(screen[3].window.x, screen[3].window.y, value, 7);
            MenuDrawHighlightBar(screen[4].window.x, (screen[4].window.y + 48.0f) + ((entry - gMenuItemListTop) * 28), screen[4].window.width, 0x18);
            sprite.p.x = screen[4].window.x + 240.0f;
            sprite.tanim = gMenuArrowAnim;
            if (gMenuItemListTop > 0) {
                sprite.p.y = (screen[4].window.y - 32.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                DrawSprite2D(&sprite, 2, -15.0f, 0x22);
            }
            if ((gMenuItemListTop + 8) < gMenuEntryListCounts[slot]) {
                sprite.p.y = ((screen[4].window.y + screen[4].window.height) - 12.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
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
                        value = m->equip[0];
                        break;
                    case 1:
                        value = m->equip[1];
                        break;
                    case 2:
                        value = m->equip[2];
                        break;
                    case 3:
                        value = m->equip[3];
                        break;
                    case 4:
                        value = m->equip[4];
                        break;
                    case 5:
                        value = m->equip[5];
                        break;
                }
                MenuDrawItemDescription(value, 0);
            } else
                if (gMenuPage == 0x2200) {
                MenuDrawListedItemDescription(slot, entry);
            }
        } else if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x80)) | 0x40;
        }
        if (gMenuPage != 0x2000) {
            item = gItemTable;
            if (gMenuPage == 0x2100) {
                switch (slot) {
                    case 0:
                        value = m->equip[0];
                        break;
                    case 1:
                        value = m->equip[1];
                        break;
                    case 2:
                        value = m->equip[2];
                        break;
                    case 3:
                        value = m->equip[3];
                        break;
                    case 4:
                        value = m->equip[4];
                        break;
                    case 5:
                        value = m->equip[5];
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
            if (item->use != 0xFFFFFFFF) {
                MenuDrawSkillKindIcon(40.0f, 408.0f, (((s8 *) gItemTable) + item->use)[1]);
            } else {
                MenuDrawSkillKindIcon(40.0f, 408.0f, 0);
            }
        }
    }
}
