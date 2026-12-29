/* Parked: score 375. The first constants are loaded later than on the disc. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
} Vec00115F20;
typedef struct  {
    s32 u : 16;
    s32 v : 16;
} Uv00115F20;
typedef struct  {
    s32 pos;
    s32 color;
    s32 uv;
    s32 count;
} Sprite00115F20;
typedef struct  {
    s32 state;
    s32 started;
} Unk16CBF0;
extern Unk16CBF0 btlScreenFxKind;
extern u8 btlScreenFxTexList[];
extern void BtlKeyListAlloc8(Sprite00115F20 *, s32);
extern void BtlKeyListFree8(Sprite00115F20 *);
extern void BtlDrawTriangle2D(Sprite00115F20 *, s32, s32, f32);

void FrameEffectTestBlurDraw(void) {
    Sprite00115F20 sprite;
    Vec00115F20 *pos;
    s32 i;
    Unk16CBF0 *state;
    state = &btlScreenFxKind;
    BtlKeyListAlloc8(&sprite, 4);
    pos = (Vec00115F20 *) sprite.pos;
    pos[0].x = 0.0f;
    pos[0].y = 0.0f;
    pos[1].x = 640.0f;
    pos[1].y = 0.0f;
    pos[2].x = 0.0f;
    pos[2].y = 480.0f;
    pos[3].x = 640.0f;
    pos[3].y = 480.0f;
    do {
    } while (0);
    ((Uv00115F20 *) sprite.uv)[0].u = 0;
    ((Uv00115F20 *) sprite.uv)[0].v = 0;
    ((Uv00115F20 *) sprite.uv)[1].u = 160;
    ((Uv00115F20 *) sprite.uv)[1].v = 0;
    ((Uv00115F20 *) sprite.uv)[2].u = 0;
    ((Uv00115F20 *) sprite.uv)[2].v = 240;
    ((Uv00115F20 *) sprite.uv)[3].u = 160;
    ((Uv00115F20 *) sprite.uv)[3].v = 240;
    ((void (*)(void *)) (*((s32 *) 0x100A14)))(btlScreenFxTexList);
    ((void (*)(s32)) (*((s32 *) 0x100A24)))(0);
    if (state->started != 0) {
        for (i = 0; i < 4; i++) {
            ((u32 *) sprite.color)[i] = 0x80FFFFFF;
        }
        BtlDrawTriangle2D(&sprite, 2, 0x80000062, -3.0f);
    } else {
        state->started = 1;
    }
    ((void (*)(s32)) (*((s32 *) 0x1008E4)))(0);
    for (i = 0; i < 4; i++) {
        ((u32 *) sprite.color)[i] = 0xFFFFFFFF;
    }
    pos = (Vec00115F20 *) sprite.pos;
    pos[0].x = 0.0f;
    pos[0].y = 0.0f;
    pos[1].x = 640.0f;
    pos[1].y = 0.0f;
    pos[2].x = 0.0f;
    pos[2].y = 480.0f;
    pos[3].x = 640.0f;
    pos[3].y = 480.0f;
    BtlDrawTriangle2D(&sprite, 2, 0x80000022, -3.0f);
    BtlKeyListFree8(&sprite);
}
