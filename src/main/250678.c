#include "common.h"

extern void padRepeatInit();
extern void sysCheckVmsWarning();
extern void sysChangeDir(s32 *);
extern void njInitTexture(s32 *, s32);
extern void njInitTextureBuffer(s32, s32);
extern void njLoadTexture(s32 *);
extern void njSetTextureName(s32 *, s32 *, s32, s32);
extern void memFree(s32);
extern s32 memAlloc(s32);
extern s32 D_002AF3A8;
extern s32 D_002B3550;
extern s32 D_002B3560;
extern s32 D_002B35A4;
extern s32 D_003FA8E0;
extern s32 D_003FA8E8;

void sysInputInit(void) {
    padRepeatInit();
    sysCheckVmsWarning();
}

void func_00250698(void) {
    s32 buffer;

    njInitTexture(&D_002B3560, 1);
    buffer = memAlloc(0x20800);
    D_002B35A4 = buffer;
    njInitTextureBuffer(buffer, 0x20000);
    sysChangeDir(&D_003FA8E0);
    njSetTextureName(&D_002B3550, &D_003FA8E8, 0, 0x800000);
    njLoadTexture(&D_002AF3A8);
    memFree(D_002B35A4);
}
