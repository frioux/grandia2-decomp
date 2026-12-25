#include "common.h"

extern s32 *D_00246D90[];

void *func_001D52B8(void) {
    s32 *temp_a0;
    s32 temp_v1;
    temp_a0 = D_00246D90[0];
    temp_v1 = *temp_a0;
    *temp_a0 = temp_v1 + 1;
    return (s32 *) (((u8 *) temp_a0) + ((temp_v1 * 0x58) + 4));
}
