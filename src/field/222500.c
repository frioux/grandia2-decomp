#include "common.h"

typedef struct {
    s32 unk0;
    f32 rate;
    s32 unk8;
    s32 color;
} Fade;

extern Fade gScreenFade;

void FadeSet(s32 color, f32 rate) {
    gScreenFade.color = color;
    gScreenFade.rate = rate;
}
