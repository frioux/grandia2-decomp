/* Parked: score 1840. The vertex pointers are volatile only to force the reloads the disc has. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
} Vec00115F20;
typedef struct  {
    s16 u;
    s16 v;
} Uv00115F20;
typedef struct  {
    Vec00115F20 *volatile pos;
    u32 *volatile color;
    Uv00115F20 *volatile uv;
    s32 count;
} Sprite00115F20;
typedef struct  {
    s32 state;
    s32 started;
} Unk16CBF0;
extern Unk16CBF0 D_16CBF0;
extern u8 D_16CBE8[];
extern void func_0010B0B0(Sprite00115F20 *, s32);
extern void func_0010B130(Sprite00115F20 *);
extern void func_0010DEB8(Sprite00115F20 *, s32, s32, f32);

void func_00115F20(void) {
    Sprite00115F20 sprite;
    Vec00115F20 *pos;
    s32 i;
    Unk16CBF0 *state;
    state = &D_16CBF0;
    func_0010B0B0(&sprite, 4);
    pos = sprite.pos;
    pos[0].x = 0.0f;
    pos[0].y = 0.0f;
    pos[1].x = 640.0f;
    pos[1].y = 0.0f;
    pos[2].x = 0.0f;
    pos[2].y = 480.0f;
    pos[3].x = 640.0f;
    pos[3].y = 480.0f;
    sprite.uv[0].u = 0;
    sprite.uv[0].v = 0;
    sprite.uv[1].u = 160;
    sprite.uv[1].v = 0;
    sprite.uv[2].u = 0;
    sprite.uv[2].v = 240;
    sprite.uv[3].u = 160;
    sprite.uv[3].v = 240;
    ((void (*)(void *)) (*((s32 *) 0x100A14)))(D_16CBE8);
    ((void (*)(s32)) (*((s32 *) 0x100A24)))(0);
    if (state->started != 0) {
        for (i = 0; i < 4; i++) {
            sprite.color[i] = 0x80FFFFFF;
        }
        func_0010DEB8(&sprite, 2, 0x80000062, -3.0f);
    } else {
        state->started = 1;
    }
    ((void (*)(s32)) (*((s32 *) 0x1008E4)))(0);
    for (i = 0; i < 4; i++) {
        sprite.color[i] = 0xFFFFFFFF;
    }
    pos = sprite.pos;
    pos[0].x = 0.0f;
    pos[0].y = 0.0f;
    pos[1].x = 640.0f;
    pos[1].y = 0.0f;
    pos[2].x = 0.0f;
    pos[2].y = 480.0f;
    pos[3].x = 640.0f;
    pos[3].y = 480.0f;
    func_0010DEB8(&sprite, 2, 0x80000022, -3.0f);
    func_0010B130(&sprite);
}
