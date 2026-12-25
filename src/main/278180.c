#include "common.h"

void func_00278180(void) {
}

s32 func_00278188(void *arg0, void **arg1) {
    s32 temp_v1;

    temp_v1 = *(s32 *)((u8 *)(arg0) + 0x180008) - *(s32 *)((u8 *)(arg0) + 0x180004);
    if (temp_v1 != 0) {
        *arg1 = arg0 + *(s32 *)((u8 *)(arg0) + 0x180000);
    }
    return temp_v1;
}

void func_002781B8(void *arg0, s32 arg1) {
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_v0;
    s32 temp_v0_2;
    temp_a3 = *((s32 *) (((u8 *) arg0) + 0x180008));
    temp_t0 = *((s32 *) (((u8 *) arg0) + 0x180004));
    temp_v0 = temp_a3 - temp_t0;
    temp_v0_2 = (arg1 < temp_v0) ? (arg1) : (temp_v0);
    *((s32 *) (((u8 *) arg0) + 0x180000)) = (s32) (((s32) ((*((s32 *) (((u8 *) arg0) + 0x180000))) + temp_v0_2)) % temp_a3);
    *((s32 *) (((u8 *) arg0) + 0x180004)) = (s32) (temp_t0 + temp_v0_2);
}
