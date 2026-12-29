/* Menu: the skill page. */
#include "common.h"
#include "field_menu_state.h"
#include "field_skill.h"
#include "field_item.h"
#include "field_member.h"
#include "field_draw.h"
#include "slots.h"

#define sysMemcpy (*(void *(**)(void *, void *, s32))memcpySlot)

/* a record of the skill file, as far as the page reads it */
typedef struct {
    u8 unk0[0x17];
    s8 kind;
    u8 unk18[0x54];
} SkillRecord;

typedef struct {
    MenuWindow windows[7];
} SkillPageWindows;

typedef struct {
    f32 x;
    f32 y;
    u16 name;
    s16 mode;
} SpellPlace;

extern s32 gMenuMembers[];
extern const SkillPageWindows gMenuSkillWindowPlaces;
extern MovingWindow *gMovingWindows;
extern ItemRecord *gItemTable;
extern SkillRecord *gSkillTable;
extern u16 gMenuPage;
void MenuDrawHelpWindow(void);
void MenuDrawWindow(MenuWindow *window, s32 style);
void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);
void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
extern s32 gMenuMemberCount;
extern s32 gMenuMemberStates[];
extern u32 gMenuRedrawFlags;
extern s32 gMenuFrame;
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
extern void MenuDrawMemberAilments(f32 x, f32 y, SaveMember *member);
extern void MenuDrawItemIconName(f32 x, f32 y, s32 item, s32 count);
extern void MenuDrawMemberSkillRow(SpellPlace *place, s32 member, s32 slot);
extern void MenuDrawBookSkillRow(SpellPlace *place, s32 egg, s32 index, s32 member);
extern void MenuDrawTextCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawScreenIcon(f32 x, f32 y, s32 n);
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);
extern void MenuDrawNumber(f32 pri, s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits);

/* the windows of the skill page, and the skill's kind icon */
void MenuSkillDrawWindows(void) {
    SkillPageWindows layout = gMenuSkillWindowPlaces;
    MovingWindow moving;
    MovingWindow *panels = gMovingWindows;
    s32 index = gMenuState.skill.index;
    SaveMember *member = gMembers;
    s32 id = gMenuMembers[gMenuState.skill.member];

    member += id;
    if (gMenuPage != 0x1100) {
        MenuDrawHelpWindow();
    }
    switch (gMenuPage) {
    case 0x1000:
        MenuDrawWindow(&layout.windows[0], 0);
        break;
    case 0x1100:
        sysMemcpy(&moving, &panels[2], sizeof(MovingWindow));
        moving.window.height = 0;
        moving.window.y += 40.0f;
        MenuMovingWindowDrawDivider(&moving, 0);
        break;
    case 0x1110:
        MenuDrawWindow(&layout.windows[6], 0);
    case 0x1120:
        MenuDrawWindow(&layout.windows[4], 0);
        break;
    }
    if (gMenuPage != 0x1000) {
        ItemRecord *item = gItemTable;
        SkillBook *set = gSkillBookTable;
        SkillRecord *entry = gSkillTable;
        MemberSkillSet *row = gMemberSkillTable;
        u8 *base = (u8 *) item;

        if (member->equip[5] != 0 && index >= 6) {
            item += member->equip[5];
            if (item->equip != 0xFFFFFFFF) {
                s32 total = 0;
                s32 i;

                set += ((ItemEquipData *) (base + item->equip))->effect;
                entry += set->skill[index - 6].skill;
                for (i = 0; i < 18; i++) {
                    total += set->skill[i].rank;
                }
                if (total >= set->skill[index - 6].limit) {
                    MenuDrawSkillKindIcon(entry->kind, 40.0f, 408.0f);
                }
            }
        } else if (index < 6) {
            row += id + 1;
            entry += row->skill[index].skill;
            if (ScriptVarCompare(1, 8, row->skill[index].unlock, 3) != 0) {
                MenuDrawSkillKindIcon(entry->kind, 40.0f, 408.0f);
            }
        }
    }
}

/* the skill page: a member's skills and skill book, and passing a book on */
void MenuSkillDrawPage(void) {
    NJS_SPRITE sprite;
    SkillPageWindows windows = gMenuSkillWindowPlaces;
    SpellPlace place;
    s32 id2;
    s32 state2;
    SaveMember *m = gMembers;
    SaveMember *m2 = gMembers;
    s32 who = gMenuState.skill.member;
    MovingWindow *screen = gMovingWindows;
    MemberSkillSet *entry = gMemberSkillTable;
    s32 row;
    s32 other;
    s32 id;
    s32 state;
    s32 i;
    row = gMenuState.skill.index;
    other = gMenuState.skill.other;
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
            MenuDrawScreenIcon(windows.windows[0].x, windows.windows[0].y - 56.0f, 1);
            MenuDrawTextCell(windows.windows[0].x + 48.0f, (windows.windows[0].y - 48.0f) - 4.0f, gMenuSkillTextAnim, 1);
            MenuDrawTextCell(windows.windows[0].x + 24.0f, windows.windows[0].y, gMenuSkillTextAnim, 2);
            MenuDrawCell((who * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f), gMenuArrowAnim, 2);
            MenuDrawCell(screen[0].window.x, screen[0].window.y - 48.0f, gMenuMemberMarkAnim, state);
            MenuDrawCell(screen[0].window.x + 32.0f, screen[0].window.y - 48.0f, gMenuMemberLabelAnim, state);
            MenuDrawMemberLevel(screen[0].window.x + 24.0f, screen[0].window.y, id);
            MenuDrawMemberAilments(screen[0].window.x + 24.0f, screen[0].window.y + 72.0f, m);
            break;
        case 0x1100:
            MenuDrawScreenIcon(32.0f, 40.0f, 1);
            MenuDrawTextCell(70.0f, 44.0f, gMenuSkillTextAnim, 1);
            if (gMenuMemberCount > 1) {
            MenuDrawCell((screen[1].window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen[1].window.y - 56.0f, gMenuArrowAnim, 0);
            MenuDrawCell((screen[1].window.x + 96.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen[1].window.y - 56.0f, gMenuArrowAnim, 1);
        }
            place.mode = 0;
            place.x = screen[1].window.x;
            place.y = screen[1].window.y;
            MenuDrawMemberFace(&place, state, who, m->level);
            MenuDrawMemberLevel(screen[1].window.x + 120.0f, windows.windows[1].y, id);
            MenuDrawMemberAilments(screen[1].window.x + 120.0f, windows.windows[1].y + 72.0f, m);
            if (row >= 6) {
            MenuDrawItemIconName(screen[2].window.x, screen[2].window.y + 1.0f, m->equip[5], 2);
        } else {
            MenuDrawTextCell(screen[2].window.x + 32.0f, screen[2].window.y + 1.0f, gMenuSkillTextAnim, 2);
        }
            if (row >= 6) {
            sprite.p.x = (screen[2].window.x + 216.0f) + 12.0f;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuDigitAnim;
            sprite.p.y = screen[2].window.y + 1.0f;
            MenuDrawNumber(-16.0f, row / 6, &sprite, 1, 2);
            DrawSprite2D(&sprite, 12, -16.0f, 0x22);
            MenuDrawNumber(-16.0f, 3, &sprite, 1, 2);
        }
            place.x = screen[2].window.x;
            if (row >= 6) {
            for (i = 0; i < 6; i++) {
                place.name = i + 3;
                place.y = ((screen[2].window.y + 48.0f) + (i * 40.0f)) - 4.0f;
                MenuDrawBookSkillRow(&place, m->equip[5], (((row - 6) / 6) * 6) + i, id);
            }
        } else {
            for (i = 0; i < 6; i++) {
                place.name = i + 3;
                place.y = ((screen[2].window.y + 48.0f) + (i * 40.0f)) - 4.0f;
                MenuDrawMemberSkillRow(&place, id, i);
            }
        }
            MenuDrawHighlightBar(screen[2].window.x, ((screen[2].window.y + 48.0f) + ((row % 6) * 40.0f)) - 4.0f, screen[2].window.width, 0x28);
            if (row >= 6) {
            MenuDrawCell((screen[2].window.x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen[2].window.y + (screen[2].window.width / 2), gMenuArrowAnim, 4);
        }
            if ((m->equip[5] != 0) && ((row / 6) < 3)) {
            MenuDrawCell((screen[2].window.x + screen[2].window.width) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), screen[2].window.y + (screen[2].window.width / 2), gMenuArrowAnim, 5);
        }
            MenuDrawDescriptionText();
            if (gMenuRedrawFlags & 0x40) {
            entry = gMemberSkillTable;
            entry += id + 1;
            gMenuRedrawFlags &= ~0x40;
            if (row >= 6) {
                MenuDrawSlotSkillHelp(m->equip[5], row - 6);
            } else {
                MenuDrawSkillName(entry->skill[row].skill, entry->skill[row].unlock);
            }
        } else if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags = (gMenuRedrawFlags & (~0x80)) | 0x40;
        }
            break;
        case 0x1110:
        case 0x1120:
            MenuDrawCell(windows.windows[4].x, windows.windows[4].y - 48.0f, gMenuMemberMarkAnim, state);
            MenuDrawCell(windows.windows[4].x + 32.0f, windows.windows[4].y - 48.0f, gMenuMemberLabelAnim, state);
            place.x = windows.windows[4].x;
            place.y = windows.windows[4].y;
            place.name = 2;
            MenuDrawBookSkillRow(&place, m->equip[5], row - 6, id);
            MenuDrawCell(screen[0].window.x, screen[0].window.y - 48.0f, gMenuMemberMarkAnim, state2);
            MenuDrawCell(screen[0].window.x + 32.0f, screen[0].window.y - 48.0f, gMenuMemberLabelAnim, state2);
            MenuDrawMemberLevel(screen[0].window.x + 24.0f, screen[0].window.y, id2);
            MenuDrawMemberAilments(screen[0].window.x + 24.0f, screen[0].window.y + 72.0f, m2);
            MenuDrawCell((other * 148.0f) + 40.0f, 120.0f - __builtin_fabsf((gMenuFrame % 24) - 12.0f), gMenuArrowAnim, 2);
            if (gMenuPage == 0x1120) {
            for (i = 0; i < gMenuMemberCount; i++) {
                if (i != other) {
                    MenuDrawCell((i * 148.0f) + 40.0f, 120.0f, gMenuArrowAnim, 2);
                }
            }
        } else {
            MenuDrawTextCell(windows.windows[6].x + 24.0f, windows.windows[6].y, gMenuSkillTextAnim, 2);
        }
            break;
    }
}
