#include "common.h"

typedef struct {
    f32 unk0;
    u8 pad4[0x8];
    f32 unkC;
} S22E430_arg0;

void VecSwapXWMiniGameDraw(S22E430_arg0 *arg0) {
    f32 temp_f1;
    temp_f1 = (f32) (s32) (arg0->unk0);
    (arg0->unk0) = (f32) -(arg0->unkC);
    (arg0->unkC) = temp_f1;
}
