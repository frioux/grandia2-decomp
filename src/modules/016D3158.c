#include "common.h"
#include "btl_slots.h"

extern s32 func_016D2988(s32);

void func_016D3158(s32 a0) {
    s32 v4;
    v4 = (a0 + 0x5780);
    if (*(s32 *)v4) {
        njSetTextureNum(3);
        njDrawTexture3DExStart(1);
        func_016D2988(v4);
        njDrawTexture3DExEnd();
    }
}
