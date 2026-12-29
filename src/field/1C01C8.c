#include "common.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    f32 x;
    f32 y;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
} Unk1C01D8;
extern Unk1C01D8 D_00237938;

void MenuWheelClear(void) {
    D_00237938.unk0 = 0;
}

void MenuWheelInit(void) {
    Point unused;

    unused.x = 0.0f;
    unused.y = 0.0f;
    unused.z = 0.0f;
    D_00237938.unk0 = 0x10;
    D_00237938.unk4 = 0;
    D_00237938.unkC = 0;
    D_00237938.unk8 = 0;
    D_00237938.x = 320.0f;
    D_00237938.y = -120.0f;
    D_00237938.unk20 = 0;
    D_00237938.unk24 = 0;
    D_00237938.unk28 = 0;
    D_00237938.unk2C = -0.025f;
    D_00237938.unk30 = 320.0f;
    D_00237938.unk34 = -120.0f;
}
