#include "common.h"

extern s32 gShadowYaw;
extern s32 gShadowPitch;
extern void * FldPointLightGet(s32);
extern void VecToAngles(void *, s32 *, s32 *);

void ShadowUpdateAngles(void) {
    u8 sp[16];
    VecToAngles(FldPointLightGet(1) + 0x10, sp, (sp + 0x4));
    gShadowYaw = (*(s32 *)(sp + 0x4)) + 0x8000;
    gShadowPitch = (*(s32 *)(sp + 0x0));
}
