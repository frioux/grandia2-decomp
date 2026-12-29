/*
 * The debug border page, and drawing border lines and walls.
 */
#include "common.h"
#include "field_border.h"
#include "field_debug.h"

/* a wall is not transparent when its colour has a full alpha */
#define WALL_ATTR(color) (((color >> 24) & 0xFF) != 0xFF ? 0x62 : 0x22)

extern s32 gDebugBorderCursor;
extern s32 gDebugBorderCursorLine;
extern s32 gDebugShowMapWalls;
extern char *gDebugBorderSwitchNames[];

void DebugBorderPage(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugBorderCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugBorderCursor += 1;
        }
        if (gDebugBorderCursor >= 2) {
            gDebugBorderCursor = 0;
        }
        if (gDebugBorderCursor < 0) {
            gDebugBorderCursor = 1;
        }
        if (gDebugBorderCursor == 0) {
            gDebugBorderCursorLine = 0;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gDebugShowMapWalls != 0) {
                    gDebugShowMapWalls = 0;
                } else {
                    gDebugShowMapWalls = 1;
                }
            }
        }
    }
    njPrintC(0xA0002, STR_0023EEE8);
    njPrintC((gDebugBorderCursorLine + 5) | 0x10000, STR_0023EEF8);
    njPrint(0x20005, STR_0023EF00, gDebugBorderSwitchNames[gDebugShowMapWalls]);
}

/* draws a line through the points */
void DebugDrawBorderLine(BorderLine *line) {
    NJS_POINT3COL strip;
    NJS_COLOR *colors = (NJS_COLOR *)gFieldWorkBuffer;
    NJS_VECTOR *points = (NJS_VECTOR *)(colors + line->count);
    s32 i;

    strip.col = colors;
    strip.p = points;
    strip.tex = NULL;
    for (i = 0; i < line->count; i++) {
        points[i].x = line->point[i].x;
        points[i].y = line->point[i].y;
        points[i].z = line->point[i].z;
        colors[i].color = 0xFFC0C0C0;
    }
    strip.num = line->count;
    njDrawLine3DFn(&strip, strip.num - 1, 2);
}

/* draws a fence along the points, from `height` above to `height` below the player */
void DebugDrawWallStrip(BorderLine *line, s32 color, f32 height) {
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
void DebugDrawWallCircle(BorderCircle *circle) {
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
    njDrawLine3DFn(&line, 8, 2);
}

/* draws the circle as the wall DebugDrawWallStrip draws */
void DebugDrawWallCylinder(BorderCircle *circle, s32 color, f32 height) {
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
