/* Score 1105: the magic screen (mana eggs and spells). Real code, 8 bytes
 * long; a few registers and one repeated flag differ. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    MenuWindow window[7];
} Windows;

typedef struct {
    MovingWindow members;
    MovingWindow skills;
    MovingWindow list;
} Screen;

typedef struct {
    u8 pad0[0x12];
    s8 level;
    u8 pad13[0x37];
    s16 egg;
    u8 pad4C[0x20];
} Member;

typedef struct {
    f32 x;
    f32 y;
    u16 name;
    s16 mode;
} SpellPlace;

typedef struct {
    struct  {
        s8 unk0;
        u8 pad1;
        u16 unk2;
    } slots[6];
} Row;

extern Windows gMenuSkillWindowPlaces;
extern s32 gMenuState[];
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u32 gMenuRedrawFlags;
extern s32 gMenuFrame;
extern Member *gMembers;
extern Row *gMemberSkillTable;
extern Screen *gMovingWindows;
extern u16 gMenuPage;
extern NJS_TEXANIM D_00237B80[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern void MenuDrawSlotSkillHelp(s16 id, s32 index);
extern void MenuDrawSkillName(s8 arg0, u16 arg1);
extern void MenuDrawDescriptionText(void);
extern void MenuDrawMemberFace(SpellPlace *place, s32 state, s32 member, s32 level);
extern void MenuDrawMemberLevel(s32 member, f32 x, f32 y);
extern void MenuDrawMemberAilments(Member *member, f32 x, f32 y);
extern void MenuDrawItemIconName(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawMemberSkillRow(SpellPlace *place, s32 member, s32 slot);
extern void MenuDrawBookSkillRow(SpellPlace *place, s32 egg, s32 index, s32 member);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

void MenuSkillDrawPage(void) {
    s32 id2;
    Member *m2;
    NJS_SPRITE sprite;
    s32 state2;
    Windows windows = gMenuSkillWindowPlaces;
    SpellPlace place;
    s32 who;
    s32 other;
    s32 row;
    s32 id;
    s32 state;
    Member *m;
    Screen *screen;
    s32 i;
    screen = gMovingWindows;
    row = gMenuState[0x1C / 4];
    m = gMembers;
    who = gMenuState[0x18 / 4];
    id = gMenuMembers[who];
    other = gMenuState[0x20 / 4];
    id2 = gMenuMembers[other];
    m2 = m;
    m += id;
    state = gMenuMemberStates[who];
    m2 += id2;
    state2 = gMenuMemberStates[other];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = D_00237B80;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    switch (gMenuPage) {
        case 0x1000:
            MenuDrawScreenIcon(1, windows.window[0].x, windows.window[0].y - 56.0f);
            MenuDrawTextCell(D_00237B80, 1, windows.window[0].x + 48.0f, (windows.window[0].y - 48.0f) - 4.0f);
            MenuDrawTextCell(D_00237B80, 2, windows.window[0].x + 24.0f, windows.window[0].y);
            MenuDrawCell(gMenuArrowAnim, 2, (who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f));
            MenuDrawCell(gMenuMemberMarkAnim, state, screen->members.window.x, screen->members.window.y - 48.0f);
            MenuDrawCell(gMenuMemberLabelAnim, state, screen->members.window.x + 32.0f, screen->members.window.y - 48.0f);
            MenuDrawMemberLevel(id, screen->members.window.x + 24.0f, screen->members.window.y);
            MenuDrawMemberAilments(m, screen->members.window.x + 24.0f, screen->members.window.y + 72.0f);
            break;
        case 0x1100:
            MenuDrawScreenIcon(1, 32.0f, 40.0f);
            MenuDrawTextCell(D_00237B80, 1, 70.0f, 44.0f);
            if (gMenuMemberCount > 1) {
            MenuDrawCell(gMenuArrowAnim, 0, (screen->skills.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->skills.window.y - 56.0f);
            MenuDrawCell(gMenuArrowAnim, 1, (screen->skills.window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->skills.window.y - 56.0f);
        }
            place.mode = 0;
            place.x = screen->skills.window.x;
            place.y = screen->skills.window.y;
            MenuDrawMemberFace(&place, state, who, m->level);
            MenuDrawMemberLevel(id, screen->skills.window.x + 120.0f, windows.window[1].y);
            MenuDrawMemberAilments(m, screen->skills.window.x + 120.0f, windows.window[1].y + 72.0f);
            if (row >= 6) {
            MenuDrawItemIconName(m->egg, 2, screen->list.window.x, screen->list.window.y + 1.0f);
        } else {
            MenuDrawTextCell(D_00237B80, 2, screen->list.window.x + 32.0f, screen->list.window.y + 1.0f);
        }
            if (row >= 6) {
            sprite.p.x = (screen->list.window.x + 216.0f) + 12.0f;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuDigitAnim;
            sprite.p.y = screen->list.window.y + 1.0f;
            MenuDrawNumber(row / 6, &sprite, -16.0f, 1, 2);
            DrawSprite2D(&sprite, 12, -16.0f, 0x22);
            MenuDrawNumber(3, &sprite, -16.0f, 1, 2);
        }
            do {
        }
        while (0);
            place.x = screen->list.window.x;
            if (row >= 6) {
            for (i = 0; i < 6; i++) {
                place.name = i + 3;
                place.y = ((screen->list.window.y + 48.0f) + (i * 40.0f)) - 4.0f;
                MenuDrawBookSkillRow(&place, m->egg, (((row - 6) / 6) * 6) + i, id);
            }
        } else {
            for (i = 0; i < 6; i++) {
                place.name = i + 3;
                place.y = ((screen->list.window.y + 48.0f) + (i * 40.0f)) - 4.0f;
                MenuDrawMemberSkillRow(&place, id, i);
            }
        }
            MenuDrawHighlightBar(screen->list.window.width, 0x28, screen->list.window.x, ((screen->list.window.y + 48.0f) + ((row % 6) * 40.0f)) - 4.0f);
            do {
        }
        while (0);
            if (row >= 6) {
            MenuDrawCell(gMenuArrowAnim, 4, (screen->list.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->list.window.y + (screen->list.window.width / 2));
        }
            if ((m->egg != 0) && ((row / 6) < 3)) {
            MenuDrawCell(gMenuArrowAnim, 5, (screen->list.window.x + screen->list.window.width) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->list.window.y + (screen->list.window.width / 2));
        }
            MenuDrawDescriptionText();
            if (gMenuRedrawFlags & 0x40) {
            Row *entry = &gMemberSkillTable[id + 1];
            gMenuRedrawFlags &= ~0x40;
            if (row >= 6) {
                MenuDrawSlotSkillHelp(m->egg, row - 6);
            } else {
                MenuDrawSkillName(entry->slots[row].unk0, entry->slots[row].unk2);
            }
        } else
            if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x80)) | 0x40;
        }
            break;
        case 0x1110:
        case 0x1120:
            MenuDrawCell(gMenuMemberMarkAnim, state, windows.window[4].x, windows.window[4].y - 48.0f);
            MenuDrawCell(gMenuMemberLabelAnim, state, windows.window[4].x + 32.0f, windows.window[4].y - 48.0f);
            place.x = windows.window[4].x;
            place.y = windows.window[4].y;
            place.name = 2;
            MenuDrawBookSkillRow(&place, m->egg, row - 6, id);
            MenuDrawCell(gMenuMemberMarkAnim, state2, screen->members.window.x, screen->members.window.y - 48.0f);
            MenuDrawCell(gMenuMemberLabelAnim, state2, screen->members.window.x + 32.0f, screen->members.window.y - 48.0f);
            MenuDrawMemberLevel(id2, screen->members.window.x + 24.0f, screen->members.window.y);
            MenuDrawMemberAilments(m2, screen->members.window.x + 24.0f, screen->members.window.y + 72.0f);
            MenuDrawCell(gMenuArrowAnim, 2, (other * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f));
            if (gMenuPage == 0x1120) {
            for (i = 0; i < gMenuMemberCount; i++) {
                if (i != other) {
                    MenuDrawCell(gMenuArrowAnim, 2, (i * 148.0f) + 40.0f, 120.0f);
                }
            }
        } else {
            MenuDrawTextCell(D_00237B80, 2, windows.window[6].x + 24.0f, windows.window[6].y);
        }
            break;
    }
}
