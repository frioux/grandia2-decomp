/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s32 _impure_ptr;

s32 __errno(void) {
    return _impure_ptr;
}
