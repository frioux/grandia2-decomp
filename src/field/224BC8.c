#include "common.h"
#include "slots.h"

extern s16 gFldLensFlareMask;
extern u16 gFldLensFlareOn;

void FldLensFlareSetMask(s16 value) {
    gFldLensFlareMask = value;
}

void FldLensFlareSetOn(s32 arg0) {
    gFldLensFlareOn = arg0 & 1;
}

typedef struct {
    f32 x;
    f32 z;
    f32 length;
    f32 angle;
} S224BE8;

extern f32 D_0023B200;
extern f32 D_0023B204;
extern f32 D_0023B208;
extern f32 D_0023B20C;
extern f32 D_0023B210[2];

void FldLensFlareSet(S224BE8 *in) {
    f32 c;
    f32 s;
    f32 zero;

    if (0.0f < in->x) {
        D_0023B200 = in->x;
    }
    if (0.0f < in->z) {
        D_0023B204 = in->z;
    }
    if (!(gFldLensFlareOn & 1)) {
        if (0.0f < in->length) {
            D_0023B208 = in->length;
        } else {
            D_0023B208 = D_0023B204;
        }
        if (180.0f <= in->angle) {
            in->angle -= 360.0f;
        }
        if (in->angle < -180.0f) {
            in->angle += 360.0f;
        }
        D_0023B20C = in->angle;
        c = njCos((s32)((-D_0023B20C * 65536.0) / 360.0));
        s = njSin((s32)((-D_0023B20C * 65536.0) / 360.0));
        zero = 0.0f;
        D_0023B210[0] = D_0023B208 * c - s * zero;
        D_0023B210[1] = D_0023B208 * s + c * zero;
    }
}
