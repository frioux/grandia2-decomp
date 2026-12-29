#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vector;

/* the unit vector of the angles (in degrees) `angles->x` and `angles->y` */
void OccVecToRotStub(Vector *angles, Vector *out) {
    s32 yaw = (s32) (angles->x * 65536.0 / 360.0);
    s32 pitch = (s32) (angles->y * 65536.0 / 360.0);
    f32 a = njSin(pitch);
    f32 x = a * njCos(yaw);
    f32 b = njCos(pitch);
    f32 z = b * njCos(yaw);
    f32 y = njTan(yaw);
    f32 length = sqrtf(x * x + z * z);

    out->z = z;
    out->x = x;
    out->y = -y * length;
}
