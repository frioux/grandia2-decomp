#include "common.h"

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S22FA90_arg0;

void LightSetPositionXYZMiniGameDraw(S22FA90_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk4 = fparg0;
    arg0->unk8 = fparg1;
    arg0->unkC = fparg2;
}
