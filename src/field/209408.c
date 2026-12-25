#include "common.h"

extern void func_001F8380(s32);
extern void *D_0023A878;

void *func_00209408(void) {
    s32 *temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    temp_s0 = *((s32 **) (((u8 *) D_0023A878) + 0x20));
    temp_s2 = *temp_s0;
    temp_s1 = temp_s2 + 1;
    if ((*((s32 *) (((u8 *) D_0023A878) + 8))) < temp_s1) {
        func_001F8380(0xA);
    }
    *temp_s0 = temp_s1;
    return (s32 *) (((u8 *) temp_s0) + ((temp_s2 * 0x44) + 4));
}
