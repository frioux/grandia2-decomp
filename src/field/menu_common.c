/* What the menu pages share: background, description, totals, help, portraits and faces. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"
#include "field_save.h"
#include "field_msg.h"
#include "field_menu.h"
#include "field_member.h"

/* the scrolling picture behind the menu (Ninja's NJS_SCROLL) */
typedef struct {
    s16 celps;
    s16 lpx;
    s16 lpy;
    s16 mpx;
    s16 mpy;
    u8 unkA[0x2];
    NJS_TEXLIST *tlist;
    s32 *uv;
    f32 x;
    f32 y;
    s32 unk1C;
    s32 unk20;
    f32 pri;
    s16 map;
    u8 unk2A[0x2];
    f32 spx;
    f32 spy;
    u8 unk34[0x8];
    s16 ang;
    u8 unk3E[0x2];
    f32 cx;
    f32 cy;
    u8 unk48[0x10];
    s32 attr;
    u8 unk5C[0x14];
    u8 color[4];
} MenuScroll;

typedef struct {
    MenuWindow window[2];
} TotalsWindows;

typedef struct {
    NJS_TEXANIM anim[3];
} Anims;

typedef struct {
    NJS_TEXANIM anim[2];
} SpeakerAnims;

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb;

typedef struct {
    NJS_TEXANIM anim[2];
} FaceAnims;

extern s32 *gMenuBackgroundUv;
extern MenuScroll *gMenuBackground;
extern NJS_TEXLIST gMenuTexList;
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern const MenuWindow gMenuDescriptionWindowPlace;
extern const NJS_TEXANIM gMenuDescriptionAnim;
extern NJS_TEXLIST gMenuHeadingTexList;
extern s32 gMenuRedrawFlags;
extern TotalsWindows gMenuTotalsWindowPlaces;
extern Anims gMenuTotalsAnims;
extern NJS_TEXANIM gMenuNumberAnim[];
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern const MenuWindow gMenuHelpWindowPlace;
extern SpeakerAnims gMsgPortraitAnims;
extern NJS_TEXANIM gMsgUiPartsAnim[];
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gTextTexList;
extern FaceAnims gMenuMemberFaceAnims;
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, MenuNumber *number);

void MenuDrawDescriptionText(void);

/* sets up the scrolling picture and its corners */
void MenuBackgroundInit(void) {
    s32 *uv = gMenuBackgroundUv;
    f32 depth;
    MenuScroll *panel = gMenuBackground;

    *uv++ = 0;
    *uv++ = 0x8000;
    panel->spx = 1.0f;
    *uv++ = 0x80;
    *uv++ = 0x8080;
    *uv++ = 0x80;
    *uv++ = 0x8080;
    *uv++ = 0;
    *uv++ = 0x8000;
    panel->celps = 0x40;
    panel->lpx = 4;
    panel->lpy = 2;
    panel->spy = 1.0f;
    panel->mpx = 0;
    panel->mpy = 0;
    panel->tlist = &gMenuTexList;
    panel->uv = gMenuBackgroundUv;
    panel->x = 0;
    panel->y = 0;
    panel->unk1C = 0;
    depth = 256.0f;
    panel->unk20 = 0;
    panel->pri = -depth;
    panel->map = 0;
    panel->ang = 0;
    panel->cx = 320.0f;
    panel->cy = 240.0f;
    panel->attr = 0x8000A;
    panel->color[0] = panel->color[1] = panel->color[2] = panel->color[3] = 0xFF;
}

/* scrolls it a pixel each way and draws it */
void MenuBackgroundDraw(void) {
    gMenuBackground->x -= 1.0f;
    gMenuBackground->y -= 1.0f;
    njDrawScroll(gMenuBackground);
}

/* the description window alone */
void MenuDrawDescriptionFrame(void) {
    MenuWindow window = gMenuDescriptionWindowPlace;

    MenuDrawWindow(&window, 0);
}

/* the description window with its text */
void MenuDrawDescriptionWindow(void) {
    NJS_SPRITE unused;
    MenuWindow window = gMenuDescriptionWindowPlace;

    MenuDrawWindow(&window, 0);
    MenuDrawDescriptionText();
}

/* the text, unless a redraw is still pending */
void MenuDrawDescriptionText(void) {
    NJS_SPRITE sprite;
    MenuWindow window = gMenuDescriptionWindowPlace;
    NJS_TEXANIM tanim = gMenuDescriptionAnim;

    if (!(gMenuRedrawFlags & 0xC0)) {
        sprite.tlist = &gMenuHeadingTexList;
        sprite.tanim = &tanim;
        sprite.p.x = window.x + 96.0f - 8.0f;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0.0f;
        sprite.p.y = window.y;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    }
}

/* the window of the party's totals: skill points, magic points and gold */
void MenuDrawTotalsWindow(s32 which) {
    NJS_SPRITE sprite;
    TotalsWindows windows = gMenuTotalsWindowPlaces;
    SaveStatus *save = gSaveData;
    Anims anims = gMenuTotalsAnims;
    s32 i;

    sprite.tanim = anims.anim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    for (i = 0; i < 3; i++) {
        sprite.tanim = anims.anim;
        sprite.p.x = windows.window[which].x;
        sprite.tlist = &gMenuHeadingTexList;
        sprite.p.y = windows.window[which].y + i * 24.0f;
        DrawSprite2D(&sprite, i, -16.0f, 0x22);
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuNumberAnim;
        sprite.p.x = windows.window[which].x + 216.0f - 6.0f;
        DrawSprite2D(&sprite, i + 22, -16.0f, 0x22);
    }
    sprite.tanim = gMenuNumberAnim;
    sprite.p.x = windows.window[which].x + 144.0f + 6.0f;
    sprite.p.y = windows.window[which].y;
    MenuDrawNumber(save->skillPoints, &sprite, -16.0f, 1, 5);
    sprite.p.x = windows.window[which].x + 144.0f + 6.0f;
    sprite.p.y += 24.0f;
    MenuDrawNumber(save->magicPoints, &sprite, -16.0f, 1, 5);
    sprite.p.x = windows.window[which].x + 120.0f + 6.0f;
    sprite.p.y += 24.0f;
    MenuDrawNumber(save->gold, &sprite, -16.0f, 1, 7);
    MenuDrawWindow(&windows.window[which], 0);
}

/* the window of the help line */
void MenuDrawHelpWindow(void) {
    MenuWindow window = gMenuHelpWindowPlace;

    MenuDrawWindow(&window, 0);
}

/* draws each speaker's face and the name box under it */
void MsgDrawPortraits(void) {
    NJS_SPRITE sprite;
    SpeakerAnims anims = gMsgPortraitAnims;
    Argb argb;
    s32 i;
    s32 width;

    argb.a = 1.0f;
    argb.b = 1.0f;
    argb.g = 1.0f;
    argb.r = 1.0f;
    njSetConstantMaterial((f32 *) &argb);
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    for (i = 0; i < 3; i++) {
        if (gMsgPortraits[i].state == 0xFF) {
            continue;
        }
        if (gMsgPortraits[i].state == 1) {
            sprite.tanim = anims.anim;
            switch (gMsgPortraits[i].side >> 4) {
            case 0:
                sprite.p.x = 40.0f;
                sprite.p.y = 220.0f;
                break;
            case 1:
                sprite.p.x = 480.0f;
                sprite.p.y = 220.0f;
                break;
            case 2:
                sprite.p.x = 40.0f;
                sprite.p.y = 96.0f;
                break;
            case 3:
                sprite.p.x = 480.0f;
                sprite.p.y = 64.0f;
                break;
            case 4:
                sprite.p.x = 272.0f;
                sprite.p.y = 220.0f;
                break;
            }
            if (gMsgPortraits[i].face != 0xFF) {
                sprite.tlist = &msgFaceTexList;
                if (gMsgPortraits[i].loaded & 1) {
                    gMsgPortraits[i].loaded++;
                }
                gMsgPortraits[i].loaded &= 3;
                if (gMsgPortraits[i].loaded == 2) {
                    anims.anim[0].texid = i * 2 + 1;
                } else {
                    anims.anim[0].texid = i * 2;
                }
                DrawSprite2D(&sprite, 0, -1.2f, 0x22);
            }
            if (gMsgPortraits[i].nameLength != 0 && gMsgPortraits[i].side == 0 && gMsgPortraits[i].unk3 == 0) {
                sprite.tlist = &gTextTexList;
                sprite.p.y += 103.0f;
                if (gMsgPortraits[i].named & 1) {
                    gMsgPortraits[i].named++;
                }
                gMsgPortraits[i].named &= 3;
                if (gMsgPortraits[i].named == 2) {
                    anims.anim[1].texid = 5;
                } else {
                    anims.anim[1].texid = 4;
                }
                DrawSprite2D(&sprite, 1, -1.1f, 0x22);
                sprite.tlist = &gMsgTexList;
                sprite.tanim = gMsgUiPartsAnim;
                sprite.p.x = 16.0f;
                sprite.p.y -= 4.0f;
                if (gMsgPortraits[i].nameLength < 8) {
                    width = 0x60;
                } else {
                    width = gMsgPortraits[i].nameLength * 12;
                }
                DrawSprite2D(&sprite, 4, -1.11f, 0x22);
                width += 0x30;
                sprite.p.x += width - 0x20;
                DrawSprite2D(&sprite, 6, -1.11f, 0x22);
                sprite.p.x -= 32.0f;
                width = width - 48.0f;
                for (width -= 0x20; width > 0; width -= 12) {
                    DrawSprite2D(&sprite, 5, -1.12f, 0x22);
                    sprite.p.x -= 12.0f;
                }
            }
        }
        if (gMsgPortraits[i].state == 2) {
            gMsgPortraits[i].state = 0xFF;
        }
    }
}

/* a member's face, level and state at one place on the screen */
void MenuDrawMemberFace(MenuPlace *place, s32 state, s32 member, s32 level) {
    NJS_SPRITE sprite;
    FaceAnims anims = gMenuMemberFaceAnims;
    MenuNumber number;

    sprite.tlist = &msgFaceTexList;
    sprite.tanim = anims.anim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (EvtScnrFlagGet(0x8DF)) {
        state = 0;
    }
    anims.anim[0].texid = member;
    sprite.p.x = place->x;
    sprite.p.y = place->y;
    DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    sprite.tlist = &gMsgTexList;
    sprite.tanim = anims.anim;
    sprite.p.x = place->x;
    sprite.p.y = place->y + 72.0f;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuSmallLabelAnim;
    sprite.p.x = place->x + 4.0f;
    sprite.p.y = place->y + 80.0f;
    DrawSprite2D(&sprite, 5, -15.9f, 0x22);
    sprite.p.x += 64.0f;
    sprite.p.y -= 8.0f;
    number.value = level;
    number.pri = -15.8f;
    number.digits = 2;
    number.wide = 2;
    number.padding = 1;
    number.color = 0;
    number.suffix = 0;
    MenuDrawNumberEx(&sprite, &number);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuMemberLabelAnim;
    switch (place->mode) {
    case 0:
        sprite.p.x = place->x;
        sprite.p.y = place->y - 48.0f;
        break;
    case 1:
        sprite.p.x = place->x + 104.0f;
        sprite.p.y = place->y;
        break;
    case -1:
        return;
    }
    if (state >= 7) {
        DrawSprite2D(&sprite, state, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, state, -16.0f, 0x22);
    }
}
