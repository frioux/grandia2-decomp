#include "common.h"
#include "slots.h"

typedef struct  {
    s32 on;
    f32 unk4;
    f32 unk8;
    s32 unkC;
} S23B270;
extern s32 gFogColor;
extern f32 D_0023B160;
extern f32 D_0023B168;
extern u8 D_249518[];
extern S23B270 gScreenFade;
extern S23B270 gScreenDim;
extern s8 gDebugEnabled;

void FogInit(void) {
    njSetFogColor(gFogColor);
    (*((void (**)(u8 *, f32, f32)) func_002590D8Slot))(D_249518, D_0023B160, D_0023B168);
    (*((void (**)(u8 *)) njSetFogTableSlot))(D_249518);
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
