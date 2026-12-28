/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern void func_002A44A0(s32, s16);

void func_002A3F50(void *arg0) {
    func_002A44A0(*((s32 *) (((u8 *) arg0) + 0x54)), *((s16 *) (((u8 *) arg0) + 0xE)));
    NO_TAIL_CALL();
}
