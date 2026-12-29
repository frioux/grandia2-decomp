#include "common.h"

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
} S217BA8_arg0;

void LightSetColorDraw(S217BA8_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk28 = fparg0;
    arg0->unk2C = fparg1;
    arg0->unk30 = fparg2;
}
