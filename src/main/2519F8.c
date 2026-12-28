#include "common.h"

extern s32 D_002E4FD0;
extern void EffSpawnModelEffects(s32);

void func_002519F8(void) {
    EffSpawnModelEffects(D_002E4FD0);
}

typedef struct {
    f32 unk00;
    s32 unk04;
    f32 unk08;
    s32 unk0C;
    s32 unk10;
    u32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    u32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    u32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    u32 unk5C;
} S;
extern S D_002E5030;

void func_00251A08(void) {
    D_002E5030.unk00 = 0.0f;
    D_002E5030.unk04 = 0;
    D_002E5030.unk08 = 0.5f;
    D_002E5030.unk0C = 0;
    D_002E5030.unk10 = 0;
    D_002E5030.unk14 = 0xFFFFFFFF;
    D_002E5030.unk18 = D_002E5030.unk00;
    D_002E5030.unk1C = 512.0f;
    D_002E5030.unk20 = 0.5f;
    D_002E5030.unk24 = D_002E5030.unk00;
    D_002E5030.unk28 = 1.0f;
    D_002E5030.unk2C = 0xFFFFFFFF;
    D_002E5030.unk30 = 1024.0f;
    D_002E5030.unk34 = D_002E5030.unk00;
    D_002E5030.unk38 = 0.5f;
    D_002E5030.unk3C = 1.0f;
    D_002E5030.unk40 = D_002E5030.unk00;
    D_002E5030.unk44 = 0xFFFFFFFF;
    D_002E5030.unk48 = 1024.0f;
    D_002E5030.unk4C = 512.0f;
    D_002E5030.unk50 = 0.5f;
    D_002E5030.unk54 = 1.0f;
    D_002E5030.unk58 = 1.0f;
    D_002E5030.unk5C = 0xFFFFFFFF;
}
