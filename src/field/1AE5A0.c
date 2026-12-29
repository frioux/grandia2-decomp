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
extern NJS_TEXANIM gMenuSkillTextAnim[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern void MenuDrawSlotSkillHelp(s16 id, s32 index);
extern void MenuDrawSkillName(s8 arg0, u16 arg1);
extern void MenuDrawDescriptionText(void);
extern void MenuDrawMemberFace(SpellPlace *place, s32 state, s32 member, s32 level);
extern void MenuDrawMemberLevel(f32 x, f32 y, s32 member);
extern void MenuDrawMemberAilments(f32 x, f32 y, Member *member);
extern void MenuDrawItemIconName(f32 x, f32 y, s32 item, s32 count);
extern void MenuDrawMemberSkillRow(SpellPlace *place, s32 member, s32 slot);
extern void MenuDrawBookSkillRow(SpellPlace *place, s32 egg, s32 index, s32 member);
extern void MenuDrawTextCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawScreenIcon(f32 x, f32 y, s32 n);
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);
extern void MenuDrawNumber(f32 pri, s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits);

void MenuSkillDrawPage(void) {
    NJS_SPRITE sprite;
    Windows windows = gMenuSkillWindowPlaces;
    SpellPlace place;
    s32 id2;
    s32 state2;
    Member *m = gMembers;
    Member *m2 = gMembers;
    s32 who = gMenuState[0x18 / 4];
    Screen *screen = gMovingWindows;
    Row *entry = gMemberSkillTable;
    s32 row;
    s32 other;
    s32 id;
    s32 state;
    s32 i;
    row = gMenuState[0x1C / 4];
    other = gMenuState[0x20 / 4];
    id = gMenuMembers[who];
    m += id;
    state = gMenuMemberStates[who];
    id2 = gMenuMembers[other];
    m2 += id2;
    state2 = gMenuMemberStates[other];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuSkillTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    switch (gMenuPage) {
        case 0x1000:
            MenuDrawScreenIcon(windows.window[0].x, windows.window[0].y - 56.0f, 1);
            MenuDrawTextCell(windows.window[0].x + 48.0f, (windows.window[0].y - 48.0f) - 4.0f, gMenuSkillTextAnim, 1);
            MenuDrawTextCell(windows.window[0].x + 24.0f, windows.window[0].y, gMenuSkillTextAnim, 2);
            MenuDrawCell((who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f), gMenuArrowAnim, 2);
            MenuDrawCell(screen->members.window.x, screen->members.window.y - 48.0f, gMenuMemberMarkAnim, state);
            MenuDrawCell(screen->members.window.x + 32.0f, screen->members.window.y - 48.0f, gMenuMemberLabelAnim, state);
            MenuDrawMemberLevel(screen->members.window.x + 24.0f, screen->members.window.y, id);
            MenuDrawMemberAilments(screen->members.window.x + 24.0f, screen->members.window.y + 72.0f, m);
            break;
        case 0x1100:
            MenuDrawScreenIcon(32.0f, 40.0f, 1);
            MenuDrawTextCell(70.0f, 44.0f, gMenuSkillTextAnim, 1);
            if (gMenuMemberCount > 1) {
            MenuDrawCell((screen->skills.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->skills.window.y - 56.0f, gMenuArrowAnim, 0);
            MenuDrawCell((screen->skills.window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->skills.window.y - 56.0f, gMenuArrowAnim, 1);
        }
            place.mode = 0;
            place.x = screen->skills.window.x;
            place.y = screen->skills.window.y;
            MenuDrawMemberFace(&place, state, who, m->level);
            MenuDrawMemberLevel(screen->skills.window.x + 120.0f, windows.window[1].y, id);
            MenuDrawMemberAilments(screen->skills.window.x + 120.0f, windows.window[1].y + 72.0f, m);
            if (row >= 6) {
            MenuDrawItemIconName(screen->list.window.x, screen->list.window.y + 1.0f, m->egg, 2);
        } else {
            MenuDrawTextCell(screen->list.window.x + 32.0f, screen->list.window.y + 1.0f, gMenuSkillTextAnim, 2);
        }
            if (row >= 6) {
            sprite.p.x = (screen->list.window.x + 216.0f) + 12.0f;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuDigitAnim;
            sprite.p.y = screen->list.window.y + 1.0f;
            MenuDrawNumber(-16.0f, row / 6, &sprite, 1, 2);
            DrawSprite2D(&sprite, 12, -16.0f, 0x22);
            MenuDrawNumber(-16.0f, 3, &sprite, 1, 2);
        }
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
            MenuDrawHighlightBar(screen->list.window.x, ((screen->list.window.y + 48.0f) + ((row % 6) * 40.0f)) - 4.0f, screen->list.window.width, 0x28);
            if (row >= 6) {
            MenuDrawCell((screen->list.window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->list.window.y + (screen->list.window.width / 2), gMenuArrowAnim, 4);
        }
            if ((m->egg != 0) && ((row / 6) < 3)) {
            MenuDrawCell((screen->list.window.x + screen->list.window.width) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen->list.window.y + (screen->list.window.width / 2), gMenuArrowAnim, 5);
        }
            MenuDrawDescriptionText();
            if (gMenuRedrawFlags & 0x40) {
            entry = gMemberSkillTable;
            entry += id + 1;
            gMenuRedrawFlags &= ~0x40;
            if (row >= 6) {
                MenuDrawSlotSkillHelp(m->egg, row - 6);
            } else {
                MenuDrawSkillName(entry->slots[row].unk0, entry->slots[row].unk2);
            }
        } else if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x80)) | 0x40;
        }
            break;
        case 0x1110:
        case 0x1120:
            MenuDrawCell(windows.window[4].x, windows.window[4].y - 48.0f, gMenuMemberMarkAnim, state);
            MenuDrawCell(windows.window[4].x + 32.0f, windows.window[4].y - 48.0f, gMenuMemberLabelAnim, state);
            place.x = windows.window[4].x;
            place.y = windows.window[4].y;
            place.name = 2;
            MenuDrawBookSkillRow(&place, m->egg, row - 6, id);
            MenuDrawCell(screen->members.window.x, screen->members.window.y - 48.0f, gMenuMemberMarkAnim, state2);
            MenuDrawCell(screen->members.window.x + 32.0f, screen->members.window.y - 48.0f, gMenuMemberLabelAnim, state2);
            MenuDrawMemberLevel(screen->members.window.x + 24.0f, screen->members.window.y, id2);
            MenuDrawMemberAilments(screen->members.window.x + 24.0f, screen->members.window.y + 72.0f, m2);
            MenuDrawCell((other * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f), gMenuArrowAnim, 2);
            if (gMenuPage == 0x1120) {
            for (i = 0; i < gMenuMemberCount; i++) {
                if (i != other) {
                    MenuDrawCell((i * 148.0f) + 40.0f, 120.0f, gMenuArrowAnim, 2);
                }
            }
        } else {
            MenuDrawTextCell(windows.window[6].x + 24.0f, windows.window[6].y, gMenuSkillTextAnim, 2);
        }
            break;
    }
}
