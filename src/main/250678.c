#include "common.h"

extern void func_00251060();
extern void func_00251568();
extern void func_00251E60(s32 *);
extern void njInitTexture(s32 *, s32);
extern void njInitTextureBuffer(s32, s32);
extern void njLoadTexture(s32 *);
extern void njSetTextureName(s32 *, s32 *, s32, s32);
extern void EffSpawnModelEffects(s32);
extern s32 func_0025F090(s32);
extern s32 D_002AF3A8;
extern s32 D_002B3550;
extern s32 D_002B3560;
extern s32 D_002B35A4;
extern s32 D_003FA8E0;
extern s32 D_003FA8E8;

void func_00250678(void) {
    func_00251060();
    func_00251568();
}

void func_00250698(void) {
    s32 buffer;

    njInitTexture(&D_002B3560, 1);
    buffer = func_0025F090(0x20800);
    D_002B35A4 = buffer;
    njInitTextureBuffer(buffer, 0x20000);
    func_00251E60(&D_003FA8E0);
    njSetTextureName(&D_002B3550, &D_003FA8E8, 0, 0x800000);
    njLoadTexture(&D_002AF3A8);
    EffSpawnModelEffects(D_002B35A4);
}
