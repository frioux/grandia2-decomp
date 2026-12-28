#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S21CF70;

extern S21CF70 D_0023B0D0[6];
extern u8 D_0023B130[];

void func_0021CF70(S21CF70 *pos, f32 size) {
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    size *= 0.5f;
    D_0023B0D0[0].x = x - size;
    D_0023B0D0[0].y = y;
    D_0023B0D0[0].z = z;
    D_0023B0D0[1].x = x + size;
    D_0023B0D0[1].y = y;
    D_0023B0D0[1].z = z;
    D_0023B0D0[2].x = x;
    D_0023B0D0[2].y = y - size;
    D_0023B0D0[2].z = z;
    D_0023B0D0[3].x = x;
    D_0023B0D0[3].y = y + size;
    D_0023B0D0[3].z = z;
    D_0023B0D0[4].x = x;
    D_0023B0D0[4].y = y;
    D_0023B0D0[4].z = z - size;
    D_0023B0D0[5].x = x;
    D_0023B0D0[5].y = y;
    D_0023B0D0[5].z = z + size;
    (*(void (**)(u8 *, s32, s32))0x1005D8)(D_0023B130, 3, 0);
}
