#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
    f32 u;
    f32 v;
} TexVertex;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
} GaugeVertex;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 rate;
} GaugeState;

extern f32 gMiniGameGaugeFrameTops[];
extern TexVertex gMiniGameGaugeFrameVerts[];
extern GaugeVertex gFieldBarSlideVerts[];
extern GaugeState *gMiniGamePlayer;
extern GaugeState *gMiniGameRival;

void MiniGameGaugesDraw(void) {
    TexVertex *quad;
    TexVertex *quads;
    u32 i;
    f32 width;

    quads = gMiniGameGaugeFrameVerts;
    for (i = 0; i < 3; i++) {
        f32 *y = &gMiniGameGaugeFrameTops[i];

        quad = quads;
        do {
            quad[0].y = quad[2].y = *y;
            quad[3].y = quad[1].y = *y + 32.0f;
            (*(void (**)(TexVertex *, s32, s32, s32)) njDrawTextureSlot)(quad, 4, 100, 1);
            quad += 4;
        } while (quad < &quads[12]);
    }
    width = gMiniGamePlayer->y * gMiniGamePlayer->rate * 2.2745099f;
    gFieldBarSlideVerts[6].x = width + 30.0f;
    gFieldBarSlideVerts[7].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&gFieldBarSlideVerts[4], 4, 1);
    width = gMiniGamePlayer->x * 0.0088502327f;
    gFieldBarSlideVerts[10].x = width + 30.0f;
    gFieldBarSlideVerts[11].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&gFieldBarSlideVerts[8], 4, 1);
    width = gMiniGameRival->y * gMiniGameRival->rate * 2.2745099f;
    gFieldBarSlideVerts[14].x = width + 30.0f;
    gFieldBarSlideVerts[15].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&gFieldBarSlideVerts[12], 4, 1);
}
