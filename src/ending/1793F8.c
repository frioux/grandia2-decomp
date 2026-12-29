#include "common.h"

s32 EndingSoftResetRequested(void) {
    return 0;
}

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
    s32 unkC;
} Unk00187B08;

extern Unk00187B08 endingFade;

void FadeSet(s32 a, f32 b) {
    endingFade.unkC = a;
    endingFade.unk4 = b;
}
