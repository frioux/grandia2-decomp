#include "common.h"

typedef struct {
    s32 unk0;
    f32 rate;
    s32 unk8;
    s32 color;
} Fade;

extern Fade gScreenFade;

void FadeGet(s32 *color, f32 *rate) {

    *color = gScreenFade.color;
    *rate = gScreenFade.rate;
}
