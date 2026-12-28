/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

s32 atoi(s32);
s64 strtol(s32, s32, s32);
s32 atoi(s32 arg0) {
    return strtol(arg0, 0, 10);
}
