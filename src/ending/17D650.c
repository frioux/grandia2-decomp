#include "common.h"
#include "ninja.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    NJS_POINT2 pos[4];
    NJS_COLOR col[4];
    NJS_COLOR uv[4];
} Quad;
typedef struct  {
    void *image;
    s32 line;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 pitch;
    char *text;
} TextDraw;
extern Quad gEndingLineQuads[24];
extern s32 gEndingLineNumber;
extern u8 gTextColor;
extern u8 endingTextTexList[];
extern s32 EvtMsgGetLine(s32, char *);
extern void TextRenderString();

s32 EndingNextLine(void) {
    char text[0x30];
    TextDraw draw;
    s32 lines;
    (*((void (**)(void *, s32, s32)) memsetSlot))(text, 0, 0x30);
    lines = EvtMsgGetLine(gEndingLineNumber, text);
    if (lines != 0) {
        draw.image = endingTextTexList;
        draw.line = gEndingLineNumber % 24;
        gTextColor = 0xF;
        draw.height = 24;
        draw.width = 0x200;
        draw.pitch = 0x200;
        draw.x = 0;
        draw.y = 0;
        draw.text = text;
        TextRenderString(&draw, lines);
        gEndingLineQuads[draw.line].pos[0].y = 480.0f;
        gEndingLineQuads[draw.line].pos[1].y = 480.0f;
        gEndingLineQuads[draw.line].pos[2].y = 512.0f;
        gEndingLineQuads[draw.line].pos[3].y = 512.0f;
        gEndingLineQuads[draw.line].col[0].color = 0xFFFFFF;
        gEndingLineQuads[draw.line].col[1].color = 0xFFFFFF;
        gEndingLineQuads[draw.line].col[2].color = 0xFFFFFF;
        gEndingLineQuads[draw.line].col[3].color = 0xFFFFFF;
        return 1;
    }
    return 0;
}
