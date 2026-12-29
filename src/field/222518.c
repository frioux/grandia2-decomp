#include "common.h"

typedef struct {
    s32 unk0;
    f32 rate;
    s32 unk8;
    s32 color;
} Fade;

extern Fade D_0023B270;

void FadeGet(s32 *color, f32 *rate) {

    *color = D_0023B270.color;
    *rate = D_0023B270.rate;
}
