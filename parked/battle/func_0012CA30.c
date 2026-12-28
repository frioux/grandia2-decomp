/* Parked: score 1440. Register numbers in the set up and the order of the corner stores. */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec0012CA30;

typedef struct {
    f32 size;
    f32 mark;               /* +0x4 */
    u8 pad8[8];
    Vec0012CA30 at;         /* +0x10 */
    s32 turn;               /* +0x1C */
} Splash0012CA30;

typedef struct {
    Vec0012CA30 at;
    f32 width;
    f32 height;
    s32 unk14;
    void *texture;
    void *uv;
} Ground0012CA30;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} Vertex0012CA30;

typedef struct {
    u8 pad0[0x40];
    s32 light[3];
} View0012CA30;

extern u8 D_00167C08[];
extern u8 D_00161AB8[];
extern Splash0012CA30 D_0016D958[];
extern View0012CA30 D_001655E8;
extern u32 __fixunssfsi(f32);

/* Draws the splashes: their marks on the ground, then the rings. */
void func_0012CA30(void) {
    Ground0012CA30 ground;
    Vertex0012CA30 quad[4];
    Splash0012CA30 *splash;
    s32 i;
    f32 x;
    f32 z;
    f32 w;

    ground.texture = D_00161AB8;
    ground.uv = D_00167C08;
    ground.unk14 = 0;
    for (i = 0x7F, splash = D_0016D958; i >= 0; i--, splash++) {
        if (splash->size <= 0.0f) {
            continue;
        }
        ground.width = ground.height = splash->mark;
        ground.at = splash->at;
        ((void (*)(Ground0012CA30 *, s32, s32)) *(s32 *)0x100618)(&ground, splash->turn, 0x30);
    }
    ((s32 (*)(void *)) *(s32 *)0x100A14)(D_00161AB8);
    ((void (*)(s32)) *(s32 *)0x100A24)(0);
    ((void (*)(s32)) *(s32 *)0x10062C)(1);
    quad[0].color = D_001655E8.light[0] + D_001655E8.light[1] + D_001655E8.light[2];
    quad[0].y = quad[1].y = quad[2].y = quad[3].y = 0.01f;
    quad[0].u = quad[0].v = quad[1].u = quad[2].v = 0.0f;
    quad[1].v = quad[2].u = quad[3].u = quad[3].v = 1.0f;
    for (i = 0x7F, splash = D_0016D958; i >= 0; i--, splash++) {
        if (splash->size <= 0.0f) {
            continue;
        }
        quad[0].color &= 0xFFFFFF;
        quad[0].color += __fixunssfsi(splash->size * 2415919104.0f) & 0xFF000000;
        quad[1].color = quad[2].color = quad[3].color = quad[0].color;
        x = splash->at.x;
        w = splash->mark;
        z = splash->at.z;
        quad[0].x = x;
        quad[0].z = z + w;
        quad[1].x = x + w;
        quad[1].z = z;
        quad[2].x = x - w;
        quad[2].z = z;
        quad[3].x = x;
        quad[3].z = z - w;
        ((void (*)(Vertex0012CA30 *, s32)) *(s32 *)0x100628)(quad, 4);
    }
    ((void (*)(void)) *(s32 *)0x100624)();
}
