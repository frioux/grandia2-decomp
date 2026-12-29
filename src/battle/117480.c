#include "common.h"
#include "slots.h"

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
} Rect00117480;

#define DRAW(r) ((*(void (**)(Rect00117480 *, f32))njDrawQuadTextureSlot)(r, z))

void BtlDrawQuadTextureOutlined(Rect00117480 *r, s32 flags, f32 z) {
    DRAW(r);
    if (flags & 1) {
        r->x0 += 1.0f;
        r->x1 += 1.0f;
        DRAW(r);
        r->y0 += 1.0f;
        r->y1 += 1.0f;
        DRAW(r);
        r->x0 -= 1.0f;
        r->x1 -= 1.0f;
        DRAW(r);
        r->y0 -= 1.0f;
        r->y1 -= 1.0f;
    }
}
