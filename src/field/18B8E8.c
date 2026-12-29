#include "common.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    Point point[1];
} Line;

typedef union {
    u32 value;
    u8 bytes[4];
} Colour;

typedef struct {
    Point *point;
    u32 *color;
    s32 unk8;
    s32 count;
} Strip;

typedef struct {
    u8 pad0[8];
    Point pos;
} Place;

typedef struct {
    u8 pad0[0x24];
    Place *at;
} Actor;

extern u8 *gFieldWorkBuffer;
extern Actor *PartyMemberGet(s32);

/* draws a fence along the points, from `height` above to `height` below the player */
void DebugDrawWallStrip(Line *line, s32 color, f32 height) {
    Strip strip;
    u8 *scratch = gFieldWorkBuffer;
    u32 *tint = (u32 *) scratch;
    Point *out = (Point *) (scratch + (line->count * 8));
    f32 y = PartyMemberGet(0)->at->pos.y;
    s32 i;
    strip.point = out;
    strip.color = tint;
    strip.unk8 = 0;
    for (i = 0; i < line->count;) {
        out->x = line->point[i].x;
        out->y = y + height;
        out->z = line->point[i].z;
        ((Colour *)tint++)->value = color;
        out++;
        out->x = line->point[i].x;
        out->y = y - height;
        out->z = line->point[i++].z;
        out++;
        ((Colour *)tint++)->value = color;
    }
    strip.count = line->count * 2;
    ((void (*)(Strip *, s32, s32)) (*((s32 *) 0x10064C)))(&strip, strip.count - 2, (((color >> 24) & 0xFF) != 0xFF) ? (0x62) : (0x22));
}
