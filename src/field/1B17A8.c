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
    u8 pad13[0x59];
} Member;

typedef struct {
    u8 pad0[0x1A];
    u8 block;
    u8 pad1B[0x29];
    u32 tree;
    u8 pad48[8];
} Item;

typedef struct {
    s8 spell;
    s8 level;
    s16 need;
} Teach;

typedef struct {
    Teach magic[18];
} Book;

typedef struct {
    u8 pad0[0x17];
    s8 text;
    u8 pad18[0x54];
} Spell;

typedef struct {
    s8 id;
    u8 pad1;
    u16 level;
} Cast;

typedef struct {
    Cast skill[6];
} Casts;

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

typedef struct {
    s32 column[3];
} Columns;

extern Windows gMenuUpgradeDrawWindowPlaces;
extern Columns gMenuUpgradeIcons;
extern s32 gMenuState[];
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern u32 gMenuRedrawFlags;
extern s32 gMenuFrame;
extern Member *gMembers;
extern Item *gItemTable;
extern Book *gSkillBookTable;
extern Spell *gSkillTable;
extern Casts *gMemberSkillTable;
extern Screen *gMovingWindows;
extern u16 gMenuPage;
extern s32 gMenuListedItemIds[];
extern s32 gMenuListedItemMembers[];
extern s32 gMenuListedItemCount;
extern s32 gOwnedSetSkillIds[];
extern Mark gMenuSetSkillMarks[][8];
extern s32 gOwnedSetSkillCount;
extern NJS_TEXANIM gMenuUpgradeTextAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern s32 EvtScnrFlagGet(s32 flag);
extern void MenuDrawItemHelp(s32 item, s32 value);
extern void MenuDrawSlotSkillHelp(s32 item, s32 index);
extern void MenuDrawSkillName(s8 id, u16 level);
extern void MenuDrawSetSkillName(s32 item, s32 index);
extern void MenuDrawDescriptionText(void);
extern void MenuDrawMemberFace(Place *place, s32 state, s32 who, s32 level);
extern void MenuDrawMemberLevel(s32 member, f32 x, f32 y);
extern void MenuDrawMemberAilments(Member *member, f32 x, f32 y);
extern void MenuDrawItemLine(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawItemIconName(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawMemberSkillRow(Place *place, s32 member, s32 slot);
extern void MenuDrawSetSkillRow(Place *place, s32 id, s32 level);
extern void MenuDrawBookSkillRow(Place *place, s32 egg, s32 index, s32 member);
extern void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);
extern void MenuDrawRainbowCursor(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern s32 SkillBookLevelTotal(s32 item);
extern s32 SetSkillBookLevelTotal(s32 item);

/* how far the arrows sway sideways in this frame */
#define SWAY __builtin_fabsf(gMenuFrame % 24 - 12.0f)

void MenuUpgradeDrawPage(void) {
    NJS_SPRITE sprite;
    Windows windows = gMenuUpgradeDrawWindowPlaces;
    Place place;
    Member *member = gMembers;
    Item *items = gItemTable;
    Book *teach = gSkillBookTable;
    Spell *spells = gSkillTable;
    s32 caster = gMenuState[0x60 / 4];
    s32 row = gMenuState[0x64 / 4];
    s32 entry = gMenuState[0x68 / 4];
    s32 slot = gMenuState[0x6C / 4];
    s32 egg = gMenuState[0x70 / 4];
    s32 spell = gMenuState[0x74 / 4];
    s32 state;
    s32 page = spell / 6;
    s32 id = gMenuMembers[caster];
    Screen *screen = gMovingWindows;
    Columns columns = gMenuUpgradeIcons;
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
        MenuDrawTextCell(gMenuUpgradeTextAnim, 5, windows.window[0].x + 24.0f, windows.window[0].y + 1.0f);
        if (EvtScnrFlagGet(0x8DF)) {
            member = gMembers;
            member += gMenuMembers[0];
            place.p.x = windows.window[0].x + 24.0f + 0.0f;
            place.p.y = windows.window[0].y + 48.0f;
            place.p.mode = -1;
            MenuDrawMemberFace(&place, 0, caster, member->level);
        } else {
            for (i = 0; i < gMenuMemberCount; i++) {
                member = gMembers;
                id = gMenuMembers[i];
                member += id;
                place.p.x = windows.window[0].x + 24.0f + i * 120;
                place.p.y = windows.window[0].y + 48.0f;
                place.p.mode = -1;
                MenuDrawMemberFace(&place, id, i, member->level);
            }
        }
        MenuDrawRainbowCursor(100, 100, windows.window[0].x + 24.0f + caster * 120 - 4.0f, windows.window[0].y + 48.0f - 4.0f);
        break;
    case 0x4010:
        member = gMembers;
        member += id;
        MenuDrawTextCell(gMenuUpgradeTextAnim, 11, screen->skills.window.x + 24.0f, screen->skills.window.y + 1.0f);
        place.p.x = screen->members.window.x;
        place.p.mode = 0;
        place.p.y = screen->members.window.y;
        if (EvtScnrFlagGet(0x8DF)) {
            MenuDrawMemberFace(&place, gMenuMembers[0], caster, member->level);
        } else if (gMenuRedrawFlags & 2) {
            MenuDrawMemberFace(&place, state, caster + 4, member->level);
        } else {
            MenuDrawMemberFace(&place, state, caster, member->level);
        }
        MenuDrawMemberLevel(id, screen->members.window.x + 120.0f, windows.window[2].y);
        MenuDrawMemberAilments(member, screen->members.window.x + 120.0f, windows.window[2].y + 72.0f);
        place.p.x = screen->skills.window.x;
        place.p.name = 4;
        place.p.y = screen->skills.window.y + 48.0f;
        for (i = 0; i < 6; i++) {
            MenuDrawMemberSkillRow(&place, id, i);
            place.p.y += 40.0f;
            place.p.name++;
        }
        MenuDrawHighlightBar(screen->skills.window.x, screen->skills.window.y + 48.0f + row * 40.0f, screen->skills.window.width, 40);
        if (gMenuMemberCount > 1) {
            MenuDrawCell(screen->members.window.x - 24.0f - SWAY, screen->members.window.y - 56.0f, gMenuArrowAnim, 0);
            MenuDrawCell(screen->members.window.x + 96.0f + SWAY, screen->members.window.y - 56.0f, gMenuArrowAnim, 1);
        }
        MenuDrawDescriptionText();
        if (gMenuRedrawFlags & 0x40) {
            Casts *casts = gMemberSkillTable;

            casts += id + 1;
            gMenuRedrawFlags &= ~0x40;
            MenuDrawSkillName(casts->skill[row].id, casts->skill[row].level);
        } else if (gMenuRedrawFlags & 0x80) {
            gMenuRedrawFlags &= ~0x80;
            gMenuRedrawFlags |= 0x40;
        }
        break;
    case 0x4100:
        MenuDrawTextCell(gMenuUpgradeTextAnim, 5, windows.window[0].x + 24.0f, windows.window[0].y + 1.0f);
        if (gOwnedSetSkillCount != 0) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 2; j++) {
                    if (gOwnedSetSkillIds[i * 2 + j] != 0) {
                        MenuDrawItemLine(gOwnedSetSkillIds[i * 2 + j], i * 2 + 4 + j, windows.window[0].x + 24.0f + j * 240.0f, windows.window[0].y + 48.0f + i * 24.0f - 4.0f);
                    }
                }
            }
            MenuDrawHighlightBar(windows.window[0].x + 24.0f + (entry & 1) * 240.0f, windows.window[0].y + 48.0f + entry / 2 * 24.0f - 4.0f, 0xE0, 24);
        }
        break;
    case 0x4110:
        MenuDrawTextCell(gMenuUpgradeTextAnim, 11, screen->skills.window.x + 24.0f, screen->skills.window.y);
        MenuDrawItemLine(gOwnedSetSkillIds[entry], 2, screen->list.window.x + 24.0f, screen->list.window.y);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 9, screen->list.window.x + 24.0f, screen->list.window.y + 24.0f);
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        sprite.p.x = screen->list.window.x + 168.0f;
        sprite.p.y = screen->list.window.y + 24.0f;
        MenuDrawNumber(SetSkillBookLevelTotal(gOwnedSetSkillIds[entry]), &sprite, -16.0f, 1, 2);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 7, screen->list.window.x + 12.0f, screen->list.window.y + 72.0f - 2.0f);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 8, screen->list.window.x + 12.0f, screen->list.window.y + 96.0f - 2.0f);
        place.p.x = screen->skills.window.x;
        place.p.y = screen->skills.window.y + 48.0f - 4.0f;
        place.p.name = 4;
        place.p.mode = 2;
        for (i = 0; i < 6; i++) {
            place.p.mark = gMenuSetSkillMarks[entry][i].mark;
            MenuDrawSetSkillRow(&place, gOwnedSetSkillIds[entry], i);
            place.p.y += 40.0f;
            place.p.name++;
        }
        MenuDrawHighlightBar(screen->skills.window.x, screen->skills.window.y + 48.0f + slot % 6 * 40.0f - 4.0f, screen->skills.window.width, 40);
        if (gOwnedSetSkillCount > 1) {
            MenuDrawCell(screen->list.window.x - 24.0f - SWAY, screen->list.window.y, gMenuArrowAnim, 0);
            MenuDrawCell(screen->list.window.x + 264.0f - 12.0f + SWAY, screen->list.window.y, gMenuArrowAnim, 1);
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
        MenuDrawTextCell(gMenuUpgradeTextAnim, 5, windows.window[0].x + 24.0f, windows.window[0].y + 1.0f);
        if (gMenuListedItemCount != 0) {
            sprite.tlist = &gMenuTexList;
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 2 && j + i * 2 < gMenuListedItemCount; j++) {
                    MenuDrawItemIconName(gMenuListedItemIds[j + i * 2], j + 4 + i * 2, windows.window[0].x + 24.0f + j * 240, windows.window[0].y + 48.0f + i * 24 - 4.0f);
                }
            }
            MenuDrawHighlightBar(windows.window[0].x + 24.0f + (egg & 1) * 240.0f, windows.window[0].y + 48.0f + egg / 2 * 24.0f - 4.0f, 0xE0, 24);
        }
        break;
    case 0x4210:
        items += gMenuListedItemIds[egg];
        if (items->tree != -1) {
            teach += ((Item *) ((u8 *) gItemTable + items->tree))->block;
            spells += teach->magic[spell].spell;
            total = 0;
            for (i = 0; i < 18; i++) {
                total += teach->magic[i].level;
            }
            if (total >= teach->magic[spell].need) {
                MenuDrawSkillKindIcon(spells->text, 40.0f, 408.0f);
            }
        }
        gMenuUpgradeTextAnim[11].texid = 15;
        for (i = 0; i < 3; i++) {
            MenuDrawTextCell(gMenuUpgradeTextAnim, 11, screen->skills.window.x + 12.0f + i * 96.0f, screen->skills.window.y + 1.0f);
            gMenuUpgradeTextAnim[11].texid++;
        }
        gMenuUpgradeTextAnim[11].texid = 15;
        MenuDrawHighlightBar(screen->skills.window.x + 12.0f + spell / 6 * 96, screen->skills.window.y + 1.0f, 72, 24);
        MenuDrawItemIconName(gMenuListedItemIds[egg], 2, screen->list.window.x + 24.0f, screen->list.window.y);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 9, screen->list.window.x + 24.0f, screen->list.window.y + 24.0f);
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        sprite.p.x = screen->list.window.x + 168.0f;
        sprite.p.y = screen->list.window.y + 24.0f;
        MenuDrawNumber(SkillBookLevelTotal(gMenuListedItemIds[egg]), &sprite, -16.0f, 1, 2);
        element = gMenuListedItemMembers[egg];
        if (element != -1) {
            if (element >= 7) {
                MenuDrawCell(screen->list.window.x + 216.0f, screen->list.window.y + 24.0f, gMenuMemberMarkAnim, 0);
            } else if (element == 6) {
                MenuDrawCell(screen->list.window.x + 216.0f, screen->list.window.y + 24.0f, gMenuMemberMarkAnim, 3);
            } else {
                MenuDrawCell(screen->list.window.x + 216.0f, screen->list.window.y + 24.0f, gMenuMemberMarkAnim, element);
            }
        }
        MenuDrawTextCell(gMenuUpgradeTextAnim, 7, screen->list.window.x + 12.0f, screen->list.window.y + 72.0f - 2.0f);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 8, screen->list.window.x + 12.0f, screen->list.window.y + 96.0f - 2.0f);
        if (gMenuListedItemCount > 1) {
            MenuDrawCell(screen->list.window.x - 24.0f - SWAY, screen->list.window.y, gMenuArrowAnim, 0);
            MenuDrawCell(screen->list.window.x + 264.0f - 12.0f + SWAY, screen->list.window.y, gMenuArrowAnim, 1);
        }
        place.p.x = screen->skills.window.x;
        place.p.y = screen->skills.window.y + 48.0f - 4.0f;
        place.p.name = 4;
        for (i = 0; i < 6; i++) {
            if (i + page * 6 < 18) {
                MenuDrawBookSkillRow(&place, gMenuListedItemIds[egg], i + page * 6, id);
                place.p.y += 40.0f;
                place.p.name++;
            }
        }
        MenuDrawHighlightBar(screen->skills.window.x, screen->skills.window.y + 48.0f + spell % 6 * 40.0f - 4.0f, screen->skills.window.width, 40);
        sprite.tanim = gMenuArrowAnim;
        if (spell >= 6) {
            sprite.p.x = screen->skills.window.x - 24.0f - SWAY;
            sprite.p.y = screen->skills.window.y + 144.0f;
            DrawSprite2D(&sprite, 4, -14.9f, 0x22);
        }
        if ((spell / 6 + 1) * 6 < 18) {
            sprite.p.x = screen->skills.window.x + 264.0f + SWAY;
            sprite.p.y = screen->skills.window.y + 144.0f;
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
