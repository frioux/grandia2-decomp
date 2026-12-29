/*
 * The roll's lines: a ring of textured quads. Each new line of the message is
 * rendered into the next texture and put below the screen.
 */
#include "common.h"
#include "ninja.h"
#include "field_draw.h"
#include "slots.h"
#include "text.h"

#define ROLL_LINES 24

/* one line of the roll: a textured quad that scrolls up and fades at both ends */
typedef struct {
    NJS_POINT2 pos[4];
    NJS_COLOR col[4];
    NJS_COLOR uv[4];
} LineQuad;

/* njDrawPolygon2D's argument */
typedef struct {
    NJS_POINT2 *pos;
    NJS_COLOR *col;
    NJS_COLOR *uv;
    s32 count;
} Polygon;

extern u32 gEndingEmptyLines; /* empty lines since the text ran out */
extern s32 gEndingIsPal; /* 1: PAL timing */
extern struct NJS_TEXLIST endingTextTexList;
extern s32 gEndingLineNumber;
extern u32 gRollBackdropColor; /* the backdrop's colour, fading in */
extern u32 gRollBackdropTarget; /* and what it fades to */
extern LineQuad gEndingLineQuads[ROLL_LINES];
extern u8 gTextColor;
extern s32 EvtMsgGetLine(s32, char *);

/* the program's heap is the main executable's */
void EndingHeapAlloc(void) {
    (*(void (**)(void))memAllocSlot)();
}

void EndingHeapFree(void) {
    (*(void (**)(void))memFreeSlot)();
}

/* all the lines white, far below the screen */
void EndingInitLineQuads(void) {
    s32 i;
    LineQuad *q = gEndingLineQuads;

    for (i = 0; i < ROLL_LINES; i++) {
        q->pos[0].x = 64.0f;
        q->pos[0].y = 1100.0f;
        q->pos[1].x = 576.0f;
        q->pos[1].y = 1100.0f;
        q->pos[2].x = 576.0f;
        q->pos[2].y = 1132.0f;
        q->pos[3].x = 64.0f;
        q->pos[3].y = 1132.0f;
        q->col[0].color = 0xFFFFFFFF;
        q->col[1].color = 0xFFFFFFFF;
        q->col[2].color = 0xFFFFFFFF;
        q->col[3].color = 0xFFFFFFFF;
        q->uv[0].tex.u = 0;
        q->uv[0].tex.v = 0;
        q->uv[1].tex.u = 0xFF;
        q->uv[1].tex.v = 0;
        q->uv[2].tex.u = 0xFF;
        q->uv[2].tex.v = 0xFF;
        q->uv[3].tex.u = 0;
        q->uv[3].tex.v = 0xFF;
        q++;
    }
}

/* draws the backdrop and the lines, scrolling and fading them */
void EndingDrawLines(void) {
    Polygon quad;
    NJS_POINT2 pos[4];
    NJS_COLOR col[4];
    NJS_COLOR uv[4];
    s32 i;
    quad.pos = pos;
    quad.col = col;
    quad.uv = uv;
    quad.count = 4;
    col[0].color = (col[1].color = (col[2].color = (col[3].color = gRollBackdropColor)));
    if (((s32) gEndingLineNumber) >= 2) {
        gRollBackdropColor += 0x02000000;
        if (gRollBackdropColor >= gRollBackdropTarget) {
            gRollBackdropColor = gRollBackdropTarget;
        }
    }
    uv[0].tex.u = 0; uv[0].tex.v = 0;
    uv[1].tex.u = 0xFF; uv[1].tex.v = 0;
    uv[2].tex.u = 0xFF; uv[2].tex.v = 0xFF;
    uv[3].tex.u = 0; uv[3].tex.v = 0xFF;
    pos[0].x = pos[3].x = 0.0f;
    pos[1].x = pos[2].x = 640.0f;
    pos[0].y = pos[1].y = 0.0f;
    pos[2].y = pos[3].y = 480.0f;
    (*((void (**)(Polygon *, s32, u32, f32)) njDrawPolygon2DSlot))(&quad, 4, 0x60, 0.0625f);
    (*((void (**)(struct NJS_TEXLIST *)) njSetTextureSlot))(&endingTextTexList);
    for (i = 0; i < ROLL_LINES; i++) {
        quad.pos = gEndingLineQuads[i].pos;
        quad.col = gEndingLineQuads[i].col;
        quad.uv = gEndingLineQuads[i].uv;
        quad.count = 4;
        if ((gEndingEmptyLines < 0xB) || ((i != ((((s32) gEndingLineNumber) % ROLL_LINES) - 1)) && (i != ((((s32) gEndingLineNumber) % ROLL_LINES) - 2)))) {
            if (gEndingIsPal == 1) {
                gEndingLineQuads[i].pos[0].y = (gEndingLineQuads[i].pos[1].y = gEndingLineQuads[i].pos[0].y - 1.2f);
            } else {
                gEndingLineQuads[i].pos[0].y = (gEndingLineQuads[i].pos[1].y = gEndingLineQuads[i].pos[0].y - 1.0f);
            }
                gEndingLineQuads[i].pos[2].y = (gEndingLineQuads[i].pos[3].y = gEndingLineQuads[i].pos[0].y + 32.0f);
        }
        if ((gEndingLineQuads[i].pos[0].y < 96.0f) && (gEndingLineQuads[i].pos[0].y > 64.0f)) {
            if (gEndingLineQuads[i].col[0].color & 0xFF000000) {
                gEndingLineQuads[i].col[0].color -= 0x08000000;
                gEndingLineQuads[i].col[1].color = gEndingLineQuads[i].col[0].color;
            }
        } else
            if ((gEndingLineQuads[i].pos[0].y < 420.0f) && (gEndingLineQuads[i].pos[0].y > 388.0f)) {
            if ((gEndingLineQuads[i].col[0].color & 0xFF000000) != 0xFF000000) {
                gEndingLineQuads[i].col[0].color += 0x08000000;
                gEndingLineQuads[i].col[1].color = gEndingLineQuads[i].col[0].color;
            }
        }
        if ((gEndingLineQuads[i].pos[2].y < 96.0f) && (gEndingLineQuads[i].pos[2].y > 64.0f)) {
            if (gEndingLineQuads[i].col[2].color & 0xFF000000) {
                gEndingLineQuads[i].col[2].color -= 0x08000000;
                gEndingLineQuads[i].col[3].color = gEndingLineQuads[i].col[2].color;
            }
        } else
            if ((gEndingLineQuads[i].pos[2].y < 420.0f) && (gEndingLineQuads[i].pos[2].y > 388.0f)) {
            if ((gEndingLineQuads[i].col[2].color & 0xFF000000) != 0xFF000000) {
                gEndingLineQuads[i].col[2].color += 0x08000000;
                gEndingLineQuads[i].col[3].color = gEndingLineQuads[i].col[2].color;
            }
        }
        (*((void (**)(s32)) njSetTextureNumSlot))(i);
        (*((void (**)(Polygon *, s32, u32, f32)) njDrawPolygon2DSlot))(&quad, 4, 0x80000060, 0.06666667f);
    }
}

/* renders the next line of the message; 0 when there is none */
s32 EndingNextLine(void) {
    char text[0x30];
    TextRender draw;
    s32 lines;
    (*((void (**)(void *, s32, s32)) memsetSlot))(text, 0, 0x30);
    lines = EvtMsgGetLine(gEndingLineNumber, text);
    if (lines != 0) {
        draw.texture = &endingTextTexList;
        draw.page = gEndingLineNumber % ROLL_LINES;
        gTextColor = 0xF;
        draw.height = 24;
        draw.width = 0x200;
        draw.stride = 0x200;
        draw.x = 0;
        draw.y = 0;
        draw.text = text;
        TextRenderString(&draw, lines);
        gEndingLineQuads[draw.page].pos[0].y = 480.0f;
        gEndingLineQuads[draw.page].pos[1].y = 480.0f;
        gEndingLineQuads[draw.page].pos[2].y = 512.0f;
        gEndingLineQuads[draw.page].pos[3].y = 512.0f;
        gEndingLineQuads[draw.page].col[0].color = 0xFFFFFF;
        gEndingLineQuads[draw.page].col[1].color = 0xFFFFFF;
        gEndingLineQuads[draw.page].col[2].color = 0xFFFFFF;
        gEndingLineQuads[draw.page].col[3].color = 0xFFFFFF;
        return 1;
    }
    return 0;
}
