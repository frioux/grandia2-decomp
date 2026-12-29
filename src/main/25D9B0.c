#include "common.h"

extern s16 njUserClipLeft, njUserClipRight, njUserClipTop, njUserClipBottom;

void njUserClipping(s32 on, f32 *r) {
    if (on == 0) {
        njUserClipLeft = 0;
        njUserClipTop = 0;
        njUserClipRight = 0x280;
        njUserClipBottom = 0x1E0;
    } else {
        njUserClipLeft = r[0] * 32.0f;
        njUserClipTop = r[1] * 32.0f;
        njUserClipRight = r[2] * 32.0f + 31.0f;
        njUserClipBottom = r[3] * 32.0f + 31.0f;
    }
}
