#include "common.h"
#include "btl_slots.h"

extern s32 func_015129E0(s32);

void func_015131B0(s32 a0) {
    s32 v4;
    v4 = (a0 + 0x37e0);
    if (*(s32 *)v4) {
        njSetTextureNum(3);
        njDrawTexture3DExStart(1);
        func_015129E0(v4);
        njDrawTexture3DExEnd();
    }
}
