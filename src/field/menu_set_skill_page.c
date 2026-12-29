/* Menu: the page for setting special skills. */
#include "common.h"
#include "field_menu_state.h"
#include "field_member.h"
#include "field_menu.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    MenuWindow windows[9];
} SetSkillPageWindows;

typedef struct {
    u16 mark;
    u16 pad;
} Mark;

extern SetSkillPageWindows gMenuSetSkillWindowPlaces;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern MovingWindow *gMovingWindows;
extern u16 gMenuPage;
extern s32 gOwnedSetSkillIds[];
extern NJS_TEXANIM gMenuSetSkillTextAnim[];
extern NJS_TEXANIM gMenuNumberAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern void MenuDrawHelpWindow(void);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawWindowDivider(MenuWindow *window, s32 style);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawMemberFace(MenuPlace *place, s32 state, s32 member, s32 level);
extern s32 MemberRecalcStats(SaveMember *member, s16 slot, s32 item, s16 arg3, s32 mode);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, MenuNumber *number);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);
extern void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
extern s32 gMenuMemberCount;
extern u32 gMenuRedrawFlags;
extern volatile s32 gMenuFrame;
extern s32 gMenuNoHelpText;
extern Mark gMenuSetSkillMarks[][8];
extern s32 gOwnedSetSkillCount;
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuHeadingTexList;
extern void TextDrawSjisProportional(s32 text, void *window, s32 line, s32 flags);
extern void MenuDrawSetSkillName(s32 member, s32 index);
extern void MenuDrawMemberSets(s32 member, s32 row, s32 count);
extern void MenuDrawDescriptionText(void);
extern void MenuDrawItemLine(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawMemberSlotRow(MenuPlace *place, s32 member, s32 slot);
extern void MenuDrawSetSkillRow(MenuPlace *place, s32 id, s32 level);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

/* the windows beside the page: the member's figures, and what putting in the
 * chosen set skill would change */
void MenuSetSkillDrawWindows(void) {
    SetSkillPageWindows windows = gMenuSetSkillWindowPlaces;
    s32 level;
    NJS_SPRITE sprite;
    MenuPlace place;
    SaveMember buf[2];
    MenuNumber number;
    MovingWindow w;
    s32 slot;
    s32 hpDiff;
    s32 mpDiff;
    s32 spDiff;
    s32 strDiff;
    s32 staDiff;
    s32 agiDiff;
    s32 runDiff;
    s32 mgpDiff;
    s32 mrgDiff;
    s32 who;
    s32 entry;
    s32 state;
    MovingWindow *screen;
    SaveMember *m = gMembers;
    s32 change;
    s32 i;
    s32 j;
    slot = gMenuState.setSkill.slot;
    who = gMenuState.setSkill.member;
    entry = gMenuState.setSkill.row;
    level = gMenuState.setSkill.index;
    screen = gMovingWindows;
    hpDiff = (mpDiff = (spDiff = (strDiff = (staDiff = (agiDiff = (runDiff = (mgpDiff = (mrgDiff = 0))))))));
    m += gMenuMembers[who];
    state = gMenuMemberStates[who];
    switch (gMenuPage) {
        case 0x5000:
            MenuDrawHelpWindow();
            MenuDrawWindow(windows.windows, 0);
            break;
        case 0x5100:
        case 0x5200:
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuSetSkillTextAnim;
            sprite.ang = 0;
            sprite.sx = 1.0f;
            sprite.sy = 1.0f;
            sprite.p.z = 0.0f;
            MenuDrawScreenIcon(5, 32.0f, 40.0f);
            MenuDrawTextCell(gMenuSetSkillTextAnim, 1, 70.0f, 44.0f);
            place.x = screen[1].window.x;
            place.y = screen[1].window.y;
            place.mode = 0;
            MenuDrawMemberFace(&place, state, who, m->level);
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuNumberAnim;
            if (gMenuPage == 0x5200) {
            memcpy(&buf[0], m, sizeof(SaveMember));
            (*(s32 (**)(void *, void *, s32))memcpySlot)(&buf[1], m, sizeof(SaveMember));
            MemberRecalcStats(&buf[0], 0, 0, 0, 3);
            MemberRecalcStats(&buf[1], slot, (s16)gOwnedSetSkillIds[entry], level, 0);
            hpDiff = buf[1].maxHp - buf[0].maxHp;
            mpDiff = buf[1].maxMp - buf[0].maxMp;
            spDiff = buf[1].maxSp - buf[0].maxSp;
            strDiff = buf[1].str - buf[0].str;
            staDiff = buf[1].sta - buf[0].sta;
            agiDiff = buf[1].agi - buf[0].agi;
            runDiff = buf[1].run - buf[0].run;
            mgpDiff = buf[1].mgp - buf[0].mgp;
            mrgDiff = buf[1].mrg - buf[0].mrg;
        } else {
            memcpy(&buf[1], m, sizeof(SaveMember));
            MemberRecalcStats(&buf[1], 0, 0, 0, 3);
        }
            number.padding = 1;
            sprite.tlist = &gMenuTextTexList;
            number.pri = -16.0f;
            number.wide = 0;
            sprite.tanim = gMenuSetSkillTextAnim;
            for (i = 0; i < 3; i++) {
            gMenuSetSkillTextAnim[7].texid = i + 0x12;
            sprite.p.x = (screen[1].window.x + 96.0f) + 12.0f;
            sprite.p.y = (screen[1].window.y + (i * 24.0f)) + 12.0f;
            DrawSprite2D(&sprite, 7, -16.0f, 0x22);
            switch (i) {
                case 0:
                    number.value = buf[1].maxHp;
                    number.digits = 4;
                    sprite.p.x += 96.0f;
                    change = hpDiff;
                    break;
                case 1:
                    number.value = buf[1].maxMp;
                    sprite.p.x += 108.0f;
                    change = mpDiff;
                    number.digits = 3;
                    break;
                case 2:
                    number.value = buf[1].maxSp;
                    sprite.p.x += 108.0f;
                    change = spDiff;
                    number.digits = 3;
                    break;
            }
            number.color = 0;
            number.suffix = 0;
            if (change > 0) {
                number.suffix = 1;
                number.color = 3;
            } else
                if (change < 0) {
                number.suffix = 2;
                number.color = 2;
            }
            MenuDrawNumberEx(&sprite, &number);
        }
            sprite.tlist = &gMenuTextTexList;
            gMenuSetSkillTextAnim[2].texid = 12;
            sprite.tanim = gMenuSetSkillTextAnim;
            for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                sprite.p.x = (screen[1].window.x + (i * 144.0f)) + 12.0f;
                sprite.p.y = ((screen[1].window.y + 120.0f) + (j * 24.0f)) - 4.0f;
                DrawSprite2D(&sprite, 2, -16.0f, 0x22);
                sprite.p.x += 60.0f;
                gMenuSetSkillTextAnim[2].texid++;
                switch (j + (i * 3)) {
                    case 0:
                        number.value = buf[1].str;
                        change = strDiff;
                        break;
                    case 1:
                        number.value = buf[1].agi;
                        change = agiDiff;
                        break;
                    case 2:
                        number.value = buf[1].mgp;
                        change = mgpDiff;
                        break;
                    case 3:
                        number.value = buf[1].sta;
                        change = staDiff;
                        break;
                    case 4:
                        number.value = buf[1].run;
                        change = runDiff;
                        break;
                    case 5:
                        number.value = buf[1].mrg;
                        change = mrgDiff;
                        break;
                }
                number.color = 0;
                number.suffix = 0;
                if (change > 0) {
                    number.suffix = 1;
                    number.color = 3;
                } else
                    if (change < 0) {
                    number.suffix = 2;
                    number.color = 2;
                }
                MenuDrawNumberEx(&sprite, &number);
            }
        }
            if (gMenuPage == 0x5100) {
            memcpy(&w, &screen[1], sizeof(MovingWindow));
            w.window.y += 112.0f;
            w.window.height = 0;
            MenuMovingWindowDrawDivider(&w, 0);
        } else {
            MenuDrawWindow(&windows.windows[4], 0);
            MenuDrawWindowDivider(&windows.windows[7], 0);
            MenuDrawWindowDivider(&windows.windows[8], 0);
        }
            memcpy(&w, &screen[2], sizeof(MovingWindow));
            w.window.y += 40.0f;
            w.window.height = 0;
            MenuMovingWindowDrawDivider(&w, 0);
            if (gMenuPage == 0x5100) {
            if (m->skillItem[slot] != 0) {
                MenuDrawSkillKindIcon(0x10, 40.0f, 408.0f);
            }
        } else {
            MenuDrawSkillKindIcon(0x10, 40.0f, 408.0f);
        }
            break;
    }
}

/* the member's set skills, the list of owned ones and each one's ranks */
void MenuSetSkillDrawPage(void) {
    NJS_SPRITE sprite;
    SetSkillPageWindows windows = gMenuSetSkillWindowPlaces;
    MenuPlace place;
    s32 who;
    s32 slot;
    s32 entry;
    s32 level;
    s32 page;
    s32 id;
    s32 state;
    SaveMember *m = gMembers;
    MovingWindow *screen;
    s32 i;
    who = gMenuState.setSkill.member;
    screen = gMovingWindows;
    slot = gMenuState.setSkill.slot;
    entry = gMenuState.setSkill.row;
    level = gMenuState.setSkill.index;
    page = gMenuState.setSkill.command;
    id = gMenuMembers[who];
    m += id;
    state = gMenuMemberStates[who];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuSetSkillTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    switch (gMenuPage) {
        case 0x5000:
            MenuDrawScreenIcon(5, windows.windows[0].x, windows.windows[0].y - 56.0f);
            MenuDrawTextCell(gMenuSetSkillTextAnim, 1, windows.windows[0].x + 32.0f, (windows.windows[0].y - 48.0f) - 4.0f);
            MenuDrawTextCell(gMenuSetSkillTextAnim, 3, windows.windows[0].x + 24.0f, windows.windows[0].y);
            if (id >= 7) {
            MenuDrawCell(gMenuMemberMarkAnim, 0, screen[0].window.x, screen[0].window.y - 48.0f);
            MenuDrawCell(gMenuMemberLabelAnim, 0, screen[0].window.x + 32.0f, screen[0].window.y - 48.0f);
        } else {
            MenuDrawCell(gMenuMemberMarkAnim, state, screen[0].window.x, screen[0].window.y - 48.0f);
            MenuDrawCell(gMenuMemberLabelAnim, state, screen[0].window.x + 32.0f, screen[0].window.y - 48.0f);
        }
            if (!(gMenuRedrawFlags & 0x30)) {
            if (screen[0].frames < 6) {
                place.name = 4;
                place.x = screen[0].window.x + 24.0f;
                place.y = screen[0].window.y;
                for (i = 0; i < m->skillMax; i++) {
                    MenuDrawMemberSlotRow(&place, id, i);
                    place.y += 24.0f;
                    place.name++;
                }
            }
        } else
            if (gMenuRedrawFlags & 0x20) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x20)) | 0x10;
        } else
            if (gMenuRedrawFlags & 0x10) {
            MenuDrawMemberSets(id, 4, m->skillMax);
            gMenuRedrawFlags &= ~0x10;
        }
{ s32 t = gMenuFrame; MenuDrawCell(gMenuArrowAnim, 2, (who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((t % 24) - 12.0f)); }
            break;
        case 0x5100:
        case 0x5200:
            sprite.tlist = &gMenuTexList;
            if (gMenuPage == 0x5100) {
            sprite.tanim = gMenuArrowAnim;
            if (gMenuMemberCount > 1) {
                sprite.p.x = (screen[1].window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen[1].window.y - 56.0f;
                DrawSprite2D(&sprite, 0, -15.0f, 0x22);
                sprite.p.x = (screen[1].window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen[1].window.y - 56.0f;
                DrawSprite2D(&sprite, 1, -15.0f, 0x22);
            }
        }
            sprite.tanim = gMenuSetSkillTextAnim;
            if (gMenuPage == 0x5100) {
            sprite.tlist = &gMenuTextTexList;
            sprite.p.x = screen[2].window.x + 48.0f;
            sprite.p.y = screen[2].window.y;
            DrawSprite2D(&sprite, 3, -16.0f, 0x22);
            MenuDrawHighlightBar(0x48, 0x18, (screen[2].window.x + 48.0f) + (page * 84.0f), screen[2].window.y);
            if (!(gMenuRedrawFlags & 0x30)) {
                sprite.tanim = gMenuSetSkillTextAnim;
                place.x = screen[2].window.x;
                place.name = 4;
                place.y = screen[2].window.y + 48.0f;
                place.mark = 0xFF;
                place.mode = 0;
                for (i = 0; i < m->skillMax; i++) {
                    MenuDrawSetSkillRow(&place, m->skillItem[i], m->skillNo[i]);
                    place.y += 40.0f;
                    place.name++;
                }
            } else
                if (gMenuRedrawFlags & 0x20) {
                gMenuRedrawFlags = (gMenuRedrawFlags & (~0x20)) | 0x10;
            } else
                if (gMenuRedrawFlags & 0x10) {
                MenuDrawMemberSets(id, 4, m->skillMax);
                gMenuRedrawFlags &= ~0x10;
            }
            MenuDrawHighlightBar(0x108, 0x28, screen[2].window.x, (screen[2].window.y + 48.0f) + (slot * 40.0f));
        } else {
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuNumberAnim;
            sprite.p.x = screen[2].window.x + 216.0f;
            sprite.p.y = screen[2].window.y;
            MenuDrawNumber(entry + 1, &sprite, -16.0f, 1, 2);
            DrawSprite2D(&sprite, 12, -16.0f, 0x22);
            MenuDrawNumber(gOwnedSetSkillCount, &sprite, -16.0f, 1, 2);
            MenuDrawItemLine(gOwnedSetSkillIds[entry], 3, screen[2].window.x, screen[2].window.y);
            place.name = 4;
            place.x = screen[2].window.x;
            place.mode = 1;
            place.y = screen[2].window.y + 48.0f;
            for (i = 0; i < 6; i++) {
                place.mark = gMenuSetSkillMarks[entry][i].mark;
                MenuDrawSetSkillRow(&place, gOwnedSetSkillIds[entry], i);
                place.y += 40.0f;
                place.name++;
            }
            MenuDrawHighlightBar(0x108, 0x28, screen[2].window.x, (screen[2].window.y + 48.0f) + (level * 40.0f));
            if (m->skillItem[slot] != 0) {
                place.name = 2;
                place.x = windows.windows[4].x;
                place.y = windows.windows[4].y + 216.0f;
                place.mark = 0xFF;
                place.mode = 0;
                MenuDrawSetSkillRow(&place, m->skillItem[slot], m->skillNo[slot]);
            }
            if (gOwnedSetSkillCount > 1) {
                sprite.tanim = gMenuArrowAnim;
                sprite.tlist = &gMenuTexList;
                sprite.p.x = (screen[2].window.x - 12.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen[2].window.y + (screen[2].window.height / 2);
                DrawSprite2D(&sprite, 4, -15.0f, 0x22);
                sprite.p.x = ((screen[2].window.x + screen[2].window.width) - 12.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f);
                sprite.p.y = screen[2].window.y + (screen[2].window.height / 2);
                DrawSprite2D(&sprite, 5, -15.0f, 0x22);
            }
        }
            MenuDrawDescriptionText();
            if (gMenuRedrawFlags & 0x40) {
            gMenuRedrawFlags &= ~0x40;
            if (gMenuPage == 0x5100) {
                if (m->skillItem[slot] != 0) {
                    MenuDrawSetSkillName(m->skillItem[slot], m->skillNo[slot]);
                } else {
                    TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
                }
            } else
                if (gMenuPage == 0x5200) {
                MenuDrawSetSkillName(gOwnedSetSkillIds[entry], level);
            }
        } else
            if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x80)) | 0x40;
        }
            break;
    }
}
