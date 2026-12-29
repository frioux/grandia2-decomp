#include "common.h"

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S22F9B8_arg0;

typedef struct {
    f32 unk0;
} S22F9B8_arg1;

unsigned long long LightGetDirectionMiniGameDraw(S22F9B8_arg0 *arg0, S22F9B8_arg1 *arg1) {
    arg1->unk0 = (f32) (arg0->unk10);
    arg1 = ((u8 *) arg1) + 0x4;
    *((f32 *) arg1) = (f32) (arg0->unk14);
    *((f32 *) (((u8 *) ((u8 *) arg1 + 0x2)) + 0x2)) = (f32) (arg0->unk18);
}
