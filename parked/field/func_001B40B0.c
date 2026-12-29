/* Score 1145: right length; registers, operands or order differ. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    NJS_TEXANIM anim[7];
} Faces;

typedef struct {
    NJS_TEXANIM anim[12];
} MenuAnims;

typedef struct {
    u8 unk0[0x23];
    u8 style;
} Party;

typedef struct {
    u8 unk0[0x68];
    u8 style;
    u8 unk69[3];
} Chara;

typedef struct {
    u8 unk0[0x90];
    s32 cursor;
} MenuState;

extern Faces D_002408B8;
extern MenuAnims gMenuTacticsChoiceAnims;
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMenuTexList;
extern MovingWindow *gMovingWindows;
extern MenuState gMenuState;
extern Party *gSaveData;
extern Chara *gMembers;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern u16 gMenuPage;
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
extern void MenuTacticsDrawChoices(s32 chosen);

void MenuTacticsDrawWindows(void) {
    NJS_SPRITE sprite;
    Faces faces = D_002408B8;
    MenuAnims anims = gMenuTacticsChoiceAnims;
    f32 pri[5];
    MovingWindow *window;
    Party *party;
    s32 cursor;
    s32 member;
    Chara *chara;
    s32 i;
    cursor = gMenuState.cursor;
    party = gSaveData;
    window = gMovingWindows;
    ((void (*)(u32, s32)) (*((s32 *) 0x1009E0)))(0x89000002, 0);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = anims.anim;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    sprite.ang = 0;
    if (window->window.unk0 != 0) {
        MenuDrawHighlightBar(128, 32, window->window.x + 96.0f, window->window.y + (cursor * 40));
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
        DrawSprite2D(&sprite, (party->style & 0xF) + 2, pri[0], 0x22);
        for (i = 0; i < gMenuMemberCount; i++) {
            sprite.p.x = window->window.x;
            sprite.p.y = window->window.y + ((i + 1) * 40);
            member = gMenuMembers[i];
            chara = &gMembers[member];
            sprite.tlist = &msgFaceTexList;
            sprite.tanim = faces.anim;
            do {
                faces.anim[member].texid = i;
            }
            while (0);
            DrawSprite2D(&sprite, member, pri[i + 1], 0x22);
            sprite.p.x = window->window.x + 96.0f;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = anims.anim;
            sprite.p.y = window->window.y + ((i + 1) * 40);
            DrawSprite2D(&sprite, (chara->style & 0xF) + 2, pri[i + 1], 0x22);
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
