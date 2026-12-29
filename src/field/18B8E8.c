#include "common.h"
#include "field_border.h"

/* a wall is not transparent when its colour has a full alpha */
#define WALL_ATTR(color) (((color >> 24) & 0xFF) != 0xFF ? 0x62 : 0x22)

/* draws a fence along the points, from `height` above to `height` below the player */
void DebugDrawBorderFence(BorderLine *line, s32 color, f32 height) {
    NJS_POINT3COL strip;
    NJS_COLOR *colors = (NJS_COLOR *)gFieldWorkBuffer;
    NJS_VECTOR *points = (NJS_VECTOR *)(colors + line->count * 2);
    f32 y = PartyMemberGet(0)->model->pos.y;
    s32 i;

    strip.p = points;
    strip.col = colors;
    strip.tex = NULL;
    for (i = 0; i < line->count; i++) {
        points->x = line->point[i].x;
        points->y = y + height;
        points->z = line->point[i].z;
        points++;
        colors->color = color;
        colors++;
        points->x = line->point[i].x;
        points->y = y - height;
        points->z = line->point[i].z;
        points++;
        colors->color = color;
        colors++;
    }
    strip.num = line->count * 2;
    njDrawTriangleStrip3D(&strip, strip.num - 2, WALL_ATTR(color));
}

/* draws the circle as an octagon, `pos.y` above the player */
void DebugDrawBorderCircle(BorderCircle *circle) {
    NJS_POINT3COL line;
    f32 s;
    f32 c;
    NJS_COLOR *colors = (NJS_COLOR *)gFieldWorkBuffer;
    NJS_VECTOR *points = (NJS_VECTOR *)(gFieldWorkBuffer + 0x40);
    f32 radius = circle->radius;
    f32 height;
    s32 step = 0x2000;
    s32 i;

    line.p = points;
    line.col = colors;
    line.tex = NULL;
    height = PartyMemberGet(0)->model->pos.y;
    for (i = 0; i < 9; i++) {
        MtxSinCos(i * step, &s, &c);
        points[i].x = circle->pos.x + c * radius;
        points[i].y = circle->pos.y + height;
        points[i].z = circle->pos.z + s * radius;
        colors[i].color = 0xFFC0C0C0;
    }
    line.num = 9;
    njDrawLine3D(&line, 8, 2);
}

/* draws the circle as the wall DebugDrawBorderFence draws */
void DebugDrawBorderCylinder(BorderCircle *circle, s32 color, f32 height) {
    NJS_POINT3COL strip;
    f32 s;
    f32 c;
    NJS_COLOR *colors = (NJS_COLOR *)gFieldWorkBuffer;
    NJS_VECTOR *points = (NJS_VECTOR *)(gFieldWorkBuffer + 0x80);
    f32 y = PartyMemberGet(0)->model->pos.y;
    f32 top = y + height;
    f32 bottom = y - height;
    f32 radius = circle->radius;
    s32 angle = 0;
    s32 i;

    strip.p = points;
    strip.col = colors;
    strip.tex = NULL;
    for (i = 0; i < 9; i++) {
        MtxSinCos(angle, &s, &c);
        angle += 0x2000;
        points->x = circle->pos.x + c * radius;
        points->y = top;
        points->z = circle->pos.z + s * radius;
        points++;
        colors->color = color;
        colors++;
        points->x = circle->pos.x + c * radius;
        points->y = bottom;
        points->z = circle->pos.z + s * radius;
        points++;
        colors->color = color;
        colors++;
    }
    strip.num = 18;
    njDrawTriangleStrip3D(&strip, 16, WALL_ATTR(color));
}
