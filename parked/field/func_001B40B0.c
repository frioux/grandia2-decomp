/* Score 1880, same size and frame: only the schedule at the top of the members' loop and one branch at its end differ. */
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

#define njSetTextureColor ((void (*)(u32, s32))*(s32 *)0x1009E0)

extern Faces D_002408B8;
extern MenuAnims D_00240948;
extern NJS_TEXLIST D_002397B8;
extern NJS_TEXLIST D_002397D0;
extern MovingWindow *D_0023848C;
extern MenuState D_002372C0;
extern Party *D_0023A358;
extern Chara *D_0023A360;
extern s32 D_0023739C;
extern s32 D_002373A0[];
extern u16 D_002397EC;
extern void func_001BBEA8(s32 width, s32 height, f32 x, f32 y);
extern void func_001B45F0(s32 chosen);

/* the list of who to look at: the whole party and each member, then the chosen screen */
void func_001B40B0(void) {
    NJS_SPRITE sprite;
    Faces faces = D_002408B8;
    MenuAnims anims = D_00240948;
    f32 pri[5];
    MovingWindow *window;
    Party *party;
    s32 cursor;
    s32 member;
    Chara *chara;
    s32 i;

    cursor = D_002372C0.cursor;
    party = D_0023A358;
    window = D_0023848C;
    njSetTextureColor(0x89000002, 0);
    sprite.tlist = &D_002397D0;
    sprite.tanim = anims.anim;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    sprite.ang = 0;
    if (window->window.unk0 != 0) {
        func_001BBEA8(128, 32, window->window.x + 96.0f, window->window.y + cursor * 40);
        if (D_002397EC == 0x6000) {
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
        sprite.tlist = &D_002397D0;
        sprite.tanim = anims.anim;
        sprite.p.x = window->window.x + 24.0f;
        sprite.p.y = window->window.y + 0.0f;
        DrawSprite2D(&sprite, 11, pri[0], 0x22);
        sprite.p.x = window->window.x + 96.0f;
        sprite.p.y = window->window.y + 0.0f;
        DrawSprite2D(&sprite, (party->style & 0xF) + 2, pri[0], 0x22);
        for (i = 0; i < D_0023739C; i++) {
//P
            sprite.p.x = window->window.x;
            sprite.p.y = window->window.y + (i + 1) * 40;
            member = D_002373A0[i];
            chara = &D_0023A360[member];
//E
            sprite.tlist = &D_002397B8;
            sprite.tanim = faces.anim;
            faces.anim[member].texid = i;
            DrawSprite2D(&sprite, member, pri[i + 1], 0x22);
            sprite.p.x = window->window.x + 96.0f;
            sprite.tlist = &D_002397D0;
            sprite.tanim = anims.anim;
            sprite.p.y = window->window.y + (i + 1) * 40;
            DrawSprite2D(&sprite, (chara->style & 0xF) + 2, pri[i + 1], 0x22);
        }
    }
    switch (D_002397EC) {
    case 0x6000:
        func_001B45F0(0);
        break;
    case 0x6100:
        func_001B45F0(0x10);
        break;
    case 0x6110:
        func_001B45F0(0x11);
        break;
    case 0x6200:
        func_001B45F0(0x20);
        break;
    }
}
