/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

s32 atoi(s32);
s64 strtol(s32, s32, s32);
s32 atoi(s32 arg0) {
    return strtol(arg0, 0, 10);
}
