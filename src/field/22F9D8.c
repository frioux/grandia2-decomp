#include "common.h"

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S22F9D8_arg0;

void LightSetDirectionXYZMiniGameDraw(S22F9D8_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk10 = fparg0;
    arg0->unk14 = fparg1;
    arg0->unk18 = fparg2;
}
