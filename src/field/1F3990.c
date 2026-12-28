#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vector;

/* the unit vector of the angles (in degrees) `angles->x` and `angles->y` */
void OccVecToRotStub(Vector *angles, Vector *out) {
    s32 yaw = (s32) (angles->x * 65536.0 / 360.0);
    s32 pitch = (s32) (angles->y * 65536.0 / 360.0);
    f32 a = (*(f32 (**)(s32)) 0x100A44)(pitch);
    f32 x = a * (*(f32 (**)(s32)) 0x100598)(yaw);
    f32 b = (*(f32 (**)(s32)) 0x100598)(pitch);
    f32 z = b * (*(f32 (**)(s32)) 0x100598)(yaw);
    f32 y = (*(f32 (**)(s32)) 0x100A60)(yaw);
    f32 length = (*(f32 (**)(f32)) 0x101994)(x * x + z * z);

    out->z = z;
    out->x = x;
    out->y = -y * length;
}
