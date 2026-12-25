#include "common.h"

void func_0010AF20(void *arg0, s32 arg1) {
    s32 temp_v0;

    (*(s32 *)((u8 *)(arg0) + 0)) = (*(s32 (**)(s32))0x1017A8)(arg1 * 8);
    temp_v0 = (*(s32 (**)(s32))0x1017A8)(arg1 * 4);
    (*(s32 *)((u8 *)(arg0) + 0xC)) = arg1;
    (*(s32 *)((u8 *)(arg0) + 4)) = temp_v0;
    (*(s32 *)((u8 *)(arg0) + 8)) = 0;
}
