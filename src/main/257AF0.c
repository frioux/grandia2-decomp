#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4[3];
    f32 unk10[3];
    u8 pad1C[0xC];
    f32 unk28;
    f32 unk2C;
} Unk2E7230;

extern Unk2E7230 njCnkSimpleMultiLights[];

void njCnkSetSimpleMultiLightPoint(s32 index, f32 x, f32 y, f32 z) {
    njCnkSimpleMultiLights[index].unk10[0] = x;
    njCnkSimpleMultiLights[index].unk10[1] = y;
    njCnkSimpleMultiLights[index].unk10[2] = z;
}
