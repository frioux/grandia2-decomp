/* score about 1900: the addressing of the previous corner (-0x24 from the current one) differs. */
#include "common.h"

typedef struct {
    f32 unk0[3];
    f32 x;
    f32 unk10[3];
    f32 y;
    f32 unk20[4];
} Vertex;

/* Keep a corner's texture coordinates within 3 of the corner after it. */
s32 func_002617E8(Vertex *v) {
    f32 x = v->x;
    f32 u = v[-1].x;
    f32 dx = u - x;
    f32 y = v->y;
    f32 t = v[-1].y;
    f32 dy = t - y;

    if (dx >= 3.0f || dx <= -3.0f || dy >= 3.0f || dy <= -3.0f) {
        if (dx >= 3.0f) {
            while (u - x >= 3.0f) {
                u -= 5.12f;
                v[-1].x = u;
            }
        } else if (dx <= -3.0f) {
            while (u - x <= -3.0f) {
                u += 5.12f;
                v[-1].x = u;
            }
        }
        if (dy >= 3.0f) {
            while (t - y >= 3.0f) {
                t -= 5.12f;
                v[-1].y = t;
            }
        } else if (dy <= -3.0f) {
            while (t - y <= -3.0f) {
                t += 5.12f;
                v[-1].y = t;
            }
        }
        return 1;
    }
    return 0;
}
