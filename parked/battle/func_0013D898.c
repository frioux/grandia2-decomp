/* Parked: score 3591. Draws a window's shaded back, corners and edges; the vertex set-up is scheduled differently. */
#include "common.h"

typedef struct  {
    f32 width;
    f32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 depth;
    s32 style;
    u32 colors[4];
} Window;
typedef struct  {
    f32 y;
    f32 x;
    f32 z;
    u32 color;
} Vertex;
typedef struct  {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 v0;
    f32 u0;
    f32 u1;
    f32 v1;
} Quad;
extern u8 btlFlareTexList[];
extern u32 __fixunssfsi(f32);

inline static u32 Fade(u32 color, f32 alpha) {
    return (color & 0xFFFFFF) | (((s32) (((s32) (color >> 24)) * alpha)) << 24);
}

void func_0013D898(Window *window) {
    Vertex vertex[4];
    Quad quad;
    f32 z;
    u32 color;
    if (window->alpha <= 0.0f) {
        return;
    }
    {
        f32 left = window->x - 2.0f;
        f32 top = window->y - 2.0f;
        f32 right = (window->width + window->x) + 2.0f;
        f32 bottom = (window->y + window->height) + 2.0f;
        z = (-1.0f) / window->depth;
        vertex[0].x = left;
        vertex[0].y = top;
        vertex[0].z = z;
        vertex[0].color = Fade(window->colors[0], window->alpha);
        vertex[1].x = right;
        do {
        }
        while (0);
        vertex[1].y = top;
        vertex[1].z = z;
        vertex[1].color = Fade(window->colors[1], window->alpha);
        vertex[2].x = left;
        vertex[2].y = bottom;
        vertex[2].z = z;
        do {
            vertex[2].color = Fade(window->colors[2], window->alpha);
        }
        while (0);
        vertex[3].x = right;
        vertex[3].y = bottom;
        vertex[3].z = z;
        vertex[3].color = Fade(window->colors[3], window->alpha);
    }
    ((void (*)(Vertex *, s32, s32)) (*((s32 *) 0x1005E4)))(vertex, 4, 1);
    ((void (*)(void *)) (*((s32 *) 0x100A14)))(btlFlareTexList);
    ((void (*)(s32)) (*((s32 *) 0x100884)))(1);
    do {
    }
    while (0);
    z = (-1.0f) / (window->depth + 0.01f);
    color = __fixunssfsi(window->alpha * 4278190080.0f) | 0xFFFFFF;
    ((void (*)(s32, u32)) (*((s32 *) 0x1009F4)))(window->style + 0x21, color);
    quad.x0 = window->x - 8.0f;
    quad.y0 = window->y - 8.0f;
    quad.x1 = quad.x0 + 16.0f;
    quad.y1 = quad.y0 + 16.0f;
    quad.u0 = 0.01f;
    quad.v0 = 0.01f;
    quad.u1 = 0.5f;
    quad.v1 = 0.5f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, z);
    quad.x0 += window->width;
    quad.x1 = quad.x0 + 16.0f;
    quad.u0 = 0.5f;
    quad.u1 = 1.0f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, z);
    quad.y0 += window->height;
    quad.y1 = quad.y0 + 16.0f;
    quad.v0 = 0.5f;
    quad.v1 = 1.0f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, z);
    quad.x0 = window->x - 8.0f;
    quad.x1 = quad.x0 + 16.0f;
    quad.u0 = 0.0f;
    quad.u1 = 0.5f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, z);
    quad.u0 = 0.01f;
    quad.v0 = 0.01f;
    quad.v1 = 0.99f;
    quad.u1 = 0.99f;
    ((void (*)(s32, u32)) (*((s32 *) 0x1009F4)))(window->style + 0x22, color);
    quad.x0 = window->x + 8.0f;
    quad.y0 = window->y - 16.0f;
    quad.x1 = (quad.x0 + window->width) - 16.0f;
    quad.y1 = quad.y0 + 16.0f;
    quad.u1 = (window->width - 16.0f) * 0.0625f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, z);
    ((void (*)(s32, u32)) (*((s32 *) 0x1009F4)))(window->style + 0x23, color);
    quad.y0 += window->height + 16.0f;
    quad.y1 = quad.y0 + 16.0f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, z);
    ((void (*)(s32, u32)) (*((s32 *) 0x1009F4)))(window->style + 0x24, color);
    quad.x0 = window->x - 16.0f;
    quad.y0 = window->y + 8.0f;
    quad.x1 = quad.x0 + 16.0f;
    quad.y1 = (quad.y0 + window->height) - 16.0f;
    quad.u1 = 0.99f;
    quad.v1 = (window->height - 16.0f) * 0.0625f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, z);
    ((void (*)(s32, u32)) (*((s32 *) 0x1009F4)))(window->style + 0x25, color);
    quad.x0 += window->width + 16.0f;
    quad.x1 = quad.x0 + 16.0f;
    ((void (*)(Quad *, f32)) (*((s32 *) 0x100600)))(&quad, z);
    ((void (*)(void)) (*((s32 *) 0x100880)))();
}
