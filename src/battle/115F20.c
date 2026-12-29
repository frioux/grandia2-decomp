#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
} Vec00115F20;
typedef union { s32 all; struct { s16 u, v; } s; } Uv00115F20;
typedef struct {
    s32 pos;
    s32 color;
    s32 uv;
    s32 count;
} Sprite00115F20;
typedef struct {
    s32 state;
    s32 started;
} Unk16CBF0;
extern Unk16CBF0 btlScreenFxKind;
extern u8 btlScreenFxTexList[];
extern void Point2ColTexAlloc(Sprite00115F20 *, s32);
extern void Point2ColTexFree(Sprite00115F20 *);
extern void BtlDrawTriangle2D(Sprite00115F20 *, s32, s32, f32);

void FrameEffectTestBlurDraw(void) {
    Sprite00115F20 sprite;
    Vec00115F20 *pos;
    s32 i;
    Unk16CBF0 *state;
    state = &btlScreenFxKind;
    Point2ColTexAlloc(&sprite, 4);
    pos = (Vec00115F20 *)sprite.pos;
    pos[0].x = 0.0f;
    pos[0].y = 0.0f;
    pos[1].x = 640.0f;
    pos[1].y = 0.0f;
    pos[2].x = 0.0f;
    pos[2].y = 480.0f;
    pos[3].x = 640.0f;
    pos[3].y = 480.0f;
    ((Uv00115F20 *)sprite.uv)[0].s.u = 0;
    ((Uv00115F20 *)sprite.uv)[0].s.v = 0;
    ((Uv00115F20 *)sprite.uv)[1].s.u = 160;
    ((Uv00115F20 *)sprite.uv)[1].s.v = 0;
    ((Uv00115F20 *)sprite.uv)[2].s.u = 0;
    ((Uv00115F20 *)sprite.uv)[2].s.v = 240;
    ((Uv00115F20 *)sprite.uv)[3].s.u = 160;
    ((Uv00115F20 *)sprite.uv)[3].s.v = 240;
    ((s32 (*)(void *))*(s32 *)njSetTextureSlot)(btlScreenFxTexList);
    ((s32 (*)(s32))*(s32 *)njSetTextureNumSlot)(0);
    if (state->started != 0) {
        for (i = 0; i < 4; i++) {
            ((u32 *)sprite.color)[i] = 0x80FFFFFF;
        }
        BtlDrawTriangle2D(&sprite, 2, 0x80000062, -3.0f);
    } else {
        state->started = 1;
    }
    ((void (*)(s32))*(s32 *)njRenderTextureNumSlot)(0);
    for (i = 0; i < 4; i++) {
        ((u32 *)sprite.color)[i] = 0xFFFFFFFF;
    }
    pos = (Vec00115F20 *)sprite.pos;
    pos[0].x = 0.0f;
    pos[0].y = 0.0f;
    pos[1].x = 640.0f;
    pos[1].y = 0.0f;
    pos[2].x = 0.0f;
    pos[2].y = 480.0f;
    pos[3].x = 640.0f;
    pos[3].y = 480.0f;
    BtlDrawTriangle2D(&sprite, 2, 0x80000022, -3.0f);
    Point2ColTexFree(&sprite);
}
