#include "common.h"

extern void *D_003F8B9C;
extern s32 D_003F8CC4;
extern s32 D_003F9440;

void func_0028DFA8(void) {
    void *temp_a0;
    temp_a0 = *((void **) (((u8 *) D_003F8B9C) + 0x40));
    if ((*((s32 *) (((u8 *) temp_a0) + 8))) != 2) {
        *((s32 *) (((u8 *) temp_a0) + 0xAC)) = (s32) D_003F8CC4;
        *((s32 *) (((u8 *) temp_a0) + 8)) = 2;
    }
    D_003F9440 = 1;
}
