/* parked, score 850: registers and order in the copy loop */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Point;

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
    Point *temp_new;
    strip.color = (u32 *) D_0023A3D4;
    strip.unk8 = 0;
    temp_new = (Point *) (D_0023A3D4 + (line->count * 4));
    strip.point = temp_new;
    for (i = 0; i < line->count; i++) {
        strip.point[i].x = line->point[i].x;
        strip.point[i].y = line->point[i].y;
        strip.point[i].z = line->point[i].z;
        strip.color[i] = 0xFFC0C0C0;
    }
    strip.count = line->count;
    ((void (*)()) (*((s32 *) 0x1005D8)))(&strip, strip.count - 1, 2, temp_new);
}
