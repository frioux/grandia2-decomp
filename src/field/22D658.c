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

extern f32 D_0023B7C8[];
extern TexVertex D_0023B6A8[];
extern GaugeVertex D_0023B528[];
extern GaugeState *D_00249860;
extern GaugeState *D_00249864;

void func_0022D658(void) {
    TexVertex *quad;
    TexVertex *quads;
    u32 i;
    f32 width;

    quads = D_0023B6A8;
    for (i = 0; i < 3; i++) {
        f32 *y = &D_0023B7C8[i];

        quad = quads;
        do {
            quad[0].y = quad[2].y = *y;
            quad[3].y = quad[1].y = *y + 32.0f;
            (*(void (**)(TexVertex *, s32, s32, s32)) njDrawTextureSlot)(quad, 4, 100, 1);
            quad += 4;
        } while (quad < &quads[12]);
    }
    width = D_00249860->y * D_00249860->rate * 2.2745099f;
    D_0023B528[6].x = width + 30.0f;
    D_0023B528[7].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&D_0023B528[4], 4, 1);
    width = D_00249860->x * 0.0088502327f;
    D_0023B528[10].x = width + 30.0f;
    D_0023B528[11].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&D_0023B528[8], 4, 1);
    width = D_00249864->y * D_00249864->rate * 2.2745099f;
    D_0023B528[14].x = width + 30.0f;
    D_0023B528[15].x = width + 30.0f;
    (*(void (**)(GaugeVertex *, s32, s32)) njDrawPolygonSlot)(&D_0023B528[12], 4, 1);
}
