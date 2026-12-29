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
extern S23B270 D_0023B270;
extern S23B270 D_0023B260;
extern s8 gDebugEnabled;

void FogInit(void) {
    njSetFogColor(gFogColor);
    (*((void (**)(u8 *, f32, f32)) func_002590D8Slot))(D_249518, D_0023B160, D_0023B168);
    (*((void (**)(u8 *)) njSetFogTableSlot))(D_249518);
    njFogEnable();
    D_0023B270.on = 1;
    D_0023B270.unk8 = 1.25f;
    D_0023B270.unkC = 0;
    {
        if (gDebugEnabled) {
            D_0023B270.unk4 = 1.0f;
        } else {
            D_0023B270.unk4 = 1.0f;
        }
    }
    D_0023B260.on = (float) 1;
    D_0023B260.unk8 = 0.8f;
    D_0023B260.unkC = 0;
    D_0023B260.unk4 = 0.0f;
    if (gDebugEnabled) {
    }
}
