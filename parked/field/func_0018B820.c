/* PARKED at score 180: the load of the draw routine's first argument sits on the other side of the decrement. */
#include "common.h"
#include "slots.h"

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
    s32 count;
} Strip;

extern u8 *D_0023A3D4; /* scratch memory */

/* draws a line through the points */
void func_0018B820(Line *line) {
    Strip strip;
    s32 i;
    Colour *color = (Colour *) D_0023A3D4;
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
    do {
        strip.count = line->count;
    } while (0);
    (*(void (**)(Strip *, s32, s32)) njDrawLine3DSlot)(&strip, strip.count - 1, 2);
}
