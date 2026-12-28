#include "common.h"

extern u16 *titleTextWork;
extern u16 *D_0018BA90;
extern s32 D_0018EFA0;

void func_0017FD30(s32 x, s32 y, s32 stride, u16 color) {
    u16 *buffer = titleTextWork;
    u16 *temp_new;
    if (D_0018EFA0 == 1) {
        buffer = D_0018BA90;
    }
    temp_new = (u16 *) ((((u8 *) buffer) + ((y * stride) * 2)) + (x * 2));
    *temp_new = color;
}
