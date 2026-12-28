/* PARKED at score 230: parked: the two vertex writes of the fence interleave differently */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    Point point[1];
} Line;

typedef struct {
    Point *point;
    u32 *color;
    s32 unk8;
    s32 count;
} Strip;

typedef struct {
    u8 pad0[0x24];
    Point *at;
} Actor;

extern u8 *D_0023A3D4;
extern Actor *func_001CEE38(s32);

/* draws a fence along the points, from `height` above to `height` below the player */
void func_0018B8E8(Line *line, s32 color, f32 height) {
    Strip strip;
    u8 *scratch = D_0023A3D4;
    u32 *tint = (u32 *) scratch;
    Point *out = (Point *) (scratch + (line->count * 8));
    f32 y = func_001CEE38(0)->at->y;
    s32 i;
    strip.point = out;
    strip.color = tint;
    strip.unk8 = 0;
    for (i = 0; i < line->count; i++) {
        out->x = line->point[i].x;
        out->y = y + height;
        out->z = line->point[i].z;
        *(tint++) = color;
        out++;
        out->x = line->point[i].x;
        out->y = y - height;
        out->z = line->point[i].z;
        *(tint++) = color;
        do {
            out++;
        }
        while (0);
    }
    strip.count = line->count * 2;
    ((void (*)(Strip *, s32, s32)) (*((s32 *) 0x10064C)))(&strip, strip.count - 2, (((color >> 24) & 0xFF) != 0xFF) ? (0x62) : (0x22));
}
