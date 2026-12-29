#include "common.h"
#include "field_debug.h"
#include "slots.h"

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
    njPrintC(0xA0002, STR_0023EEE8);
    njPrintC((D_00236BDC + 5) | 0x10000, STR_0023EEF8);
    njPrint(0x20005, STR_0023EF00, D_00236BD0[D_00236BC8]);
}

typedef struct {
    f32 x, y, z;
} Point;

typedef union {
    u32 value;
    u8 bytes[4];
} Colour;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    Point point[1];
} Line;

/* what the main executable's strip and line routines take */
typedef struct {
    Point *point;
    u32 *color;
    s32 unk8;
    union {
        s32 value;
        char byte;
    } count; /* a union, or the call's arguments are set up in another order */
} Strip;

extern u8 *gFieldWorkBuffer; /* scratch memory */

/* draws a line through the points */
void func_0018B820(Line *line) {
    Strip strip;
    s32 i;
    Colour *color = (Colour *) gFieldWorkBuffer;
    Point *out;

    strip.color = (u32 *) color;
    out = (Point *) (color + line->count);
    strip.point = out;
    strip.unk8 = 0;
    for (i = 0; i < line->count; i++) {
        out[i].x = line->point[i].x;
        out[i].y = line->point[i].y;
        out[i].z = line->point[i].z;
        color[i].value = 0xFFC0C0C0;
    }
        strip.count.value = line->count;
    (*(void (**)(Strip *, s32, s32)) njDrawLine3DSlot)(&strip, strip.count.value - 1, 2);
}
