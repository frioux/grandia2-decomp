#include "common.h"

extern s32 D_00239490;
extern s32 D_00247278;
extern s32 D_00247274;
extern s32 D_00247270;

s32 func_001FCEF8(s32 base) {
    s32 end;

    D_00247278 = base;
    D_00247274 = base;
    end = base + 0x238000;
    D_00247270 = end;
    D_00239490 = end;
    return end + 0x640;
}
