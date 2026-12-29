#include "common.h"
#include "field_draw.h"
#include "slots.h"

/* the status screen: a member's figures, resistances, elements or skills,
 * and experience */

typedef struct {
    MenuWindow window[9];
} Windows;

typedef struct {
    MovingWindow members;
    MovingWindow skills;
    MovingWindow list;
} Screen;

typedef struct {
    u8 pad0[0x12];
    s8 level;
    u8 pad13;
    s32 exp;
    s32 next;
    u8 pad1C[0xC];
    s16 stat[6];
    s16 resist[4];
    u8 pad3C[4];
    s16 element[6];
    s8 count;
    s8 equipped[6];
    s8 slot[0x19];
} Member;

typedef struct {
    f32 x;
    f32 y;
    u16 name;
    s16 mode;
    s16 mark;
} SkillPlace;

extern Windows gMenuStatusWindowPlaces;
extern s32 gMenuState[];
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern s32 gMenuFrame;
extern Member *gMembers;
extern Screen *gMovingWindows;
extern u16 gMenuPage;
extern NJS_TEXANIM gMenuStatusTextAnim[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern void MenuDrawMemberFace(SkillPlace *place, s32 state, s32 member, s32 level);
extern void MenuDrawMemberLevel(s32 member, f32 x, f32 y);
extern void MenuDrawMemberAilments(Member *member, f32 x, f32 y);
extern void MenuDrawMemberElements(Member *member, f32 x, f32 y);
extern void MenuDrawSetSkillRow(SkillPlace *place, s32 id, s32 level);
extern void MenuDrawEquipRow(s32 value, s32 name, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MemberEquip(Member *member, s8 slot, s32 item, s32 mode);
extern void MemberRecalcStats(Member *member, s16 slot, s32 item, s16 arg3, s32 mode);

void MenuStatusDrawPage(void) {
    NJS_SPRITE sprite;
    Windows windows = gMenuStatusWindowPlaces;
    Member copy;
    SkillPlace place;
    s32 who;
    s32 page;
    s32 id;
    s32 state;
    Member *m;
    Screen *screen;
    s32 value;
    f32 x;
    s32 i;
    s32 j;
    who = gMenuState[0x48 / 4];
    m = gMembers;
    page = gMenuState[0x4C / 4];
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
        MenuDrawScreenIcon(3, windows.window[7].x, windows.window[7].y - 56.0f);
        MenuDrawTextCell(gMenuStatusTextAnim, 1, windows.window[7].x + 48.0f, (windows.window[7].y - 48.0f) - 4.0f);
        MenuDrawTextCell(gMenuStatusTextAnim, 3, windows.window[7].x + 24.0f, windows.window[7].y);
        MenuDrawCell(gMenuMemberMarkAnim, state, screen->members.window.x, screen->members.window.y - 48.0f);
        MenuDrawCell(gMenuMemberLabelAnim, state, screen->members.window.x + 32.0f, screen->members.window.y - 48.0f);
        MenuDrawCell(gMenuArrowAnim, 2, (who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f));
        MenuDrawMemberLevel(id, screen->members.window.x + 24.0f, windows.window[8].y);
        MenuDrawMemberAilments(m, screen->members.window.x + 24.0f, windows.window[8].y + 72.0f);
    } else {
        MenuDrawScreenIcon(3, 32.0f, 40.0f);
        MenuDrawTextCell(gMenuStatusTextAnim, 1, 70.0f, 44.0f);
        MenuDrawTextCell(gMenuStatusTextAnim, 5, windows.window[1].x + 24.0f, windows.window[1].y + 1.0f);
        MenuDrawHighlightBar((page) ? (0x48) : (0x6C), 0x18, (windows.window[1].x + 24.0f) + ((page * 12.0f) * 10.0f), windows.window[1].y + 1.0f);
        place.mode = 0;
        place.x = screen->skills.window.x;
        place.y = screen->skills.window.y;
        MenuDrawMemberFace(&place, state, who, m->level);
        if (gMenuMemberCount > 1) {
            MenuDrawCell(gMenuArrowAnim, 0, (screen->skills.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->skills.window.y - 56.0f);
            MenuDrawCell(gMenuArrowAnim, 1, (screen->skills.window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->skills.window.y - 56.0f);
        }
        memcpy(&copy, m, sizeof(Member));
        MemberRecalcStats(&copy, 0, 0, 0, 3);
        MemberEquip(&copy, -1, 0, 3);
        MenuDrawMemberLevel(id, screen->skills.window.x + 120.0f, windows.window[0].y);
        MenuDrawMemberAilments(&copy, screen->skills.window.x + 120.0f, windows.window[0].y + 72.0f);
        gMenuStatusTextAnim[2].texid = 1;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                MenuDrawTextCell(gMenuStatusTextAnim, 2, (screen->skills.window.x + (i * 144.0f)) + 12.0f, ((screen->skills.window.y + 144.0f) + (j * 24.0f)) - 4.0f);
                sprite.tlist = &gMenuTexList;
                gMenuStatusTextAnim[2].texid++;
                sprite.tanim = gMenuDigitAnim;
sprite.p.x = (screen->skills.window.x + (i * 144.0f)) + 12.0f;
sprite.p.y = ((screen->skills.window.y + 144.0f) + (j * 24.0f)) - 4.0f;
sprite.p.x += 60.0f;
                switch (j + (i * 3)) {
                    case 0:
                        MenuDrawNumber(copy.stat[0], &sprite, -16.0f, 1, 3);
                        break;
                    case 1:
                        MenuDrawNumber(copy.stat[2], &sprite, -16.0f, 1, 3);
                        break;
                    case 2:
                        MenuDrawNumber(copy.stat[4], &sprite, -16.0f, 1, 3);
                        break;
                    case 3:
                        MenuDrawNumber(copy.stat[1], &sprite, -16.0f, 1, 3);
                        break;
                    case 4:
                        MenuDrawNumber(copy.stat[3], &sprite, -16.0f, 1, 3);
                        break;
                    case 5:
                        MenuDrawNumber(copy.stat[5], &sprite, -16.0f, 1, 3);
                        break;
                }
            }
        }
        if (page == 0) {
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
                MenuDrawEquipRow(value, i + 14, windows.window[1].x, (windows.window[1].y + 48.0f) + (i * 24));
            }
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 2; j++) {
                    MenuDrawTextCell(gMenuStatusTextAnim, 2, (windows.window[1].x + (j * 144.0f)) + 12.0f, ((windows.window[1].y + 216.0f) + (i * 24.0f)) - 4.0f);
                    sprite.tlist = &gMenuTexList;
                    gMenuStatusTextAnim[2].texid++;
                    sprite.tanim = gMenuDigitAnim;
                    sprite.p.x = ((windows.window[1].x + (j * 144.0f)) + 12.0f) + 60.0f;
                    sprite.p.y = ((windows.window[1].y + 216.0f) + (i * 24.0f)) - 4.0f;
                    switch (j + (i * 2)) {
                        case 0:
                            MenuDrawNumber(copy.resist[0], &sprite, -16.0f, 1, 3);
                            break;
                        case 1:
                            MenuDrawNumber(copy.resist[1], &sprite, -16.0f, 1, 3);
                            break;
                        case 2:
                            MenuDrawNumber(copy.resist[2], &sprite, -16.0f, 1, 3);
                            break;
                        case 3:
                            MenuDrawNumber(copy.resist[3], &sprite, -16.0f, 1, 3);
                            break;
                    }
                }
            }
            MenuDrawMemberElements(&copy, windows.window[1].x, (windows.window[1].y + 288.0f) - 4.0f);
        } else {
            place.name = 14;
            place.x = windows.window[1].x;
            place.mode = 0;
            place.y = (windows.window[1].y + 48.0f) + 4.0f;
            for (i = 0; i < m->count; i++) {
                MenuDrawSetSkillRow(&place, m->equipped[i], m->slot[i]);
                place.y += 48.0f;
                place.name++;
            }
        }
        MenuDrawTextCell(gMenuStatusTextAnim, 3, windows.window[2].x + 36.0f, windows.window[2].y);
        sprite.p.x = (windows.window[2].x + 120.0f) + 12.0f;
        sprite.p.y = windows.window[2].y;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        MenuDrawNumber(m->exp, &sprite, -16.0f, 1, 7);
        MenuDrawCell(gMenuDigitAnim, 17, (windows.window[2].x + 216.0f) + 12.0f, windows.window[2].y);
        MenuDrawTextCell(gMenuStatusTextAnim, 4, windows.window[2].x + 24.0f, windows.window[2].y + 24.0f);
        sprite.p.x = (windows.window[2].x + 120.0f) + 12.0f;
        sprite.p.y = windows.window[2].y + 24.0f;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        MenuDrawNumber(m->next, &sprite, -16.0f, 1, 7);
        MenuDrawCell(gMenuDigitAnim, 17, (windows.window[2].x + 216.0f) + 12.0f, windows.window[2].y + 24.0f);
    }
}
