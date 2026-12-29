#include "common.h"
#include "slots.h"

typedef struct  {
    s32 on;
    f32 unk4;
    f32 unk8;
    s32 unkC;
} S23B270;
extern s32 gFogColor;
extern f32 gFogNear;
extern f32 gFogFar;
extern u8 gFogTable[];
extern S23B270 gScreenFade;
extern S23B270 gScreenDim;
extern s8 gDebugEnabled;

void FogInit(void) {
    njSetFogColor(gFogColor);
    (*((void (**)(u8 *, f32, f32)) njGenerateFogTable3Slot))(gFogTable, gFogNear, gFogFar);
    (*((void (**)(u8 *)) njSetFogTableSlot))(gFogTable);
    njFogEnable();
    gScreenFade.on = 1;
    gScreenFade.unk8 = 1.25f;
    gScreenFade.unkC = 0;
    {
        if (gDebugEnabled) {
            gScreenFade.unk4 = 1.0f;
        } else {
            gScreenFade.unk4 = 1.0f;
        }
    }
    gScreenDim.on = (float) 1;
    gScreenDim.unk8 = 0.8f;
    gScreenDim.unkC = 0;
    gScreenDim.unk4 = 0.0f;
    if (gDebugEnabled) {
    }
}
