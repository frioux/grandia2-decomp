#include "common.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} S23B218;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} S224F30;

extern S23B218 D_0023B218[8];

void func_00224F30(s32 arg0, S224F30 *arg1) {
    arg0 &= 7;
    if (arg1->x > 0) {
        D_0023B218[arg0].x = arg1->x;
    }
    D_0023B218[arg0].y = arg1->y;
    if (arg1->z < 0) {
        D_0023B218[arg0].z = 0;
    } else if (arg1->z >= 0x100) {
        D_0023B218[arg0].z = 0xFF;
    } else {
        D_0023B218[arg0].z = arg1->z;
    }
    D_0023B218[arg0].w = arg1->w & 1;
}
