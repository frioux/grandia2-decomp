/* PARKED at score 180: registers for the four coordinates and one extra nop
 * after the width test. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 image;
    s32 dest;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 limit;
} Line;
typedef struct  {
    s32 width;
    s32 height;
    s32 srcX;
    s32 srcY;
    s32 dstX;
    s32 dstY;
    s32 bufWidth;
} Transfer;
extern u8 gMsgWindow;
extern s32 gTextWork;
extern s32 D_00236E7C;
extern s32 D_00236E80;
extern u16 D_00237292;

s32 EvtScnrFlagGet(s32 flag);

void TextUploadRect(Line *line) {
    Transfer t;
    s32 width = line->width;
    s32 rest;
    rest = width % 32;
    if (rest != 0) {
        s32 round = width;
        round += 32 - rest;
        if (line->limit < round) {
            t.width = width;
        } else {
            t.width = round;
        }
    } else {
        t.width = width;
    }
    ((union { __typeof__(t.height) v; char b; } *) &(t.height))->v = line->height;
    t.srcX = line->x;
    t.srcY = line->y;
    t.dstY = line->y;
    ((union { __typeof__(t.dstX) v; char b; } *) &(t.dstX))->v = line->x;
    t.bufWidth = line->limit;
    do {
    }
    while (0);
    (*((s32 (**)()) njSetTextureSlot))();
    if (D_00237292 & 2) {
        (*((s32 (**)(s32, s32, s32, Transfer *)) njReLoadRectangleTexturePartNumSlot))(line->dest, D_00236E80, 0x40000000, &t);
    } else {
        (*((s32 (**)(s32, s32, s32, Transfer *)) njReLoadRectangleTexturePartNumSlot))(line->dest, gTextWork, 0x40000000, &t);
    }
    if ((gMsgWindow != 0xFF) && (!(D_00237292 & 2))) {
        t.width = 0x20;
        t.height = 0x48;
        t.srcX = 0;
        t.srcY = 0;
        t.dstX = 0;
        t.dstY = 0;
        t.bufWidth = 0x20;
        if (EvtScnrFlagGet(0x8DF)) {
            (*((s32 (**)(s32, s32, s32, Transfer *)) njReLoadRectangleTexturePartNumSlot))(line->dest + 2, D_00236E7C, 0x40000000, &t);
        } else {
            (*((s32 (**)(s32, s32, s32, Transfer *)) njReLoadRectangleTexturePartNumSlot))(line->dest + 6, D_00236E7C, 0x40000000, &t);
        }
    }
}
