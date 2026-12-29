#include "common.h"
#include "slots.h"

typedef struct {
    f32 width;
    f32 height;
    s32 angle;
    s32 flags;
    s32 colour;
    s32 fade;
} Sprite001198A0;
typedef struct {
    f32 width;
    f32 height;
    f32 originX;
    f32 originY;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Frame001198A0;
typedef struct {
    f32 x;
    f32 y;
    f32 depth;
    f32 u;
    f32 v;
    s32 colour;
    s32 fade;
} Vertex001198A0;
extern f32 btlCameraShotFovScale;
extern f32 btlCameraView[];
extern f32 MtxDot4();
extern void UtilVecNormalize();

/* Draws a sprite that faces the camera at a place in the world, as four corners with colours of their own. */
void BtlSpriteDraw3dStrip(Sprite001198A0 *sprite, Frame001198A0 *frame, f32 x, f32 y, f32 z, f32 depth) {
    f32 rect[4];
    f32 uv[4];
    f32 screen[4];
    f32 world[4];
    Vertex001198A0 vertex[4];
    f32 *camera;
    f32 distance;
    f32 facing;
    s32 flags;
    s32 i;
    Vertex001198A0 *v;
    camera = btlCameraView;
    rect[0] = x - *camera++;
    rect[1] = y - *camera++;
    rect[2] = z - *camera++;
    uv[0] = *camera++;
    uv[1] = *camera++;
    uv[2] = *camera++;
    rect[3] = 0.0f;
    uv[3] = 0.0f;
    distance = sqrtf(MtxDot4(rect, rect));
    UtilVecNormalize(rect);
    UtilVecNormalize(uv);
    facing = MtxDot4(rect, uv);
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
    (*((void (**)(s32, f32 *, f32 *)) njProjectScreenSlot))(0, world, screen);
    x = screen[0];
    y = screen[1];
    flags = sprite->flags;
    if (!(flags & 4)) {
        depth = 1.0f / distance;
    }
    if (flags & 8) {
        z = 1.0f;
    } else {
        z = (btlCameraShotFovScale * 554.2563f) / distance;
    }
    if (flags & 1) {
        vertex[0].u = vertex[1].u = frame->u1;
        vertex[2].u = vertex[3].u = frame->u0;
    } else {
        vertex[0].u = vertex[1].u = frame->u0;
        vertex[2].u = vertex[3].u = frame->u1;
    }
    if (flags & 2) {
        vertex[0].v = vertex[2].v = frame->v1;
        vertex[1].v = vertex[3].v = frame->v0;
    } else {
        vertex[0].v = vertex[2].v = frame->v0;
        vertex[1].v = vertex[3].v = frame->v1;
    }
    if ((sprite->angle & 0xFFFF) == 0) {
        vertex[0].x = vertex[1].x = x - frame->originX * sprite->width * z;
        vertex[2].x = vertex[3].x = vertex[0].x + frame->width * sprite->width * z;
        /* Both arms are the same: the second one probably should not squeeze. */
        if (flags & 0x10) {
            vertex[0].y = vertex[2].y = y - frame->originY * sprite->height * z * 0.91f;
            vertex[1].y = vertex[3].y = vertex[0].y + frame->height * sprite->height * z * 0.91f;
        } else {
            vertex[0].y = vertex[2].y = y - frame->originY * sprite->height * z * 0.91f;
            vertex[1].y = vertex[3].y = vertex[0].y + frame->height * sprite->height * z * 0.91f;
        }
    } else {
        if (flags & 0x10) {
            s32 angle = ((s32) ((atan2f(-(frame->originX * sprite->width), -(frame->originY * sprite->height)) * 65536.0) / 6.283184)) + sprite->angle;
            vertex[0].x = x + ((njSin(angle) * njSqrt(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * z);
            vertex[0].y = y + (((njCos(angle) * njSqrt(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * z) * 0.91f);
            vertex[1].y = (((frame->height * sprite->height) * njCos(sprite->angle)) * z) * 0.91f;
            vertex[2].y = (((frame->width * sprite->width) * njCos(sprite->angle + 0x4000)) * z) * 0.91f;
        } else {
            s32 angle = ((s32) ((atan2f(-(frame->originX * sprite->width), -(frame->originY * sprite->height)) * 65536.0) / 6.283184)) + sprite->angle;
            vertex[0].x = x + ((njSin(angle) * njSqrt(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * z);
            vertex[0].y = y + ((njCos(angle) * njSqrt(((frame->originX * sprite->width) * (frame->originX * sprite->width)) + ((frame->originY * sprite->height) * (frame->originY * sprite->height)))) * z);
            vertex[1].y = ((frame->height * sprite->height) * njCos(sprite->angle)) * z;
            vertex[2].y = ((frame->width * sprite->width) * njCos(sprite->angle + 0x4000)) * z;
        }
        vertex[1].x = ((frame->height * sprite->height) * njSin(sprite->angle)) * z;
        vertex[2].x = ((frame->width * sprite->width) * njSin(sprite->angle + 0x4000)) * z;
        vertex[3].x = (vertex[1].x + vertex[2].x) + vertex[0].x;
        vertex[3].y = (vertex[1].y + vertex[2].y) + vertex[0].y;
        vertex[1].x += vertex[0].x;
        vertex[1].y += vertex[0].y;
        vertex[2].x += vertex[0].x;
        vertex[2].y += vertex[0].y;
    }
    for (i = 0, v = vertex; i < 4; i++, v++) {
        v->depth = depth;
        v->colour = sprite->colour;
        v->fade = sprite->fade;
    }
    (*((void (**)(Vertex001198A0 *, s32, s32, s32)) func_00258EE8Slot))(vertex, 4, njGetTextureNum(), 1);
}
