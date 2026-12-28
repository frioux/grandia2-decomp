/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

void Bfree(void *arg0, void *arg1) {
    void **temp_v0;

    if (arg1 != 0) {
        temp_v0 = (*(s32 *)((u8 *)(arg1) + 4) * 4) + *(s32 *)((u8 *)(arg0) + 0x4C);
        *(void **)((u8 *)(arg1) + 0) = (void *) *temp_v0;
        *temp_v0 = arg1;
    }
}
