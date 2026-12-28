#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec0010E080;

typedef struct {
    u8 pad0[0x14];
    Vec0010E080 eye;
    Vec0010E080 origin;
} Camera0010E080;

extern Camera0010E080 D_001656E8;

void UtilWorldToScreen(void *arg0, Vec0010E080 *point, f32 *out) {
    Vec0010E080 from;
    Vec0010E080 to;

    from.x = D_001656E8.eye.x - D_001656E8.origin.x;
    from.y = D_001656E8.eye.y - D_001656E8.origin.y;
    from.z = D_001656E8.eye.z - D_001656E8.origin.z;
    to.x = point->x - D_001656E8.origin.x;
    to.y = point->y - D_001656E8.origin.y;
    to.z = point->z - D_001656E8.origin.z;
    if (0.0f < (*(f32 (**)(Vec0010E080 *, Vec0010E080 *))0x100730)(&from, &to)) {
        (*(void (**)(void *, Vec0010E080 *, f32 *))0x10083C)(arg0, point, out);
    } else {
        out[1] = out[0] = 32767.0f;
    }
}
