#include "common.h"
#include "field_border.h"
#include "field_debug.h"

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
