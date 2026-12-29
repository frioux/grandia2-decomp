#include "common.h"

extern s32 sysTextImage;
extern void memFree(s32);

void sysWarningTextFree(void) {
    memFree(sysTextImage);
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
extern S sysTextQuad;

void sysWarningQuadInit(void) {
    sysTextQuad.unk00 = 0.0f;
    sysTextQuad.unk04 = 0;
    sysTextQuad.unk08 = 0.5f;
    sysTextQuad.unk0C = 0;
    sysTextQuad.unk10 = 0;
    sysTextQuad.unk14 = 0xFFFFFFFF;
    sysTextQuad.unk18 = sysTextQuad.unk00;
    sysTextQuad.unk1C = 512.0f;
    sysTextQuad.unk20 = 0.5f;
    sysTextQuad.unk24 = sysTextQuad.unk00;
    sysTextQuad.unk28 = 1.0f;
    sysTextQuad.unk2C = 0xFFFFFFFF;
    sysTextQuad.unk30 = 1024.0f;
    sysTextQuad.unk34 = sysTextQuad.unk00;
    sysTextQuad.unk38 = 0.5f;
    sysTextQuad.unk3C = 1.0f;
    sysTextQuad.unk40 = sysTextQuad.unk00;
    sysTextQuad.unk44 = 0xFFFFFFFF;
    sysTextQuad.unk48 = 1024.0f;
    sysTextQuad.unk4C = 512.0f;
    sysTextQuad.unk50 = 0.5f;
    sysTextQuad.unk54 = 1.0f;
    sysTextQuad.unk58 = 1.0f;
    sysTextQuad.unk5C = 0xFFFFFFFF;
}
