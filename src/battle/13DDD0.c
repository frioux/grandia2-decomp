#include "common.h"

typedef struct {
    f32 *points;
    u8 *colours;
    s32 used;
    s32 count;
} Shape;

extern s32 btlFrameCount;
extern void func_0010AF20(Shape *, s32);
typedef union {
    u32 value;
    u8 rgba[4];
} Colour;
typedef struct {
    Colour c[4];
} Colours;
extern Colour func_0013DF98(f32);
extern void func_0010DF48(Shape *, f32, s32, s32);
extern void func_0010AF88(Shape *);

void func_0013DDD0(f32 x, f32 y, f32 width, f32 height, f32 alpha, f32 depth) {
    Shape shape;
    f32 *xy;
    f32 grow;
    f32 tall;
    f32 right;
    f32 bottom;
    s32 a;

    func_0010AF20(&shape, 4);
    ((Colours *)shape.colours)->c[0] = func_0013DF98((f32)(btlFrameCount & 0x7F) * 512.0f);
    ((Colours *)shape.colours)->c[1] = func_0013DF98((f32)((btlFrameCount + 0x20) & 0x7F) * 512.0f);
    ((Colours *)shape.colours)->c[2] = func_0013DF98((f32)((btlFrameCount + 0x40) & 0x7F) * 512.0f);
    ((Colours *)shape.colours)->c[3] = func_0013DF98((f32)((btlFrameCount + 0x60) & 0x7F) * 512.0f);
    a = alpha * 255.0f;
    shape.colours[3] = shape.colours[7] = shape.colours[11] = shape.colours[15] = a;
    right = x + width;
    bottom = y + height;
    x -= width;
    y -= height;
    grow = __builtin_fabsf((f32)(btlFrameCount & 0x1F) - 16.0f);
    tall = grow * 0.25f;
    x -= grow;
    right += grow;
    y -= tall;
    bottom += tall;
    xy = shape.points;
    xy[0] = xy[6] = x;
    xy[1] = xy[3] = y;
    xy[2] = xy[4] = right;
    xy[5] = xy[7] = bottom;
    func_0010DF48(&shape, depth, 4, 0x40);
    func_0010AF88(&shape);
}
