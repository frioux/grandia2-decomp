#include "common.h"
#include "slots.h"

typedef struct {
    f32 x, y, z;
} Vec0012CA30;

/* A puff of battle dust and the mark it leaves on the ground. */
typedef struct {
    f32 size;                   /* +0x0 0 when free */
    f32 mark;                   /* +0x4 */
    u8 pad8[8];
    Vec0012CA30 at;             /* +0x10 */
    s32 frame;                  /* +0x1C */
} Dust0012CA30;

/* The library's sprite (NJS_SPRITE). */
typedef struct {
    Vec0012CA30 p;
    f32 sx, sy;
    s32 ang;
    void *tlist;
    void *tanim;
} Sprite0012CA30;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} Vertex0012CA30;

typedef struct {
    u8 pad0[0x40];
    s32 light[3];
} View0012CA30;

extern u8 ptclBtlDustAnim[];
extern u8 btlFlareTexList[];
extern Dust0012CA30 ptclBtlDustPool[];
extern View0012CA30 envStageParam;

/* Draws the dust: the puffs as sprites, then the marks as quads on the ground. */
void PtclBtlDustDraw(void) {
    Sprite0012CA30 sprite;
    Vertex0012CA30 quad[4];
    Dust0012CA30 *dust;
    s32 i;
    s32 j;
    f32 x;
    f32 z;
    f32 w;

    sprite.tlist = btlFlareTexList;
    sprite.tanim = ptclBtlDustAnim;
    sprite.ang = 0;
    for (i = 0; i < 128; i++) {
        if (ptclBtlDustPool[i].size <= 0.0f) {
            continue;
        }
        sprite.sx = sprite.sy = ptclBtlDustPool[i].mark;
        sprite.p = ptclBtlDustPool[i].at;
        ((void (*)(Sprite0012CA30 *, s32, s32))*(s32 *)njDrawSprite3DSlot)(&sprite, ptclBtlDustPool[i].frame, 0x30);
    }
    ((s32 (*)(void *))*(s32 *)njSetTextureSlot)(btlFlareTexList);
    ((void (*)(s32))*(s32 *)njSetTextureNumSlot)(0);
    ((void (*)(s32))*(s32 *)njDrawTexture3DExStartSlot)(1);
    quad[0].u = quad[0].v = quad[1].u = quad[2].v = 0.0f;
    quad[1].v = quad[2].u = quad[3].u = quad[3].v = 1.0f;
    quad[0].y = quad[1].y = quad[2].y = quad[3].y = 0.01f;
    quad[0].color = envStageParam.light[0] + envStageParam.light[1] + envStageParam.light[2];
    for (j = 0, dust = ptclBtlDustPool; j < 128; j++, dust++) {
        if (dust->size <= 0.0f) {
            continue;
        }
        quad[0].color &= 0xFFFFFF;
        quad[0].color += (u32)(dust->size * 2415919104.0f) & 0xFF000000;
        quad[1].color = quad[2].color = quad[3].color = quad[0].color;
        x = dust->at.x;
        w = dust->mark;
        z = dust->at.z;
        quad[0].x = quad[3].x = x;
        quad[1].z = quad[2].z = z;
        quad[1].x = x + w;
        quad[2].x = x - w;
        quad[0].z = z + w;
        quad[3].z = z - w;
        ((void (*)(Vertex0012CA30 *, s32))*(s32 *)njDrawTexture3DExSetDataSlot)(quad, 4);
    }
    ((void (*)(void))*(s32 *)njDrawTexture3DExEndSlot)();
}
