/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s8 ctypeTable;

s32 func_0029A2F8(s32 arg0) {
    return (*(arg0 + (&ctypeTable))) & 3;
}
