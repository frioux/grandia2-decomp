/* Menu: the tactics page. */
#include "common.h"
#include "field_menu_state.h"
#include "field_member.h"
#include "field_save.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    NJS_TEXANIM anim[7];
} Faces;

typedef struct {
    NJS_TEXANIM anim[12];
} MenuAnims;

typedef struct {
    s32 unk0[14];
} Unused;

typedef struct {
    NJS_TEXANIM cell[2];
} MenuTitleAnim;

extern Faces gMenuTacticsFaceAnims;
extern MenuAnims gMenuTacticsChoiceAnims;
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMenuTexList;
extern MovingWindow *gMovingWindows;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern u16 gMenuPage;
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);
extern Unused gMenuTacticsUnused;
extern s32 gMenuTacticsLastChosen;
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern const MenuTitleAnim gMenuTacticsTitleAnim;

void MenuTacticsDrawChoices(s32 chosen);

/* the whole party's tactic and each member's, then the choices */
void MenuTacticsDrawWindows(void) {
    NJS_SPRITE sprite;
    Faces faces = gMenuTacticsFaceAnims;
    MenuAnims anims = gMenuTacticsChoiceAnims;
    f32 pri[5];
    MovingWindow *window;
    SaveStatus *save;
    s32 cursor;
    s32 member;
    SaveMember *chara = gMembers;
    s32 i;

    cursor = gMenuState.tactics.who;
    save = gSaveData;
    window = gMovingWindows;
    njSetPaletteBankNumG(0x89000002, 0);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = anims.anim;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    sprite.ang = 0;
    if (window->window.state != 0) {
        MenuDrawHighlightBar(window->window.x + 96.0f, window->window.y + (cursor * 40), 128, 32);
        if (gMenuPage == 0x6000) {
            for (i = 0; i < 5; i++) {
                pri[i] = -16.0f;
            }
        } else {
            for (i = 0; i < 5; i++) {
                if (i == cursor) {
                    pri[i] = -16.0f;
                } else {
                    pri[i] = -35.0f;
                }
            }
        }
        sprite.tlist = &gMenuTexList;
        sprite.tanim = anims.anim;
        sprite.p.x = window->window.x + 24.0f;
        sprite.p.y = window->window.y + 0.0f;
        DrawSprite2D(&sprite, 11, pri[0], 0x22);
        sprite.p.x = window->window.x + 96.0f;
        sprite.p.y = window->window.y + 0.0f;
        DrawSprite2D(&sprite, (save->ai & 0xF) + 2, pri[0], 0x22);
        for (i = 0; i < gMenuMemberCount; i++) {
            member = gMenuMembers[i];
            chara = gMembers;
            chara += member;
            sprite.tanim = faces.anim;
            sprite.p.x = window->window.x;
            sprite.p.y = window->window.y + ((i + 1) * 40);
            sprite.tlist = &msgFaceTexList;
            faces.anim[member].texid = i;
            DrawSprite2D(&sprite, member, pri[i + 1], 0x22);
            sprite.p.x = window->window.x + 96.0f;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = anims.anim;
            sprite.p.y = window->window.y + ((i + 1) * 40);
            DrawSprite2D(&sprite, (chara->ai & 0xF) + 2, pri[i + 1], 0x22);
        }
    }
    switch (gMenuPage) {
        case 0x6000:
            MenuTacticsDrawChoices(0);
            break;
        case 0x6100:
            MenuTacticsDrawChoices(0x10);
            break;
        case 0x6110:
            MenuTacticsDrawChoices(0x11);
            break;
        case 0x6200:
            MenuTacticsDrawChoices(0x20);
            break;
    }
}

/* the title and the eight choices of one of the menu's screens */
void MenuTacticsDrawChoices(s32 chosen) {
    NJS_SPRITE sprite;
    Unused unused = gMenuTacticsUnused;
    MenuAnims anims = gMenuTacticsChoiceAnims;
    s32 current = gMenuState.tactics.row;
    MovingWindow *window = gMovingWindows;
    s32 i;
    s32 j;

    njSetPaletteBankNumG(0x89000002, 0);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = anims.anim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (chosen != 0 || gMenuTacticsLastChosen != 0) {
        MenuDrawScreenIcon(6, 32.0f, 40.0f);
        MenuDrawTextCell(anims.anim, 1, 70.0f, 44.0f);
    }
    if (window[1].window.state == 1 || window[1].frames != 0) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 4; i++) {
                if (current == j * 4 + i && (chosen == 0x11 || chosen == 0x20)) {
                    njSetPaletteBankNumG(0x89000002, 0);
                } else {
                    njSetPaletteBankNumG(0x89000002, 0x20);
                }
                MenuDrawCell(anims.anim, j * 4 + i + 2, window[1].window.x + j * 144, window[1].window.y + i * 32);
            }
        }
        njSetPaletteBankNumG(0x89000002, 0);
    }
    gMenuTacticsLastChosen = chosen;
}

/* the page's title alone */
void MenuTacticsDrawPage(void) {
    MenuTitleAnim anim = gMenuTacticsTitleAnim;

    MenuDrawScreenIcon(6, 32.0f, 40.0f);
    MenuDrawTextCell(anim.cell, 1, 70.0f, 44.0f);
}
