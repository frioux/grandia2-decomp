#include "common.h"

typedef struct {
    f32 x, y, z;
    u8 padC[0x20];
} Unk164BA0;

extern f32 D_00164B80[];
extern Unk164BA0 D_00164BA0[];

void func_00121A68(s32 i, f32 x, f32 y, f32 z) {
    f32 *v;

    if (i >= 0) {
        if (i < 0x10) {
            v = &D_00164BA0[i].x;
        } else {
            v = D_00164B80;
        }
        *v++ = x;
        *v++ = y;
        *v = z;
    }
}
