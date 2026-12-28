/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* Takes bit 8 of a flag word, clearing it. */
s32 func_0027CCF0(u32 *flags) {
    s32 old = *flags;
    s16 taken;

    *flags = old & ~0x100;
    taken = old >> 8; /* the disc narrows before masking */
    return taken & 1;
}
