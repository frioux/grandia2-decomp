/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s8 ctypeTable;

s32 func_0029DF80(s32 arg0) {
    return (!((*(arg0 + (&ctypeTable))) & 2)) ? (arg0) : (arg0 - 0x20);
}
