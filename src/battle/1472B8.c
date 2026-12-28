#include "common.h"

typedef struct  {
    f32 *points;
    u32 *colours;
    s32 used;
    s32 count;
} Shape;
extern s32 D_00165640;
extern s32 D_00165644;
extern s32 D_001708F8;
extern void func_0010AF20(Shape *, s32);
extern void func_0010DEB8(Shape *, f32, s32, s32);
extern void func_0010AF88(Shape *);

void func_001472B8(void) {
    Shape shape;
    f32 *xy;
    s32 i;
    s32 *fade = &D_001708F8;

    if (D_00165640 == 1 && D_00165644 == 1) {
        func_0010AF20(&shape, 4);
        for (i = 0; i < 4; i++) {
            ((u32 *)*(s32 *)&shape.colours)[i] = 0xFF000000;
        }
        ((u8 *)shape.colours)[3] = ((u8 *)shape.colours)[7] = (u16)((0x80 - *fade) * 0.0078125f * 127.0f) + 0x80;
        ((u8 *)shape.colours)[11] = ((u8 *)shape.colours)[15] = (s32)((0x80 - *fade) * 0.0078125f * 255.0f);
        xy = shape.points;
        xy[0] = xy[4] = 0.0f;
        xy[2] = xy[6] = 640.0f;
        xy[1] = xy[3] = 0.0f;
        xy[5] = xy[7] = (0x80 - *fade) * 0.0078125f * 240.0f;
        func_0010DEB8(&shape, -1.27f, 2, 0x62);
        xy = shape.points;
        xy[0] = xy[4] = 0.0f;
        xy[2] = xy[6] = 640.0f;
        xy[1] = xy[3] = 480.0f;
        xy[5] = xy[7] = *fade * 240.0f * 0.0078125f + 240.0f;
        func_0010DEB8(&shape, -1.27f, 2, 0x62);
        func_0010AF88(&shape);
    }
}
