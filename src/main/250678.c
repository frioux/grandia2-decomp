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
extern s32 sysTexList;
extern s32 sysTexName;
extern s32 sysTexMem;
extern s32 sysTexBuffer;
extern s32 D_003FA8E0;
extern s32 D_003FA8E8;

void sysInputInit(void) {
    padRepeatInit();
    sysCheckVmsWarning();
}

void sysLoadLogoTexture(void) {
    s32 buffer;

    njInitTexture(&sysTexMem, 1);
    buffer = memAlloc(0x20800);
    sysTexBuffer = buffer;
    njInitTextureBuffer(buffer, 0x20000);
    sysChangeDir(&D_003FA8E0);
    njSetTextureName(&sysTexName, &D_003FA8E8, 0, 0x800000);
    njLoadTexture(&sysTexList);
    memFree(sysTexBuffer);
}
