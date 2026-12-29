#include "common.h"

void FadeGet(f32 *color, f32 *rate);
void FadeSet(s32 color, f32 rate);
void FldMoveCmdFadeLevel(s32 code, f32 value);

void MenuScreenFade(s32 flag) {
    f32 v[2];

    FadeGet(&v[0], &v[1]);
    FadeSet(0, v[1]);
    if (flag != 0) {
        FldMoveCmdFadeLevel(0xF, 1.0f);
    } else {
        FldMoveCmdFadeLevel(0xF, 0.0f);
    }
}
