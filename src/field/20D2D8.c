#include "common.h"

extern void *func_0020D248(s32);

void func_0020D2D8(void) {
    void *temp_v0;

    temp_v0 = func_0020D248(9);
    (*(s32 (**)(s32))0x1008AC)((*(s32 *)((u8 *)((*(void **)((u8 *)(temp_v0) + 0x24))) + 0x64)));
    (*(s32 *)((u8 *)((*(void **)((u8 *)(temp_v0) + 0x24))) + 0x64)) = 0;
}
