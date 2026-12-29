#include "common.h"

extern void ModelPlistScrollUv(s32, s16, s16);

void ModelTreeScrollUv(void *arg0, s16 arg1, s16 arg2) {
    void *temp_a0;
    void *temp_a0_2;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)(arg0) + 4);
    if (temp_v0 != 0) {
        ModelPlistScrollUv(*(s32 *)((u8 *)(temp_v0) + 4), arg1, arg2);
    }
    temp_a0 = *(void **)((u8 *)(arg0) + 0x2C);
    if (temp_a0 != 0) {
        ModelTreeScrollUv(temp_a0, arg1, arg2);
    }
    temp_a0_2 = *(void **)((u8 *)(arg0) + 0x30);
    if (temp_a0_2 != 0) {
        ModelTreeScrollUv(temp_a0_2, arg1, arg2);
    }
}
