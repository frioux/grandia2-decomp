#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Point;

/* the heading from `to` to `from`, in degrees */
f32 func_001F35D8(Point *from, Point *to) {
    f32 dx = from->x - to->x;
    f32 dz = from->z - to->z;
    f32 length = (*(f32 (**)(f32)) 0x100A4C)(dx * dx + dz * dz);
//{
    f32 angle = (f32) ((*(f32 (**)(f32)) 0x101904)(dx / length) * 180.0 / 3.14159265358979);
//|
    f32 cosine = dx / length;
    f32 angle = (f32)((*(f32 (**)(f32))0x101904)(cosine) * 180.0 / 3.14159265358979);
//|
    f32 angle;
    dx /= length;
    angle = (f32)((*(f32 (**)(f32))0x101904)(dx) * 180.0 / 3.14159265358979);
//|
    f32 angle;
    length = dx / length;
    angle = (f32)((*(f32 (**)(f32))0x101904)(length) * 180.0 / 3.14159265358979);
//|
    f32 angle;
    angle = dx / length;
    angle = (f32)((*(f32 (**)(f32))0x101904)(angle) * 180.0 / 3.14159265358979);
//|
    f32 angle = (*(f32 (**)(f32))0x101904)(dx / length);
    angle = (f32)(angle * 180.0 / 3.14159265358979);
//}

    if (to->z > from->z) {
        angle = angle - 90.0f;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
    } else {
        angle = 270.0f - angle;
    }
    return angle;
}
