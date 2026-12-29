#include "common.h"
#include "slots.h"

extern s32 gFogColor;

void FogGetColor(s32 *arg0) {
    *arg0 = gFogColor;
}

extern s32 D_00249514;
extern u8 D_00249518[];

void FogRestore(void) {
    if (D_00249514 != 0) {
        njSetFogColor(gFogColor);
        (*(void (**)(u8 *))njSetFogTableSlot)(D_00249518);
        D_00249514 = 0;
    }
}
