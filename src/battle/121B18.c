#include "common.h"

typedef struct {
    f32 x, y, z, w;
    u8 pad10[0x1C];
} Unk164BAC;

extern f32 D_00164B60[];
extern Unk164BAC D_00164BAC[];

void func_00121B18(s32 i, f32 x, f32 y, f32 z, f32 w) {
    f32 *v;

    if (i >= 0) {
        if (i < 0x10) {
            v = &D_00164BAC[i].x;
        } else {
            v = D_00164B60;
        }
        *v++ = x;
        *v++ = y;
        *v++ = z;
        *v = w;
    }
}
