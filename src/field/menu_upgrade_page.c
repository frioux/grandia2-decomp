/* Menu: the page that raises skill and magic levels. */
#include "common.h"
#include "field_member.h"
#include "field_skill.h"
#include "field_item.h"
#include "field_menu_state.h"
#include "field_draw.h"
#include "slots.h"

#define sysMemcpy ((s32 (*)(void *, void *, s32))*(s32 *)memcpySlot)
#define SWAY __builtin_fabsf(gMenuFrame % 24 - 12.0f)

typedef struct {
    MenuWindow windows[7];
} UpgradePageWindows;

typedef struct {
    s32 column[3];
} UpgradeColumns;

/* a record of the skill file, as far as the page reads it */
typedef struct {
    u8 unk0[0x17];
    s8 kind;
    u8 unk18[0x54];
} SkillRecord;

typedef struct {
    u16 mark;
    u16 pad;
} Mark;

typedef union {
    struct {
        f32 x;
        f32 y;
        u16 name;
        s16 mode;
        u16 mark;
    } p;
    u8 pad[0x80];
} Place;

extern UpgradePageWindows gMenuUpgradeWindowPlaces;
extern s32 gMenuMembers[];
extern MovingWindow *gMovingWindows;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuUpgradeTextAnim[];
extern UpgradeColumns gMenuUpgradeIcons;
extern SkillRecord *gSkillTable;
extern ItemRecord *gItemTable;
extern u16 gMenuPage;
extern s32 gMenuUpgradeLastPage;
extern s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
extern void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawWindowDivider(MenuWindow *window, s32 style);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);
extern UpgradePageWindows D_002406D0;
extern s32 gMenuMemberCount;
extern s32 gMenuMemberStates[];
extern u32 gMenuRedrawFlags;
extern s32 gMenuFrame;
extern s32 gMenuListedItemIds[];
extern s32 gMenuListedItemMembers[];
extern s32 gMenuListedItemCount;
extern s32 gOwnedSetSkillIds[];
extern Mark gMenuSetSkillMarks[][8];
extern s32 gOwnedSetSkillCount;
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern s32 EvtScnrFlagGet(s32 flag);
extern void MenuDrawItemHelp(s32 item, s32 value);
extern void MenuDrawSlotSkillHelp(s32 item, s32 index);
extern void MenuDrawSkillName(s8 id, u16 level);
extern void MenuDrawSetSkillName(s32 item, s32 index);
extern void MenuDrawDescriptionText(void);
extern void MenuDrawMemberFace(Place *place, s32 state, s32 who, s32 level);
extern void MenuDrawMemberLevel(s32 member, f32 x, f32 y);
extern void MenuDrawMemberAilments(SaveMember *member, f32 x, f32 y);
extern void MenuDrawItemLine(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawItemIconName(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawMemberSkillRow(Place *place, s32 member, s32 slot);
extern void MenuDrawSetSkillRow(Place *place, s32 id, s32 level);
extern void MenuDrawBookSkillRow(Place *place, s32 egg, s32 index, s32 member);
extern void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);
extern void MenuDrawRainbowCursor(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern s32 SkillBookLevelTotal(s32 item);
extern s32 SetSkillBookLevelTotal(s32 item);

/* the windows of the page that raises skill and magic levels */
void MenuUpgradeDrawWindows(void) {
    UpgradePageWindows layout = gMenuUpgradeWindowPlaces;
    NJS_SPRITE sprite;
    MovingWindow moving;
    MovingWindow *windows = gMovingWindows;
    MemberSkillSet *set = gMemberSkillTable;
    SkillRecord *info = gSkillTable;
    s32 line = gMenuState.upgrade.slot;
    UpgradeColumns icons = gMenuUpgradeIcons;
    s32 member;
    s32 i;

    member = gMenuMembers[gMenuState.upgrade.member];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuUpgradeTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if ((gMenuPage != 0x4000) || (gMenuUpgradeLastPage != 0x4000)) {
        MenuDrawScreenIcon(4, 32.0f, 40.0f);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 1, 70.0f, 44.0f);
    }
    gMenuUpgradeLastPage = gMenuPage;
    sprite.tlist = &gMenuTexList;
    if ((gMenuPage & 0xF0) == 0) {
        sprite.tanim = gMenuUpgradeTextAnim;
        sprite.p.x = 70.0f;
        sprite.p.y = 48.0f;
        for (i = 0; i < 3; i++) {
            sprite.p.x = (i * 48) + 328.0f;
            DrawSprite2D(&sprite, icons.column[i] + 2, -16.0f, 0x22);
        }
    }
    switch (gMenuPage) {
        case 0x4010: {
            set += member + 1;
            info += set->skill[line].skill;
            if (ScriptVarCompare(1, 8, set->skill[line].unlock, 3) != 0) {
                MenuDrawSkillKindIcon(info->kind, 40.0f, 408.0f);
            }
            sysMemcpy(&moving, &windows[1], sizeof(MovingWindow));
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            break;
        }
        case 0x4110:
            sysMemcpy(&moving, &windows[1], sizeof(MovingWindow));
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            sysMemcpy(&moving, &windows[2], sizeof(MovingWindow));
            moving.window.y += 64.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            break;
        case 0x4000:
        case 0x4100:
        case 0x4200:
            MenuDrawWindow(&layout.windows[0], 0);
            MenuDrawWindowDivider(&layout.windows[3], 0);
            break;
        case 0x4210:
            sysMemcpy(&moving, &windows[1], sizeof(MovingWindow));
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            sysMemcpy(&moving, &windows[2], sizeof(MovingWindow));
            moving.window.y += 64.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            break;
    }
}

/* the page's heading */
void MenuUpgradeDrawTitle(void) {
    MenuDrawScreenIcon(4, 32.0f, 40.0f);
    MenuDrawTextCell(gMenuUpgradeTextAnim, 1, 70.0f, 44.0f);
}

/* the page that raises skill and magic levels */
void MenuUpgradeDrawPage(void) {
    NJS_SPRITE sprite;
    UpgradePageWindows windows = D_002406D0;
    Place place;
    SaveMember *member = gMembers;
    ItemRecord *items = gItemTable;
    SkillBook *teach = gSkillBookTable;
    SkillRecord *spells = gSkillTable;
    s32 caster = gMenuState.upgrade.member;
    s32 row = gMenuState.upgrade.slot;
    s32 entry = gMenuState.upgrade.set;
    s32 slot = gMenuState.upgrade.skill;
    s32 egg = gMenuState.upgrade.item;
    s32 spell = gMenuState.upgrade.part;
    s32 state;
    s32 page = spell / 6;
    s32 id = gMenuMembers[caster];
    MovingWindow *screen = gMovingWindows;
    UpgradeColumns columns = gMenuUpgradeIcons;
    s32 i;
    s32 j;
    s32 total;
    s32 element;

    state = gMenuMemberStates[caster];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuUpgradeTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;

    if (!(gMenuPage & 0xF0)) {
        MenuDrawCell(columns.column[(gMenuPage & 0xF00) >> 8] * 48 + 328.0f - 24.0f - SWAY, 48.0f, gMenuArrowAnim, 0);
        MenuDrawCell(columns.column[(gMenuPage & 0xF00) >> 8] * 48 + 328.0f + 24.0f + SWAY, 48.0f, gMenuArrowAnim, 1);
    }
    switch (gMenuPage) {
    case 0x4000:
        MenuDrawTextCell(gMenuUpgradeTextAnim, 5, windows.windows[0].x + 24.0f, windows.windows[0].y + 1.0f);
        if (EvtScnrFlagGet(0x8DF)) {
            member = gMembers;
            member += gMenuMembers[0];
            place.p.x = windows.windows[0].x + 24.0f + 0.0f;
            place.p.y = windows.windows[0].y + 48.0f;
            place.p.mode = -1;
            MenuDrawMemberFace(&place, 0, caster, member->level);
        } else {
            for (i = 0; i < gMenuMemberCount; i++) {
                member = gMembers;
                id = gMenuMembers[i];
                member += id;
                place.p.x = windows.windows[0].x + 24.0f + i * 120;
                place.p.y = windows.windows[0].y + 48.0f;
                place.p.mode = -1;
                MenuDrawMemberFace(&place, id, i, member->level);
            }
        }
        MenuDrawRainbowCursor(100, 100, windows.windows[0].x + 24.0f + caster * 120 - 4.0f, windows.windows[0].y + 48.0f - 4.0f);
        break;
    case 0x4010:
        member = gMembers;
        member += id;
        MenuDrawTextCell(gMenuUpgradeTextAnim, 11, screen[1].window.x + 24.0f, screen[1].window.y + 1.0f);
        place.p.x = screen[0].window.x;
        place.p.mode = 0;
        place.p.y = screen[0].window.y;
        if (EvtScnrFlagGet(0x8DF)) {
            MenuDrawMemberFace(&place, gMenuMembers[0], caster, member->level);
        } else if (gMenuRedrawFlags & 2) {
            MenuDrawMemberFace(&place, state, caster + 4, member->level);
        } else {
            MenuDrawMemberFace(&place, state, caster, member->level);
        }
        MenuDrawMemberLevel(id, screen[0].window.x + 120.0f, windows.windows[2].y);
        MenuDrawMemberAilments(member, screen[0].window.x + 120.0f, windows.windows[2].y + 72.0f);
        place.p.x = screen[1].window.x;
        place.p.name = 4;
        place.p.y = screen[1].window.y + 48.0f;
        for (i = 0; i < 6; i++) {
            MenuDrawMemberSkillRow(&place, id, i);
            place.p.y += 40.0f;
            place.p.name++;
        }
        MenuDrawHighlightBar(screen[1].window.x, screen[1].window.y + 48.0f + row * 40.0f, screen[1].window.width, 40);
        if (gMenuMemberCount > 1) {
            MenuDrawCell(screen[0].window.x - 24.0f - SWAY, screen[0].window.y - 56.0f, gMenuArrowAnim, 0);
            MenuDrawCell(screen[0].window.x + 96.0f + SWAY, screen[0].window.y - 56.0f, gMenuArrowAnim, 1);
        }
        MenuDrawDescriptionText();
        if (gMenuRedrawFlags & 0x40) {
            MemberSkillSet *casts = gMemberSkillTable;

            casts += id + 1;
            gMenuRedrawFlags &= ~0x40;
            MenuDrawSkillName(casts->skill[row].skill, casts->skill[row].unlock);
        } else if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags &= ~0x80;
            gMenuRedrawFlags |= 0x40;
        }
        break;
    case 0x4100:
        MenuDrawTextCell(gMenuUpgradeTextAnim, 5, windows.windows[0].x + 24.0f, windows.windows[0].y + 1.0f);
        if (gOwnedSetSkillCount != 0) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 2; j++) {
                    if (gOwnedSetSkillIds[i * 2 + j] != 0) {
                        MenuDrawItemLine(gOwnedSetSkillIds[i * 2 + j], i * 2 + 4 + j, windows.windows[0].x + 24.0f + j * 240.0f, windows.windows[0].y + 48.0f + i * 24.0f - 4.0f);
                    }
                }
            }
            MenuDrawHighlightBar(windows.windows[0].x + 24.0f + (entry & 1) * 240.0f, windows.windows[0].y + 48.0f + entry / 2 * 24.0f - 4.0f, 0xE0, 24);
        }
        break;
    case 0x4110:
        MenuDrawTextCell(gMenuUpgradeTextAnim, 11, screen[1].window.x + 24.0f, screen[1].window.y);
        MenuDrawItemLine(gOwnedSetSkillIds[entry], 2, screen[2].window.x + 24.0f, screen[2].window.y);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 9, screen[2].window.x + 24.0f, screen[2].window.y + 24.0f);
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        sprite.p.x = screen[2].window.x + 168.0f;
        sprite.p.y = screen[2].window.y + 24.0f;
        MenuDrawNumber(SetSkillBookLevelTotal(gOwnedSetSkillIds[entry]), &sprite, -16.0f, 1, 2);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 7, screen[2].window.x + 12.0f, screen[2].window.y + 72.0f - 2.0f);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 8, screen[2].window.x + 12.0f, screen[2].window.y + 96.0f - 2.0f);
        place.p.x = screen[1].window.x;
        place.p.y = screen[1].window.y + 48.0f - 4.0f;
        place.p.name = 4;
        place.p.mode = 2;
        for (i = 0; i < 6; i++) {
            place.p.mark = gMenuSetSkillMarks[entry][i].mark;
            MenuDrawSetSkillRow(&place, gOwnedSetSkillIds[entry], i);
            place.p.y += 40.0f;
            place.p.name++;
        }
        MenuDrawHighlightBar(screen[1].window.x, screen[1].window.y + 48.0f + slot % 6 * 40.0f - 4.0f, screen[1].window.width, 40);
        if (gOwnedSetSkillCount > 1) {
            MenuDrawCell(screen[2].window.x - 24.0f - SWAY, screen[2].window.y, gMenuArrowAnim, 0);
            MenuDrawCell(screen[2].window.x + 264.0f - 12.0f + SWAY, screen[2].window.y, gMenuArrowAnim, 1);
        }
        MenuDrawSkillKindIcon(16, 40.0f, 408.0f);
        MenuDrawDescriptionText();
        if (gMenuRedrawFlags & 0x40) {
            gMenuRedrawFlags &= ~0x40;
            MenuDrawItemHelp(gOwnedSetSkillIds[entry], 14);
            MenuDrawSetSkillName(gOwnedSetSkillIds[entry], slot);
        } else if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags &= ~0x80;
            gMenuRedrawFlags |= 0x40;
        }
        break;
    case 0x4200:
        MenuDrawTextCell(gMenuUpgradeTextAnim, 5, windows.windows[0].x + 24.0f, windows.windows[0].y + 1.0f);
        if (gMenuListedItemCount != 0) {
            sprite.tlist = &gMenuTexList;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 2 && j + i * 2 < gMenuListedItemCount; j++) {
                    MenuDrawItemIconName(gMenuListedItemIds[j + i * 2], j + 4 + i * 2, windows.windows[0].x + 24.0f + j * 240, windows.windows[0].y + 48.0f + i * 24 - 4.0f);
                }
            }
            MenuDrawHighlightBar(windows.windows[0].x + 24.0f + (egg & 1) * 240.0f, windows.windows[0].y + 48.0f + egg / 2 * 24.0f - 4.0f, 0xE0, 24);
        }
        break;
    case 0x4210:
        items += gMenuListedItemIds[egg];
        if (items->equip != -1) {
            teach += ((ItemEquipData *) ((u8 *) gItemTable + items->equip))->effect;
            spells += teach->skill[spell].skill;
            total = 0;
            for (i = 0; i < 18; i++) {
                total += teach->skill[i].rank;
            }
            if (total >= teach->skill[spell].limit) {
                MenuDrawSkillKindIcon(spells->kind, 40.0f, 408.0f);
            }
        }
        gMenuUpgradeTextAnim[11].texid = 15;
        for (i = 0; i < 3; i++) {
            MenuDrawTextCell(gMenuUpgradeTextAnim, 11, screen[1].window.x + 12.0f + i * 96.0f, screen[1].window.y + 1.0f);
            gMenuUpgradeTextAnim[11].texid++;
        }
        gMenuUpgradeTextAnim[11].texid = 15;
        MenuDrawHighlightBar(screen[1].window.x + 12.0f + spell / 6 * 96, screen[1].window.y + 1.0f, 72, 24);
        MenuDrawItemIconName(gMenuListedItemIds[egg], 2, screen[2].window.x + 24.0f, screen[2].window.y);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 9, screen[2].window.x + 24.0f, screen[2].window.y + 24.0f);
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        sprite.p.x = screen[2].window.x + 168.0f;
        sprite.p.y = screen[2].window.y + 24.0f;
        MenuDrawNumber(SkillBookLevelTotal(gMenuListedItemIds[egg]), &sprite, -16.0f, 1, 2);
        element = gMenuListedItemMembers[egg];
        if (element != -1) {
            if (element >= 7) {
                MenuDrawCell(screen[2].window.x + 216.0f, screen[2].window.y + 24.0f, gMenuMemberMarkAnim, 0);
            } else if (element == 6) {
                MenuDrawCell(screen[2].window.x + 216.0f, screen[2].window.y + 24.0f, gMenuMemberMarkAnim, 3);
            } else {
                MenuDrawCell(screen[2].window.x + 216.0f, screen[2].window.y + 24.0f, gMenuMemberMarkAnim, element);
            }
        }
        MenuDrawTextCell(gMenuUpgradeTextAnim, 7, screen[2].window.x + 12.0f, screen[2].window.y + 72.0f - 2.0f);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 8, screen[2].window.x + 12.0f, screen[2].window.y + 96.0f - 2.0f);
        if (gMenuListedItemCount > 1) {
            MenuDrawCell(screen[2].window.x - 24.0f - SWAY, screen[2].window.y, gMenuArrowAnim, 0);
            MenuDrawCell(screen[2].window.x + 264.0f - 12.0f + SWAY, screen[2].window.y, gMenuArrowAnim, 1);
        }
        place.p.x = screen[1].window.x;
        place.p.y = screen[1].window.y + 48.0f - 4.0f;
        place.p.name = 4;
        for (i = 0; i < 6; i++) {
            if (i + page * 6 < 18) {
                MenuDrawBookSkillRow(&place, gMenuListedItemIds[egg], i + page * 6, id);
                place.p.y += 40.0f;
                place.p.name++;
            }
        }
        MenuDrawHighlightBar(screen[1].window.x, screen[1].window.y + 48.0f + spell % 6 * 40.0f - 4.0f, screen[1].window.width, 40);
        sprite.tanim = gMenuArrowAnim;
        if (spell >= 6) {
            sprite.p.x = screen[1].window.x - 24.0f - SWAY;
            sprite.p.y = screen[1].window.y + 144.0f;
            DrawSprite2D(&sprite, 4, -14.9f, 0x22);
        }
        if ((spell / 6 + 1) * 6 < 18) {
            sprite.p.x = screen[1].window.x + 264.0f + SWAY;
            sprite.p.y = screen[1].window.y + 144.0f;
            DrawSprite2D(&sprite, 5, -14.9f, 0x22);
        }
        MenuDrawDescriptionText();
        if (gMenuRedrawFlags & 0x40) {
            gMenuRedrawFlags &= ~0x40;
            MenuDrawItemHelp(gMenuListedItemIds[egg], 14);
            MenuDrawSlotSkillHelp(gMenuListedItemIds[egg], spell);
        } else if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags &= ~0x80;
            gMenuRedrawFlags |= 0x40;
        }
        break;
    }
}
