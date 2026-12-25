#include "common.h"

typedef struct {
    s32 active;
    f32 alpha;
    s32 unk8;
    s32 unkC;
    f32 target;
    f32 step;
} Fade17FAB0;

extern Fade17FAB0 D_0017FAB0;

void func_00179438(s32 mode) {
    switch (mode) {
    case 0:
        D_0017FAB0.active = 1;
        D_0017FAB0.step = -0.06f;
        D_0017FAB0.target = 0.0f;
        break;
    case 1:
        D_0017FAB0.active = mode;
        D_0017FAB0.target = 1.0f;
        D_0017FAB0.step = 0.02f;
        break;
    }
}
