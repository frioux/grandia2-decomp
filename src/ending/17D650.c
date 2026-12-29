#include "common.h"
#include "ninja.h"
#include "field_draw.h"
#include "slots.h"
#include "text.h"

typedef struct {
    NJS_POINT2 pos[4];
    NJS_COLOR col[4];
    NJS_COLOR uv[4];
} Quad;
extern Quad gEndingLineQuads[24];
extern s32 gEndingLineNumber;
extern u8 gTextColor;
extern u8 endingTextTexList[];
extern s32 EvtMsgGetLine(s32, char *);


s32 EndingNextLine(void) {
    char text[0x30];
    TextRender draw;
    s32 lines;
    (*((void (**)(void *, s32, s32)) memsetSlot))(text, 0, 0x30);
    lines = EvtMsgGetLine(gEndingLineNumber, text);
    if (lines != 0) {
        draw.texture = endingTextTexList;
        draw.page = gEndingLineNumber % 24;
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
