/* Menu: the status page. */
#include "common.h"
#include "field_member.h"
#include "field_menu_state.h"
#include "field_draw.h"
#include "slots.h"

#define sysMemcpy (((void *(**)(void *, void *, s32))memcpySlot)[0])

typedef struct {
    MenuWindow windows[9];
} StatusPageWindows;

typedef struct {
    f32 x;
    f32 y;
    u16 name;
    s16 mode;
    s16 mark;
    u8 unkE[0x2];
} SkillPlace;

extern StatusPageWindows gMenuStatusWindowPlaces;
extern StatusPageWindows gMenuStatusWindowPlaces;
extern u16 gMenuPage;
extern MovingWindow *gMovingWindows;
extern void MenuDrawHelpWindow(void);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawWindowDivider(MenuWindow *window, s32 style);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern s32 gMenuFrame;
extern NJS_TEXANIM gMenuStatusTextAnim[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern void MenuDrawMemberFace(SkillPlace *place, s32 state, s32 member, s32 level);
extern void MenuDrawMemberLevel(s32 member, f32 x, f32 y);
extern void MenuDrawMemberAilments(SaveMember *member, f32 x, f32 y);
extern void MenuDrawMemberElements(SaveMember *member, f32 x, f32 y);
extern void MenuDrawSetSkillRow(SkillPlace *place, s32 id, s32 level);
extern void MenuDrawEquipRow(s32 value, s32 name, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MemberEquip(SaveMember *member, s8 slot, s32 item, s32 mode);
extern void MemberRecalcStats(SaveMember *member, s16 slot, s32 item, s16 arg3, s32 mode);

/* the windows of the status page */
void MenuStatusDrawWindows(void) {
    StatusPageWindows layout = gMenuStatusWindowPlaces;
    MovingWindow moving;
    s32 hidden = gMenuState.status.tab;
    MovingWindow *panels = gMovingWindows;

    switch (gMenuPage) {
    case 0x3000:
        MenuDrawHelpWindow();
        MenuDrawWindow(&layout.windows[7], 0);
        break;
    case 0x3100:
    case 0x3110:
        sysMemcpy(&moving, &panels[1], sizeof(MovingWindow));
        moving.window.height = 0;
        moving.window.y += 136.0f;
        MenuMovingWindowDrawDivider(&moving, 0);
        MenuDrawWindow(&layout.windows[1], 0);
        MenuDrawWindowDivider(&layout.windows[4], 0);
        if (hidden == 0) {
            MenuDrawWindowDivider(&layout.windows[5], 0);
            MenuDrawWindowDivider(&layout.windows[6], 0);
        }
        MenuDrawWindow(&layout.windows[2], 0);
        break;
    }
}

/* the status page: a member's figures, resistances, elements or set skills, and experience */
void MenuStatusDrawPage(void) {
    NJS_SPRITE sprite;
    StatusPageWindows windows = gMenuStatusWindowPlaces;
    SaveMember copy;
    SkillPlace place;
    s32 who;
    s32 page;
    s32 id;
    s32 state;
    SaveMember *m;
    MovingWindow *screen;
    s32 value;
    f32 x;
    s32 i;
    s32 j;
    who = gMenuState.status.member;
    m = gMembers;
    page = gMenuState.status.tab;
    screen = gMovingWindows;
    id = gMenuMembers[who];
    state = gMenuMemberStates[who];
    m += id;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuStatusTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (gMenuPage == 0x3000) {
        MenuDrawScreenIcon(3, windows.windows[7].x, windows.windows[7].y - 56.0f);
        MenuDrawTextCell(gMenuStatusTextAnim, 1, windows.windows[7].x + 48.0f, (windows.windows[7].y - 48.0f) - 4.0f);
        MenuDrawTextCell(gMenuStatusTextAnim, 3, windows.windows[7].x + 24.0f, windows.windows[7].y);
        MenuDrawCell(gMenuMemberMarkAnim, state, screen[0].window.x, screen[0].window.y - 48.0f);
        MenuDrawCell(gMenuMemberLabelAnim, state, screen[0].window.x + 32.0f, screen[0].window.y - 48.0f);
        MenuDrawCell(gMenuArrowAnim, 2, (who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f));
        MenuDrawMemberLevel(id, screen[0].window.x + 24.0f, windows.windows[8].y);
        MenuDrawMemberAilments(m, screen[0].window.x + 24.0f, windows.windows[8].y + 72.0f);
    } else {
        MenuDrawScreenIcon(3, 32.0f, 40.0f);
        MenuDrawTextCell(gMenuStatusTextAnim, 1, 70.0f, 44.0f);
        MenuDrawTextCell(gMenuStatusTextAnim, 5, windows.windows[1].x + 24.0f, windows.windows[1].y + 1.0f);
        MenuDrawHighlightBar((page) ? (0x48) : (0x6C), 0x18, (windows.windows[1].x + 24.0f) + ((page * 12.0f) * 10.0f), windows.windows[1].y + 1.0f);
        place.mode = 0;
        place.x = screen[1].window.x;
        place.y = screen[1].window.y;
        MenuDrawMemberFace(&place, state, who, m->level);
        if (gMenuMemberCount > 1) {
            MenuDrawCell(gMenuArrowAnim, 0, (screen[1].window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen[1].window.y - 56.0f);
            MenuDrawCell(gMenuArrowAnim, 1, (screen[1].window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen[1].window.y - 56.0f);
        }
        memcpy(&copy, m, sizeof(SaveMember));
        MemberRecalcStats(&copy, 0, 0, 0, 3);
        MemberEquip(&copy, -1, 0, 3);
        MenuDrawMemberLevel(id, screen[1].window.x + 120.0f, windows.windows[0].y);
        MenuDrawMemberAilments(&copy, screen[1].window.x + 120.0f, windows.windows[0].y + 72.0f);
        gMenuStatusTextAnim[2].texid = 1;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                MenuDrawTextCell(gMenuStatusTextAnim, 2, (screen[1].window.x + (i * 144.0f)) + 12.0f, ((screen[1].window.y + 144.0f) + (j * 24.0f)) - 4.0f);
                sprite.tlist = &gMenuTexList;
                gMenuStatusTextAnim[2].texid++;
                sprite.tanim = gMenuDigitAnim;
sprite.p.x = (screen[1].window.x + (i * 144.0f)) + 12.0f;
sprite.p.y = ((screen[1].window.y + 144.0f) + (j * 24.0f)) - 4.0f;
sprite.p.x += 60.0f;
                switch (j + (i * 3)) {
                    case 0:
                        MenuDrawNumber(copy.str, &sprite, -16.0f, 1, 3);
                        break;
                    case 1:
                        MenuDrawNumber(copy.agi, &sprite, -16.0f, 1, 3);
                        break;
                    case 2:
                        MenuDrawNumber(copy.mgp, &sprite, -16.0f, 1, 3);
                        break;
                    case 3:
                        MenuDrawNumber(copy.sta, &sprite, -16.0f, 1, 3);
                        break;
                    case 4:
                        MenuDrawNumber(copy.run, &sprite, -16.0f, 1, 3);
                        break;
                    case 5:
                        MenuDrawNumber(copy.mrg, &sprite, -16.0f, 1, 3);
                        break;
                }
            }
        }
        if (page == 0) {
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
                MenuDrawEquipRow(value, i + 14, windows.windows[1].x, (windows.windows[1].y + 48.0f) + (i * 24));
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 2; j++) {
                    MenuDrawTextCell(gMenuStatusTextAnim, 2, (windows.windows[1].x + (j * 144.0f)) + 12.0f, ((windows.windows[1].y + 216.0f) + (i * 24.0f)) - 4.0f);
                    sprite.tlist = &gMenuTexList;
                    gMenuStatusTextAnim[2].texid++;
                    sprite.tanim = gMenuDigitAnim;
                    sprite.p.x = ((windows.windows[1].x + (j * 144.0f)) + 12.0f) + 60.0f;
                    sprite.p.y = ((windows.windows[1].y + 216.0f) + (i * 24.0f)) - 4.0f;
                    switch (j + (i * 2)) {
                        case 0:
                            MenuDrawNumber(copy.ofe, &sprite, -16.0f, 1, 3);
                            break;
                        case 1:
                            MenuDrawNumber(copy.def, &sprite, -16.0f, 1, 3);
                            break;
                        case 2:
                            MenuDrawNumber(copy.act, &sprite, -16.0f, 1, 3);
                            break;
                        case 3:
                            MenuDrawNumber(copy.mov, &sprite, -16.0f, 1, 3);
                            break;
                    }
                }
            }
            MenuDrawMemberElements(&copy, windows.windows[1].x, (windows.windows[1].y + 288.0f) - 4.0f);
        } else {
            place.name = 14;
            place.x = windows.windows[1].x;
            place.mode = 0;
            place.y = (windows.windows[1].y + 48.0f) + 4.0f;
            for (i = 0; i < m->skillMax; i++) {
                MenuDrawSetSkillRow(&place, m->skillItem[i], m->skillNo[i]);
                place.y += 48.0f;
                place.name++;
            }
        }
        MenuDrawTextCell(gMenuStatusTextAnim, 3, windows.windows[2].x + 36.0f, windows.windows[2].y);
        sprite.p.x = (windows.windows[2].x + 120.0f) + 12.0f;
        sprite.p.y = windows.windows[2].y;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        MenuDrawNumber(m->exp, &sprite, -16.0f, 1, 7);
        MenuDrawCell(gMenuDigitAnim, 17, (windows.windows[2].x + 216.0f) + 12.0f, windows.windows[2].y);
        MenuDrawTextCell(gMenuStatusTextAnim, 4, windows.windows[2].x + 24.0f, windows.windows[2].y + 24.0f);
        sprite.p.x = (windows.windows[2].x + 120.0f) + 12.0f;
        sprite.p.y = windows.windows[2].y + 24.0f;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        MenuDrawNumber(m->nextExp, &sprite, -16.0f, 1, 7);
        MenuDrawCell(gMenuDigitAnim, 17, (windows.windows[2].x + 216.0f) + 12.0f, windows.windows[2].y + 24.0f);
    }
}
