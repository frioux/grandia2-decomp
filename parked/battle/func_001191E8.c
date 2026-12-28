/* Parked: score 80. Sprite draw; the angle and a function pointer's address swap saved registers. */
#include "common.h"

typedef struct  {
    f32 width;
    f32 height;
    s32 angle;
    s32 flags;
} Sprite001191E8;
typedef struct  {
    f32 width;
    f32 height;
    f32 originX;
    f32 originY;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Frame001191E8;
typedef struct  {
    f32 x;
    f32 y;
    f32 depth;
    f32 axes[4];
    f32 pad1C;
    f32 uv[6];
} Quad001191E8;
extern f32 D_00165728;
extern f32 D_00165738[];
extern f32 func_0015F768(f32 *a, f32 *b);
extern void func_0010D310(f32 *v);

void func_001191E8(Sprite001191E8 *sprite, Frame001191E8 *frame, f32 x, f32 y, f32 z, f32 depth) {
    f32 rect[4];
    f32 uv[4];
    f32 screen[4];
    f32 world[4];
    Quad001191E8 quad;
    f32 *camera;
    f32 distance;
    f32 facing;
    f32 scale;
    s32 temp_new;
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
    func_0010D310(uv);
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
    x = screen[0];
    y = screen[1];
    if (!(sprite->flags & 4)) {
        depth = 1.0f / distance;
    }
    if (sprite->flags & 8) {
        scale = 1.0f;
    } else {
        scale = (D_00165728 * 554.2563f) / distance;
    }
    temp_new = sprite->angle & 0xFFFF;
    do {
        do {
            if (temp_new == 0) {
                if (sprite->flags & 3) {
                    if (sprite->flags & 1) {
                        uv[2] = frame->u0;
                        uv[0] = frame->u1;
                    } else {
                        uv[0] = frame->u0;
                        uv[2] = frame->u1;
                    }
                    if (sprite->flags & 2) {
                        uv[3] = frame->v0;
                        uv[1] = frame->v1;
                    } else {
                        uv[1] = frame->v0;
                        uv[3] = frame->v1;
                    }
                } else {
                    uv[0] = frame->u0;
                    uv[1] = frame->v0;
                    uv[2] = frame->u1;
                    uv[3] = frame->v1;
                }
                rect[0] = x - ((frame->originX * sprite->width) * scale);
                rect[2] = rect[0] + ((frame->width * sprite->width) * scale);
                if (sprite->flags & 0x10) {
                    rect[1] = y - (((frame->originY * sprite->height) * scale) * 0.91f);
                    rect[3] = rect[1] + (((frame->height * sprite->height) * scale) * 0.91f);
                } else {
                    rect[1] = y - ((frame->originY * sprite->height) * scale);
                    rect[3] = rect[1] + ((frame->height * sprite->height) * scale);
                }
                (*((void (**)(f32 *, f32)) 0x100600))(rect, depth);
            } else {
                quad.uv[3] = (quad.uv[4] = 0.0f);
                if (sprite->flags & 1) {
                    quad.uv[0] = frame->u1;
                    quad.uv[2] = frame->u0 - frame->u1;
                } else {
                    quad.uv[0] = frame->u0;
                    quad.uv[2] = frame->u1 - frame->u0;
                }
                if (sprite->flags & 2) {
                    quad.uv[1] = frame->v1;
                    quad.uv[5] = frame->v0 - frame->v1;
                } else {
                    quad.uv[1] = frame->v0;
                    quad.uv[5] = frame->v1 - frame->v0;
                }
                quad.depth = depth;
                if (sprite->flags & 0x10) {
                    s32 angle = ((s32) (((*((f32 (**)(f32, f32)) 0x10190C))(-(frame->originX * sprite->width), -(frame->originY * sprite->height)) * 65536.0) / 6.283184)) + sprite->angle;
                    quad.x = x + (((*((f32 (**)(s32)) 0x100A44))(angle) * (*((f32 (**)(f32)) 0x100A4C))(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * scale);
                    quad.y = y + ((((*((f32 (**)(s32)) 0x100598))(angle) * (*((f32 (**)(f32)) 0x100A4C))(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * scale) * 0.91f);
                    quad.axes[1] = (((frame->width * sprite->width) * scale) * 0.91f) * (*((f32 (**)(s32)) 0x100598))(sprite->angle + 0x4000);
                    quad.axes[3] = (((frame->height * sprite->height) * scale) * 0.91f) * (*((f32 (**)(s32)) 0x100598))(sprite->angle);
                } else {
                    s32 angle = ((s32) (((*((f32 (**)(f32, f32)) 0x10190C))(-(frame->originX * sprite->width), -(frame->originY * sprite->height)) * 65536.0) / 6.283184)) + sprite->angle;
                    quad.x = x + (((*((f32 (**)(s32)) 0x100A44))(angle) * (*((f32 (**)(f32)) 0x100A4C))(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * scale);
                    quad.y = y + (((*((f32 (**)(s32)) 0x100598))(angle) * (*((f32 (**)(f32)) 0x100A4C))(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * scale);
                    quad.axes[1] = ((frame->width * sprite->width) * scale) * (*((f32 (**)(s32)) 0x100598))(sprite->angle + 0x4000);
                    quad.axes[3] = ((frame->height * sprite->height) * scale) * (*((f32 (**)(s32)) 0x100598))(sprite->angle);
                }
                quad.axes[0] = ((frame->width * sprite->width) * scale) * (*((f32 (**)(s32)) 0x100A44))(sprite->angle + 0x4000);
                quad.axes[2] = ((frame->height * sprite->height) * scale) * (*((f32 (**)(s32)) 0x100A44))(sprite->angle);
                (*((void (**)(Quad001191E8 *)) 0x100604))(&quad);
            }
        }
        while (0);
    }
    while (0);
}
