#include "common.h"
#include "slots.h"
#pragma cc 991111-01

typedef struct  {
    f32 x;
    f32 z;
} S23B210;
extern u16 gFldLensFlareOn;
extern S23B210 D_0023B210;
extern f32 D_0023B208;
extern f32 D_0023B20C;

void FldLensFlareSetOffset(S23B210 *in) {
    f32 x;
    f32 z;
    f32 length;
    f32 angle;
    if (gFldLensFlareOn & 1) {
        x = in->x;
        z = -in->z;
        D_0023B210.x = x;
        D_0023B210.z = z;
        length = njSqrt((x * x) + (z * z));
        if (length != 0.0f) {
            angle = x / length;
            angle = acosf(angle);
            angle = (((s32) ((angle * 65536.0) / 6.283184)) * 360.0) / 65536.0;
            if (0.0f <= z) {
                angle = -angle;
            }
        } else {
            angle = D_0023B208;
        }
        D_0023B208 = length;
        D_0023B20C = angle;
    }
}
