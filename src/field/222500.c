#include "common.h"

typedef struct {
    s32 unk0;
    f32 rate;
    s32 unk8;
    s32 color;
} Fade;

extern Fade D_0023B270;

void FadeSet(s32 color, f32 rate) {
    D_0023B270.color = color;
    D_0023B270.rate = rate;
}
