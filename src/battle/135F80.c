#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 pad[2];
} Point00135F80;
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[8];
    f32 dx;
    f32 dy;
} Frame00135F80;
extern const f32 ipAuraEdgeKeys[4][9];

/* The value of row k between its key frames i - 1 and i. */
#define L(k) ((ipAuraEdgeKeys[k][i] - ipAuraEdgeKeys[k][i - 1]) * time + ipAuraEdgeKeys[k][i - 1])

void IpRagePanelRim(Point00135F80 *out, f32 time, Frame00135F80 *frame, f32 stretch) {
    s32 i;
    if (time < 1.0f) {
        i = 1;
    } else if (time < 2.0f) {
        i = 2;
    } else if (time < 3.0f) {
        i = 3;
    } else if (time < 4.0f) {
        i = 4;
    } else if (time < 5.0f) {
        i = 5;
    } else if (time < 6.0f) {
        i = 6;
    } else if (time < 7.0f) {
        i = 7;
    } else {
        i = 8;
    }
    if (time >= 8.0f) {
        time = 1.0f;
    } else {
        time = ((f32 (*)(f32)) *(s32 *)njFractionSlot)(time);
    }
    out[0].x = L(0);
    out[0].y = L(1);
    out[1].x = L(2);
    out[1].y = L(3);
    out[1].x = (out[1].x - out[0].x) * stretch + out[0].x;
    out[1].y = (out[1].y - out[0].y) * stretch + out[0].y;
    out[0].x += frame->x + frame->dx + 0.0f + 24.0f;
    out[0].y += frame->y + frame->dy + 4.0f + 24.0f;
    out[1].x += frame->x + frame->dx + 0.0f + 24.0f;
    out[1].y += frame->y + frame->dy + 4.0f + 24.0f;
}
