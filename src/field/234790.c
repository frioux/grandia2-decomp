#include "common.h"

void TexEntriesPin(void) {
    s32 temp_v0;
    s32 var_a0;
    void *var_v1;

    temp_v0 = **(s32 **)0x1020C0;
    var_v1 = **(void ***)0x1020BC;
    if (temp_v0 > 0) {
        var_a0 = temp_v0;
        do {
            if ((*(s32 *)((u8 *)(var_v1) + 0) != 0xFFFFFFFF) && (*(u16 *)((u8 *)(var_v1) + 0x40) == 0)) {
                *(u16 *)((u8 *)(var_v1) + 0x40) = 0x1000U;
            }
            var_a0 -= 1;
            var_v1 += 0x44;
        } while (var_a0 != 0);
    }
}

void TexEntriesUnpin(void) {
    s32 temp_v0;
    s32 var_a0;
    void *var_v1;

    temp_v0 = **(s32 **)0x1020C0;
    var_v1 = **(void ***)0x1020BC;
    if (temp_v0 > 0) {
        var_a0 = temp_v0;
        do {
            if ((*(s32 *)((u8 *)(var_v1) + 0) != 0xFFFFFFFF) && (*(u16 *)((u8 *)(var_v1) + 0x40) == 0x1000)) {
                *(u16 *)((u8 *)(var_v1) + 0x40) = 0U;
            }
            var_a0 -= 1;
            var_v1 += 0x44;
        } while (var_a0 != 0);
    }
}
