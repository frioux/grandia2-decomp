#include "common.h"

typedef struct {
    u8 pad0[0x10];
    f32 min;
    f32 max;
} S214050;

extern S214050 *func_001FCDD8(void);

f32 func_00214050(f32 angle) {
    S214050 *lim = func_001FCDD8();

    if (lim->min > lim->max) {
        if (0.0f <= angle) {
            if (angle < lim->min) {
                angle = lim->min;
            }
        } else if (lim->max < angle) {
            angle = lim->max;
        }
    } else {
        if (angle < lim->min) {
            angle = lim->min;
        } else if (lim->max < angle) {
            angle = lim->max;
        }
    }
    if (angle < 0.0f) {
        angle += 360.0;
    }
    return angle;
}
