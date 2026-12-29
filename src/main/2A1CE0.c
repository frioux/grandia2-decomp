/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _impure_ptr;
extern void _cleanup_r(s32);

void newlibCleanup(void) {
    _cleanup_r(_impure_ptr);
}
