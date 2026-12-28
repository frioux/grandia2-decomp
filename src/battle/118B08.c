#include "common.h"

typedef struct {
    f32 scaleX, scaleY;     /* +0x0 */
    s32 angle;              /* +0x8 */
    u32 flags;              /* +0xC */
    s32 colour;             /* +0x10 */
    s32 specular;           /* +0x14 */
} Style00118B08;

typedef struct {
    f32 width, height;      /* +0x0 */
    f32 originX, originY;   /* +0x8 */
    f32 u0, v0, u1, v1;     /* +0x10 */
} Frame00118B08;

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

#define SIN (*(f32 (**)(s32))0x100A44)
#define COS (*(f32 (**)(s32))0x100598)
#define SQRT (*(f32 (**)(f32))0x100A4C)

/* Draws a sprite frame at a point, turned if the style says so. */
void func_00118B08(Style00118B08 *style, Frame00118B08 *frame, f32 x, f32 y, f32 z) {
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
        (*(void (**)(Rect00118B08 *, f32))0x100600)(&rect, z);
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
        base = (s32)((*(f32 (**)(f32, f32))0x10190C)(-(frame->originX * style->scaleX), -(frame->originY * style->scaleY))
                     * 65536.0 / 6.283184) + style->angle;
        turned.x = x + SIN(base) * SQRT(frame->originX * style->scaleX * (frame->originX * style->scaleX) +
                                        frame->originY * style->scaleY * (frame->originY * style->scaleY));
        turned.y = y + COS(base) * SQRT(frame->originX * style->scaleX * (frame->originX * style->scaleX) +
                                        frame->originY * style->scaleY * (frame->originY * style->scaleY));
        turned.z = z;
        turned.ax = frame->width * style->scaleX * SIN(style->angle + 0x4000);
        turned.ay = frame->width * style->scaleX * COS(style->angle + 0x4000);
        turned.bx = frame->height * style->scaleY * SIN(style->angle);
        turned.by = frame->height * style->scaleY * COS(style->angle);
        (*(void (**)(Turned00118B08 *))0x100604)(&turned);
    }
}



typedef struct {
    f32 x, y, z;            /* +0x0 */
    f32 u, v;               /* +0xC */
    s32 colour;             /* +0x14 */
    s32 specular;           /* +0x18 */
} Vertex00118E78;


/* The same sprite as a four-cornered strip. */
void func_00118E78(Style00118B08 *style, Frame00118B08 *frame, f32 x, f32 y, f32 z) {
    Vertex00118E78 vertex[4];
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
        base = (s32)((*(f32 (**)(f32, f32))0x10190C)(-(frame->originX * style->scaleX), -(frame->originY * style->scaleY))
                     * 65536.0 / 6.283184) + style->angle;
        vertex[0].x = x + SIN(base) * SQRT(frame->originX * style->scaleX * (frame->originX * style->scaleX) +
                                           frame->originY * style->scaleY * (frame->originY * style->scaleY));
        vertex[0].y = y + COS(base) * SQRT(frame->originX * style->scaleX * (frame->originX * style->scaleX) +
                                           frame->originY * style->scaleY * (frame->originY * style->scaleY));
        vertex[1].x = frame->height * style->scaleY * SIN(style->angle);
        vertex[1].y = frame->height * style->scaleY * COS(style->angle);
        vertex[2].x = frame->width * style->scaleX * SIN(style->angle + 0x4000);
        vertex[2].y = frame->width * style->scaleX * COS(style->angle + 0x4000);
        vertex[3].x = vertex[1].x + vertex[2].x + vertex[0].x;
        vertex[3].y = vertex[1].y + vertex[2].y + vertex[0].y;
        vertex[1].x += vertex[0].x;
        vertex[1].y += vertex[0].y;
        vertex[2].x += vertex[0].x;
        vertex[2].y += vertex[0].y;
    }
    {
        Vertex00118E78 *v = vertex;

        for (i = 3; i >= 0; i--) {
            v->z = z;
            v->colour = style->colour;
            v->specular = style->specular;
            v++;
        }
    }
    (*(void (**)(Vertex00118E78 *, s32, s32, s32))0x100640)(vertex, 4, (*(s32 (**)(void))0x1006F4)(), 1);
}
