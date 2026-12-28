/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

extern s8 ctypeTable;

s32 func_0029A2F8(s32 arg0) {
    return (*(arg0 + (&ctypeTable))) & 3;
}
