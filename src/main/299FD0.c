/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

s32 func_00299FD0(s32 arg0) {
    int negative;
    int var_v0;
    var_v0 = arg0;
    negative = arg0 < 0;
    if (negative) {
        var_v0 = -var_v0;
    }
    return var_v0;
}
