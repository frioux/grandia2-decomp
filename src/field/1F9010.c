#include "common.h"
#include "slots.h"

extern u8 D_00239802;
extern s32 D_00239E60;
extern s32 D_00239E68;

void FieldDrawInit(void) {
    njControl3D(4);
    njSetConstantAttr(0xFDFFFFFF, 0);
    njSetBackColor(0, 0, 0);
    njSetBorderColor(0);
    D_00239802 = 0;
    D_00239E60 = D_00239E68;
}
