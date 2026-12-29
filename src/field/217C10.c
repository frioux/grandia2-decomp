#include "common.h"

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S217C10_arg0;

void LightGetDirectionXYZDraw(S217C10_arg0 *arg0, f32 *arg1) {
    *arg1 = arg0->unk10;
    *arg1 = arg0->unk14;
    *arg1 = arg0->unk18;
}

typedef struct {
    u8 pad0[0x3C];
    f32 unk3C;
    f32 unk40;
} S217C30_arg0;

void LightSetIntensityDraw(S217C30_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk3C = fparg0;
    arg0->unk40 = fparg1;
}
