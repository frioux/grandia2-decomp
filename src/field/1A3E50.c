#include "common.h"

void FadeGet(f32 *color, f32 *rate);
void FadeSet(s32 color, f32 rate);
void FldMoveCmdGlobalAdd12(s32 code, f32 value);

void MenuScreenFade(s32 flag) {
    f32 v[2];

    FadeGet(&v[0], &v[1]);
    FadeSet(0, v[1]);
    if (flag != 0) {
        FldMoveCmdGlobalAdd12(0xF, 1.0f);
    } else {
        FldMoveCmdGlobalAdd12(0xF, 0.0f);
    }
}
