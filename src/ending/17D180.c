#include "common.h"
#include "slots.h"

typedef struct {
    f32 x0, y0, x1, y1, x2, y2, x3, y3;
    u32 color0, color1, color2, color3;
    s16 u0, v0, u1, v1, u2, v2, u3, v3;
} Quad;
extern Quad gEndingLineQuads[24];

void EndingHeapAlloc(void) {
    (*(void (**)(void))memAllocSlot)();
}

void EndingHeapFree(void) {
    (*(void (**)(void))memFreeSlot)();
}

void EndingInitLineQuads(void) {
    s32 i;
    Quad *q = gEndingLineQuads;

    for (i = 0; i < 24; i++) {
        q->x0 = 64.0f;
        q->y0 = 1100.0f;
        q->x1 = 576.0f;
        q->y1 = 1100.0f;
        q->x2 = 576.0f;
        q->y2 = 1132.0f;
        q->x3 = 64.0f;
        q->y3 = 1132.0f;
        q->color0 = 0xFFFFFFFF;
        q->color1 = 0xFFFFFFFF;
        q->color2 = 0xFFFFFFFF;
        q->color3 = 0xFFFFFFFF;
        q->u0 = 0;
        q->v0 = 0;
        q->u1 = 0xFF;
        q->v1 = 0;
        q->u2 = 0xFF;
        q->v2 = 0xFF;
        q->u3 = 0;
        q->v3 = 0xFF;
        q++;
    }
}
