#include "common.h"

f32 thDepthBias(f32 fparg0) {
    return fparg0 + 65535.0f;
}

f32 thInvDepth2D(f32 v) {
    if (v != 0.0f) {
        v = -(1.0f / v);
    } else {
        v = 0.0f;
    }
    /* both arms are the same; the disc still compares */
    if (v >= -30000.0f) {
        v += 65535.0f;
    } else {
        v += 65535.0f;
    }
    return v;
}
