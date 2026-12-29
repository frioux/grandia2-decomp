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

void njCnkSetSimpleMultiLightRange(s32 index, f32 a, f32 b) {
    njCnkSimpleMultiLights[index].unk28 = a;
    njCnkSimpleMultiLights[index].unk2C = b;
}
