/* Parked: score 1216. The four-vertex form of the sprite draw; saved registers of the position differ. */
#include "common.h"

typedef struct  {
    f32 width;
    f32 height;
    s32 angle;
    s32 flags;
    s32 colour;
    s32 fade;
} Sprite001198A0;
typedef struct  {
    f32 width;
    f32 height;
    f32 originX;
    f32 originY;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Frame001198A0;
typedef struct  {
    f32 x;
    f32 y;
    f32 depth;
    f32 u;
    f32 v;
    s32 colour;
    s32 fade;
} Vertex001198A0;
extern f32 D_00165728;
extern f32 D_00165738[];
extern f32 func_0015F768();
extern void func_0010D310();

void func_001198A0(Sprite001198A0 *sprite, Frame001198A0 *frame, f32 x, f32 y, f32 z, f32 depth) {
    f32 rect[4];
    f32 uv[4];
    f32 screen[4];
    f32 world[4];
    Vertex001198A0 vertex[4];
    f32 *camera;
    f32 distance;
    f32 facing;
    f32 scale;
    s32 flags;
    s32 i;
    camera = D_00165738;
    rect[0] = x - (*(camera++));
    rect[1] = y - (*(camera++));
    rect[2] = z - (*(camera++));
    uv[0] = *(camera++);
    uv[1] = *(camera++);
    uv[2] = *(camera++);
    rect[3] = 0.0f;
    uv[3] = 0.0f;
    distance = (*((f32 (**)(f32)) 0x101994))(func_0015F768(rect, rect));
    func_0010D310(rect);
    func_0010D310(uv, frame);
    facing = func_0015F768(rect, uv);
    if (facing <= 0.0f) {
        return;
    }
    distance *= facing;
    if (distance < 4.0f) {
        return;
    }
    world[0] = x;
    world[1] = y;
    world[2] = z;
    (*((void (**)(s32, f32 *, f32 *)) 0x10083C))(0, world, screen);
    y = screen[1];
    flags = sprite->flags;
    x = screen[0];
    if (!(flags & 4)) {
        depth = 1.0f / distance;
    }
    if (flags & 8) {
        scale = 1.0f;
    } else {
        scale = (D_00165728 * 554.2563f) / distance;
    }
    if (flags & 1) {
        vertex[0].u = (vertex[1].u = frame->u1);
        vertex[2].u = (vertex[3].u = frame->u0);
    } else {
        vertex[0].u = (vertex[1].u = frame->u0);
        vertex[2].u = (vertex[3].u = frame->u1);
    }
    if (flags & 2) {
        vertex[0].v = (vertex[2].v = frame->v1);
        vertex[1].v = (vertex[3].v = frame->v0);
    } else {
        vertex[0].v = (vertex[2].v = frame->v0);
        vertex[1].v = (vertex[3].v = frame->v1);
    }
    if ((sprite->angle & 0xFFFF) == 0) {
        vertex[0].x = (vertex[1].x = x - ((frame->originX * sprite->width) * scale));
        vertex[3].x = (vertex[2].x = vertex[0].x + ((frame->width * sprite->width) * scale));
        do {
        }
        while (0);
        vertex[0].y = (vertex[2].y = y - (((frame->originY * sprite->height) * scale) * 0.91f));
        vertex[3].y = (vertex[1].y = vertex[0].y + (((frame->height * sprite->height) * scale) * 0.91f));
    } else {
        if (flags & 0x10) {
            s32 angle = ((s32) (((*((f32 (**)(f32, f32)) 0x10190C))(-(frame->originX * sprite->width), -(frame->originY * sprite->height)) * 65536.0) / 6.283184)) + sprite->angle;
            vertex[0].x = x + (((*((f32 (**)(s32)) 0x100A44))(angle) * (*((f32 (**)(f32)) 0x100A4C))(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * scale);
            vertex[0].y = y + ((((*((f32 (**)(s32)) 0x100598))(angle) * (*((f32 (**)(f32)) 0x100A4C))(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * scale) * 0.91f);
            vertex[1].y = (((frame->height * sprite->height) * (*((f32 (**)(s32)) 0x100598))(sprite->angle)) * scale) * 0.91f;
            vertex[2].y = (((frame->width * sprite->width) * (*((f32 (**)(s32)) 0x100598))(sprite->angle + 0x4000)) * scale) * 0.91f;
        } else {
            s32 angle = ((s32) (((*((f32 (**)(f32, f32)) 0x10190C))(-(frame->originX * sprite->width), -(frame->originY * sprite->height)) * 65536.0) / 6.283184)) + sprite->angle;
            vertex[0].x = x + (((*((f32 (**)(s32)) 0x100A44))(angle) * (*((f32 (**)(f32)) 0x100A4C))(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * scale);
            vertex[0].y = y + (((*((f32 (**)(s32)) 0x100598))(angle) * (*((f32 (**)(f32)) 0x100A4C))(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * scale);
            vertex[1].y = ((frame->height * sprite->height) * (*((f32 (**)(s32)) 0x100598))(sprite->angle)) * scale;
            vertex[2].y = ((frame->width * sprite->width) * (*((f32 (**)(s32)) 0x100598))(sprite->angle + 0x4000)) * scale;
        }
        vertex[1].x = ((frame->height * sprite->height) * (*((f32 (**)(s32)) 0x100A44))(sprite->angle)) * scale;
        vertex[2].x = ((frame->width * sprite->width) * (*((f32 (**)(s32)) 0x100A44))(sprite->angle + 0x4000)) * scale;
        vertex[3].x = (vertex[1].x + vertex[2].x) + vertex[0].x;
        vertex[3].y = (vertex[1].y + vertex[2].y) + vertex[0].y;
        vertex[1].x += vertex[0].x;
        vertex[1].y += vertex[0].y;
        vertex[2].x += vertex[0].x;
        vertex[2].y += vertex[0].y;
    }
    for (i = 0; i < 4; i++) {
        vertex[i].depth = depth;
        do {
        }
        while (0);
        while (0) {
            vertex[i].colour = sprite->colour;
        }
        vertex[i].fade = sprite->fade;
    }
    (*((void (**)(Vertex001198A0 *, s32, s32, s32)) 0x100640))(vertex, 4, (*((s32 (**)(void)) 0x1006F4))(), 1);
}
