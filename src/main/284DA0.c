/* Third-party library code (newlib, fdlibm-derived): see THIRD_PARTY.md. */
#include "common.h"

extern void dpcmp(s64, s64);

s32 matherr(void *arg0) {
    s64 temp_a0;

    temp_a0 = *(s64 *)((u8 *)(arg0) + 8);
    dpcmp(temp_a0, temp_a0);
    return 0;
}
