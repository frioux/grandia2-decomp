/* score 360 - 2 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

extern s32 D_00249508;
extern u32 D_0024950C;

u32 func_0021F500(s32 *arg0) {
    u32 end = (u32)arg0;

    D_0024950C = end;
    *arg0 = 0;
    end += 0x25C;
    if (end & 0x1F) {
        end = (end & ~0x1F) + 0x20;
    }
    D_00249508 = 0;
    return end;
}
