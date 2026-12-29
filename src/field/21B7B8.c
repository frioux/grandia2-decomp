#include "common.h"

extern s32 D_0023B058;
extern s32 D_0023B05C;
extern void * FldPointLightGet(s32);
extern void VecToAngles(void *, s32 *, s32 *);

void ShadowUpdateAngles(void) {
    u8 sp[16];
    VecToAngles(FldPointLightGet(1) + 0x10, sp, (sp + 0x4));
    D_0023B058 = (*(s32 *)(sp + 0x4)) + 0x8000;
    D_0023B05C = (*(s32 *)(sp + 0x0));
}
