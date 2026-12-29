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

extern f32 gFldLensFlareScale;
extern f32 gFldLensFlareDefaultDistance;
extern f32 gFldLensFlareDistance;
extern f32 gFldLensFlareAngle;
extern f32 gFldLensFlareOffset[2];

void FldLensFlareSet(S224BE8 *in) {
    f32 c;
    f32 s;
    f32 zero;

    if (0.0f < in->x) {
        gFldLensFlareScale = in->x;
    }
    if (0.0f < in->z) {
        gFldLensFlareDefaultDistance = in->z;
    }
    if (!(gFldLensFlareOn & 1)) {
        if (0.0f < in->length) {
            gFldLensFlareDistance = in->length;
        } else {
            gFldLensFlareDistance = gFldLensFlareDefaultDistance;
        }
        if (180.0f <= in->angle) {
            in->angle -= 360.0f;
        }
        if (in->angle < -180.0f) {
            in->angle += 360.0f;
        }
        gFldLensFlareAngle = in->angle;
        c = njCos((s32)((-gFldLensFlareAngle * 65536.0) / 360.0));
        s = njSin((s32)((-gFldLensFlareAngle * 65536.0) / 360.0));
        zero = 0.0f;
        gFldLensFlareOffset[0] = gFldLensFlareDistance * c - s * zero;
        gFldLensFlareOffset[1] = gFldLensFlareDistance * s + c * zero;
    }
}
