/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern void _close_r(s32, s16);

void __sclose(void *arg0) {
    _close_r(*((s32 *) (((u8 *) arg0) + 0x54)), *((s16 *) (((u8 *) arg0) + 0xE)));
    NO_TAIL_CALL();
}
