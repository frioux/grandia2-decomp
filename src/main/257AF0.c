#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4[3];
    f32 unk10[3];
    u8 pad1C[0xC];
    f32 unk28;
    f32 unk2C;
} Unk2E7230;

extern Unk2E7230 njCnkGaLights[];

void func_00257AF0(s32 index, f32 x, f32 y, f32 z) {
    njCnkGaLights[index].unk10[0] = x;
    njCnkGaLights[index].unk10[1] = y;
    njCnkGaLights[index].unk10[2] = z;
}
