#include "common.h"

extern void *func_0020D248(s32);

void func_00228030(void) {
    void *temp_v0;

    temp_v0 = func_0020D248(8);
    *(u16 *)((u8 *)(temp_v0) + 8) = (u16) (*(u16 *)((u8 *)(temp_v0) + 8) & 0xFFBF);
}
