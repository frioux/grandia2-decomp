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
extern Quad D_001828A0[24];
extern s32 D_00182890;
extern u8 D_0018288C;
extern u8 D_0017FC40[];
extern s32 EvtMsgGetLine(s32, char *);
extern void func_0017A190();

s32 func_0017D650(void) {
    char text[0x30];
    TextDraw draw;
    s32 lines;
    (*((void (**)(void *, s32, s32)) memsetSlot))(text, 0, 0x30);
    lines = EvtMsgGetLine(D_00182890, text);
    if (lines != 0) {
        draw.image = D_0017FC40;
        draw.line = D_00182890 % 24;
        D_0018288C = 0xF;
        draw.height = 24;
        draw.width = 0x200;
        draw.pitch = 0x200;
        draw.x = 0;
        draw.y = 0;
        draw.text = text;
        func_0017A190(&draw, lines);
        D_001828A0[draw.line].pos[0].y = 480.0f;
        D_001828A0[draw.line].pos[1].y = 480.0f;
        D_001828A0[draw.line].pos[2].y = 512.0f;
        D_001828A0[draw.line].pos[3].y = 512.0f;
        D_001828A0[draw.line].col[0].color = 0xFFFFFF;
        D_001828A0[draw.line].col[1].color = 0xFFFFFF;
        D_001828A0[draw.line].col[2].color = 0xFFFFFF;
        D_001828A0[draw.line].col[3].color = 0xFFFFFF;
        return 1;
    }
    return 0;
}
