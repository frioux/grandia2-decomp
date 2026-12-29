#include "common.h"

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S217CC8_arg0;

void LightGetPositionXYZDraw(S217CC8_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk4;
    *arg2 = arg0->unk8;
    *arg3 = arg0->unkC;
}

typedef struct {
    u8 pad0[0x3];
    u8 unk3;
} S217CE8_arg0;

void LightOnDraw(S217CE8_arg0 *arg0) {
    arg0->unk3 = (u8) (arg0->unk3 | 1);
}

void LightOffDraw(S217CE8_arg0 *arg0) {
    arg0->unk3 = (u8) (arg0->unk3 & 0xFE);
}
