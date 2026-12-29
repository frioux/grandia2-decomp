#include "common.h"
#include "slots.h"

extern u16 D_0010CB8C;
extern void func_00108770(s32 arg0, s32 arg1);
extern void func_00108798(void);

void func_001087B0(void) {
    s32 height = 0x38;
    f32 scale;

    njSetBorderColor(0);
    switch (syCblCheckBroadcast()) {
    case 1:
        scale = 1.0f;
        height = 1;
        break;
    case 0:
        scale = 0.91f;
        break;
    case 2:
        scale = 1.09f;
        height = 0x3A;
        break;
    }
    njSetAspect(1.0f, scale);
    njChangeSystem(height, 5, 2);
    if (D_0010CB8C == 0) {
        njInitVertexBuffer(0xFFF3CB00, 0, 0x30D40, 0, 0);
        njInitPrint(0, 0, 0);
        (*(void (**)(s32))njPrintSizeSlot)(0xC);
    }
    njSetConstantAttr(0xFFFFFFFFu, 0x602000);
    (*(void (**)(void *, s32))func_00254E88Slot)(func_00108770, 0);
    (*(void (**)(void *))njSetVSyncFunctionSlot)(func_00108798);
    njSetBackColor(0, 0, 0);
}
