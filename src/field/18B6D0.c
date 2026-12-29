#include "common.h"
#include "field_border.h"
#include "field_debug.h"

extern s32 D_00236BD8;
extern s32 D_00236BDC;
extern s32 D_00236BC8;
extern char *D_00236BD0[];

void DebugBorderPage(void) {
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236BD8 -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236BD8 += 1;
        }
        if (D_00236BD8 >= 2) {
            D_00236BD8 = 0;
        }
        if (D_00236BD8 < 0) {
            D_00236BD8 = 1;
        }
        if (D_00236BD8 == 0) {
            D_00236BDC = 0;
            if (gFieldPad->pressed & 0xC0) {
                if (D_00236BC8 != 0) {
                    D_00236BC8 = 0;
                } else {
                    D_00236BC8 = 1;
                }
            }
        }
    }
    DebugPuts(0xA0002, STR_0023EEE8);
    DebugPuts((D_00236BDC + 5) | 0x10000, STR_0023EEF8);
    DebugPrintf(0x20005, STR_0023EF00, D_00236BD0[D_00236BC8]);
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
    njDrawLine3D(&strip, strip.num - 1, 2);
}
