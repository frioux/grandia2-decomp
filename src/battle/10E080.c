#include "common.h"
#include "slots.h"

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

extern Camera0010E080 btlCameraShot;

void UtilWorldToScreen(void *arg0, Vec0010E080 *point, f32 *out) {
    Vec0010E080 from;
    Vec0010E080 to;

    from.x = btlCameraShot.eye.x - btlCameraShot.origin.x;
    from.y = btlCameraShot.eye.y - btlCameraShot.origin.y;
    from.z = btlCameraShot.eye.z - btlCameraShot.origin.z;
    to.x = point->x - btlCameraShot.origin.x;
    to.y = point->y - btlCameraShot.origin.y;
    to.z = point->z - btlCameraShot.origin.z;
    if (0.0f < (*(f32 (**)(Vec0010E080 *, Vec0010E080 *))njInnerProductSlot)(&from, &to)) {
        njProjectScreen(arg0, point, out);
    } else {
        out[1] = out[0] = 32767.0f;
    }
}
