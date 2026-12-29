// Parked: score 857.
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 x3;
    f32 y3;
    u32 color0;
    u32 color1;
    u32 color2;
    u32 color3;
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 u3;
    s16 v3;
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

inline static void setY(Quad *q, f32 top, f32 bottom) {
    q->y0 = top;
    q->y1 = top;
    q->y2 = bottom;
    q->y3 = bottom;
}

inline static void setColor(Quad *q, u32 color) {
    q->color0 = color;
    q->color1 = color;
    q->color2 = color;
    q->color3 = color;
}

s32 func_0017D650(void) {
    char text[0x30];
    TextDraw draw;
    Quad *q;
    s32 lines;
    (*((void (**)(void *, s32, s32)) memsetSlot))(text, 0, 0x30);
    lines = EvtMsgGetLine(D_00182890, text);
    if (lines != 0) {
        draw.image = D_0017FC40;
        draw.line = D_00182890 % 24;
        D_0018288C = 0xF;
        draw.height = 24;
        draw.pitch = 0x200;
        draw.width = 0x200;
        draw.x = 0;
        draw.y = 0;
        draw.text = text;
        func_0017A190(&draw, lines);
        q = D_001828A0;
        q += draw.line;
        setY(q, 480.0f, 512.0f);
        setColor(q, 0xFFFFFF);
        return 1;
    }
    return 0;
}
