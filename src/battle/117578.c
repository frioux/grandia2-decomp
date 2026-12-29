#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
} Point00117578;

#define DRAW(p) ((*(void (**)(Point00117578 *))njDrawQuadTextureExSlot)(p))

void BtlDrawSpriteTurnedOutlined(Point00117578 *p, s32 flags) {
    DRAW(p);
    if (flags & 1) {
        p->x += 1.0f;
        DRAW(p);
        p->y += 1.0f;
        DRAW(p);
        p->x -= 1.0f;
        DRAW(p);
        p->y -= 1.0f;
    }
}
