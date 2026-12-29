#include "common.h"

typedef struct {
    u8 pad0[0x3C];
    f32 unk3C;
    f32 unk40;
} S22FA18_arg0;

void LightGetIntensityMiniGameDraw(S22FA18_arg0 *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = arg0->unk3C;
    *arg2 = arg0->unk40;
}

typedef struct {
    u8 pad0[0x34];
    f32 unk34;
    f32 unk38;
} S22FA30_arg0;

void LightSetSpotAnglesMiniGameDraw(S22FA30_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk34 = fparg0;
    arg0->unk38 = fparg1;
}

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
    f32 unk20;
} S22FA40_arg0;

void LightSetRangeMiniGameDraw(S22FA40_arg0 *arg0, f32 fparg0, f32 fparg1) {
    arg0->unk1C = fparg0;
    arg0->unk20 = fparg1;
}
