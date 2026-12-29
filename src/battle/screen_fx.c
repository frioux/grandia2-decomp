/* Effects on the whole screen: the picture that was drawn last is put into a
 * texture and drawn over the new one. The battle uses only the first, a blur;
 * the debug menu shows the three others. */
#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_draw.h"
#include "btl_files.h"
#include "btl_screen_fx.h"

/* the texture: a quarter of the screen's width and half its height are used */
#define SCREEN_U 160
#define SCREEN_V 240

#define DRAW_OPAQUE 0x80000022
#define DRAW_BLENDED 0x80000062

typedef struct {
    s32 state;
    u32 color;
} ScreenBlur;

/* the effect the debug menu has chosen */
typedef struct {
    s32 kind;               /* 0 none */
    s32 state;
    s32 time;               /* +0x8 */
    f32 dx;                 /* +0xC: how far the halves have slid */
    f32 dy;
} ScreenTest;

extern s32 btlScreenFxMode;
extern ScreenTest btlScreenFxKind;
extern ScreenBlur *btlScreenEffectFade;
extern BtlTexName D_16CBD8[1];
extern BtlTexList btlScreenFxTexList;

void FrameEffectBlurDraw(void);
void FrameEffectTestBlurDraw(void);
void BtlScreenFxDrawWave(void);
void FrameEffectSlideDraw(void);

/* Makes the texture that the picture is copied to. */
static inline void ScreenTextureCreate(void) {
    TextureInfo info;
    s32 *pixels;

    pixels = (s32 *)memAlloc(0x100000);
    *pixels = 0;
    njSetTextureInfo(&info, pixels, 0x901, 0x400, 0x200);
    njSetTextureName(D_16CBD8, &info, 0xFF, 0x40800000);
    btlScreenFxTexList.names = D_16CBD8;
    btlScreenFxTexList.count = 1;
    njLoadTexture(&btlScreenFxTexList);
    memFree(pixels);
}

void BtlScreenFxInit(void) {
    btlScreenFxMode = 0;
    btlScreenFxKind.kind = 0;
}

void BtlScreenFxRelease(void) {
}

void BtlScreenFxStart(s32 mode) {
    ScreenTextureCreate();
    btlScreenFxMode = mode;
    if (mode == 1) {
        /* matching quirk: a conversion from void * would show */
        btlScreenEffectFade = ((ScreenBlur *(*)(s32))BattleAlloc)(sizeof(ScreenBlur));
        btlScreenEffectFade->state = 0;
    }
}

void BtlScreenFxStop(void) {
    njReleaseTexture(&btlScreenFxTexList);
    btlScreenFxMode = 0;
    BattleFree(btlScreenEffectFade);
}

void BtlScreenFxDraw(void) {
    switch (btlScreenFxMode) {
    case 0:
        break;
    case 1:
        FrameEffectBlurDraw();
        break;
    }
    switch (btlScreenFxKind.kind) {
    case 1:
        FrameEffectTestBlurDraw();
        break;
    case 2:
        BtlScreenFxDrawWave();
        break;
    case 3:
        FrameEffectSlideDraw();
        break;
    }
}

/* Draws the picture from before over the screen, darker each frame. */
void FrameEffectBlurDraw(void) {
    ScreenBlur *blur = btlScreenEffectFade;
    NJS_POINT2COL quad;
    s32 i;

    njTextureFilterMode(0);
    njSetTexture(&btlScreenFxTexList);
    njSetTextureNum(0);
    switch (blur->state) {
    case 0:
        blur->color = 0xFFFFFFFF;
        njRenderTextureNum(0);
        blur->state++;
    case 1:
        if (blur->color > 0xFF606060) {
            blur->color -= 0x020202;
        }
        Point2ColTexAlloc(&quad, 4);
        SCREEN_POINT(quad.p, 0, 0.0f, 0.0f);
        SCREEN_POINT(quad.p, 1, 640.0f, 0.0f);
        SCREEN_POINT(quad.p, 2, 0.0f, 480.0f);
        SCREEN_POINT(quad.p, 3, 640.0f, 480.0f);
        SCREEN_TEX(quad.tex, 0, 0, 0);
        SCREEN_TEX(quad.tex, 1, SCREEN_U, 0);
        SCREEN_TEX(quad.tex, 2, 0, SCREEN_V);
        SCREEN_TEX(quad.tex, 3, SCREEN_U, SCREEN_V);
        for (i = 0; i < 4; i++) {
            quad.col[i].color = blur->color;
        }
        BtlDrawTriangle2D(&quad, 2, -3.0f, DRAW_OPAQUE);
        Point2ColTexFree(&quad);
        break;
    }
    njTextureFilterMode(1);
}

/* The debug menu's page that tries the effects. */
void DbgBtlScreenFxPage(void) {
    ScreenTest *test = &btlScreenFxKind;

    if (btlPads[1].pressed & PAD_LEFT) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 3;
        }
    } else if (btlPads[1].pressed & PAD_RIGHT) {
        if (++btlDebugCursor >= 4) {
            btlDebugCursor = 0;
        }
    }
    if (btlPads[1].pressed & PAD_A) {
        if (test->kind == 0) {
            if (btlDebugCursor != 0) {
                ScreenTextureCreate();
            }
        } else if (btlDebugCursor == 0) {
            njReleaseTexture(&btlScreenFxTexList);
        }
        test->state = 0;
        test->kind = btlDebugCursor;
    }
    njPrint(AT(1, 7), STR_00167518);
    DbgBtlPrintCursor(2, 10);
    switch (test->kind) {
    case 0:
        njPrint(AT(1, 8), STR_00167530);
        break;
    case 1:
        njPrint(AT(1, 8), STR_00167540);
        break;
    case 2:
        njPrint(AT(1, 8), STR_00167550);
        break;
    case 3:
        njPrint(AT(1, 8), STR_00167558);
        break;
    }
    switch (btlDebugCursor) {
    case 0:
        njPrint(AT(4, 10), STR_00167560);
        break;
    case 1:
        njPrint(AT(4, 10), STR_00167570);
        break;
    case 2:
        njPrint(AT(4, 10), STR_00167580);
        break;
    case 3:
        njPrint(AT(4, 10), STR_00167588);
        break;
    }
}

/* Half of the picture from before over each new one, which adds up to a blur. */
void FrameEffectTestBlurDraw(void) {
    NJS_POINT2COL quad;
    s32 i;
    ScreenTest *test = &btlScreenFxKind;

    Point2ColTexAlloc(&quad, 4);
    SCREEN_POINT(quad.p, 0, 0.0f, 0.0f);
    SCREEN_POINT(quad.p, 1, 640.0f, 0.0f);
    SCREEN_POINT(quad.p, 2, 0.0f, 480.0f);
    SCREEN_POINT(quad.p, 3, 640.0f, 480.0f);
    SCREEN_TEX(quad.tex, 0, 0, 0);
    SCREEN_TEX(quad.tex, 1, SCREEN_U, 0);
    SCREEN_TEX(quad.tex, 2, 0, SCREEN_V);
    SCREEN_TEX(quad.tex, 3, SCREEN_U, SCREEN_V);
    njSetTexture(&btlScreenFxTexList);
    njSetTextureNum(0);
    if (test->state != 0) {
        for (i = 0; i < 4; i++) {
            quad.col[i].color = 0x80FFFFFF;
        }
        BtlDrawTriangle2D(&quad, 2, -3.0f, DRAW_BLENDED);
    } else {
        test->state = 1;
    }
    njRenderTextureNum(0);
    for (i = 0; i < 4; i++) {
        quad.col[i].color = 0xFFFFFFFF;
    }
    SCREEN_POINT(quad.p, 0, 0.0f, 0.0f);
    SCREEN_POINT(quad.p, 1, 640.0f, 0.0f);
    SCREEN_POINT(quad.p, 2, 0.0f, 480.0f);
    SCREEN_POINT(quad.p, 3, 640.0f, 480.0f);
    BtlDrawTriangle2D(&quad, 2, -3.0f, DRAW_OPAQUE);
    Point2ColTexFree(&quad);
}

/* Draws the picture as a waving strip of seventeen rows. */
void BtlScreenFxDrawWave(void) {
    ScreenTest *test = &btlScreenFxKind;
    NJS_POINT2COL strip;
    s32 i;

    if (test->state == 0) {
        test->time = 0;
        test->state = 1;
    } else {
        test->time++;
    }
    njSetTexture(&btlScreenFxTexList);
    njSetTextureNum(0);
    njRenderTextureNum(0);
    Point2ColTexAlloc(&strip, 34);
    for (i = 0; i < 17; i++) {
        strip.p[i * 2].x = 0.0f;
        strip.p[i * 2 + 1].x = 640.0f;
        strip.p[i * 2].y = strip.p[i * 2 + 1].y =
            i * 30.0f + njSin(((test->time + i * 4) & 0x3F) << 10) * 30.0f;
    }
    for (i = 0; i < 34; i++) {
        strip.col[i].color = 0xFFFFFFFF;
    }
    for (i = 0; i < 17; i++) {
        strip.tex[i * 2].tex.u = 0;
        strip.tex[i * 2 + 1].tex.u = SCREEN_U;
        strip.tex[i * 2].tex.v = strip.tex[i * 2 + 1].tex.v = i * 15;
    }
    BtlDrawTriangle2D(&strip, 32, -3.0f, DRAW_OPAQUE);
    Point2ColTexFree(&strip);
}

/* The two halves of the picture slide apart, along a slanting edge, and fade. */
void FrameEffectSlideDraw(void) {
    NJS_POINT2COL quad;
    NJS_POINT2COL half;
    ScreenTest *test = &btlScreenFxKind;
    s32 i;

    njSetTexture(&btlScreenFxTexList);
    njSetTextureNum(0);
    switch (test->state) {
    case 0:
        njRenderTextureNum(0);
        test->time = 0;
        test->dx = 0.0f;
        test->dy = 0.0f;
        test->state++;
    case 1:
        Point2ColTexAlloc(&quad, 4);
        SCREEN_POINT(quad.p, 0, 0.0f, 0.0f);
        SCREEN_POINT(quad.p, 1, 640.0f, 0.0f);
        SCREEN_POINT(quad.p, 2, 0.0f, 480.0f);
        SCREEN_POINT(quad.p, 3, 640.0f, 480.0f);
        SCREEN_TEX(quad.tex, 0, 0, 0);
        SCREEN_TEX(quad.tex, 1, SCREEN_U, 0);
        SCREEN_TEX(quad.tex, 2, 0, SCREEN_V);
        SCREEN_TEX(quad.tex, 3, SCREEN_U, SCREEN_V);
        for (i = 0; i < 4; i++) {
            quad.col[i].color = 0xFFFFFFFF;
        }
        BtlDrawTriangle2D(&quad, 2, -3.0f, DRAW_OPAQUE);
        Point2ColTexFree(&quad);
        test->time = 0;
        test->state++;
        break;
    case 2:
        test->dx += test->time * 0.0625f;
        test->dy += test->time * 0.25f;
        njSetTexture(&btlScreenFxTexList);
        njSetTextureNum(0);
        Point2ColTexAlloc(&half, 5);
        for (i = 0; i < 5; i++) {
            half.col[i].color = ~(test->time << 26);
        }
        SCREEN_POINT(half.p, 0, 0.0f, 0.0f);
        SCREEN_POINT(half.p, 1, 0.0f, 480.0f);
        SCREEN_POINT(half.p, 2, 260.0f, 0.0f);
        SCREEN_POINT(half.p, 3, 260.0f, 480.0f);
        SCREEN_POINT(half.p, 4, 380.0f, 0.0f);
        for (i = 0; i < 5; i++) {
            half.p[i].x -= test->dx;
            half.p[i].y += test->dy;
        }
        SCREEN_TEX(half.tex, 0, 0, 0);
        SCREEN_TEX(half.tex, 1, 0, SCREEN_V);
        SCREEN_TEX(half.tex, 2, 65, 0);
        SCREEN_TEX(half.tex, 3, 65, SCREEN_V);
        SCREEN_TEX(half.tex, 4, 95, 0);
        BtlDrawTriangle2D(&half, 3, -3.0f, DRAW_BLENDED);
        SCREEN_POINT(half.p, 0, 260.0f, 480.0f);
        SCREEN_POINT(half.p, 1, 380.0f, 0.0f);
        SCREEN_POINT(half.p, 2, 380.0f, 480.0f);
        SCREEN_POINT(half.p, 3, 640.0f, 0.0f);
        SCREEN_POINT(half.p, 4, 640.0f, 480.0f);
        for (i = 0; i < 5; i++) {
            half.p[i].x += test->dx;
            half.p[i].y -= test->dy;
        }
        SCREEN_TEX(half.tex, 0, 65, SCREEN_V);
        SCREEN_TEX(half.tex, 1, 95, 0);
        SCREEN_TEX(half.tex, 2, 95, SCREEN_V);
        SCREEN_TEX(half.tex, 3, SCREEN_U, 0);
        SCREEN_TEX(half.tex, 4, SCREEN_U, SCREEN_V);
        BtlDrawTriangle2D(&half, 3, -3.0f, DRAW_BLENDED);
        Point2ColTexFree(&half);
        if (++test->time >= 0x40) {
            test->state = 0;
        }
        break;
    }
}
