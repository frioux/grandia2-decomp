#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S21CF70;

extern S21CF70 D_0023B060[6];
extern u8 D_0023B0C0[];

void func_0021CEA0(f32 size) {
    D_0023B060[0].x = size * -1.0;
    D_0023B060[1].x = size;
    D_0023B060[2].y = size * -1.0;
    D_0023B060[3].y = size;
    D_0023B060[4].z = size * -1.0;
    D_0023B060[5].z = size;
    (*(void (**)(u8 *, s32, s32))0x1005D8)(D_0023B0C0, 3, 0);
}
