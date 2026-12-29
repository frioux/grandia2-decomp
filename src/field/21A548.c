#include "common.h"
#include "slots.h"

extern s32 gProfileOn;

void ProfileSetOn(s32 value) {
    gProfileOn = value;
}

s32 ProfileIsOn(void) {
    return gProfileOn;
}

extern u8 *gFieldWorkBuffer;
extern s32 gFieldModelDrawFuncs[8];
extern u8 *D_00249490;
extern u8 *D_00249494;

void FieldModelDrawFuncsInit(void) {
    gFieldModelDrawFuncs[0] = *(s32 *)njCnkEasyDrawModelSlot;
    D_00249490 = gFieldWorkBuffer;
    D_00249494 = gFieldWorkBuffer + 0x8000;
    gFieldModelDrawFuncs[1] = *(s32 *)njCnkEasyMultiDrawModelSlot;
    gFieldModelDrawFuncs[2] = *(s32 *)njCnkSimpleDrawModelSlot;
    gFieldModelDrawFuncs[3] = *(s32 *)njCnkSimpleMultiDrawModelSlot;
    gFieldModelDrawFuncs[5] = gFieldModelDrawFuncs[4] = *(s32 *)njCnkGaMultiDrawModelSlot;
    gFieldModelDrawFuncs[7] = gFieldModelDrawFuncs[6] = *(s32 *)njCnkDrawModelSlot;
}
