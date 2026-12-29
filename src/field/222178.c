#include "common.h"
#include "slots.h"

extern s32 gFogColor;

void FogGetColor(s32 *arg0) {
    *arg0 = gFogColor;
}

extern s32 gFogDirty;
extern u8 gFogTable[];

void FogRestore(void) {
    if (gFogDirty != 0) {
        njSetFogColor(gFogColor);
        (*(void (**)(u8 *))njSetFogTableSlot)(gFogTable);
        gFogDirty = 0;
    }
}
