/* Cursors, arrows, icons, highlight bars and boxes of the menus. */
#include "common.h"
#include "field_draw.h"
#include "field_msg.h"
#include "field_menu_state.h"
#include "slots.h"

#define Hue(i) (((gMenuFrame + (i) * 0x20) % 128) * (1.0f / 128.0f) * 65536.0f)

typedef struct {
    u8 state;
    u8 unk1;
    u16 x;
    u16 y;
} Arrow;

typedef struct {
    u16 kind;
    u16 x;
    u16 y;
    s8 bob;
    s8 unk7;
    u8 unk8[0x4];
    s8 always;
    u8 unkD;
    s16 event;
    s16 value;
} MenuPointer;

/* the cursors as one array, six words to a screen */
typedef struct {
    s32 word[4][6];
} MenuCursorWords;

typedef struct {
    s32 state;
    s32 frames;
    f32 fromShade;
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    f32 toShade;
    f32 fromX;
    f32 fromY;
    f32 fromHalfWidth;
    f32 fromHalfHeight;
} Spotlight;

typedef struct {
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 u1;
    f32 v1;
    f32 u2;
    f32 v2;
} Quad;

typedef union {
    u32 all;
    u8 c[4]; /* b, g, r, a */
} Argb8;

typedef struct {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    Argb8 colors[4];
} Gradient;

extern Arrow gMsgArrow;
extern s32 gMsgPageCursorFrame;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMsgUiPartsAnim;
extern MenuPointer gMenuTutorialArrows[8];
extern NJS_TEXANIM gMenuPointerAnim[];
extern u16 gMenuPage;
extern volatile s32 gMenuFrame;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gMenuScreenIconAnim;
extern NJS_TEXANIM gMenuMiscIconAnim;
extern NJS_TEXANIM gMenuSkillKindIconAnim;
extern NJS_TEXANIM gMenuArrowAnim;
/* the frame count */
extern s32 ColorFromHue(f32 hue);
extern void DrawPolygon2DScaled();
extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr);

/* the blinking arrow under a finished page of text */
void MsgDrawPageCursor(void) {
    NJS_SPRITE sprite;

    if (gMsg.id == MSG_NONE) {
        return;
    }
    if (gBoxes[0].kind == 0xFF && gBoxes[1].kind == gBoxes[0].kind) {
        return;
    }
    if (EvtScnrFlagGet(0x8F2) != 0) {
        return;
    }
    if (EvtScnrFlagGet(0x8D8) != 0) {
        return;
    }
    if (!(gWin.flags & WIN_PAGE_DONE)) {
        return;
    }
    if (gMsgArrow.state == 0) {
        return;
    }
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMsgUiPartsAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.p.x = gMsgArrow.x;
    sprite.p.y = gMsgArrow.y;
    gMsgPageCursorFrame++;
    if (gMsgPageCursorFrame >= 13) {
        gMsgPageCursorFrame = 0;
    }
    DrawSprite2D(&sprite, gMsgPageCursorFrame >> 2, -1.0f, 0x22);
}

/* the tutorial's pointers, each pointing its way and bobbing; one may show only
 * on a page, or while a cursor word of the page holds a value */
void MenuDrawTutorialArrows(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM *anim;
    s32 i;

    if (gMsgState.id == MSG_NONE) {
        return;
    }
    sprite.tlist = &gMenuTexList;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.tanim = gMenuPointerAnim;
    for (i = 0; i < 8; i++) {
        if (gMenuTutorialArrows[i].kind == 0xFFFF || gMenuTutorialArrows[i].unk7 == -1) {
            continue;
        }
        if (gMenuPage == 0xFFFF || gMenuTutorialArrows[i].kind == 0) {
            continue;
        }
        if (!gMenuTutorialArrows[i].always) {
            if (gMenuTutorialArrows[i].event != gMenuPage) {
                continue;
            }
            if (gMenuTutorialArrows[i].event == 0x4210) {
                if ((gMenuTutorialArrows[i].value & 0xF) != gMenuState.upgrade.part / 6 + 1) {
                    continue;
                }
                if (((gMenuTutorialArrows[i].value & 0xF0) >> 4) != gMenuState.upgrade.item + 1) {
                    continue;
                }
            }
        }
        if (gMenuTutorialArrows[i].always == 1) {
            if (((MenuCursorWords *) &gMenuState)->word[gMenuPage >> 12][gMenuTutorialArrows[i].event] != gMenuTutorialArrows[i].value) {
                continue;
            }
        }
        anim = &gMenuPointerAnim[gMenuTutorialArrows[i].kind];
        sprite.p.x = gMenuTutorialArrows[i].x;
        if (gMenuTutorialArrows[i].bob == 1) {
            sprite.p.x += __builtin_fabsf(gMenuFrame % anim->sx - (anim->sx >> 1));
        }
        sprite.p.y = gMenuTutorialArrows[i].y;
        if (gMenuTutorialArrows[i].bob == 0) {
            sprite.p.y += __builtin_fabsf(gMenuFrame % anim->sy - (anim->sy >> 1));
        }
        switch (gMenuTutorialArrows[i].kind) {
        case 0:
            sprite.ang = 0x4000;
            break;
        case 1:
            sprite.ang = 0;
            break;
        case 2:
            sprite.ang = -0x4000;
            break;
        case 3:
            sprite.ang = 0x8000;
            break;
        }
        DrawSprite2D(&sprite, 0, -2.0f, 0x23);
    }
}

/* darkens the screen but for a round light, moving towards its new place */
void DrawSpotlightQuad(Spotlight *light) {
    Quad quad;
    u32 color;
    f32 rate;
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;

    if (light->frames > 0) {
        light->frames--;
        if (light->frames <= 0) {
            switch (light->state) {
                case 2:
                    light->state = 3;
                    break;
                case 1:
                    light->x = 320.0f;
                    light->y = 240.0f;
                    light->state = 0;
                    light->fromShade = 0.0f;
                    light->halfWidth = 600.0f;
                    light->halfHeight = 600.0f;
                    break;
            }
        }
    }
    (*(void (**)(s32))njTextureFilterModeSlot)(1);
    njQuadTextureStart(1);
    color = 0xA0FFFFFF;
    if (light->frames > 0) {
        color = 0xFFFFFF; color |= ((s32) (((light->toShade - light->fromShade) * (light->frames * 0.0625f) + light->fromShade) * 160.0f) << 24);
    }
    (*(void (**)(NJS_TEXLIST *))njSetTextureSlot)(&gMsgTexList);
    njSetQuadTexture(3, color);
    if (light->frames <= 0) {
        x = light->x;
        y = light->y;
        halfWidth = light->halfWidth;
        halfHeight = light->halfHeight;
    } else {
        rate = (njCos(light->frames << 11) + 1.0f) * 0.5f;
        x = (light->x - light->fromX) * rate + light->fromX;
        y = (light->y - light->fromY) * rate + light->fromY;
        halfWidth = (light->halfWidth - light->fromHalfWidth) * rate + light->fromHalfWidth;
        halfHeight = (light->halfHeight - light->fromHalfHeight) * rate + light->fromHalfHeight;
    }
    
    quad.x1 = quad.y1 = 0.0f;
    quad.u1 = quad.v1 = 0.0625f;
    quad.u2 = quad.v2 = 0.1875f;
    quad.x2 = 640.0f;
    quad.y2 = y - halfHeight;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.y1 = y + halfHeight;
    quad.y2 = 480.0f;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.x1 = 0.0f;
    quad.x2 = x - halfWidth;
    quad.y1 = y - halfHeight;
    quad.y2 = y + halfHeight;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.x2 = 640.0f;
    quad.x1 = x + halfWidth;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.x1 = x - halfWidth;
    quad.x2 = x;
    quad.y2 = y;
    quad.y1 = y - halfHeight;
    quad.u1 = quad.v1 = 0.25f;
    quad.u2 = quad.v2 = 0.984375f;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.y1 = y + halfHeight;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.x1 = x + halfWidth;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    quad.y1 = y - halfHeight;
    (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)(&quad, 1.0f / 1.22f);
    njQuadTextureEnd();
    (*(void (**)(s32))njTextureFilterModeSlot)(0);
}

/* the icon of a skill kind */
void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuSkillKindIconAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    if (n < 9) {
        DrawSprite2D(&sprite, n, -16.0f, 0x22);
    } else if (n == 16) {
        DrawSprite2D(&sprite, 10, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, 9, -16.0f, 0x22);
    }
}

/* a cell of the text textures */
void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = tanim;
    sprite.p.x = x;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

/* a cell of the menu's textures */
void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = tanim;
    sprite.p.x = x;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

/* a page's icon, placed by its corner */
void MenuDrawScreenIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuScreenIconAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x + 16.0f;
    sprite.p.z = 0.0f;
    sprite.p.y = y + 16.0f;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

/* an arrow at a size */
void MenuDrawArrowScaled(s32 n, f32 x, f32 y, f32 scale) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuArrowAnim;
    sprite.p.x = x;
    sprite.ang = 0;
    sprite.sx = scale;
    sprite.sy = scale;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

/* one of the odds and ends; those from 3 up draw behind */
void MenuDrawIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    if (n < 2 || n == 7) {
        sprite.tlist = &gMenuTexList;
    } else {
        sprite.tlist = &gMsgTexList;
    }
    sprite.tanim = &gMenuMiscIconAnim;
    sprite.p.x = x;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    sprite.p.y = y;
    if (n < 3 || n == 7) {
        DrawSprite2D(&sprite, n, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, n, -15.0f, 0x22);
    }
}

/* points a polygon at its four corners, colours and texture places */
static inline void InitPoly(NJS_POINT2COL *poly, NJS_POINT2 *p, void *col, void *tex) {
    poly->p = p;
    poly->col = col;
    poly->num = 4;
    poly->tex = tex;
}

/* the green bar behind a chosen line */
void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u32 uv[4];
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;

    InitPoly(&poly, points, colors, uv);
    ((Argb8 *)poly.col)[0].all = 0x8010D010;
    ((Argb8 *)poly.col)[1].all = 0x8010D010;
    ((Argb8 *)poly.col)[2].all = 0x801080A0;
    ((Argb8 *)poly.col)[3].all = 0x801080A0;
    right = x + width;
    bottom = y + height;
    x -= 0.0f;
    y += 0.0f;
    poly.p[0].x = poly.p[3].x = x;
    poly.p[1].x = poly.p[2].x = right;
    poly.p[0].y = poly.p[1].y = y;
    poly.p[2].y = poly.p[3].y = bottom;
    njDrawPolygon2D(&poly, 4, -16.1f, 0x60);
}

/* a swaying, colour-cycling frame around a chosen thing */
void MenuDrawRainbowCursor(s32 width, s32 height, f32 x, f32 y) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u8 uv[0x10];
    Argb8 *colored;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    poly.p = points;
    poly.col = colors;
    poly.tex = uv;
    poly.num = 4;
    ((Argb8 *)poly.col)[0].all = ColorFromHue(Hue(0));
    ((Argb8 *)poly.col)[1].all = ColorFromHue(Hue(1));
    ((Argb8 *)poly.col)[2].all = ColorFromHue(Hue(2));
    ((Argb8 *)poly.col)[3].all = ColorFromHue(Hue(3));
    colored = poly.col;
    colored[3].c[3] = 0xFF;
    colored[2].c[3] = 0xFF;
    colored[1].c[3] = 0xFF;
    colored[0].c[3] = 0xFF;
    left = x - __builtin_fabsf(gMenuFrame % 16 - 16.0f);
    right = x + width + __builtin_fabsf(gMenuFrame % 16 - 16.0f);
    top = y - __builtin_fabsf(gMenuFrame % 16 - 16.0f) * 0.25f;
    bottom = y + height + __builtin_fabsf(gMenuFrame % 16 - 16.0f) * 0.25f;
    poly.p[0].y = poly.p[1].y = top;
    poly.p[1].x = poly.p[2].x = right;
    poly.p[0].x = poly.p[3].x = left;
    poly.p[2].y = poly.p[3].y = bottom;
    DrawPolygon2DScaled(&poly, 4, -6.0, 0x40);
}

/* a rectangle with a colour in each corner */
void MenuDrawGradientBox(const Gradient box) {
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u32 uv[4];

    poly.col = colors;
    poly.p = points;
    poly.tex = uv;
    poly.num = 4;
    ((Argb8 *)poly.col)[0] = box.colors[0];
    ((Argb8 *)poly.col)[1] = box.colors[1];
    ((Argb8 *)poly.col)[2] = box.colors[2];
    ((Argb8 *)poly.col)[3] = box.colors[3];
    ((Argb8 *)poly.col)[0].c[3] *= 1.0;
    ((Argb8 *)poly.col)[1].c[3] *= 1.0;
    ((Argb8 *)poly.col)[2].c[3] *= 1.0;
    ((Argb8 *)poly.col)[3].c[3] *= 1.0;
    poly.p[0].x = poly.p[2].x = box.x;
    poly.p[0].y = poly.p[1].y = box.y;
    poly.p[1].x = poly.p[3].x = poly.p[0].x + box.width;
    poly.p[2].y = poly.p[3].y = poly.p[0].y + box.height;
    DrawTriangle2DScaled(&poly, 2, -15.9f, 0x62);
}
