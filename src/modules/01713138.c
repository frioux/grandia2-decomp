#include "common.h"
#include "btl_slots.h"

extern s32 func_01712968(s32);

void func_01713138(s32 a0) {
    s32 v4;
    v4 = (a0 + 0x1e40);
    if (*(s32 *)v4) {
        njSetTextureNum(3);
        njDrawTexture3DExStart(1);
        func_01712968(v4);
        njDrawTexture3DExEnd();
    }
}
