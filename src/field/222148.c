#include "common.h"
#include "slots.h"

extern s32 gFogColor;

void FogSetColor(s32 arg0) {
    gFogColor = arg0;
    njSetFogColor(arg0);
}
