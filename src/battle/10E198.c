#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
} Vec0010E198;

typedef struct {
    Vec0010E198 *pos;
} Sprite0010E198;

#define DRAW (*(void (**)(Sprite0010E198 *, s32, f32, s32))njDrawTriangle2DSlot)

void BtlDrawQuadOutlined(Sprite0010E198 *sprite, s32 outline, f32 z, f32 dx) {
    Vec0010E198 pos[4];
    Vec0010E198 *saved;
    s32 i;
    Vec0010E198 *d;
    Vec0010E198 *src;

    saved = sprite->pos;
    d = pos;
    src = saved;
    for (i = 3; i >= 0; i--) {
        d->x = src->x;
        d->y = src->y;
        src++;
        d++;
    }
    sprite->pos = pos;
    d = pos;
    for (i = 1; i >= 0; i--) {
        d->x += dx;
        d++;
    }
    DRAW(sprite, 2, z, 0x80000062);
    if (outline != 0) {
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->x += 1.0f;
            d++;
        }
        DRAW(sprite, 2, z, 0x80000062);
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->y += 1.0f;
            d++;
        }
        DRAW(sprite, 2, z, 0x80000062);
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->x -= 1.0f;
            d++;
        }
        DRAW(sprite, 2, z, 0x80000062);
    }
    sprite->pos = saved;
}
