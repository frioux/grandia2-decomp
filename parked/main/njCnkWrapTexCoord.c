/* score 1725: the addressing of the previous corner (-0x24 from the current one) differs. */
#include "common.h"

typedef struct  {
    f32 unk0[3];
    f32 x;
    f32 unk10[3];
    f32 y;
    f32 unk20[4];
} Vertex;

s32 njCnkWrapTexCoord(Vertex *v) {
    f32 x = v->x;
    f32 u = v[-1].x;
    f32 dx = u - x;
    f32 y = v->y;
    f32 t = v[-1].y;
    f32 dy = t - y;
    if ((((dx >= 3.0f) || (dx <= (-3.0f))) || (dy >= 3.0f)) || (dy <= (-3.0f))) {
        if (dx >= 3.0f) {
            while ((u - x) >= 3.0f) {
                u -= 5.12f;
                v[-1].x = u;
            }
        } else
            if (dx <= (-3.0f)) {
            while ((u - x) <= (-3.0f)) {
                v[-1].x = u;
                u += 5.12f;
            }
        }
        do {
            if (dy >= 3.0f) {
                while ((t - y) >= 3.0f) {
                    do {
                    }
                    while (0);
                    t -= 5.12f;
                    v[-1].y = t;
                }
            } else
                if (dy <= (-3.0f)) {
                while ((t - y) <= (-3.0f)) {
                    do {
                    }
                    while (0);
                    v[-1].y = t;
                    t += 5.12f;
                }
            }
        }
        while (0);
        return 1;
    }
    return 0;
}
