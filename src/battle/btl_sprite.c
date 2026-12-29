/* Sprites on screen and in the world. */
#include "common.h"
#include "slots.h"
#include "btl_draw.h"
#include "btl_camera.h"

typedef struct {
    f32 x0, y0, x1, y1;     /* +0x0 */
    f32 u0, v0, u1, v1;     /* +0x10 */
} Rect00118B08;

typedef struct {
    f32 x, y, z;            /* +0x0 */
    f32 ax, ay;             /* +0xC */
    f32 bx, by;             /* +0x14 */
    f32 pad;
    f32 u, v;               /* +0x20 */
    f32 ux, uy;
    f32 vx, vy;
} Turned00118B08;

typedef struct {
    f32 x;
    f32 y;
    f32 depth;
    f32 axes[4];
    f32 pad1C;
    f32 uv[6];
} Quad001191E8;

extern f32 MtxDot4(f32 *a, f32 *b);
extern void UtilVecNormalize(f32 *v);

/* Draws a sprite frame at a point, turned if the style says so. */
void BtlSpriteDraw(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z) {
    if (!(style->angle & 0xFFFF)) {
        Rect00118B08 rect;

        if (style->flags & 3) {
            if (style->flags & 1) {
                rect.u1 = frame->u0;
                rect.u0 = frame->u1;
            } else {
                rect.u0 = frame->u0;
                rect.u1 = frame->u1;
            }
            if (style->flags & 2) {
                rect.v1 = frame->v0;
                rect.v0 = frame->v1;
            } else {
                rect.v0 = frame->v0;
                rect.v1 = frame->v1;
            }
        } else {
            rect.u0 = frame->u0;
            rect.v0 = frame->v0;
            rect.u1 = frame->u1;
            rect.v1 = frame->v1;
        }
        rect.x0 = x - frame->originX * style->scaleX;
        rect.y0 = y - frame->originY * style->scaleY;
        rect.x1 = rect.x0 + frame->width * style->scaleX;
        rect.y1 = rect.y0 + frame->height * style->scaleY;
        njDrawQuadTexture(&rect, z);
    } else {
        Turned00118B08 turned;
        s32 base;

        turned.uy = turned.vx = 0.0f;
        if (style->flags & 1) {
            turned.u = frame->u1;
            turned.ux = frame->u0 - turned.u;
        } else {
            turned.u = frame->u0;
            turned.ux = frame->u1 - turned.u;
        }
        if (style->flags & 2) {
            turned.v = frame->v1;
            turned.vy = frame->v0 - turned.v;
        } else {
            turned.v = frame->v0;
            turned.vy = frame->v1 - turned.v;
        }
        base = (s32)(atan2f(-(frame->originX * style->scaleX), -(frame->originY * style->scaleY))
                     * 65536.0 / 6.283184) + style->angle;
        turned.x = x + njSin(base) * njSqrt(frame->originX * style->scaleX * (frame->originX * style->scaleX) +
                                        frame->originY * style->scaleY * (frame->originY * style->scaleY));
        turned.y = y + njCos(base) * njSqrt(frame->originX * style->scaleX * (frame->originX * style->scaleX) +
                                        frame->originY * style->scaleY * (frame->originY * style->scaleY));
        turned.z = z;
        turned.ax = frame->width * style->scaleX * njSin(style->angle + 0x4000);
        turned.ay = frame->width * style->scaleX * njCos(style->angle + 0x4000);
        turned.bx = frame->height * style->scaleY * njSin(style->angle);
        turned.by = frame->height * style->scaleY * njCos(style->angle);
        njDrawQuadTextureEx(&turned);
    }
}

/* The same sprite as a four-cornered strip. */
void BtlSpriteDrawStrip(SpriteStyle *style, const SpriteFrame *frame, f32 x, f32 y, f32 z) {
    BtlVertex vertex[4];
    s32 base;
    s32 i;

    if (style->flags & 1) {
        vertex[0].u = vertex[1].u = frame->u1;
        vertex[2].u = vertex[3].u = frame->u0;
    } else {
        vertex[0].u = vertex[1].u = frame->u0;
        vertex[2].u = vertex[3].u = frame->u1;
    }
    if (style->flags & 2) {
        vertex[0].v = vertex[2].v = frame->v1;
        vertex[1].v = vertex[3].v = frame->v0;
    } else {
        vertex[0].v = vertex[2].v = frame->v0;
        vertex[1].v = vertex[3].v = frame->v1;
    }
    if (!(style->angle & 0xFFFF)) {
//P
        vertex[0].x = vertex[1].x = x - frame->originX * style->scaleX;
        vertex[0].y = vertex[2].y = y - frame->originY * style->scaleY;
        vertex[2].x = vertex[3].x = vertex[0].x + frame->width * style->scaleX;
        vertex[1].y = vertex[3].y = vertex[0].y + frame->height * style->scaleY;
    } else {
        base = (s32)(atan2f(-(frame->originX * style->scaleX), -(frame->originY * style->scaleY))
                     * 65536.0 / 6.283184) + style->angle;
        vertex[0].x = x + njSin(base) * njSqrt(frame->originX * style->scaleX * (frame->originX * style->scaleX) +
                                           frame->originY * style->scaleY * (frame->originY * style->scaleY));
        vertex[0].y = y + njCos(base) * njSqrt(frame->originX * style->scaleX * (frame->originX * style->scaleX) +
                                           frame->originY * style->scaleY * (frame->originY * style->scaleY));
        vertex[1].x = frame->height * style->scaleY * njSin(style->angle);
        vertex[1].y = frame->height * style->scaleY * njCos(style->angle);
        vertex[2].x = frame->width * style->scaleX * njSin(style->angle + 0x4000);
        vertex[2].y = frame->width * style->scaleX * njCos(style->angle + 0x4000);
        vertex[3].x = vertex[1].x + vertex[2].x + vertex[0].x;
        vertex[3].y = vertex[1].y + vertex[2].y + vertex[0].y;
        vertex[1].x += vertex[0].x;
        vertex[1].y += vertex[0].y;
        vertex[2].x += vertex[0].x;
        vertex[2].y += vertex[0].y;
    }
    {
        BtlVertex *v = vertex;

        for (i = 3; i >= 0; i--) {
            v->z = z;
            v->color = style->color;
            v->specular = style->specular;
            v++;
        }
    }
    thDrawPolygonByGbix(vertex, 4, njGetTextureNum(), 1);
}

void BtlSpriteDraw3d(SpriteStyle *sprite, const SpriteFrame *frame, f32 x, f32 y, f32 z, f32 depth) {
    f32 rect[4];
    f32 uv[4];
    f32 screen[4];
    f32 world[4];
    Quad001191E8 quad;
    f32 *camera;
    f32 distance;
    f32 facing;
    camera = &btlCameraView.p.x;
    rect[0] = x - (*(camera++));
    rect[1] = y - (*(camera++));
    rect[2] = z - (*(camera++));
    uv[0] = *(camera++);
    uv[1] = *(camera++);
    uv[2] = *(camera++);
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
    if (!(sprite->flags & 4)) {
        depth = 1.0f / distance;
    }
    if (sprite->flags & 8) {
        z = 1.0f;
    } else {
        z = (btlCameraShot.fovScale * 554.2563f) / distance;
    }
            if ((sprite->angle & 0xFFFF) == 0) {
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
                rect[0] = x - ((frame->originX * sprite->scaleX) * z);
                rect[2] = rect[0] + ((frame->width * sprite->scaleX) * z);
                if (sprite->flags & 0x10) {
                    rect[1] = y - (((frame->originY * sprite->scaleY) * z) * 0.91f);
                    rect[3] = rect[1] + (((frame->height * sprite->scaleY) * z) * 0.91f);
                } else {
                    rect[1] = y - ((frame->originY * sprite->scaleY) * z);
                    rect[3] = rect[1] + ((frame->height * sprite->scaleY) * z);
                }
                (*((void (**)(f32 *, f32)) njDrawQuadTextureSlot))(rect, depth);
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
                    s32 angle = ((s32)((atan2f(-(frame->originX * sprite->scaleX), -(frame->originY * sprite->scaleY)) * 65536.0) / 6.283184)) + sprite->angle;
                    quad.x = x + ((njSin(angle) * njSqrt(((frame->originX * sprite->scaleX) * (frame->originX * sprite->scaleX)) + ((frame->originY * sprite->scaleY) * (frame->originY * sprite->scaleY)))) * z);
                    quad.y = y + (((njCos(angle) * njSqrt(((frame->originX * sprite->scaleX) * (frame->originX * sprite->scaleX)) + ((frame->originY * sprite->scaleY) * (frame->originY * sprite->scaleY)))) * z) * 0.91f);
                    quad.axes[1] = (((frame->width * sprite->scaleX) * z) * 0.91f) * njCos(sprite->angle + 0x4000);
                    quad.axes[3] = (((frame->height * sprite->scaleY) * z) * 0.91f) * njCos(sprite->angle);
                } else {
                    s32 angle = ((s32)((atan2f(-(frame->originX * sprite->scaleX), -(frame->originY * sprite->scaleY)) * 65536.0) / 6.283184)) + sprite->angle;
                    quad.x = x + ((njSin(angle) * njSqrt(((frame->originX * sprite->scaleX) * (frame->originX * sprite->scaleX)) + ((frame->originY * sprite->scaleY) * (frame->originY * sprite->scaleY)))) * z);
                    quad.y = y + ((njCos(angle) * njSqrt(((frame->originX * sprite->scaleX) * (frame->originX * sprite->scaleX)) + ((frame->originY * sprite->scaleY) * (frame->originY * sprite->scaleY)))) * z);
                    quad.axes[1] = ((frame->width * sprite->scaleX) * z) * njCos(sprite->angle + 0x4000);
                    quad.axes[3] = ((frame->height * sprite->scaleY) * z) * njCos(sprite->angle);
                }
                quad.axes[0] = ((frame->width * sprite->scaleX) * z) * njSin(sprite->angle + 0x4000);
                quad.axes[2] = ((frame->height * sprite->scaleY) * z) * njSin(sprite->angle);
                (*((void (**)(Quad001191E8 *)) njDrawQuadTextureExSlot))(&quad);
            }
}

/* Draws a sprite that faces the camera at a place in the world, as four corners with colours of their own. */
void BtlSpriteDraw3dStrip(SpriteStyle *sprite, const SpriteFrame *frame, f32 x, f32 y, f32 z, f32 depth) {
    f32 rect[4];
    f32 uv[4];
    f32 screen[4];
    f32 world[4];
    BtlVertex vertex[4];
    f32 *camera;
    f32 distance;
    f32 facing;
    s32 flags;
    s32 i;
    BtlVertex *v;
    camera = &btlCameraView.p.x;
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
        z = (btlCameraShot.fovScale * 554.2563f) / distance;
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
        vertex[0].x = vertex[1].x = x - frame->originX * sprite->scaleX * z;
        vertex[2].x = vertex[3].x = vertex[0].x + frame->width * sprite->scaleX * z;
        /* Both arms are the same: the second one probably should not squeeze. */
        if (flags & 0x10) {
            vertex[0].y = vertex[2].y = y - frame->originY * sprite->scaleY * z * 0.91f;
            vertex[1].y = vertex[3].y = vertex[0].y + frame->height * sprite->scaleY * z * 0.91f;
        } else {
            vertex[0].y = vertex[2].y = y - frame->originY * sprite->scaleY * z * 0.91f;
            vertex[1].y = vertex[3].y = vertex[0].y + frame->height * sprite->scaleY * z * 0.91f;
        }
    } else {
        if (flags & 0x10) {
            s32 angle = ((s32) ((atan2f(-(frame->originX * sprite->scaleX), -(frame->originY * sprite->scaleY)) * 65536.0) / 6.283184)) + sprite->angle;
            vertex[0].x = x + ((njSin(angle) * njSqrt(((frame->originX * sprite->scaleX) * (frame->originX * sprite->scaleX)) + ((frame->originY * sprite->scaleY) * (frame->originY * sprite->scaleY)))) * z);
            vertex[0].y = y + (((njCos(angle) * njSqrt(((frame->originX * sprite->scaleX) * (frame->originX * sprite->scaleX)) + ((frame->originY * sprite->scaleY) * (frame->originY * sprite->scaleY)))) * z) * 0.91f);
            vertex[1].y = (((frame->height * sprite->scaleY) * njCos(sprite->angle)) * z) * 0.91f;
            vertex[2].y = (((frame->width * sprite->scaleX) * njCos(sprite->angle + 0x4000)) * z) * 0.91f;
        } else {
            s32 angle = ((s32) ((atan2f(-(frame->originX * sprite->scaleX), -(frame->originY * sprite->scaleY)) * 65536.0) / 6.283184)) + sprite->angle;
            vertex[0].x = x + ((njSin(angle) * njSqrt(((frame->originX * sprite->scaleX) * (frame->originX * sprite->scaleX)) + ((frame->originY * sprite->scaleY) * (frame->originY * sprite->scaleY)))) * z);
            vertex[0].y = y + ((njCos(angle) * njSqrt(((frame->originX * sprite->scaleX) * (frame->originX * sprite->scaleX)) + ((frame->originY * sprite->scaleY) * (frame->originY * sprite->scaleY)))) * z);
            vertex[1].y = ((frame->height * sprite->scaleY) * njCos(sprite->angle)) * z;
            vertex[2].y = ((frame->width * sprite->scaleX) * njCos(sprite->angle + 0x4000)) * z;
        }
        vertex[1].x = ((frame->height * sprite->scaleY) * njSin(sprite->angle)) * z;
        vertex[2].x = ((frame->width * sprite->scaleX) * njSin(sprite->angle + 0x4000)) * z;
        vertex[3].x = (vertex[1].x + vertex[2].x) + vertex[0].x;
        vertex[3].y = (vertex[1].y + vertex[2].y) + vertex[0].y;
        vertex[1].x += vertex[0].x;
        vertex[1].y += vertex[0].y;
        vertex[2].x += vertex[0].x;
        vertex[2].y += vertex[0].y;
    }
    for (i = 0, v = vertex; i < 4; i++, v++) {
        v->z = depth;
        v->color = sprite->color;
        v->specular = sprite->specular;
    }
    (*((void (**)(BtlVertex *, s32, s32, s32)) thDrawPolygonByGbixSlot))(vertex, 4, njGetTextureNum(), 1);
}
