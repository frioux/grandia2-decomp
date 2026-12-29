/* Parked: score 290. The box is const (its loads pass the stores of the colours). What is left:
 * the disc loads the left edge, then copies it for the right one; here the copy is the left. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
} Point;
typedef union  {
    u32 value;
    struct  {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
} Color;
typedef struct  {
    Point *points;
    Color *colors;
    Point *uvs;
    u32 count;
} Shape;
typedef struct  {
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    Color colors[4];
} Box182E68;
extern void func_001815E0(Shape *, s32, f32, u32);

void func_00182E68(const Box182E68 box) {
    Shape shape;
    Point points[4];
    Color colors[4];
    Point uvs[2];
    f32 x;
    f32 y;
    f32 r;
    f32 b;
    shape.colors = colors;
    shape.points = points;
    shape.uvs = uvs;
    shape.count = 4;
    shape.colors[0] = box.colors[0];
    shape.colors[1] = box.colors[1];
    shape.colors[2] = box.colors[2];
    shape.colors[3] = box.colors[3];
    shape.colors[0].c.a = (u8) ((u32) ((double) ((s32) shape.colors[0].c.a)));
    shape.colors[1].c.a = (u8) ((u32) ((double) ((s32) shape.colors[1].c.a)));
    shape.colors[2].c.a = (u8) ((u32) ((double) ((s32) shape.colors[2].c.a)));
    shape.colors[3].c.a = (u8) ((u32) ((double) ((s32) shape.colors[3].c.a)));
    x = r = box.x;
    shape.points[0].x = x;
    y = box.y;
    r += box.w;
    b = y + box.h;
    shape.points[0].y = y;
    shape.points[3].x = r;
    shape.points[3].y = b;
    shape.points[2].x = x;
    shape.points[1].y = y;
    shape.points[1].x = r;
    shape.points[2].y = b;
    func_001815E0(&shape, 2, -15.9f, 0x62);
}
