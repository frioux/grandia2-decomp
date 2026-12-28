/* score 10 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    s32 on;
    f32 unk4;
    f32 unk8;
    s32 unkC;
} S23B270;
extern s32 D_0023B17C;
extern f32 D_0023B160;
extern f32 D_0023B168;
extern u8 D_249518[];
extern S23B270 D_0023B270;
extern S23B270 D_0023B260;
extern s8 D_002397FD;

void func_00221DF0(void) {
    (*((void (**)(s32)) 0x1009A4))(D_0023B17C);
    (*((void (**)(u8 *, f32, f32)) 0x100694))(D_249518, D_0023B160, D_0023B168);
    (*((void (**)(u8 *)) 0x1009AC))(D_249518);
    (*((void (**)(void)) 0x100670))();
    D_0023B270.on = 1;
    D_0023B270.unk8 = 1.25f;
    D_0023B270.unkC = 0;
    {
        if (D_002397FD) {
            D_0023B270.unk4 = 1.0f;
        } else {
            D_0023B270.unk4 = 1.0f;
        }
    }
    D_0023B260.on = (float) 1;
    D_0023B260.unk8 = 0.8f;
    D_0023B260.unk4 = 0;
    D_0023B260.unkC = 0;
    if (D_002397FD) {
    }
}
